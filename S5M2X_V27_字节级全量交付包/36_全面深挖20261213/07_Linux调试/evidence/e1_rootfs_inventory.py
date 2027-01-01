#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E1: rootfs0/rootfs1 (V2.7) 静态清单 —— 权限/SUID/设备节点/证书/脚本。

数据源（全部本地只读工件）：
  work/alldiff/rootfs/v27_r0.sqfs  (program#5, 3,497,984 B)
  work/alldiff/rootfs/v27_r1.sqfs  (program#6, 19,226,624 B)
  /opt/homebrew/bin/unsquashfs -ll  取 squashfs 原始 inode 元数据
  work/alldiff/rootfs/v27_r{0,1}_x/  解包树（内容/权限被解包工具拍平，仅用于取文件内容）
输出：
  out_e1_inventory.json  —— 全清单 + 统计
  out_e1_devnodes.csv    —— 121 设备节点
  out_e1_security.csv    —— SUID/SGID/world-writable/证书/密钥/更新器
  out_e1_initd.csv       —— /etc/init.d 全部脚本 + sha256 + 首行
  out_e1_scripts/        —— 关键脚本原文（rootfs0 etc/init.d + inittab/fstab/modules/passwd/shadow/group）
"""
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]          # <repo>
AD = ROOT / "work" / "alldiff" / "rootfs"
OUT = Path(__file__).resolve().parent
UNSQ = "/opt/homebrew/bin/unsquashfs"

LINE = re.compile(r"^(?P<type>[-dlcbps])(?P<perm>[rwxsStT-]{9})\s+"
                  r"(?P<uid>[^/\s]+)/(?P<gid>[^\s]+)\s+"
                  r"(?:(?P<majmin>\d+,\s*\d+)\s+)?"
                  r"(?:(?P<size>\d+)\s+)?"
                  r"(?P<date>\d{4}-\d{2}-\d{2} \d{2}:\d{2})\s+"
                  r"(?P<path>.*)$")


def mode_octal(p):
    m = 0
    for i, ch in enumerate(p):
        bit = 1 << (8 - i)
        if ch in "rwxst":
            m |= bit
        # 's'/'t' 已计入；大写 S/T 不计执行位
    return m


def list_sqfs(sqfs):
    r = subprocess.run([UNSQ, "-ll", str(sqfs)], capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit("unsquashfs failed: %s" % r.stderr[:400])
    rows = []
    for ln in r.stdout.splitlines():
        m = LINE.match(ln)
        if not m:
            continue
        d = m.groupdict()
        path = d["path"]
        if path == "squashfs-root":
            continue
        if path.startswith("squashfs-root/"):
            path = "/" + path[len("squashfs-root/"):]
        target = ""
        if d["type"] == "l" and " -> " in path:
            path, target = path.split(" -> ", 1)
        rows.append({
            "path": path, "type": d["type"], "perm": d["perm"],
            "mode": mode_octal(d["perm"]),
            "uid": d["uid"], "gid": d["gid"],
            "majmin": (d["majmin"] or "").replace(" ", ""),
            "size": int(d["size"] or 0), "mtime": d["date"], "target": target,
        })
    return rows


def sha256_file(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def main():
    out = {"roots": {}}
    devrows = ["root,path,type,major_minor,mode,uid,gid,driver_guess"]
    secrows = ["root,path,class,detail,mode,uid,gid,sha256"]
    initrows = ["root,path,size,mode,sha256,first_comment"]
    for tag, sq in (("rootfs0", AD / "v27_r0.sqfs"), ("rootfs1", AD / "v27_r1.sqfs")):
        rows = list_sqfs(sq)
        tree = AD / ("v27_r0_x" if tag == "rootfs0" else "v27_r1_x")
        stats = {"files": 0, "dirs": 0, "symlinks": 0, "devs": 0, "fifos": 0,
                 "suid": 0, "sgid": 0, "world_writable": 0,
                 "bytes": 0, "by_top": {}}
        for r in rows:
            t = r["type"]
            top = "/" + r["path"].strip("/").split("/")[0]
            stats["by_top"].setdefault(top, [0, 0])
            if t == "-":
                stats["files"] += 1
                stats["by_top"][top][0] += 1
                stats["by_top"][top][1] += r["size"]
                stats["bytes"] += r["size"]
            elif t == "d":
                stats["dirs"] += 1
            elif t == "l":
                stats["symlinks"] += 1
            elif t in "cb":
                stats["devs"] += 1
                devrows.append("%s,%s,%s,%s,%04o,%s,%s,%s" % (
                    tag, r["path"], t, r["majmin"].replace(",", ":"), r["mode"],
                    r["uid"], r["gid"], "see modules.tsv"))
            elif t == "p":
                stats["fifos"] += 1
            if r["mode"] & 0o4000:
                stats["suid"] += 1
            if r["mode"] & 0o2000:
                stats["sgid"] += 1
            if t != "l" and r["mode"] & 0o002:
                stats["world_writable"] += 1
            # 安全姿态清单
            low = r["path"].lower()
            if t == "-" and (r["mode"] & 0o6000):
                secrows.append("%s,%s,%s,%s,%04o,%s,%s," % (
                    tag, r["path"], "SUID/SGID", r["perm"], r["mode"], r["uid"], r["gid"]))
            if t == "-" and (r["mode"] & 0o002):
                secrows.append("%s,%s,%s,%s,%04o,%s,%s," % (
                    tag, r["path"], "world-writable", r["perm"], r["mode"], r["uid"], r["gid"]))
            if re.search(r"(^|/)(ssl|ca|certs?|keys?)(/|$)", low) or low.endswith(
                    (".pem", ".crt", ".cer", ".key", ".p12", ".csr", ".p7s", ".db")):
                if t == "-":
                    fp = tree / r["path"].lstrip("/")
                    sha = sha256_file(fp) if fp.is_file() else ""
                    secrows.append("%s,%s,%s,%s,%04o,%s,%s,%s" % (
                        tag, r["path"], "crypto-material", "pem/crt/key 类文件",
                        r["mode"], r["uid"], r["gid"], sha))
            if t == "-" and re.search(r"upd|upgrade|update|firmware|flash|recover", low):
                secrows.append("%s,%s,%s,%s,%04o,%s,%s," % (
                    tag, r["path"], "update-related", "名字含 upd/upgrade/flash/recover",
                    r["mode"], r["uid"], r["gid"]))
        # init.d 脚本
        if tag == "rootfs0":
            for r in rows:
                if r["type"] != "-":
                    continue
                if not r["path"].startswith("/etc/init.d/"):
                    continue
                fp = tree / r["path"].lstrip("/")
                body = fp.read_bytes() if fp.is_file() else b""
                first = ""
                for ln in body.split(b"\n"):
                    s = ln.decode("utf-8", "replace").strip()
                    if s.startswith("#"):
                        first = s
                        break
                    if s:
                        break
                initrows.append("%s,%s,%d,%04o,%s,%s" % (
                    tag, r["path"], r["size"], r["mode"],
                    hashlib.sha256(body).hexdigest(), first.replace(",", ";")))
        out["roots"][tag] = {"image": str(sq), "stats": stats,
                             "nodes": [r for r in rows if r["type"] in "cb"],
                             "files": len(rows)}
    # 关键脚本原文
    sd = OUT / "out_e1_scripts"
    sd.mkdir(exist_ok=True)
    tree0 = AD / "v27_r0_x"
    for rel in ["/etc/inittab", "/etc/fstab", "/etc/modules", "/etc/rc.local",
                "/etc/profile",
                "/etc/init.d/rc.local", "/etc/init.d/rcS", "/etc/init.d/S02-mount",
                "/etc/init.d/S03-modules", "/etc/init.d/S10-ifup",
                "/etc/init.d/netstart", "/etc/init.d/netdevstart",
                "/etc/init.d/mediastart", "/etc/init.d/usbhostinit",
                "/etc/init.d/usbdevicestart", "/etc/init.d/usbhoststart",
                "/etc/init.d/usbdevstart", "/etc/init.d/usbgadget",
                "/etc/init.d/lighttpd", "/etc/init.d/fuse",
                "/etc/init.d/iccdrvstart", "/etc/init.d/mount",
                "/etc/init.d/network", "/etc/init.d/ifup", "/etc/init.d/wlan_setting"]:
        fp = tree0 / rel.lstrip("/")
        if fp.is_file():
            (sd / rel.lstrip("/").replace("/", "_")).write_bytes(fp.read_bytes())
    # 身份/凭据类文件不落盘原文（合规）：只在上层摘要 out_e1_identity_summary.csv 记录字段统计
    for name, rows in (("out_e1_devnodes.csv", devrows),
                       ("out_e1_security.csv", secrows),
                       ("out_e1_initd.csv", initrows)):
        (OUT / name).write_text("\n".join(rows) + "\n", encoding="utf-8")
    # 附：设备节点权限分布（统计，不依赖 CSV 解析）
    from collections import Counter
    dist = Counter()
    for tag, sq in (("rootfs0", AD / "v27_r0.sqfs"),):
        for r in list_sqfs(sq):
            if r["type"] in "cb":
                dist["%04o" % r["mode"]] += 1
    (OUT / "out_e1_devperm.json").write_text(
        json.dumps(dict(sorted(dist.items())), ensure_ascii=False, indent=1))
    (OUT / "out_e1_inventory.json").write_text(
        json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")
    for tag, v in out["roots"].items():
        print(tag, v["image"], "entries:", v["files"], "stats:", json.dumps(v["stats"], ensure_ascii=False))
    print("devnodes:", len(devrows) - 1, "security rows:", len(secrows) - 1,
          "initd rows:", len(initrows) - 1)


if __name__ == "__main__":
    main()
