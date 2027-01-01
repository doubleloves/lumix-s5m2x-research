# 48 · RTOS / eep 消费侧未决复核

范围：`NREEP-0040`、`NREEP-0088`、`NREEP-0092`、`EET-0066`、`WGT-0001`、`LTC-0091`、`R2YTAB-0067` 共 7 条。结果全部保留 **未决**，但把缺口从“未扫 RTOS/组件”收窄为具体数据/运行期条件。

## 结论

- **NREEP-0040 / NREEP-0092**：`0xEA68–0xEB40` 216 B 小表（首 8×u16 = 4,1,0,14,0,14,0,57344）直读一致；RTOS 645 个 eep_fix 绝对指针均落在 0x1A000–0x1B874、0x14C60–0x16B38 等区，**没有落入 0xEA68 或 3DNR/R2Y/R6 区**；app 也无直接指针/立即数。读者仍未定位。
- **NREEP-0088**：BLDOF 确认为 TDNR 寄存器名（`0x162C0470..0478`、`0x162C06B8/0738`，配 BLDBD `0x162C0490`）；三套 eep 中 V-Log/第三套 BLDOF4=255、常量记录 BLDOF0..3 全 0、普通套为 ISO 斜坡。current/reference 方向仍为外部推断。
- **EET-0066**：R6（`0x1E400–0x20000`）13 版冻结；RTOS/组件/kernel 无指针落入；app 存在 10 个 `eep_ow_a+0x1F0C0…` 指针，但同偏移 `eep_ow_a` 消费与 R6 的对应未闭环。
- **WGT-0001**：R2Y TOP 区仅 `+0x14`（FGRCTL bit0，`0x10AFC1C`）、`+0x18`（SECCTL bit0，`0x10AFC70`）直写；TOP.CNTL 写者仍未定位。
- **LTC-0091**：LTM setter `0x107AF00/0x107B170` 支持 w1=0..3（四槽步距 0x400）；CE 调用出现 w1=0/2 与变量 w26/w22，bank 是双缓冲还是每模式 bank 仍缺运行期写序。
- **R2YTAB-0067**：A/B/C 槽 `0x81F650/58/60` 分别指向 `0x1_1E8C6C88/6D48/6CD8`；载入器 `0x81EA20` 仅在 A/C 间选择，B 槽调用者仍未定位。

## 方法

离线只读，扩大扫描到 RTOS、rootfs、V27 组件和指令引用；不联网、不接触设备/模拟器。`rid.csv` 为五列最终表，`targets.csv` 为定位点。
