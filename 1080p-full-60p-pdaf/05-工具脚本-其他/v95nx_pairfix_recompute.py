#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""v95nx_pairfix_recompute.py — u249 · 离线重算 + 恒等式验证（read_v95nx.py 修正口径后）

读 5 个旧 v95nx JSON（fields 重建 raw，raw_sha256 必须等于原值；不改原 JSON），
用 work/s9port/probe/v95nx/read_v95nx.py 的修正口径产出 *_corrected.json 的对照，
并逐轮逐项验恒等式。输出：
  work/round11/v95nx_corrected/summary.json    结构化对照 + 每轮 check 列表
（*_corrected.json 由 read_v95nx.py --from-json 生成；本脚本只读它们做对照/验证）

用法： python3 work/round11/v95nx_pairfix_recompute.py
"""
import hashlib
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
PROBE = ROOT / "work/s9port/probe/v95nx"
OUTD = HERE / "v95nx_corrected"
sys.path.insert(0, str(PROBE))
import read_v95nx as R  # noqa: E402

ROUNDS = [
    ("nx_read_60p_rec", "nx 22:16"),
    ("eep_v6_nx_read_60p_rec", "eep_v6 22:32"),
    ("nx_read_60p_highcontrast", "高对比 22:47"),
    ("v6gate_skip_read_60p_rec", "v6gate 23:00"),
    ("g3thr100_read_60p_rec", "g3thr100 23:33"),
]
GATE_RAW = ["w27p", "g3p", "vap", "vcp", "dfail", "v6e", "patb", "nb7c"]
GATE_ALL = GATE_RAW + ["g3fail", "vafail", "vcfail", "nbcond", "tfail", "v6fail", "nbb8",
                       "check_nbb8"]


def load_round(name):
    src = HERE / (name + ".json")
    cor = OUTD / (name + "_corrected.json")
    old = json.loads(src.read_text())
    new = json.loads(cor.read_text())
    return src, cor, old, new


def check_round(old, new):
    """返回 (ok, checks) —— 每项 {name, lhs, rhs, ok}。"""
    ch = []

    def ck(name, lhs, rhs):
        ch.append({"name": name, "lhs": lhs, "rhs": rhs, "ok": lhs == rhs})

    nt = new["analysis"]["gate"]["total"]
    f0 = new["analysis"]["gate"]["face0"]
    f1 = new["analysis"]["gate"]["face1"]

    # 1) 逐 face/总：脚本派生公式闭合
    for tag, g in (("f0", f0), ("f1", f1), ("total", nt)):
        ck("%s g3fail == w27p-g3p" % tag, g["g3fail"], g["w27p"] - g["g3p"])
        ck("%s vafail == g3p-vap" % tag, g["vafail"], g["g3p"] - g["vap"])
        ck("%s vcfail == vap-vcp" % tag, g["vcfail"], g["vap"] - g["vcp"])
        ck("%s nbcond == vcp-dfail" % tag, g["nbcond"], g["vcp"] - g["dfail"])
        ck("%s tfail == v6e-dfail" % tag, g["tfail"], g["v6e"] - g["dfail"])
        ck("%s v6fail == v6e-nb7c" % tag, g["v6fail"], g["v6e"] - g["nb7c"])
        ck("%s nbb8 == g3fail+vafail+vcfail+v6fail" % tag, g["nbb8"],
           g["g3fail"] + g["vafail"] + g["vcfail"] + g["v6fail"])
        ck("%s nbb8 == w27p-patb-nb7c" % tag, g["nbb8"], g["w27p"] - g["patb"] - g["nb7c"])
        ck("%s patb == nbcond-tfail (== vcp-v6e)" % tag, g["patb"], g["nbcond"] - g["tfail"])
        ck("%s v6e == dfail+tfail" % tag, g["v6e"], g["dfail"] + g["tfail"])
        ck("%s 派生计数全部 >=0" % tag,
           all(g[k] >= 0 for k in ("g3fail", "vafail", "vcfail", "nbcond", "tfail", "v6fail", "nbb8")),
           True)

    # 2) face0 + face1 == total，逐项（8 个原始量 + 派生量）
    for k in GATE_RAW:
        ck("face0+face1==total [%s]" % k, f0[k] + f1[k], nt[k])
    for k in ("g3fail", "vafail", "vcfail", "nbcond", "tfail", "v6fail", "nbb8", "check_nbb8"):
        ck("face0+face1==total [%s]" % k, f0[k] + f1[k], nt[k])

    # 3) 直方图 / nelem 对账
    hist = new["analysis"]["hist"]
    ne = new["analysis"]["nelem"]
    ck("sum(v6.total)==nelem.total", sum(hist["v6"]["total"]), ne["total"])
    ck("sum(v8.total)==nelem.total", sum(hist["v8"]["total"]), ne["total"])
    ck("sum(v6.face1)==nelem.face1", sum(hist["v6"]["face1"]), ne["face1"])
    ck("sum(v8.face1)==nelem.face1", sum(hist["v8"]["face1"]), ne["face1"])
    ck("sum(v6.face0)==nelem.face0", sum(hist["v6"]["face0"]), ne["face0"])
    ck("nelem.face0+face1==total", ne["face0"] + ne["face1"], ne["total"])
    ck("sum(w16.total)==w27p", sum(hist["w16"]["total"]), nt["w27p"])
    ck("sum(w16.face1)==w27p face1", sum(hist["w16"]["face1"]), f1["w27p"])
    for hname in ("v6", "w16", "v8"):
        h = hist[hname]
        ck("%s 每桶 face0+face1==total" % hname,
           all(h["face0"][i] + h["face1"][i] == h["total"][i] for i in range(len(h["total"]))), True)
        ck("%s total==face0+face1 合计" % hname,
           sum(h["total"]), sum(h["face0"]) + sum(h["face1"]))
    v8 = hist["v8"]
    ck("sum(v8.total)==v8 low+inrange+high", sum(v8["total"]),
       v8["total_low"] + v8["total_inrange"] + v8["total_high"])
    ck("v8 inrange == sum(bins4..12)", v8["total_inrange"], sum(v8["total"][4:13]))
    ck("v8 delta == sum(bins7..9)", v8["total_delta"], sum(v8["total"][7:10]))
    u = new["analysis"]["u32"]
    ck("u32 n == sum(hist)+invalid", u["n"], sum(u["hist"]) + u["invalid"])

    # 4) 旧口径未改的量（不受 pair bug 影响）应逐位不变
    ou = old["analysis"]["u32"]; nu = new["analysis"]["u32"]
    ck("u32 不变（非 pair）", ou, nu)
    oy = old["analysis"]["y1"]; ny = new["analysis"]["y1"]
    ck("y1 不变（非 pair）", oy, ny)
    og = old["analysis"]["gatesite"]; ng = new["analysis"]["gatesite"]
    ck("gatesite 不变（非 pair）", og, ng)
    ck("last 不变（非 pair）", old["analysis"]["last"], new["analysis"]["last"])

    # 5) raw / fields 完整性
    ck("raw_sha256 未变（旧==新）", old["raw_sha256"], new["raw_sha256"])
    ck("fields 未变（旧==新）", old["fields"], new["fields"])
    ck("raw 由 fields 重建 sha 匹配", new["correction"]["raw_sha256_match"], True)

    ok = all(x["ok"] for x in ch)
    return ok, ch, [x for x in ch if not x["ok"]]


def old_new(old, new):
    """汇总 old→new 对照（total 口径）。"""
    og = old["analysis"]["gate"]["total"]; ng = new["analysis"]["gate"]["total"]
    oh = old["analysis"]["hist"]; nh = new["analysis"]["hist"]
    ou = old["analysis"]["u32"]; nu = new["analysis"]["u32"]
    out = {"gate_total": {}, "hist": {}, "u32": {}}
    for k in GATE_RAW:
        out["gate_total"][k] = {"old": og[k], "new": ng[k]}
    for k in ("g3fail", "vafail", "vcfail", "nbcond", "tfail", "v6fail", "nbb8", "check_nbb8"):
        out["gate_total"][k] = {"old": og[k], "new": ng[k]}
    out["nelem"] = {"old": old["fields"]["nelem_0"] + old["fields"]["nelem_1"],
                    "new": new["analysis"]["nelem"]["total"]}
    out["v6_hist_total"] = {"old": oh["v6"]["total"], "new": nh["v6"]["total"]}
    out["w16_hist_total"] = {"old": oh["w16"]["total"], "new": nh["w16"]["total"]}
    for k in ("total_low", "total_inrange", "total_delta", "total_high"):
        out["hist"][k] = {"old": oh["v8"][k], "new": nh["v8"][k]}
    out["u32"] = {"hist": nu["hist"], "invalid": nu["invalid"], "n": nu["n"],
                  "valid": sum(nu["hist"]), "invalid_frac": nu["invalid_frac"]}
    out["verdict"] = {"old": old["verdict"]["conclusion"], "new": new["verdict"]["conclusion"],
                      "old_codes": old["verdict"]["codes"], "new_codes": new["verdict"]["codes"]}
    out["warnings"] = {"old": old["warnings"], "new": new["warnings"]}
    out["shares_w27p"] = new["analysis"]["gate"]["shares_w27p"]
    out["shares_nbb8"] = new["analysis"]["gate"]["shares"]
    return out


def fmt(n):
    return "{:,}".format(n)


def main():
    OUTD.mkdir(parents=True, exist_ok=True)
    summary = {"schema": "v95nx_pair_fix_summary_v1", "date": "2026-12-16",
               "rounds": [], "all_ok": True}
    for name, label in ROUNDS:
        src, cor, old, new = load_round(name)
        ok, ch, bad = check_round(old, new)
        summary["all_ok"] &= ok
        summary["rounds"].append({
            "name": name, "label": label,
            "source": str(src.relative_to(ROOT)),
            "corrected": str(cor.relative_to(ROOT)),
            "source_json_sha256": new["correction"]["source_json_sha256"],
            "raw_sha256": new["raw_sha256"],
            "raw_sha256_match": new["correction"]["raw_sha256_match"],
            "old_conclusion": old["verdict"]["conclusion"],
            "new_conclusion": new["verdict"]["conclusion"],
            "old_codes": old["verdict"]["codes"],
            "new_codes": new["verdict"]["codes"],
            "n_checks": len(ch), "n_fail": len(bad), "ok": ok,
            "failed": bad,
            "old_new": old_new(old, new),
        })
        print("%-28s checks=%d bad=%d  %s -> %s  warnings %d -> %d"
              % (name, len(ch), len(bad), old["verdict"]["conclusion"],
                 new["verdict"]["conclusion"], len(old["warnings"]), len(new["warnings"])))

    # g3thr loss budget（占 w27p）: 精确划分 w27p = nb7c + v6fail + patb + vafail + vcfail + g3fail
    g = [r for r in summary["rounds"] if r["name"] == "g3thr100_read_60p_rec"][0]["old_new"]
    gt = g["gate_total"]; w27 = gt["w27p"]["new"]
    budget = [("v6fail", gt["v6fail"]["new"]), ("pathB (patb)", gt["patb"]["new"]),
              ("nb7c", gt["nb7c"]["new"]), ("vafail", gt["vafail"]["new"]),
              ("vcfail", gt["vcfail"]["new"]), ("g3fail", gt["g3fail"]["new"])]
    btot = sum(v for _, v in budget)
    summary["g3thr_loss_budget"] = [
        {"item": k, "n": v, "pct_w27p": 100.0 * v / w27, "pct_nbb8": 100.0 * v / gt["nbb8"]["new"]}
        for k, v in budget]
    summary["g3thr_loss_budget_total"] = {"n": btot, "w27p": w27, "ok": btot == w27}

    # 5 轮统一表
    summ = []
    for r in summary["rounds"]:
        on = r["old_new"]; t = on["gate_total"]
        summ.append({
            "name": r["name"], "label": r["label"],
            "w27p": t["w27p"]["new"], "g3p": t["g3p"]["new"], "g3fail": t["g3fail"]["new"],
            "vap": t["vap"]["new"], "vcp": t["vcp"]["new"], "dfail": t["dfail"]["new"],
            "nbcond": t["nbcond"]["new"], "v6e": t["v6e"]["new"], "patb": t["patb"]["new"],
            "nb7c": t["nb7c"]["new"], "v6fail": t["v6fail"]["new"], "nbb8": t["nbb8"]["new"],
            "vafail": t["vafail"]["new"], "vcfail": t["vcfail"]["new"], "tfail": t["tfail"]["new"],
            "nelem": on["nelem"]["new"], "v6zero_pct": 100.0 * on["v6_hist_total"]["new"][0]
            / sum(on["v6_hist_total"]["new"]),
            "w16": on["w16_hist_total"]["new"],
            "u32_hist": on["u32"]["hist"], "invalid": on["u32"]["invalid"],
            "invalid_pct": 100.0 * on["u32"]["invalid_frac"],
            "concl": r["new_conclusion"],
        })
    summary["unified"] = summ

    (OUTD / "summary.json").write_text(json.dumps(summary, ensure_ascii=False, indent=1))
    print("\nall_ok =", summary["all_ok"])
    print("loss budget (占 w27p / 占 nbb8):")
    for b in summary["g3thr_loss_budget"]:
        print("  %-14s %9d  %.2f%%  %.2f%%" % (b["item"], b["n"], b["pct_w27p"], b["pct_nbb8"]))
    print("budget total", btot, "==", w27, btot == w27)
    return 0 if summary["all_ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
