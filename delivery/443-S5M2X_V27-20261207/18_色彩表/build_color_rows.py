import csv
import os

os.makedirs(r"analysis/443-data/21-color-tables", exist_ok=True)
COLS = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
        "file_offset", "length", "va", "pa", "register", "bits", "value",
        "meaning", "evidence", "confidence", "tags"]
R = []


def add(rid, comp, off, ln, va, pa, reg, val, mean, ev, conf="◆", tags="static;color"):
    R.append([rid, "WF06", "1", "色彩表静态", "host", "static", comp, off, ln, va, pa,
              reg, "", val, mean, ev, conf, tags])


add("CCT-0001", "compress_pr_app.bin", "0x1D0D1A0", "0x6660", "0x1_1E7431A0", "0x4_1E7431A0",
    "gamma 49-knot records", "126×0xD0", "49 节点 gamma 曲线 126 条：12 B 头 + X[49]u16@+0x0C + Y[49]u16@+0x6E；57 种不同 Y，全部单调",
    "work/color_tables/REPORT.md; CT-001")
add("CCT-0002", "compress_pr_app.bin", "0x1D0B618", "0x1AB8", "0x1_1E741618", "0x4_1E741618",
    "gamma 描述符表", "95×0x48", "95 条 {id,pad,rec[8]}，237 个记录指针全部 0xD0 对齐；代码 0x1D247D2C 从 +0x1978 取记录",
    "work/color_tables/REPORT.md; CT-002")
add("CCT-0003", "compress_pr_app.bin", "0x1D12A30", "0xD0", "0x1_1E748A30", "0x4_1E748A30",
    "V-Log gamma record", "49 X + 49 Y", "V-Log 49 节点 gamma：X 0..16383、Y 0..771；哈希 f36a5875b1fb09f9",
    "work/color_tables/REPORT.md; CT-003")
add("CCT-0004", "compress_pr_app.bin", "0x1D13800", "0x52D0", "0x1_1E749800", "0x4_1E749800",
    "Photo Style records", "20×0x424", "20 条 Photo Style：CC0 0x40 B + CC2 A/B 各 9×s16 + DP；V-Log ids 7/15",
    "work/color_tables/REPORT.md; CT-004")
add("CCT-0005", "compress_pr_app.bin", "0x1D158FC", "18+18", "0x1_1E7588FC", "0x4_1E7588FC",
    "CC2 V-Log 3x3", "540,-39,11 / -20,591,-59 / 32,-306,786", "V-Log 的 CC2 3×3 s16 矩阵，行和 512（Q9）；A/B 相同",
    "work/color_tables/REPORT.md; CT-005")
add("CCT-0006", "compress_pr_app.bin", "0x1D13800+0x02", "0x40", "0x1_1E749802", "0x4_1E749802",
    "CC0 / WB 12×s16", "per style 12 coeff", "CC0 块 12×s16 @+0x02/+0x14/+0x26/+0x2C；R2Y selector 用 CCYC 77/150/29 乘加",
    "work/color_tables/REPORT.md; CT-006", conf="◇")
add("CCT-0007", "compress_pr_app.bin", "0x1D0B5D0", "0x48", "0x1_1E7415D0", "0x4_1E7415D0",
    "gamma style-index map", "18×u32", "18 个 u32：9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18；TC builder 0x1D3C7924 引用",
    "work/color_tables/REPORT.md; CT-007", conf="◇")
add("CCT-0008", "compress_pr_app.bin", "0x827BD0", "0x120", "0x1_1D25DBD0", "0x4_1D25DBD0",
    "3D LUT pointer table", "36×u64", "36 个 u64 平面指针 = 12 组×3 平面；36 处 adrp+ldr 逐槽引用",
    "work/color_tables/REPORT.md; CT-008")
add("CCT-0009", "compress_pr_app.bin", "0x1E91FB0", "0xACB90", "0x1_1E8C7FB0", "0x4_1E8C7FB0",
    "3D LUT body", "12×3×4913 u32", "内置 3D LUT 体：每平面 4913 个 u32，值 0..2^21-1；平面步长 0x4CC4",
    "work/color_tables/REPORT.md; CT-009")
add("CCT-0010", "compress_pr_app.bin", "0x1F30520", "0xE64C", "0x1_1E966520", "0x4_1E966520",
    "V-Log 3D LUT id7", "3×4913 u32", "V-Log id7 的 3 个 LUT 平面：0x1F30520/0x1F351E4/0x1F39EA8",
    "work/color_tables/REPORT.md; CT-010")
add("CCT-0011", "compress_pr_app.bin", "0x1E8F8A0", "0x40", "0x1_1E8C58A0", "0x4_1E8C58A0",
    "RCG 32×u16", "0..59151", "RCG 真表：32 个 u16 严格递增 0..59151；LTM calc 0x1D23BB40 取 literal、0x1D23BB4C memcpy 0x40 B",
    "work/color_tables/REPORT.md; CT-011")
add("CCT-0012", "compress_pr_app.bin", "0x1E2F8A0", "0x40", "0x1_1E8658A0", "0x4_1E8658A0",
    "旧 RCG 地址（误归属）", "16×u32 738..1413", "旧报告写的 0x1E2F8A0 是 16×u32 块，app 内无指针/代码引用；不是 RCG 曲线",
    "work/color_tables/REPORT.md; CT-012", conf="○")
add("CCT-0013", "rtos.bin", "0x135230", "0x202", "0x1_0FA5B230", "0x4_0FA5B230",
    "R2Y deknee 257×u16", "0..16383", "RTOS R2Y deknee 257 个 u16；已由 service snap 读 live 一致",
    "work/color_tables/REPORT.md; CT-014")
add("CCT-0014", "rtos.bin", "0x135860", "0x202", "0x1_0FA5B860", "0x4_0FA5B860",
    "LTM knee 257×u16", "0..3996", "RTOS LTM 输出 knee 257 个 u16；已由 service snap 读 live 一致",
    "work/color_tables/REPORT.md; CT-015")
add("CCT-0015", "eep_fix.bin", "0x300", "0x6C", "0x1_0F870300", "0x4_0F870300",
    "AWB 27-point locus", "27×{u16 A,u16 B}", "A 1158..2602、B 799..2294 均单调；eep 基址 global 0x1CE6B0A8",
    "work/color_tables/REPORT.md; CT-021")
add("CCT-0016", "compress_pr_app.bin", "0x1CB8398", "0x288", "0x1_1E6EE398", "0x4_1E6EE398",
    "AWB 27×0x18 温度描述符", "K 1800..11500", "27 条 0x18 温度描述符；0x1CE6AF20 用 global 0x1E6EE398 二分",
    "work/color_tables/REPORT.md; CT-022")
add("CCT-0017", "rtos.bin", "0x1362A0", "0x804", "0x1_0FA662A0", "0x4_0FA662A0",
    "LTM YLOG 512×u32", "two copies", "YLOG 512 u32 + 端点；副本 0x135A90；正确哈希 52d542935d2c6e31",
    "work/color_tables/REPORT.md; CT-018", conf="◇")

with open(r"analysis/443-data/21-color-tables/rows.csv", "w", encoding="utf-8", newline="") as f:
    w = csv.DictWriter(f, fieldnames=COLS)
    w.writeheader()
    w.writerows(dict(zip(COLS, r)) for r in R)
print("rows", len(R))
