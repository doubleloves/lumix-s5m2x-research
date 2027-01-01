#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E2: WF15 启动链/进程依赖静态抽取（V2.7 rootfs0）。

三块证据：
 1) /etc/init.d 49 个脚本逐命令解析 + 目标二进制解析（rootfs0 实体 / rfs2 符号链接 / 缺失）
    —— 关键：S02/S03/S10 在 /mnt/rfs2 挂载前执行，只能用到 rootfs0 实体文件。
 2) net 的 11 个子进程表（.data 指针表 → .rodata 字符串，逐项 VA/机器码）
 3) nwa/usbd/psm/link 内 system()/popen()/execl() 调用的字符串实参（谁执行哪个脚本/命令）

输入：work/alldiff/rootfs/v27_r{0,1}_x（解包内容）+ v27_r{0,1}.sqfs（inode 类型）
输出：out_e2_script_cmds.csv / out_e2_net_children.csv / out_e2_exec_sites.csv / out_e2_summary.json
"""
import csv
import json
import re
import struct
import subprocess
import posixpath
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
AD = ROOT / "work" / "alldiff" / "rootfs"
OUT = Path(__file__).resolve().parent
R0 = AD / "v27_r0_x"
R1 = AD / "v27_r1_x"
UNSQ = "/opt/homebrew/bin/unsquashfs"
OBJDUMP = "objdump"


# ---------------- 1. inode 类型表（rootfs0） ----------------
def inode_types(sqfs):
    """path -> (type, target) 来自 unsquashfs -ll（squashfs 原始 inode）。"""
    r = subprocess.run([UNSQ, "-ll", str(sqfs)], capture_output=True, text=True)
    tab = {}
    for ln in r.stdout.splitlines():
        m = re.match(r"^([-dlcbps])[rwxsStT-]{9}\s+\S+\s+"
                     r"(?:(?:\d+,\s*\d+)\s+)?(?:\d+\s+)?"
                     r"\d{4}-\d{2}-\d{2} \d{2}:\d{2}\s+(.*)$", ln)
        if not m:
            continue
        typ, rest = m.group(1), m.group(2)
        if not rest.startswith("squashfs-root/"):
            continue
        path = "/" + rest[len("squashfs-root/"):]
        target = ""
        if typ == "l" and " -> " in path:
            path, target = path.split(" -> ", 1)
        tab[path] = (typ, target)
    return tab


def resolve_bin(name, cwd, t0, t1, depth=0):
    """解析脚本里的命令，跟随符号链接链（最多 6 跳）。
    返回 (resolved, source, chain)；source ∈ rootfs0-real / rfs2(挂载后) / missing / builtin。"""
    if name.startswith("/"):
        cur = name
    elif "/" in name:
        cur = (cwd.rstrip("/") + "/" + name.lstrip("./")).replace("//", "/")
    else:
        return "", "command-not-file", []
    chain = [cur]
    for _ in range(6):
        t, tgt = t0.get(cur, (None, ""))
        if t == "-":
            return cur, "rootfs0-real", chain
        if t == "l":
            if tgt.startswith("/mnt/rfs2/"):
                rp = tgt[len("/mnt/rfs2"):]
                chain.append(tgt)
                if t1.get(rp, (None,))[0] == "-":
                    return rp, "rfs2(挂载后)", chain
                return rp, "missing", chain
            if tgt.startswith("/"):
                cur = tgt
            else:
                cur = cur.rsplit("/", 1)[0] + "/" + tgt
            cur = posixpath.normpath(cur.replace("//", "/"))
            chain.append(cur)
            continue
        if t is not None:
            return cur, "rootfs0-%s" % t, chain
        # rootfs0 不存在：若在 rfs2 实体存在
        if t1.get(cur, (None,))[0] == "-":
            return cur, "rfs2-real", chain
        return cur, "missing", chain
    return cur, "missing(loop)", chain


def resolve_cmd(cmd, cwd, t0, t1):
    """命令名 → PATH 查找（rootfs0 PATH，与 /etc/profile 一致）。"""
    dirs = ["/sbin", "/usr/sbin", "/bin", "/usr/bin"]
    if "/" in cmd:
        return resolve_bin(cmd, cwd, t0, t1)
    best = ("", "missing", [])
    for d in dirs:
        r = resolve_bin(d + "/" + cmd, cwd, t0, t1)
        if r[1] == "rootfs0-real":
            return r
        if r[1] == "rfs2(挂载后)" and best[1] == "missing":
            best = r
    return best


SHELL_NOISE = {"start)", "stop)", "*)", "restart)", "start)", "then", "else", "fi",
               "do", "done", "esac", ";;", "(", ")", "{", "}", "|", "&", "&&", "||"}


def clean_tokens(part):
    """去掉前导变量赋值，返回 (cmd, args)；噪声行返回 None。"""
    toks = part.split()
    while toks and re.match(r"^[A-Za-z_][A-Za-z0-9_]*=", toks[0]):
        toks = toks[1:]
    if not toks:
        return None
    cmd = toks[0]
    if cmd in SHELL_NOISE or cmd.endswith("()") or cmd.endswith(")"):
        return None
    if re.search(r"[()=$'`\"<>]", cmd):
        return None
    return cmd, " ".join(toks[1:])[:120]


BUILTINS = {"cd", "export", "if", "then", "else", "elif", "fi", "for", "do", "done",
            "while", "case", "esac", "set", "trap", ".", "return", "shift", "unset",
            "local", "test", "[", "]", "true", "false", "continue", "break", "function"}
IGNORE_FIRST = {"#", ":", "{", "}", "(", ")"}


def script_commands(path, relname, t0, t1):
    """逐行抽取命令。返回 [(lineno, kind, cmd, args, resolved, source, cond_ctx)]"""
    out = []
    cur_cwd = "/"
    cond = ""
    try:
        lines = path.read_text(errors="replace").splitlines()
    except OSError:
        return out
    for no, ln in enumerate(lines, 1):
        raw = ln.strip()
        if not raw:
            continue
        if raw.startswith("#"):
            continue
        # 条件上下文
        if re.match(r"^(if|elif)\b", raw) or raw.startswith("[") or "&&" in raw or "||" in raw:
            cond = raw[:110]
        # 去掉行尾注释（粗略：空格+#）
        body = re.split(r"\s+#", raw)[0]
        # 拆分 ; 与 && 与 ||（保持简单）
        for part in re.split(r"\s*;\s*|\s*&&\s*|\s*\|\|\s*", body):
            part = part.strip()
            if not part:
                continue
            ct = clean_tokens(part)
            if not ct:
                continue
            first, argstr = ct
            if first in BUILTINS or first in IGNORE_FIRST:
                if first == "cd" and argstr:
                    cur_cwd = argstr.split()[0]
                continue
            kind = "exec"
            cmd = first
            resolved, source, chain = resolve_cmd(cmd, cur_cwd, t0, t1)
            if first == "cd":
                if argstr:
                    cur_cwd = argstr.split()[0]
                continue
            if cmd.startswith("S") or cmd.startswith("./S") or cmd.startswith("/etc/init.d/"):
                kind = "init-script"
            elif cmd in ("mount", "umount", "mknod", "insmod", "modprobe", "rmmod"):
                kind = "kernel"
            elif cmd in ("echo", "printf", "cat", "tee", "rm", "mkdir", "chmod", "ln",
                         "cp", "mv", "sync", "sh", "test", "pgrep", "killall", "sleep",
                         "usleep", "ifconfig", "ip", "route", "sysctl", "stty", "dd",
                         "touch", "chown", "kill", "wait", "dmesg", "grep", "awk", "sed"):
                kind = "busybox/other"
            if cmd == "cd" and len(toks) > 1:
                cur_cwd = toks[1]
            out.append((relname, no, kind, cmd, argstr, resolved, source,
                        "/".join(chain[-3:]), cond if cond and cond != raw else ""))
    return out


# ---------------- 2. 简易 ELF64 解析（取 .text/.rodata/.data 与段） ----------------
def elf_sections(path):
    b = path.read_bytes()
    assert b[:4] == b"\x7fELF"
    e_shoff = struct.unpack_from("<Q", b, 0x28)[0]
    e_shentsize = struct.unpack_from("<H", b, 0x3a)[0]
    e_shnum = struct.unpack_from("<H", b, 0x3c)[0]
    e_shstrndx = struct.unpack_from("<H", b, 0x3e)[0]
    shs = []
    for i in range(e_shnum):
        o = e_shoff + i * e_shentsize
        name, typ = struct.unpack_from("<II", b, o)
        flags, addr, off, size = struct.unpack_from("<QQQQ", b, o + 8)
        shs.append({"name_off": name, "type": typ, "flags": flags,
                    "addr": addr, "off": off, "size": size})
    stro = shs[e_shstrndx]["off"]
    for s in shs:
        s["name"] = b[stro + s["name_off"]:].split(b"\0")[0].decode()
    return b, {s["name"]: s for s in shs}


def va_to_off(secs, va):
    for s in secs.values():
        if s["type"] != 8 and s["addr"] and s["addr"] <= va < s["addr"] + s["size"]:
            return s["off"] + (va - s["addr"])
    return None


# ---------------- 3. net 子进程表 ----------------
def net_children(binpath):
    b, secs = elf_sections(binpath)
    data = secs[".data"]
    ro = secs[".rodata"]
    rows = []
    idx = 0
    off = data["off"] + 0x10          # 表基址 VA 0x411070，.data VA 0x411060
    while True:
        ptr = struct.unpack_from("<Q", b, off + idx * 8)[0]
        if ptr == 0 or not (ro["addr"] <= ptr < ro["addr"] + ro["size"]):
            break
        so = ro["off"] + (ptr - ro["addr"])
        s = b[so:].split(b"\0")[0].decode("latin1")
        rows.append({"index": idx, "entry_va": hex(data["addr"] + 0x10 + idx * 8),
                     "str_va": hex(ptr), "name": s})
        idx += 1
    return rows


# ---------------- 4. 二进制内 exec/system 调用实参 ----------------
CALL_RE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f ]+?)\s+(\w+)\s+(.*)$")


def exec_sites(binpath):
    """线性扫描 objdump -d，维护 adrp/add/mov 的寄存器值；在 bl system/popen/exec* 处取实参字符串。"""
    r = subprocess.run([OBJDUMP, "-d", str(binpath)], capture_output=True, text=True)
    ins = []
    for ln in r.stdout.splitlines():
        m = CALL_RE.match(ln)
        if not m:
            continue
        ins.append((int(m.group(1), 16), m.group(3), m.group(4).split("//")[0].strip()))
    b, secs = elf_sections(binpath)
    def readstr(va):
        o = va_to_off(secs, va)
        if o is None:
            return None
        s2 = b[o:o + 200].split(b"\0")[0]
        if not s2 or len(s2) < 2:
            return None
        try:
            t = s2.decode("utf-8")
        except UnicodeDecodeError:
            return None
        return t if all(32 <= ord(c) < 127 for c in t) else None
    out = []
    page, addr, mov = {}, {}, {}
    for (a, mn, ops) in ins:
        if mn == "adrp":
            m2 = re.match(r"(x\d+),\s*0x([0-9a-f]+)", ops)
            if m2:
                page[m2.group(1)] = int(m2.group(2), 16)
                addr.pop(m2.group(1), None)
                mov.pop(m2.group(1), None)
        elif mn == "add":
            m2 = re.match(r"(x\d+),\s*(x\d+),\s*#0x([0-9a-f]+)", ops)
            if m2:
                d, s2, imm = m2.group(1), m2.group(2), int(m2.group(3), 16)
                base = addr.get(s2)
                if base is None and s2 in page:
                    base = page[s2]
                if base is not None:
                    addr[d] = base + imm
                mov[d] = s2
        elif mn == "mov":
            m2 = re.match(r"(x\d+),\s*(x\d+)$", ops)
            if m2:
                mov[m2.group(1)] = m2.group(2)
        elif mn in ("bl", "b", "br", "ret"):
            tgt = ops.split("<")[1].rstrip(">") if "<" in ops else ""
            if mn == "bl" and re.match(r"^(system|popen|execl|execlp|execv|execvp)@plt$", tgt):
                want = ["x0"] if tgt.startswith(("system", "popen", "execl", "execv")) else ["x0", "x1"]
                for rn in want:
                    va = addr.get(rn)
                    if va is None and rn in mov:
                        va = addr.get(mov[rn])
                    sv = readstr(va) if va else None
                    if sv:
                        out.append({"func": tgt, "call_va": hex(a), "arg_reg": rn,
                                    "str_va": hex(va), "string": sv})
                        break
            page, addr, mov = {}, {}, {}
    return out


def nwa_wrapper_sites(binpath):
    """nwa 内部两个执行器：0x401d38 = nwa_execute_shell(cmd)（fork+system+wait，同步）；
    0x401b08 = nwa_execute_dev_stop(name)（sprintf("pgrep \\b%s\\b")+popen("r")+kill+11×300ms）。
    线性扫描 bl 到这两个地址，回溯 x0 字符串。"""
    r = subprocess.run([OBJDUMP, "-d", str(binpath)], capture_output=True, text=True)
    ins = []
    for ln in r.stdout.splitlines():
        m = CALL_RE.match(ln)
        if m:
            ins.append((int(m.group(1), 16), m.group(3), m.group(4).split("//")[0].strip()))
    b, secs = elf_sections(binpath)
    page, addr, mov = {}, {}, {}
    out = []
    for (a, mn, ops) in ins:
        if mn == "adrp":
            m2 = re.match(r"(x\d+),\s*0x([0-9a-f]+)", ops)
            if m2:
                page[m2.group(1)] = int(m2.group(2), 16)
                addr.pop(m2.group(1), None)
        elif mn == "add":
            m2 = re.match(r"(x\d+),\s*(x\d+),\s*#0x([0-9a-f]+)", ops)
            if m2:
                d, s2, imm = m2.group(1), m2.group(2), int(m2.group(3), 16)
                base = addr.get(s2) or page.get(s2)
                if base is not None:
                    addr[d] = base + imm
                mov[d] = s2
        elif mn == "mov":
            m2 = re.match(r"(x\d+),\s*(x\d+)$", ops)
            if m2:
                mov[m2.group(1)] = m2.group(2)
        elif mn in ("bl", "b", "br", "ret"):
            tgt = ops.split()[0] if ops else ""
            if mn == "bl" and tgt in ("0x401d38", "0x401b08"):
                va = addr.get("x0")
                if va is None and "x0" in mov:
                    va = addr.get(mov["x0"])
                sv = None
                if va:
                    o = va_to_off(secs, va)
                    if o is not None:
                        s2 = b[o:o + 80].split(b"\0")[0]
                        try:
                            sv = s2.decode("utf-8")
                        except UnicodeDecodeError:
                            sv = None
                        if sv is not None and not all(32 <= ord(c) < 127 for c in sv):
                            sv = None
                out.append({"call_va": hex(a),
                            "executor": "nwa_execute_shell" if tgt == "0x401d38" else "nwa_execute_dev_stop",
                            "arg_va": hex(va) if va else "", "arg_string": sv or ""})
            page, addr, mov = {}, {}, {}
    return out


def main():
    t0 = inode_types(AD / "v27_r0.sqfs")
    t1 = inode_types(AD / "v27_r1.sqfs")
    # 1) 脚本
    srow = []
    for f in sorted((R0 / "etc" / "init.d").iterdir()):
        if not f.is_file():
            continue
        rel = "/etc/init.d/" + f.name
        for rec in script_commands(f, rel, t0, t1):
            srow.append(rec)
    with open(OUT / "out_e2_script_cmds.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["script", "line", "kind", "cmd", "args", "resolved", "source", "chain", "cond_ctx"])
        w.writerows(srow)
    # 2) net 子进程表
    nc = net_children(R1 / "usr" / "pvc" / "bin" / "net")
    with open(OUT / "out_e2_net_children.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["index", "entry_va", "str_va", "name"])
        w.writeheader()
        w.writerows(nc)
    # 3) exec 站点
    erow = []
    for name, path in (("nwa", R0 / "usr" / "pvc" / "bin" / "nwa"),
                       ("usbd", R1 / "usr" / "pvc" / "bin" / "usbd"),
                       ("psm", R1 / "usr" / "pvc" / "bin" / "psm"),
                       ("link", R1 / "usr" / "pvc" / "bin" / "link"),
                       ("net", R1 / "usr" / "pvc" / "bin" / "net"),
                       ("dfs", R0 / "usr" / "pvc" / "bin" / "dfs"),
                       ("uha", R1 / "usr" / "pvc" / "bin" / "uha"),
                       ("ptpip", R1 / "usr" / "pvc" / "bin" / "ptpip"),
                       ("nws", R1 / "usr" / "pvc" / "bin" / "nws")):
        if not path.is_file():
            continue
        for rec in exec_sites(path):
            rec["binary"] = name
            erow.append(rec)
    with open(OUT / "out_e2_exec_sites.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["binary", "func", "call_va", "arg_reg", "str_va", "string"])
        w.writeheader()
        w.writerows(erow)
    # 3b) nwa 包装器调用点
    wr = nwa_wrapper_sites(R0 / "usr" / "pvc" / "bin" / "nwa")
    with open(OUT / "out_e2_nwa_wrapper.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["call_va", "executor", "arg_va", "arg_string"])
        w.writeheader()
        w.writerows(wr)
    # 汇总
    summ = {"script_rows": len(srow),
            "scripts": len({r[0] for r in srow}),
            "by_source": {},
            "net_children": [r["name"] for r in nc],
            "exec_sites": len(erow),
            "nwa_wrapper_sites": len(wr)}
    for r in srow:
        summ["by_source"][r[6]] = summ["by_source"].get(r[6], 0) + 1
    (OUT / "out_e2_summary.json").write_text(json.dumps(summ, ensure_ascii=False, indent=1))
    print(json.dumps(summ, ensure_ascii=False, indent=1))


if __name__ == "__main__":
    main()
