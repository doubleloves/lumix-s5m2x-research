#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""prop 注册表解码（纯离线）
- app 内三张表：value 表 / 3B 描述符表 / 指针表 / 反相表
- 还原 prop(id) = [可选反相] bit(index&0xF) of u32@ptr[index>>4]
- 解析 WF16 盲刷门用到的 0x40/0x43/0x78/0x7C/0x89
- 与真机服务模式页 0D151000 的实测值对照，输出 evidence/prop_registry.json
"""
import json
import struct

ROOT = "<workspace>"
APP = ROOT + "/work/compress_pr_app.bin"
PAGE = ROOT + "/analysis/443-S5M2X_V27_交付包/11_真机服务模式/page_0D151000.bin"
OUT = ROOT + "/analysis/443-deep-data/01-boot/evidence/prop_registry.json"

app = open(APP, "rb").read()
B = 0x11CA36000
T1 = 0x1E8AD20      # value 表（u32[id]），file 偏移
DESC = 0x2248160    # 3 B 描述符表，file 偏移
PTAB = 0x22487A8    # 指针表（u64[index>>4]），file 偏移
INV = 0x1E8B200     # 反相标志表（u8[id]），file 偏移
MAGIC = 0x11D228C80  # prop() 入口 VA（file 0x7F2C80）

page = open(PAGE, "rb").read() if __import__("os").path.exists(PAGE) else None


def word(addr):
    if page is None:
        return None
    off = addr & 0xFFF
    return struct.unpack_from("<I", page, off)[0] if off + 4 <= len(page) else None


def resolve(pid):
    idx = struct.unpack_from("<I", app, T1 + pid * 4)[0]
    rec = dict(prop=pid, idx=idx)
    if idx > 0x190:
        rec["kind"] = "special"
        return rec
    d = app[DESC + idx * 3:DESC + idx * 3 + 3]
    rec["desc"] = d.hex()
    if (d[2] & 0x60) == 0:
        rec["kind"] = "non-bit"
        return rec
    ptr = struct.unpack_from("<Q", app, PTAB + (idx >> 4) * 8)[0]
    bit = idx & 0xF
    inv = app[INV + pid]
    rec.update(kind="bit", ptr=ptr, bit=bit, invert=inv,
               rawword=(word(ptr) if ptr and ptr < 0x100000000 else None))
    if rec["rawword"] is not None:
        b = (rec["rawword"] >> bit) & 1
        rec["prop_value"] = (b ^ 1) if inv else b
    return rec


res = {hex(p).replace("0x", "0x"): resolve(p) for p in (0x40, 0x43, 0x78, 0x7C, 0x89, 0x8A)}

out = {
    "app": APP,
    "app_sha256": __import__("hashlib").sha256(app).hexdigest(),
    "prop_entry": hex(MAGIC),
    "tables": {"value_u32": hex(T1), "descriptor_3b": hex(DESC),
               "ptr_u64": hex(PTAB), "invert_u8": hex(INV)},
    "formula": "prop(id) = [invert_table[id] ? !bit : bit]( index&0xF, u32@ptr_table[index>>4] ), index = value_table[id]",
    "resolved": res,
    "realtime_page": PAGE,
    "realtime_words": {hex(a): (word(a) if word(a) is not None else None)
                       for a in (0xD15101C, 0xD151030, 0xD151034)},
    "notes": "真机页来自 443 交付包 11_真机服务模式（普通模式单会话只读）。prop(0x89)=!bit5(0xD151034)=1；prop(0x43)=bit7(0xD15101C)=1 ⇒ 盲刷条件2 在普通模式不成立。",
}
json.dump(out, open(OUT, "w"), indent=1, ensure_ascii=False)
print(json.dumps(out, indent=1, ensure_ascii=False))
