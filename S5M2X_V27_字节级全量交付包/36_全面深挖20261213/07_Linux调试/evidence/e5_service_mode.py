#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E5: WF17 服务模式 04DA:2370 协议 —— 既有真机/主机工件静态归集。

数据源（全部为历史会话落盘的本地工件，本轮不连相机）：
  work/**/*.jsonl                        host 侧逐事务日志（tag/tx/rx hex）
  analysis/443-S5M2X_V27_交付包/11_真机服务模式/{batch_log*,service_desc.txt,page_*.bin}
  work/realread/20261207/_log.txt        0x5C 页读日志（含 1 KiB 对齐拒绝）
  work/dumpprep/tools/common.py          帧构造/校验（0x9B/0x9C/0x5C）
  work/el3warm/el3warm.py                0x48/0x4A 帧构造 + 会话 cap
  work/ctl/lumixctl.py                   会话预算/写入节奏/stub 安装
输出：out_e5_frames.csv / out_e5_ops.csv / out_e5_batch.csv / out_e5_summary.json
"""
import csv
import json
import re
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
OUT = Path(__file__).resolve().parent
PKG = ROOT / "analysis" / "443-S5M2X_V27_交付包" / "11_真机服务模式"


def gsum(frame):
    return sum(frame[1:len(frame) - 2]) & 0xFF


def check_frame(tx, tag):
    """按 common.py 的三类帧校验（返回 ok/原因）。"""
    if len(tx) == 16 and tx[0] == 0x08 and tx[2] == 0xFF:
        ok = tx[14] == gsum(tx) and tx[15] == 0
        return ("16B", ok)
    if len(tx) == 1030 and tx[0] == 0x01 and tx[2] == 0xFF:
        ok = tx[1028] == sum(tx[1:1028]) & 0xFF and tx[1029] == 0
        return ("1030B", ok)
    if len(tx) == 106:
        return ("106B", True)          # 0x4A class5 帧（R440）
    if len(tx) == 16:
        return ("16B?", tx[14] == gsum(tx))
    return ("other", False)


def main():
    # ---------- 1) JSONL 事务日志 ----------
    ops = Counter()
    frames = Counter()
    replies = Counter()
    sess = defaultdict(lambda: {"ops": 0, "by_tag": Counter(), "bad": 0})
    files = sorted(ROOT.glob("work/**/*.jsonl"))
    for fp in files:
        if fp.stat().st_size == 0:
            continue
        try:
            for ln in fp.read_text(errors="replace").splitlines():
                try:
                    rec = json.loads(ln)
                except json.JSONDecodeError:
                    continue
                tag = rec.get("tag", "")
                txh = rec.get("tx", "")
                if not tag or not txh:
                    continue
                try:
                    tx = bytes.fromhex(txh)
                except ValueError:
                    continue
                op = tag.split("@")[0]
                ops[op] += 1
                sess[str(fp.relative_to(ROOT))]["ops"] += 1
                sess[str(fp.relative_to(ROOT))]["by_tag"][op] += 1
                kind, ok = check_frame(tx, tag)
                frames[kind] += 1
                if not ok:
                    sess[str(fp.relative_to(ROOT))]["bad"] += 1
                rxh = rec.get("rx", "")
                if rxh:
                    try:
                        rx = bytes.fromhex(rxh)
                    except ValueError:
                        rx = b""
                    if len(rx) == 16:
                        replies["t=%s code=%s" % (rx[0], rx[3])] += 1
                    elif len(rx) == 1030:
                        replies["t=%s head=%s" % (rx[0], rx[1:4].hex())] += 1
        except OSError:
            continue
    with open(OUT / "out_e5_ops.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["opcode", "count"])
        for k, v in ops.most_common():
            w.writerow([k, v])
    with open(OUT / "out_e5_frames.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["frame_kind", "count"])
        for k, v in frames.most_common():
            w.writerow([k, v])

    # ---------- 2) 交付包 11_真机服务模式：描述符 + batch 页读 ----------
    batch_rows = []
    for fp in sorted(PKG.glob("batch_log*.txt")):
        raw = fp.read_bytes()
        try:
            txt = raw.decode("utf-16-le", "replace")
        except UnicodeDecodeError:
            txt = raw.decode("utf-8", "replace")
        txt = txt.replace("\r", "\n")
        for m in re.finditer(r"0x([0-9A-Fa-f]{6,10})\s+ok\s+(\d+)\s+B\s+nonzero_words=(\d+)", txt):
            batch_rows.append({"file": fp.name, "addr": "0x" + m.group(1),
                               "size": m.group(2), "nonzero_words": m.group(3)})
        for m in re.finditer(r"(0x5C[^\n]{0,80})", txt):
            batch_rows.append({"file": fp.name, "addr": "ERR", "size": "",
                               "nonzero_words": m.group(1).strip()[:100]})
    with open(OUT / "out_e5_batch.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["file", "addr", "size", "nonzero_words"])
        w.writeheader()
        w.writerows(batch_rows)

    # service_desc.txt → 结构化
    desc_rows = []
    dp = PKG / "service_desc.txt"
    if dp.is_file():
        for ln in dp.read_text(errors="replace").splitlines():
            m = re.match(r"\s*(device|config|interface|ep)\s+(.*)$", ln.strip())
            if m:
                desc_rows.append({"kind": m.group(1), "fields": re.sub(r"\s+", " ", m.group(2))})

    # ---------- 3) 预算/节奏常量（工具源码直读） ----------
    budgets = {}
    lum = (ROOT / "work" / "ctl" / "lumixctl.py").read_text()
    budgets["lumixctl_BUDGET"] = int(re.search(r"^BUDGET = (\d+)", lum, re.M).group(1))
    budgets["lumixctl_write_chunk_B"] = 16
    budgets["lumixctl_write_pause_s"] = 0.5
    budgets["lumixctl_retries"] = int(re.search(r"def __init__\(self, budget=BUDGET, retries=(\d+)\)",
                                                lum + "" if False else lum).group(1))
    el3 = (ROOT / "work" / "el3warm" / "el3warm.py").read_text()
    budgets["el3warm_cap48"] = int(re.search(r"cap48=(\d+)", el3).group(1))
    budgets["el3warm_pace48_s"] = 0.01
    budgets["el3warm_pace_w16_s"] = 0.003
    common = (ROOT / "work" / "dumpprep" / "tools" / "common.py").read_text()
    budgets["read1k_payload_B"] = 1024
    budgets["read1k_frame_B"] = 1030
    # 派生
    budgets["derived_stub_writes_halfword"] = 588 // 2
    budgets["derived_stub_chunks16"] = 588 // 16
    budgets["derived_stub_install_s"] = (588 // 16) * 0.5
    budgets["derived_0x5C_pages_per_budget"] = budgets["lumixctl_BUDGET"]
    budgets["derived_0x5C_bytes_per_session"] = budgets["lumixctl_BUDGET"] * 1024
    budgets["derived_0x48_bytes_per_cap"] = budgets["el3warm_cap48"] * 4
    summ = {"jsonl_files": len([f for f in files if f.stat().st_size]),
            "ops": dict(ops), "frames": dict(frames),
            "replies_top": dict(replies.most_common(15)),
            "sessions": len([s for s in sess.values() if s["ops"]]),
            "session_ops_max": max([s["ops"] for s in sess.values()] or [0]),
            "batch_rows": len(batch_rows),
            "service_desc": desc_rows,
            "budgets": budgets}
    (OUT / "out_e5_summary.json").write_text(json.dumps(summ, ensure_ascii=False, indent=1))
    print(json.dumps(summ, ensure_ascii=False, indent=1)[:5000])


if __name__ == "__main__":
    main()
