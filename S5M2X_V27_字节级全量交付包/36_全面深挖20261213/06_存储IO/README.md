# 443 深挖 · 06-io（WF12 存储 / WF13 USB-PTP / 网络）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7。纯离线只读分析，**未连接相机、未启动 QEMU、未联网、未写 NAND、未改任何包/镜像**。
> 本目录是 `analysis/443-data/`（443 主数据集）之外的**深挖扩展卷**，不回写主包/`443-data`。

> ⛔ **安全边界**：本文证明 `nvmd.ko` 是 XQD/CFexpress 驱动（◆ 驱动语义），但**没有**证明 `/dev/nvmd0` 运行期节点绑定谁。AGENTS 现行红线（`/dev/nvmd0` 禁写）不因此改变；真机只读确认节点身份前，不得尝试写入。

## 1. 产物

| 文件 | 说明 |
|---|---|
| `section.md` | 正文：一屏结论、WF12/WF13 地址级链、增补/勘误表、未闭环边界、冲突对齐、复现 |
| `rows.csv` | **117 行 / 18 列**（◆ 109、◇ 8）；`rid` 原始前缀 `IO7-`（交付版与旧 master 冲突，重编号为 `DEEP-06-*`）；schema 同 `analysis/443-S5M2X_V27_交付包/05_数据/schema.md` |
| `relations.csv` | 32 条“谁写→谁读→何时”关系（7 列：`rid,subject,writer,reader,condition,evidence,confidence`） |
| `graph.json` | WF12（存储）+ WF13（USB/PTP/网络）两张 workflow 图，节点 `rows` 引用本目录 rid |
| `evidence/` | e1–e7 原始证据摘录、e8 sha256 清单、`gen_rows.py` 生成器 |
| `qa.py` | 自检脚本（18 列/rid 唯一/必填/枚举/◆ 占比/地址覆盖/relations 外键/graph 外键/证据 sha256） |

## 2. 复跑

```bash
cd <repo>
python3 analysis/443-deep-data/06-io/evidence/gen_rows.py   # 由证据事实重新生成 rows.csv
python3 analysis/443-deep-data/06-io/qa.py                  # 期望输出 QA PASS
```

`qa.py` 只读本地文件，不访问相机/网络。当前结果：`rows=117, ◆=109 (93.2%), relations=32, QA PASS`。

## 3. 关键新增结论（详见 section.md）

1. 运行期 DTB 只有 `mmc0@0x19830000`（sdhci-3.0），NAND 节点 `disabled`，root 在 slram（DRAM）——Linux 无 NAND 写路径。
2. 用户 SD 槽由松下私有 **`sdd.ko`** 直驱 `0x19820000/0x19824000`，暴露 `/dev/sdd0/1`（UHS-II 自实现）；`mmc0` 实为 **QCA9377 SDIO** 主机（◇ 综合）。
3. **`nvmd.ko` = XQD/CFexpress PCIe 驱动**（modinfo 直证），不是 NAND 驱动；但 `/dev/nvmd0` 运行期节点绑定 ○；旧“NAND 写入面”只能标待核，**禁写红线不变**。
4. USB 设备侧 Mass Storage 的 **BOT 在用户态 `ua`**：内核 `g_pvc_mass_storage.ko` 只搬 CBW/CSW（ioctl `'g'` 0–8），`ua` 经 `DFSLib_Device*` 读写 SD/USB SSD。
5. `usbd` 7×32 B 功能身份表逐字节解出；`usbd` 内 **0 个 PID/VID 立即数** ⇒ 2382/2370 由 ICC 运行期下发，2372 脚本缺省，2834 内核常量。
6. `ptpip`：TCP **15740**（`movk #0x7c3d,lsl16` 指令级）、TLS1.2、`/tmp/server.pem`、15 项类型表（type0 非空）、0x94xx 负结果。
7. PTP opcode 树实际在 postboot5_r **file 0x105520**（纠正 08d 的 0x108420）；容器 `+6`=opcode、`+0xC`=payload、`+0x10`=len、响应码写 `+6`；本树 31 个 opcode（含 10 个 0x94xx，`0x9401` 不在本树）。
8. 网络：nwa→net/psm/lighttpd/cam.fcgi 链；HTTP 明文 80（`/cam.cgi`）+ HTTPS 443（52 个 JSON FastCGI 端点）；证书链由 psm 调 `make_cert_root/make_cert_server` 生成到 `/tmp/server.pem`（HTTPS 与 PTP/IP 共用）。
9. WiFi = **QCA9377（SDIO，qcacld-new）**；`netdevstart` 参数化国家码/ACS/宽度/总线；RTSP/DLNA/DHCP/iptables/USB 网共享均已定位到脚本/配置/socket 层。

## 4. 边界

静态不能得出：exFAT 实际 mount 选项、HTTP/RTSP 最终端口值、PTP 0x9401/标准 op 的应答层、0x9416 记录格式、该机型是否装配 XQD/CFE 槽、证书是否逐台唯一、mmc0 的唯一用例确认等。全部列在 `section.md §5`，未写成“已验证”。

## 5. 合规

不含 AES 密钥本体；不含机身序列号值（DeviceInfo serial 只写长度并脱敏）；不含公网 IP/口令；不涉及 S9；未修改 `analysis/443-S5M2X_V27_交付包`、`analysis/443-data`、INDEX/TODO 等共享文件。
