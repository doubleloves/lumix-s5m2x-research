# 722b · V-K（v840b）：cave 改 0x2E18

> 纯离线，**不连相机、未安装**。3 hooks 同 v840（0x83B2C4/0x89F368/0x8CBDA0），采样不变；
> cave 由非 BIG_ZERO 的 0x7B2044 改为 **0x2E18**（V-I/v835 真机已验证 cave 区；0x2E18+464B=0x2FE8），
> 重新编码 A/B/C b/branch；洞 PA 0x4_1A017000 read 0x300 不变。
> 4 desc / NEW=476B / DESC=64B；probe_hash `d310440b…`；new_sha `83e505c1…`；desc_sha `408dc101…`。
> 离线：stage 6 PASS、Unicorn 9 PASS、read self-test 2 PASS、plan rc=0；SELFTEST PASS。未安装、无真机结论。
