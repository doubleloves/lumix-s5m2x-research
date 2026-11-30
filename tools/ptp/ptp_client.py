#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ptp_client.py -- minimal PTP client for Panasonic LUMIX bodies.

Read-only: it opens a session, reads properties and capability descriptors.
There is deliberately no CLI path that writes a setting.

Requirements
    pip install pyusb
    Windows: bind the camera to WinUSB/libusb with Zadig (the camera's PTP
    interface is a vendor class, so the default driver will not work).
    Linux: needs a udev rule or root for the USB device node.

Camera setup
    Menu -> Setup -> USB -> USB mode -> "PC(Tether)", then connect the cable.
    (In "PC(Storage)" mode the camera exposes two card readers and no PTP.)

Usage
    python ptp_client.py list
    python ptp_client.py info
    python ptp_client.py props
    python ptp_client.py get 0x020000A3
    python ptp_client.py cap 0x02000010
    python ptp_client.py cap-dump caps/
    python ptp_client.py status
    python ptp_client.py raw 0x9104 --data-in
"""
import argparse
import os
import struct
import sys
import time

try:
    import usb.core
    import usb.util
except ImportError:  # pragma: no cover
    sys.exit("pyusb is required: pip install pyusb")

PANASONIC_VID = 0x04DA
PTP_CLASS = (6, 1, 1)

CT_CMD, CT_DATA, CT_RESP, CT_EVENT = 1, 2, 3, 4

OP_GetDeviceInfo = 0x1001
OP_OpenSession = 0x1002
OP_CloseSession = 0x1003
OP_GetStorageIDs = 0x1004
OP_GetObjectHandles = 0x1007

OP_LumixOpenSession = 0x9102
OP_LumixCloseSession = 0x9103
OP_LumixGetDeviceID = 0x9104
OP_LumixGetCapabilityInfoSize = 0x9107
OP_LumixGetCapabilityInfo = 0x9108
OP_LumixGetRecInfo = 0x9402
OP_LumixGetSetupInfo = 0x940A
OP_LumixGetParamInfo = 0x9414

OPCODES = {
    0x1001: "GetDeviceInfo", 0x1002: "OpenSession", 0x1003: "CloseSession",
    0x9102: "LumixOpenSession", 0x9103: "LumixCloseSession", 0x9104: "LumixGetDeviceID",
    0x9107: "LumixGetCapabilityInfoSize", 0x9108: "LumixGetCapabilityInfo",
    0x9109: "LumixGetParamNum", 0x9402: "GetRecInfo", 0x9403: "SetRecInfo",
    0x940A: "GetSetupInfo", 0x940B: "SetSetupInfo",
    0x9414: "GetParamInfo", 0x9415: "SetParamInfo", 0x9421: "ExportConfigFile",
}

RC = {
    0x2001: "OK", 0x2002: "GeneralError", 0x2003: "SessionNotOpen",
    0x2004: "InvalidTransactionID", 0x2005: "OperationNotSupported",
    0x2006: "ParameterNotSupported", 0x2019: "DevicePropNotSupported",
    0x201D: "InvalidParameter", 0x201E: "SessionAlreadyOpen",
}


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def rc_name(code):
    return RC.get(code, "0x%04X" % code)


# --------------------------------------------------------------------------- PTP

class PTPError(Exception):
    pass


class PTPSession:
    def __init__(self, dev):
        self.dev = dev
        self.tid = 0
        self.out_ep = self.in_ep = self.evt_ep = None
        cfg = dev.get_active_configuration()
        for intf in cfg:
            if (intf.bInterfaceClass, intf.bInterfaceSubClass,
                    intf.bInterfaceProtocol) != PTP_CLASS:
                continue
            for ep in intf:
                etype = usb.util.endpoint_type(ep.bmAttributes)
                edir = usb.util.endpoint_direction(ep.bEndpointAddress)
                if etype == usb.util.ENDPOINT_TYPE_INTR and edir == usb.util.ENDPOINT_IN:
                    self.evt_ep = ep.bEndpointAddress
                elif etype == usb.util.ENDPOINT_TYPE_BULK:
                    if edir == usb.util.ENDPOINT_OUT:
                        self.out_ep = ep.bEndpointAddress
                    else:
                        self.in_ep = ep.bEndpointAddress
        if not self.out_ep or not self.in_ep:
            raise PTPError("no PTP bulk endpoints; is the camera in PC(Tether) mode?")

    # -- low level ---------------------------------------------------------
    def _write(self, buf):
        self.dev.write(self.out_ep, buf, timeout=5000)

    def _read_chunk(self, size=1 << 20, timeout=4000):
        try:
            return bytes(self.dev.read(self.in_ep, size, timeout=timeout))
        except usb.core.USBTimeoutError:
            return b""

    @staticmethod
    def _container(ctype, code, tid, params=(), data=b""):
        n = 12 + 4 * len(params) + len(data)
        head = struct.pack("<IHHI", n, ctype, code, tid)
        return head + b"".join(struct.pack("<I", p & 0xFFFFFFFF) for p in params) + data

    def transact(self, code, params=(), data=None, timeout=8000):
        """Send one operation. Returns (response_code, data_bytes)."""
        self.tid = (self.tid + 1) & 0xFFFFFFFF
        tid = self.tid
        self._write(self._container(CT_CMD, code, tid, params))

        if data is not None:
            payload = data
            while True:
                chunk = payload[:1 << 19]
                payload = payload[len(chunk):]
                more = 0x02 if payload else 0x01
                self._write(struct.pack("<IHHI", 12 + len(chunk), CT_DATA, more, tid) + chunk)
                if not payload:
                    break

        got = b""
        resp = None
        deadline = time.time() + timeout / 1000.0
        while time.time() < deadline:
            buf = self._read_chunk()
            if not buf:
                break
            off = 0
            while off + 12 <= len(buf):
                ln, ct, cc, rtid = struct.unpack_from("<IHHI", buf, off)
                if ln < 12 or off + ln > len(buf):
                    break
                body = buf[off + 12:off + ln]
                if ct == CT_DATA:
                    got += body
                elif ct == CT_RESP:
                    resp = (cc, rtid)
                off += ln
            if resp:
                break
        if resp is None:
            raise PTPError("no response (session not open?)")
        return resp[0], got

    # -- convenience -------------------------------------------------------
    def lumix_open(self):
        rc, _ = self.transact(OP_LumixOpenSession, [0x00010001])
        return rc

    def get_property(self, code):
        return self.transact(OP_LumixGetRecInfo, [code])

    def capability_size(self, obj):
        rc, data = self.transact(OP_LumixGetCapabilityInfoSize, [obj])
        if rc != 0x2001 or len(data) < 4:
            return rc, 0
        return rc, u32(data, 0)

    def capability(self, obj):
        rc, size = self.capability_size(obj)
        if rc != 0x2001:
            return rc, b""
        rc, data = self.transact(OP_LumixGetCapabilityInfo, [obj])
        return rc, data

    def param_info(self, obj):
        return self.transact(OP_LumixGetParamInfo, [obj])


# ----------------------------------------------------------------- DeviceInfo

class Cursor:
    def __init__(self, buf):
        self.b = buf
        self.o = 0

    def take(self, n):
        if self.o + n > len(self.b):
            raise PTPError("DeviceInfo truncated")
        v = self.b[self.o:self.o + n]
        self.o += n
        return v

    def u16(self):
        return struct.unpack("<H", self.take(2))[0]

    def u32(self):
        return struct.unpack("<I", self.take(4))[0]

    def u32_array(self):
        n = self.u32()
        return [self.u16() for _ in range(n)]

    def string(self):
        """PTP string: 1-byte length (including NUL) + UTF-16LE."""
        n = self.take(1)[0]
        if n == 0:
            return ""
        raw = self.take(n * 2)
        return raw.decode("utf-16-le", "replace").rstrip("\x00")


def parse_device_info(b):
    c = Cursor(b)
    info = {}
    info["standard_version"] = c.u16()
    info["vendor_extension_id"] = c.u32()
    info["vendor_extension_version"] = c.u16()
    info["vendor_extension_desc"] = c.take(64).split(b"\x00")[0].decode("latin1")
    info["functional_mode"] = c.u16()
    info["operations"] = c.u32_array()
    info["events"] = c.u32_array()
    info["properties"] = c.u32_array()
    info["capture_formats"] = c.u32_array()
    info["image_formats"] = c.u32_array()
    info["manufacturer"] = c.string()
    info["model"] = c.string()
    info["device_version"] = c.string()
    info["serial"] = c.string()
    return info


# ------------------------------------------------------------ capability TLV

def decode_records(buf, start=0, end=None, depth=0):
    """Decode the 0x9108 record stream. Returns a list of dicts.

    record := [u32 code][u32 payloadLen][payload]
      group  : payloadLen == 20, payload[0] == 0x14
               payload[+12] nchild, payload[+16] childBytes
      value  : payload[0] == 0, payload[+20] valueType
    """
    if end is None:
        end = len(buf)
    out = []
    off = start
    guard = 0
    while off + 8 <= end and guard < 4096:
        guard += 1
        code, plen = u32(buf, off), u32(buf, off + 4)
        if plen < 4 or off + 8 + plen > end:
            break
        payload = buf[off + 8: off + 8 + plen]
        node = {"code": code, "depth": depth, "children": [], "value": None}
        if plen >= 20 and u32(payload, 0) == 0x14:
            nchild = u32(payload, 12)
            child_bytes = u32(payload, 16)
            node["kind"] = "group"
            node["nchild"] = nchild
            node["child_bytes"] = child_bytes
            cstart = off + 8 + 20
            node["children"] = decode_records(buf, cstart, min(cstart + child_bytes, end), depth + 1)
        else:
            node["kind"] = "value"
            if plen >= 24:
                vsize = u32(payload, 16) - 2
                vtype = u32(payload, 20)
                body = payload[24:]
                node["vsize"] = vsize
                node["vtype"] = vtype
                node["value"] = decode_value(vtype, body, vsize)
        out.append(node)
        off += 8 + plen
    return out


def decode_value(vtype, body, vsize):
    """Decode the value body.

    enum  (type 2): [current: vsize][count: u32][count x vsize]   (packed, count is unaligned)
    range (type 1): [reserved: vsize][min][max][step]
    """
    if vsize not in (2, 4):
        return {"type": vtype, "raw": body.hex()}
    fmt = "<H" if vsize == 2 else "<I"

    def rd(o):
        return struct.unpack_from(fmt, body, o)[0]

    try:
        if vtype == 2 and len(body) >= vsize + 4:
            cur = rd(0)
            count = u32(body, vsize)
            need = vsize + 4 + count * vsize
            if need > len(body):          # tolerate a truncated descriptor
                count = max(0, (len(body) - vsize - 4) // vsize)
            vals = [rd(vsize + 4 + i * vsize) for i in range(count)]
            return {"type": "enum", "current": cur, "values": vals}
        if vtype == 1 and len(body) >= 4 * vsize:
            return {"type": "range",
                    "min": rd(vsize),
                    "max": rd(2 * vsize),
                    "step": rd(3 * vsize)}
    except struct.error:
        pass
    return {"type": vtype, "raw": body.hex()}


def top_level_span(data):
    """Bytes consumed by the record stream at the top level (0 = malformed)."""
    off = 0
    while off + 8 <= len(data):
        plen = u32(data, off + 4)
        if plen < 4 or off + 8 + plen > len(data):
            break
        off += 8 + plen
    return off


def dump_tree(nodes, indent=0):
    for n in nodes:
        pad = "  " * indent
        if n["kind"] == "group":
            print("%s[group 0x%08X] nchild=%d bytes=%d"
                  % (pad, n["code"], n["nchild"], n["child_bytes"]))
            dump_tree(n["children"], indent + 1)
        else:
            v = n.get("value") or {}
            if v.get("type") == "enum":
                print("%s[%2d] type2  cur=%s  choices=%d %s"
                      % (pad, n["code"], v.get("current"), len(v.get("values", [])),
                         v.get("values", [])[:8]))
            elif v.get("type") == "range":
                print("%s[%2d] type1  min=%s max=%s step=%s"
                      % (pad, n["code"], v["min"], v["max"], v["step"]))
            else:
                print("%s[%2d] type%s %s" % (pad, n["code"], v.get("type"), v.get("raw", "")[:40]))


# ---------------------------------------------------------------------- device

def backend():
    try:
        import libusb_package
        return libusb_package.get_libusb1_backend()
    except Exception:
        return None


def find_devices():
    kw = dict(find_all=True, idVendor=PANASONIC_VID)
    be = backend()
    if be is not None:
        kw["backend"] = be
    return list(usb.core.find(**kw))


def pick(pid=None):
    devs = find_devices()
    if not devs:
        sys.exit("no Panasonic USB device found (VID 0x04DA)")
    if pid is not None:
        devs = [d for d in devs if d.idProduct == pid]
        if not devs:
            sys.exit("no device with PID 0x%04X" % pid)
    if len(devs) > 1:
        print("multiple devices; pass --pid 0x2382 to choose:", file=sys.stderr)
        for d in devs:
            print("  %04X:%04X bus=%s addr=%s" % (d.idVendor, d.idProduct, d.bus, d.address),
                  file=sys.stderr)
    dev = devs[0]
    try:
        dev.set_configuration()
    except usb.core.USBError:
        pass
    return dev


# ------------------------------------------------------------------ commands

def cmd_list(a):
    devs = find_devices()
    if not devs:
        print("no Panasonic USB device (VID 0x04DA) found")
        return 1
    for d in devs:
        print("%04X:%04X  bus=%s addr=%s  %s"
              % (d.idVendor, d.idProduct, d.bus, d.address,
                 usb.util.get_string(d, d.iProduct) or ""))
    return 0


def cmd_info(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    rc, data = s.transact(OP_GetDeviceInfo)
    print("GetDeviceInfo: %s, %d bytes" % (rc_name(rc), len(data)))
    if data:
        info = parse_device_info(data)
        for k in ("manufacturer", "model", "device_version", "serial",
                  "standard_version", "vendor_extension_desc"):
            print("  %-22s %s" % (k, info[k]))
        print("  %-22s %d" % ("operations", len(info["operations"])))
        print("  %-22s %s" % ("private ops",
                              " ".join("0x%04X" % o for o in info["operations"]
                                       if o >= 0x9000)))
    rc, _ = s.transact(OP_OpenSession, [1])
    print("OpenSession: %s" % rc_name(rc))
    rc = s.lumix_open()
    print("LumixOpenSession(0x00010001): %s" % rc_name(rc))
    return 0


def cmd_props(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    rc = s.lumix_open()
    if rc != 0x2001:
        print("LumixOpenSession failed: %s" % rc_name(rc))
        return 1
    print("scanning 0x02000000..0x02000200 (readable properties only)\n")
    for code in range(0x02000000, 0x02000200):
        rc, data = s.get_property(code)
        if rc == 0x2001 and data:
            head = " ".join("%02x" % b for b in data[:16])
            print("0x%08X  %3d B  %s" % (code, len(data), head))
    return 0


def cmd_get(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    s.lumix_open()
    code = int(a.code, 0)
    rc, data = s.get_property(code)
    print("0x%08X: %s, %d bytes" % (code, rc_name(rc), len(data)))
    print("  " + data.hex())
    for i in range(0, len(data) - 3, 4):
        print("  +0x%02X = 0x%08X (%d)" % (i, u32(data, i), u32(data, i)))
    return 0


def cmd_cap(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    s.lumix_open()
    obj = int(a.obj, 0)
    rc, data = s.capability(obj)
    print("0x%08X: %s, %d bytes" % (obj, rc_name(rc), len(data)))
    if not data:
        return 1
    nodes = decode_records(data)
    dump_tree(nodes)
    print("\nrecords: %d, decoded bytes: %d/%d" % (len(nodes), top_level_span(data), len(data)))
    return 0


def cmd_cap_dump(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    s.lumix_open()
    os.makedirs(a.out, exist_ok=True)
    ok = fail = 0
    for code in range(0x01000000, 0x01000100):
        rc, data = s.capability(code)
        if rc == 0x2001 and data:
            with open(os.path.join(a.out, "cap_%08X.bin" % code), "wb") as f:
                f.write(data)
            ok += 1
        else:
            fail += 1
    print("wrote %d capability blobs to %s (%d unsupported)" % (ok, a.out, fail))
    return 0


def cmd_status(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    s.lumix_open()
    ids = [0x12000011, 0x12000012, 0x12000015, 0x16000010, 0x120100A0, 0x12010040]
    for obj in ids:
        rc, data = s.param_info(obj)
        print("0x%08X  %-20s %s" % (obj, rc_name(rc), data.hex() if data else ""))
    return 0


def cmd_raw(a):
    dev = pick(a.pid)
    s = PTPSession(dev)
    s.transact(OP_OpenSession, [1])
    if a.lumix:
        s.lumix_open()
    code = int(a.code, 0)
    params = [int(p, 0) for p in a.params]
    rc, data = s.transact(code, params)
    print("0x%04X %-32s -> %s, %d bytes" % (code, OPCODES.get(code, "?"), rc_name(rc), len(data)))
    if data:
        print(data.hex())
    return 0


def main():
    ap = argparse.ArgumentParser(description="LUMIX PTP client (read-only)")
    ap.add_argument("--pid", type=lambda s: int(s, 0), default=None,
                    help="USB product id, e.g. 0x2382")
    sub = ap.add_subparsers(dest="cmd")

    p = sub.add_parser("list"); p.set_defaults(f=cmd_list)
    p = sub.add_parser("info"); p.set_defaults(f=cmd_info)
    p = sub.add_parser("props"); p.set_defaults(f=cmd_props)
    p = sub.add_parser("status"); p.set_defaults(f=cmd_status)

    p = sub.add_parser("get"); p.add_argument("code"); p.set_defaults(f=cmd_get)
    p = sub.add_parser("cap"); p.add_argument("obj"); p.set_defaults(f=cmd_cap)
    p = sub.add_parser("cap-dump"); p.add_argument("out"); p.set_defaults(f=cmd_cap_dump)

    p = sub.add_parser("raw")
    p.add_argument("code")
    p.add_argument("params", nargs="*")
    p.add_argument("--lumix", action="store_true", help="call 0x9102 first")
    p.set_defaults(f=cmd_raw)

    a = ap.parse_args()
    if not getattr(a, "f", None):
        ap.print_help()
        return 2
    try:
        return a.f(a)
    except PTPError as e:
        print("PTP error: %s" % e)
        return 1


if __name__ == "__main__":
    sys.exit(main())
