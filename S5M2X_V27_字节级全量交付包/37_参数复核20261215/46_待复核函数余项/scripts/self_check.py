#!/usr/bin/env python3
"""46_待复核函数余项：自检脚本（只读 CSV/伪代码/镜像，不再写其它目录）。"""
from __future__ import annotations

import csv
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import classify_unsampled as C  # noqa: E402

HERE = Path(__file__).resolve().parents[1]
SRC = C.SRC_CSV
OUT = HERE / "函数复核.csv"


def load(p):
    with Path(p).open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


def parse_src_counts(summary: str):
    out = {}
    for key in ("跳表未恢复", "间接跳转当调用", "PIC改调用为分支", "删不可达块", "类型传播未收敛", "死循环空块"):
        m = re.search(re.escape(key) + r"×(\d+)", summary)
        out[key] = int(m.group(1)) if m else 0
    return out


def main():
    src = [r for r in load(SRC) if r["是否抽核"] != "是"]
    out = load(OUT)
    errors = []
    checks = []

    def check(ok, msg):
        checks.append(("PASS" if ok else "FAIL", msg))
        if not ok:
            errors.append(msg)

    cols = ["module", "entry", "相关层级", "原状态", "是否抽核", "警告类型", "判定", "证据", "建议"]
    check(list(out[0].keys()) == cols, f"列名一致：{list(out[0].keys())}")
    check(len(out) == 181, f"输出行数 181（实际 {len(out)}）")
    check(len(src) == 181, f"输入未抽核行数 181（实际 {len(src)}）")

    # exact key set / order / preserved fields
    s_keys = [(r["module"], C.norm_entry(r["entry"])) for r in src]
    o_keys = [(r["module"], C.norm_entry(r["entry"])) for r in out]
    check(len(set(o_keys)) == 181, "输出 (module,entry) 无重复")
    check(s_keys == o_keys, "输出与输入逐行同序、同键")
    check(all(r["是否抽核"] == "否" for r in out), "是否抽核 全部为 否")
    check(all(r["相关层级"] == s["相关层级"] for r, s in zip(out, src)), "相关层级 与输入一致")
    check(all(r["原状态"] == s["状态"] for r, s in zip(out, src)), "原状态 与输入 状态 一致")

    # warning type consistency vs source summary
    bad_w = []
    for r, s in zip(out, src):
        sc = parse_src_counts(s["警告摘要"])
        oc = parse_src_counts(r["警告类型"])
        if sc != oc:
            bad_w.append((r["module"], r["entry"], sc, oc, r["警告类型"]))
    check(not bad_w, f"警告类型计数与源警告摘要一致（差异 {len(bad_w)} 行）")
    if bad_w:
        for b in bad_w[:5]:
            print("  WARN-DIFF", b)

    # no formatting artifacts
    check(all("0x0x" not in r["证据"] for r in out), "证据无 0x0x 重复前缀")
    check(all(r["判定"].split("；")[0] in ("真实入口", "中途入口", "数据/字符串区") for r in out), "判定首段为入口类型")
    check(all(r["证据"] and r["建议"] for r in out), "证据/建议 非空")

    # independent raw spot checks
    sw_ok = sw_tot = 0
    lt_ok = lt_tot = 0
    pic_ok = pic_tot = 0
    for r in out:
        m = r["module"]
        e = C.off_of(C.norm_entry(r["entry"]))
        w, _txt = C.parse_warnings(m, r["entry"])
        if "真实 switch" in r["判定"]:
            for a in w["JT"]:
                if a is not None and C.is_near(a - e, len(C.PC_SETS[m].get(r["entry"].lower(), ())) * 4):
                    sw_tot += 1
                    at = C.raw_at(m, a)
                    prev = [C.raw_at(m, a - 4 * k) for k in range(1, 8)]
                    adr_hit = any(i is not None and i.mnemonic == "adr" and C.target_of(i) == a + 4 for i in prev)
                    add_hit = any(i is not None and i.mnemonic == "add" and ("sxtb #2" in i.op_str or "sxth #2" in i.op_str) for i in prev)
                    if at is not None and at.mnemonic == "br" and adr_hit and add_hit:
                        sw_ok += 1
                    else:
                        errors.append(f"switch raw check failed {m} {r['entry']} @{a:X}")
        if "间接日志尾调用误标" in r["判定"] and "告警来自尾调/拖入区" not in r["判定"]:
            for a in w["JT"]:
                if a is None:
                    continue
                at = C.raw_at(m, a)
                if at is not None and at.mnemonic == "br":
                    lt_tot += 1
                    prev = [C.raw_at(m, a - 4 * k) for k in range(1, 46)]
                    if any(i is not None and i.mnemonic == "bl" and re.search(r"#0x8dc\b", i.op_str) for i in prev):
                        lt_ok += 1
        if "PIC 改调用为分支，伪代码不完整" in r["判定"] and "宿主函数内" not in r["判定"]:
            for a in w["PIC"]:
                if a is None:
                    continue
                span = len(C.PC_SETS[m].get(r["entry"].lower(), ())) * 4
                if C.is_near(a - e, span):
                    pic_tot += 1
                    at = C.raw_at(m, a)
                    if at is not None and at.mnemonic == "bl":
                        pic_ok += 1
    check(sw_tot > 0 and sw_ok == sw_tot, f"真实 switch 行 raw 复核 {sw_ok}/{sw_tot} 通过")
    check(lt_tot > 0 and lt_ok == lt_tot, f"日志尾调用误标行 raw 复核 {lt_ok}/{lt_tot} 通过")
    check(pic_tot > 0 and pic_ok == pic_tot, f"近端 PIC 真实警告 raw 复核 {pic_ok}/{pic_tot} 通过")

    # summary
    from collections import Counter
    summary = {
        "rows": len(out),
        "by_level": dict(Counter(r["相关层级"] for r in out)),
        "by_module": dict(Counter(r["module"] for r in out)),
        "entry_status": dict(Counter(r["判定"].split("；")[0] for r in out)),
        "judgment_top": dict(Counter(r["判定"] for r in out).most_common(30)),
        "switch_raw_check": f"{sw_ok}/{sw_tot}",
        "logtail_raw_check": f"{lt_ok}/{lt_tot}",
        "pic_raw_check": f"{pic_ok}/{pic_tot}",
        "checks": checks,
        "errors": errors,
    }
    (HERE / "scripts/self_check.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding="utf-8")
    for st, msg in checks:
        print(st, msg)
    print("--- errors:", len(errors))
    for e in errors[:20]:
        print("ERR", e)
    print("--- entry status:", summary["entry_status"])
    print("--- summary written scripts/self_check.json")
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
