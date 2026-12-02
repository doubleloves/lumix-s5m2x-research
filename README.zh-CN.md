# LUMIX DC-S5M2X 逆向研究

面向 **Panasonic LUMIX DC-S5M2X**（平台代号 **MC8223X**，Milbeaut **SC2006A** / pvc04v，
4× Cortex-A53，Linux 4.19.124 + ThreadX RTOS）**V2.7 固件**的逆向记录、格式文档与工具集。

[English README](README.md)

> **中文研究系列（两批，共 44 份）：** 完整索引见 [docs/README.md](docs/README.md) 与
> [docs/INDEX.md](docs/INDEX.md)。
> *第一批 2026-12-01（30 份）*：固件逐部分详解、密钥收编〔本体已脱敏〕、PDAF 门控、IMX410 读出模式、
> 色彩管线差分、隐藏功能。
> *第二批 2026-12-02（14 份）*：用 QEMU 跑真机 S5M2X 固件的模拟器、VeriSilicon NBG 模型格式与能产出它的
> Acuity 工具链、关 DFD 走纯 PDAF 的补丁、ARRI LogC3 与徕卡系统移植可行性、使用手册与一页纸总结。
> 另有两个交互式讲解页面在 [visual/](visual/)，一张模拟器截图在 [images/](images/)。

---

## 一、这是什么

本仓库记录对 S5M2X 固件及其攻击面的**独立、机主自行实施**的拆解：更新包如何构造、flash 如何布局、
松下公开的 GPL 内核源码里到底改了什么、从 PC / 存储卡 / USB 设备能触达哪些接口。
研究停在**两条独立的写入原语**——通过更新包把任意明文写到任意 flash 地址，以及通过相机自身的配置导入
写设置分区，两者均已在实机验证——但**尚未拿到代码执行**。其中第二条后来被发现是一条**写策略绕过**：
它能改相机自己的 `0x9403` 写命令拒绝写入的设置。

这里没有任何"破解别人相机"的内容。所有步骤都在作者自己的机身上完成，绝大多数只读或完全可回滚，
有破坏性的步骤都单独标注了风险。

**当前进度：L1 + L4 / L5。** 这个等级不是严格线性的：解密是离线完成的；代码执行与机内读原语仍然缺失。

```
L0  下载并解包固件                          ✅
L1  任意 flash 明文写入（任意地址）          ✅  ← 我们在这里
L2  执行自定义代码                          ❌
L3  任意内存读取（读原语）                  ❌
L4  完整解密固件                            ✅  离线完成；密钥不公开（见 docs/127）
```

> **核心结论：** "我们已经拥有两条独立的持久化 flash 写原语。还缺的是一个读原语——这是唯一缺失的一块。"
> 在 MC8xxx 这一代，瓶颈已经不是"能不能写"，而是"写什么"：我们能往 flash 任意地址写明文，也能重写设置
> 分区，但读不到现有内容，所以仍然做不了 read-modify-write。所有剩余路径（Direct I/O、`ptpip`、IPC、
> exFAT、LDB）本质上都在追同一个目标。

---

## 二、成果速览

```
✅  固件容器完全解析            （头 / 92 字节目录 / CRC32 / 签名字段）
✅  任意 flash 明文写入          （实机验证，正向 + 回滚）
✅  PTP 完整 opcode 表           （111 个枚举成员 → 109 个 opcode，已实测 31 个）
✅  第二条持久化写原语           （0x9421/0x9422 配置导入——不需要 policy、不需要服务模式）
✅  配置导入绕过 PTP 写入限制     （5 个设置已验证，其中 4 个经相机屏幕确认；
                              blob 只覆盖部分设置——见 docs/21）
✅  内核全树 diff                （对比原生 4.19：新增 273 / 修改 236 / 删除 11）
✅  发现 USB 主机侧 Direct I/O 后门（厂商代码，默认编译进内核）
✅  发现 SD 卡 exFAT 内核栈溢出  （7.6 KB 可控；SD 路径不可达，见 docs/13）
✅  PTP 能力面完全测绘          （151 个对象，无隐藏项）
✅  Wi-Fi cam.cgi 会话打通      （1140 个菜单项、1053 个可写设置）
❌  十三个候选方向全部排除       （六个代码执行方向 + 七个设置/网络方向）
❌  尚未拿到读原语，也尚未拿到代码执行
```

| 结果 | 证据等级 | 详情 |
|---|---|---|
| UPD 容器格式 | `[code-proven]` | [docs/01](docs/01-firmware-container.md) |
| flash 布局，`logical` = flash 偏移 | `[code-proven]` | [docs/02](docs/02-flash-layout.md) |
| 任意 flash 写入（policy + 目录重定向） | `[observed]` | [docs/03](docs/03-arbitrary-flash-write.md) |
| 松下私有内核修改 | `[code-proven]` | [docs/04](docs/04-kernel-diff.md) |
| `CONFIG_USB_MILBEAUT_DIRECT_IO` 主机侧 DMA | `[code-proven]`，可达性 `[inferred]` | [docs/05](docs/05-direct-io-backdoor.md) |
| exFAT 栈溢出（等价 CVE-2023-4273） | `[code-proven]` | [docs/06](docs/06-exfat-vulnerability.md) |
| PTP 能力树（`0x9108`） | `[observed]` | [docs/07](docs/07-ptp-capabilities.md) |
| Wi-Fi `cam.cgi` 控制通道 | `[observed]` | [docs/08](docs/08-wifi-camcgi.md) |
| LDB 媒体数据库格式 | `[observed]` + `[inferred]` | [docs/09](docs/09-mediadb-format.md) |
| Linux↔RTOS IPC 审计 | `[code-proven]` | [docs/10](docs/10-ipc-surface.md) |
| 服务模式 / `pvc_mass_storage` | `[code-proven]` | [docs/11](docs/11-service-mode.md) |
| 完整 PTP opcode 表（111 枚举 → 109 opcode） | `[code-proven]` + `[observed]` | [docs/15](docs/15-ptp-opcode-map.md) |
| USB PTP 只读面，含 `0x9408` 影片组 | `[observed]` | [docs/16](docs/16-ptp-api-surface.md) |
| 配置导出/导入（`0x9421`/`0x9422`），第二条写原语 | `[observed]` | [docs/17](docs/17-config-export-import.md) |
| 配置导入可写 `0x9403` 拒绝的字段（写策略被绕过） | `[observed]`——5 个中 4 个经相机屏幕确认 | [docs/21](docs/21-config-write-bypass.md) |
| 配置 blob 覆盖范围：AF 模式、驱动模式**不在其中** | `[observed]` | [docs/21 §7](docs/21-config-write-bypass.md) |
| `facteth` 工厂服务 + 端口扫描（负结果） | `[code-proven]` + `[observed]` | [docs/18](docs/18-facteth-and-port-scan.md) |
| S5 用户态：什么能迁移、什么不能 | `[code-proven]` | [docs/19](docs/19-s5-userspace-reverse.md) |

**2026-11-30 已排除的方向——详见 [docs/13](docs/13-negative-results.md)**

| ❌ 方向 | 结果 | 详情 |
|---|---|---|
| SD 卡 exFAT 溢出 | 漏洞真实，但卡片由 ThreadX 解析，Linux 驱动根本不运行 | [13 §1](docs/13-negative-results.md) |
| U 盘 exFAT | 相机拒绝外来文件系统，先格式化 | [13 §2](docs/13-negative-results.md) |
| Wi-Fi `cam.cgi` fuzzing | 1,560 个请求，0 个 5xx / `err_*` / 超时 | [13 §3](docs/13-negative-results.md) |
| LDB journal `index` | 回放真实存在，但 index 有边界检查 | [13 §4](docs/13-negative-results.md) |
| Linux↔RTOS IPC | 漏洞真实，但都在禁用节点或仅本地路径之后 | [13 §5](docs/13-negative-results.md) |
| 服务模式 / `pvc_mass_storage` | 3 端点 SuperSpeed composite，不是 2 端点 gadget | [13 §6](docs/13-negative-results.md) |

**当天下半段关闭的方向——详见对应文档**

| ❌ 方向 | 结果 | 详情 |
|---|---|---|
| S5 用户态 → `0x2370` 守护进程 | S5 根本没有 USB 服务模式守护进程：2370/2382/2834、configfs/FFS、`usbd` 全部零命中；这是"USB 从 RTOS 搬到 Linux configfs+FFS"的代际迁移 | [19 §2](docs/19-s5-userspace-reverse.md) |
| `facteth` 工厂服务（零售模式） | `err_param`；5325/5326/5327 始终未开放；300 秒监听 0 个外连 | [18 §3](docs/18-facteth-and-port-scan.md) |
| `X-LIGHTTPD-send-file` 路径穿越 | send-file 链路真实存在（455 KB 菜单 XML 就是这么返回的），但路径是机型常量、`type` 精确匹配 | [18 §4–5](docs/18-facteth-and-port-scan.md) |
| 六个 App 侧 opcode 走 USB | `0x9105/06/09/0A/9114/9115` 全部 `0x2005`——只在 BLE/Wi-Fi 侧存在 | [16 §5](docs/16-ptp-api-surface.md) |
| `0x9921` LUT 读走 USB | 四种参数形态全部 `0x2005` | [15 §6](docs/15-ptp-opcode-map.md) |
| `0x9415` 作为设置写入口 | `0x201D`；回读不变——`0x9403` 仍是唯一可用的 PTP 设置写 | [16 §2](docs/16-ptp-api-surface.md) |
| "`0x9421` 是挂死接口" | 误判——补上 `0x9102` 私有会话后 5.32 秒正常返回 | [17 §3.1](docs/17-config-export-import.md) |
| **AF 模式 / 驱动模式走配置导入** | 原以为找到偏移就能写；实际在菜单里改动后 blob 差异为 **0 字节**——它们根本不在设置分区里，因此不存在偏移 | [21 §7](docs/21-config-write-bypass.md) |

**全文使用的证据等级**

| 标记 | 含义 |
|---|---|
| `[code-proven]` | 直接读自公开或松下随附的源码（GPL 包），或与源码逐字节核对过 |
| `[observed]` | 在真机上实测且可复现，步骤写在文档里 |
| `[inferred]` | 由代码/结构推理，但**未**在设备上确认 |
| `[public]` | 上游 commit、CVE 记录、邮件列表等外部来源（附链接） |

---

## 三、关键发现

### 1. 固件不是端到端加密的——flash 里是明文

更新包（`UPD\0`）由 0x200 头部、58 条目录和组件数据组成。43 个组件用**五轮 AES-128-CBC** 封装，
其余是明文。关键在于：更新器**先解密再写入**，所以 flash 本身存的是明文。正因如此，一个
**明文组件（`flags = 2`）**可以在完全不知道 AES 密钥的情况下被写到任意地址。
→ [docs/01](docs/01-firmware-container.md)、[docs/02](docs/02-flash-layout.md)

### 2. 一个字节的 policy 关掉签名检查——而服务菜单能写它

`eep_fix + 0x1801A` 是一个小端 `u16` policy 值。置 `1` 后，更新器跳过外层的 ECDSA 签名校验
（组件级 SHA-256 仍然强制）。这个值可以通过工厂 **ROM BACKUP** 菜单
（`SDALL→DSC(FORCE)`）写入——该功能把 SD 卡上的 EEPROM 文本文件原样写回，没有任何密码学校验。
policy 能跨开关机保持，但任何一次固件更新都会把它精确地恢复成官方值，因此它是"每次安装前的一次性准备"。
→ [docs/03](docs/03-arbitrary-flash-write.md)

### 3. "写到哪里"只是一个目录字段——于是有了任意 flash 写入

每条 92 字节目录记录在 `+0x14` 有个 `logical` 字段，更新器把它当作**目标 flash 地址**。
改掉它、保持 `flags = 2`、按新载荷重算记录里的 SHA-256、同步四处版本字并重算容器 CRC32，
相机就会把你的字节写到那个地址。正反两向都验证过：64 KiB 区域 100% 变成 `0xFF`；
写回原始备份后**逐字节 0 差异**。→ [docs/03](docs/03-arbitrary-flash-write.md)

### 4. 厂商在 USB 核心里留了一个主机侧物理 DMA 后门

`CONFIG_USB_MILBEAUT_DIRECT_IO` 是 `default y`，产品 defconfig 没有关掉它。在
`usb_hcd_map_urb_for_dma()` 里，内核检查**第一个 SG 页的前 44 字节**；如果是
`@@@@` + 十六进制物理地址 + `####` + 十六进制长度 + `$$$$`，就丢掉 SG 列表、把 DMA 指向你给的物理地址。
两个方向因此都变成任意物理读写。相机确实会进入 USB 主机模式（RP2040 模拟的 U 盘能被枚举，
相机还能格式化和录制），所以触发面是真实存在的。
→ [docs/05](docs/05-direct-io-backdoor.md)

### 5. SD 卡文件系统是 2012 年的 exFAT 驱动，带一个 7.6 KB 栈溢出

内核里是三星 **staging exFAT 1.3.0**（`CONFIG_EXFAT_FS=y`）。它的
`exfat_get_uni_name_from_ext_entry()` 每个名字项无条件把输出指针前进 15 个 `u16`，**完全不检查
`MAX_NAME_LENGTH`**，而调用者把 516 字节的 `struct uni_name_t` 放在内核栈上。
一个 `num_ext = 254` 的恶意目录项，在第一次 `readdir()` 时就会产生一次
线性、内容完全可控的 **7,592 字节栈写**（越过缓冲区 7,076 字节）。
这是 **CVE-2023-4273** 的 staging 等价物；上游在 6.6 修复（commit `d42334578eba`），
但这份代码在 5.7 就被移出主线，永远收不到该修复。
→ [docs/06](docs/06-exfat-vulnerability.md)

**在零售机身上不可达。** 注入 `num_ext = 254` 的恶意目录项后相机没有崩溃；把 upcase 的
`size` 改成 0 也没有出现 4 GiB 读取——SD 卡由 ThreadX 解析，不是这个驱动。USB 回退路径又被
"先格式化"策略挡住。→ [docs/13 §1–2](docs/13-negative-results.md)

### 6. 能力面有限且已全部测绘

`0x9108` 返回 TLV 记录流。请求的 151 个对象全部解析完成：**0 剩余字节、0 失败**，
其中 31 棵复合树、109 个单值包装、11 个空占位，去重后 315 个组记录 / 119 个值记录。
对象遵循 `class | page | slot` 布局，子对象永远是 `parent+1 … parent+n`。
所有"从 App 字符串里挖出来的隐藏 ID"逐个实测都返回 `0x2006`——能力面就是 151 个对象，一个不多。
→ [docs/07](docs/07-ptp-capabilities.md)

### 7. Wi-Fi 控制面是一套没有文档的 CGI 协议

端口 60606 的 `cam.cgi`，通过 SSDP 发现，带加密配对握手（`req_acc_g` / `req_acc_e`）和会话头。
它暴露 1140 个菜单项、1053 个可写设置、53 种 `cmd_type`——包括官方规格里没有的录制格式
（`mp4ed`、`avchd`）。→ [docs/08](docs/08-wifi-camcgi.md)

### 8. 其余攻击面要么在本地，要么是死的

`ipcufs` 是唯一真正活着的 Linux↔RTOS 通道；24 个 `/dev/snrtos*` 节点在产品 DTS 里全是
`status = "disabled"`；`pvc_mass_storage`（PID `0x2834`）和服务模式的 USB 个性（`0x2370`）没有关系，
后者只是一个普通的 configfs/composite gadget。没有闭源守护进程时，`g_ms` 连
`SET_CONFIGURATION` 都过不去。→ [docs/10](docs/10-ipc-surface.md)、[docs/11](docs/11-service-mode.md)

---

## 四、两条写入原语

2026-11-30 之后，我们有两条互相独立的、持久化的写入方式——门禁和边界完全不同。

| | **原语 A——更新包** | **原语 B——配置导入** |
|---|---|---|
| 机制 | UPD 包里一条 `flags = 2` 记录，把 `logical` 地址重定向 | `0x9422 [0x080000A2]` + 8,969,677 字节 CAMSET blob |
| 前提 | 服务模式 → `ROM BACKUP → SDALL→DSC(FORCE)` 把 policy 置 `1` | 普通 USB Tether 会话（`0x1002` + `0x9102`） |
| 写到哪 | **你指定的任意 flash 地址** | **只有设置分区**，偏移由相机决定 |
| 完整性校验 | 组件 SHA-256、容器 CRC32、ECDSA（policy `1` 会跳过） | **1 字节加和校验** |
| 实测粒度 | 128 KiB 组件区域 | 1 个字节 |
| 可回滚 | 仅限相机能导出文本备份的区域 | **是**——重新导入备份的导出文件 |
| 实测结论 | 64 KiB 100% 变 `0xFF`；写回后 0 字节差 | photostyle、ISO，以及五个 `0x9403` 拒绝的设置全部生效并确认（1 个经 PTP 读回、4 个经相机屏幕）；拔电池持久化测试是在 photostyle 上做的；恢复后 0 字节差 |
| API 限制 | 不涉及——它不走 API | **被绕过**——`0x9403` 返回 `0x201D`，配置导入返回 `0x2001` |
| 覆盖范围 | 不涉及 | **只有 blob 里的字段**——AF 模式、驱动模式的菜单改动产生 0 字节差异，这条路永远碰不到 |
| 风险 | 目标是启动路径时**变砖** | 仅设置异常 |
| 详情 | [03](docs/03-arbitrary-flash-write.md)、[14 §1](docs/14-what-worked.md) | [17](docs/17-config-export-import.md)、[21](docs/21-config-write-bypass.md) |

A 是门槛高、范围广的通用写入；B 是门槛为零、但被限制在一个分区内的写入——它不能指定地址、碰不到
`eep_fix`/`program`，也读不了 flash。**两条原语都不能读回 flash 或 RAM 中的现有内容。**

但 B 有一条 A 给不了、本项目其他界面也从未出现过的性质：**它的可达范围不由 API 决定。** 设置写命令
`0x9403` 会用 `0x201D` 拒绝一组字段——`videoformat`、AF 模式、驱动模式、快门、光圈、曝光范围、WB 色温
——而配置导入没有这道检查。`videoformat` 就是那个实验：写被拒绝，但我们照样改了 blob 的 `0x000A06`
（1 个内容字节 + 重算 1 个校验字节），导入返回 `0x2001`，读回是新值，再导出与修改版逐字节一致。
**策略活在命令处理函数里，而不是设置数据库里。** → [docs/21](docs/21-config-write-bypass.md)

现在有五个被拒绝的设置拿到了字节级偏移，**而且拿到了"相机真的在用"的证据**——一个靠 PTP 读回，四个靠看相机屏幕：

| 字段 | 偏移 | 编码 | 应用证据 |
|---|---|---|---|
| `videoformat` | `0x000A06` | 格式族值 + 3 | PTP 读回：`0x9408` → `3` |
| WB 色温 | `0x00D98E` | `u16` 小端，Kelvin | **屏幕** → 5,000 K |
| 光圈 | `0x00DA83` | `2·log2(N)`——f/8 → 6，f/11 → 7 | **屏幕** → f/8 |
| 快门 | `0x00DAA6` | `256 × Tv`——1/125 → `0x0700`，1/100 → `0x06AB` | **屏幕** → 1/100 |
| 快门模式（速度/角度） | `0x002CBA` | `u8`：0 = 速度，1 = 角度 | **屏幕** → 单位切回速度 |

五个都走了同一套流程：导出 → 改字节 → 重算那 1 个校验字节 → `0x9422` 返回 `0x2001` → 再导出与修改版逐字节一致 → 导入基线恢复成 0 差异。后四个是**一次导入同时写入、一次看屏幕同时确认**的，这是 PTP 读不到的设置所能拿到的最强应用证据。

还有两个**根本不在 blob 里**：AF 模式（`0x02000071`）和驱动模式（`0x02000081`）在菜单里改动后，导出差异
是 **0 字节**。设置分区只是相机设置的一个**子集**，所以这条路永远碰不到它们——这是一个有用的负结果，也是
对"只要找到偏移就能写"这个旧假设的修正。→ [docs/21 §7](docs/21-config-write-bypass.md)

### 4.1 剩余方向

只缺一块，而且所有还活着的路径最后都撞在它上面——**一个读原语**。按"能否直接换来读或代码执行"排序，
其次看成本：

| # | 方向 | 为什么还开着 | 详情 |
|---|---|---|---|
| 1 | **触发 Direct I/O 后门** | 已知唯一通向任意物理读的路径；卡在相机"先格式化"的 U 盘准入策略 | [05](docs/05-direct-io-backdoor.md)、[12 §4](docs/12-status-and-roadmap.md) |
| 2 | **`ptpip` 15740 pre-auth 溢出** | 单包、`packet_length − 0x1C` 写进 220 字节 BSS 缓冲；需要先确认 Tether/LAN 模式下端口是否监听 | [19 §4](docs/19-s5-userspace-reverse.md) |
| 3 | **补完设置地图** | 绕过方法已成立（见第四节），五个字段已验证；只剩曝光范围未定位，AF 模式/驱动模式根本不在 blob 里 | [21 §8](docs/21-config-write-bypass.md) |
| 4 | **盲写 `program` 尾部 + 官方包恢复** | 需要先有可验证的 dump 才敢做；变砖风险 | [12 §4](docs/12-status-and-roadmap.md) |
| 5 | **78 个未测 opcode** | `0x9423`、`0x9607`、`0x9902`–`0x9904`、`0x9922`–`0x9924` 是整块没碰过的子面 | [15 §7](docs/15-ptp-opcode-map.md) |
| 6 | **S5M2X 的 `psm`/`cam.fcgi`/`ptpip` 二进制** | 从 S5 继承的每个网络问题，离答案都只差一个二进制 | [19](docs/19-s5-userspace-reverse.md) |

2026-12-01 关闭：**"把配置导入当通用设置写"**——它原是上表第 3 项，现在是已验证能力而非假设
（[21](docs/21-config-write-bypass.md)）。

完整排序与红线：[20 — 剩余方向](docs/20-remaining-directions.md)。实时账本：[docs/12](docs/12-status-and-roadmap.md)。

---

## 五、我们试过并排除的方向

六个看起来像代码执行路径的方向，2026-11-30 全部核查过（能在机身上做探针的就上机，其余核对出厂源码），
全部是死路。完整记录（假设、具体步骤、数据、失败原因、对后来者的教训）在
[docs/13](docs/13-negative-results.md)。当天晚些时候又关闭了七个方向——它们不是代码执行路径，而是设置、
网络或架构问题，记录在 [15](docs/15-ptp-opcode-map.md)、[16](docs/16-ptp-api-surface.md)、
[18](docs/18-facteth-and-port-scan.md)、[19](docs/19-s5-userspace-reverse.md)。

| 方向 | 原本的预期 | 实际结果 |
|---|---|---|
| SD 卡 exFAT | 插卡时触发 7.6 KB 内核栈写 | 相机用 ThreadX 解析卡，Linux 驱动根本不运行 |
| U 盘 exFAT | 走 USB 主机路径到达同一个解析器 | 相机拒绝外来文件系统，先格式化 |
| Wi-Fi `cam.cgi` | 手写 HTTP 服务器崩溃 | 1,560 个畸形请求：0 个 5xx、0 个 `err_*`、0 个超时 |
| LDB journal `index` | 23 位 index 被当作写偏移 | 回放真实存在，但 index 有边界检查或被安全拒绝 |
| Linux↔RTOS IPC | 从 PTP / USB / Wi-Fi / SD 打到内核原语 | 漏洞真实，但都在禁用节点或仅本地路径之后 |
| 服务模式 / `pvc_mass_storage` | 主机 SCSI → 任意 DMA | 3 端点 SuperSpeed composite，不是 2 端点 gadget |

每个方向都有真实的 bug 或真实的代码路径，但都死在**可达性**上。在这台产品上，"漏洞存在"到"漏洞可利用"
之间的距离，是用操作系统归属、准入策略、传输方式和 device-tree 的 `status` 字符串来衡量的，不是用
exploit mitigation。这是今天最有价值的发现，也是为什么剩余路线图只剩一个真正的目标：读原语。

---

## 六、与公开工作的对比

| 机型 | 平台 | 公开状态 | 与本项目的关系 |
|---|---|---|---|
| **DC-S5M2X** | MC8223X | **空白**：没有解密、没有自制固件、没有工具、没有公开文档 | 就我们所知，本仓库是第一份公开材料 |
| **DC-S5** | MC801 | **Luminol** 自定义固件框架：SD 卡插件层、3D LUT、解除录制限制、DevLink。AES 密钥公开（`1943…5c2c`），`program` 已完全解密 | 比我们走得远得多——但 SoC（Venus pvc03v / Cortex-A7 / Linux 3.18）和代码库都不同，技术可借鉴、二进制不可复用 |
| **DC-S5M2** | MC8223 | 只有 **LumX** 项目（部分分析），无密钥、无自制固件 | 同代平台，卡在同一堵墙：AES 密钥不在固件里 |
| **DC-S1M2** | MC8243 | 两个研究仓库（williamwu1234、Siegfried82），无 AES 密钥、无 PTP 读内存。有价值的产出是 `0x9421` 配置 dump 流程和"死路清单" | 我们复现了 `0x9421` 并往前推了一步：同一通道能导入（`0x9422`），改 1 字节 + 重算 1 字节校验 = **已验证的持久化写入**。此外我们还有任意 flash 写入、内核全树 diff 和完整 PTP opcode 表。**他们的 FunctionFS F1/F2 结论不适用于 S5M2X**，见 [docs/04](docs/04-kernel-diff.md) |
| **DC-GH2** | — | `ptool`：纯软件修改（码率/功能） | 老一代、保护弱，不可类比 |

**为什么 MC8xxx 比 S5 难：** S5 的五轮 AES 密钥明文躺在 `program` 里；MC8xxx 的密钥**不在**固件里
（试过 469 个 EEPROM 候选，全部失败），所以所有 MC8xxx 项目都停在"解不开 `program`"。
S5M2X 的特殊之处在于：我们**根本不需要那把密钥**，写入路径绕过了它。

**这里独有的发现：** 配置通道在公开材料里只被当作**读**来用——S1M2 的工作调 `0x9421` 就结束了。
我们走通了 `0x9422` 的导入，把它对准 PTP 写路径拒绝的字段，然后对**四个 PTP 读不到值的设置**采用了
"改完之后看相机屏幕"的验证方式。就我们所知，五个偏移（`0x000A06`、`0x00D98E`、`0x00DA83`、`0x00DAA6`、
`0x002CBA`）、四种编码、"写策略在命令处理函数里、不在设置数据库里"这个结论，以及"blob 只覆盖部分设置
（AF 模式、驱动模式不在其中）"这个边界，在这一代平台上都没有公开材料（[21](docs/21-config-write-bypass.md)）。
它没有提高项目的等级——仍然是设置分区写入——但它把一组设置从"API 说不"变成了"API 说不，相机照做"，
并且顺带标出了相机到底持久化了哪些设置。

**关于负结果：** DC-S1M2 的两个仓库公开了一份"死路清单"，是与此最接近的先行工作。我们的**十三条**负结果是
独立、实机验证的：确认了 IPC / 服务模式这一类死路，并新增了公开 MC8xxx 工作没有覆盖的方向
（SD/USB exFAT 归属、`cam.cgi` fuzzing、LDB journal 回放、`facteth`、send-file 链路、USB opcode 面、
S5 服务模式的架构归属）。一个经过验证的"不行"是可以复用的结果，也是本仓库最能帮后来者省时间的部分。

---

## 七、仓库结构

```
.
├── README.md                 英文主文档
├── README.zh-CN.md           本文件
├── LICENSE                   代码 MIT，文档 CC BY-NC 4.0
├── docs/                     21 篇技术文档（英文）
│   ├── 01-firmware-container.md    UPD 容器逐字段
│   ├── 02-flash-layout.md          flash 映射、启动链、明文判定
│   ├── 03-arbitrary-flash-write.md 第一条写入原语的方法与两次验证
│   ├── 04-kernel-diff.md           内核全树 diff 与高危原语排序
│   ├── 05-direct-io-backdoor.md    USB 主机侧物理 DMA
│   ├── 06-exfat-vulnerability.md   staging exFAT 栈溢出
│   ├── 07-ptp-capabilities.md      PTP 对象模型与 151 对象图
│   ├── 08-wifi-camcgi.md           Wi-Fi 控制协议
│   ├── 09-mediadb-format.md        LDB（.B00/.D00）格式
│   ├── 10-ipc-surface.md           Linux↔RTOS mailbox / ipcufs
│   ├── 11-service-mode.md          服务模式，0x2370 与 0x2834
│   ├── 12-status-and-roadmap.md    账本、缺口、优先级
│   ├── 13-negative-results.md      六条被排除的代码执行方向与教训
│   ├── 14-what-worked.md           项目赖以成立的六项成果
│   ├── 15-ptp-opcode-map.md        完整 opcode 表：111 枚举 → 109 opcode
│   ├── 16-ptp-api-surface.md       USB PTP 只读面、0x9408 影片组
│   ├── 17-config-export-import.md  0x9421/0x9422：第二条写入原语 ★
│   ├── 18-facteth-and-port-scan.md 工厂服务 + send-file 链路（负结果）
│   ├── 19-s5-userspace-reverse.md  S5 cam.fcgi/psm/ptpip：什么能迁移
│   ├── 20-remaining-directions.md  剩余方向与排序
│   └── 21-config-write-bypass.md   0x9422 写 0x9403 拒绝的设置 ★
├── tools/
│   ├── updfmt/    UPD 解析 / 校验 / 重打包
│   ├── ptp/       最小 PTP 客户端 + 能力树解码器
│   ├── exfat/     恶意 exFAT 生成器 + 离线验证器
│   └── pico/      RP2040 U 盘模拟器（记录相机写盘）、UF2 转换
└── data/          小样本（容器头、记录布局、能力描述符、LDB 块头）
```

---

## 八、如何复现

风险是累积的。**不要跳级。** 这台相机没有已知的恢复通道：写坏 bootloader 或 `program` 入口就是变砖。

| 级别 | 做什么 | 风险 | 可回滚 |
|---|---|---|---|
| **0** | 解析你自己下载的官方更新包：`tools/updfmt/upd.py info/list/verify` | 无（纯离线） | — |
| **1** | 只读 USB：枚举 PTP、dump 能力树（`tools/ptp`）、读 Wi-Fi 菜单 | 无 | — |
| **2** | 可逆设置：`ROM BACKUP → DSC→SD`（只导出），对比五个 `.TXT` | 低 | 是 |
| **3** | 配置导出 → 改 1 字节 → 重算校验 → `0x9422` 导入。**先导出 8,969,677 字节基线并留两份**，异常时重新导入基线回滚。PTP API 拒绝的设置同样适用（[21](docs/21-config-write-bypass.md)） | 低 | 是（前提：有基线） |
| **4** | 写 policy 字节：改 `S5M2XF.TXT`（`Hc00` 行第 14 个值 → `0001`），再 `SDALL→DSC(FORCE)`；重新导出确认。用原始文件写回即可恢复 | 中 | 是（前提：原始文件已备份） |
| **5** | 自制安装包 + 重定向 `logical`。只在你有把握恢复的区域内做，且必须先备份目标区域 | **高** | 是（仅当该区域不在启动路径上） |
| **6** | 任何触碰 `program` / loader / bootloader 的操作 | **变砖** | **否** |

字段偏移、命令与预期输出：更新包路径见 [docs/03](docs/03-arbitrary-flash-write.md)，配置路径见
[docs/17](docs/17-config-export-import.md)。工具本身不会对硬件做任何写入。

**任何 4 级及以上操作之前：** 导出全部五个 EEPROM 区域、存两份、再做一张全卡镜像。
**任何 3 级操作之前：** 导出两份配置基线，并确认两份逐字节相同。

---

## 九、这里刻意不包含什么

* **没有任何固件二进制**：没有 `.bin` 更新包、没有解密组件、没有 `program`、没有内核 `zImage`。
  一是版权，二是这个仓库给一个哈希比给 90 MB 更有用。
* **没有任何从相机提取的私有数据**：没有 LDB 内容、没有序列号、没有 EEPROM dump、没有 Wi-Fi 凭据，
  也**没有配置 blob 的内容**。配置文档给出偏移、记录格式和校验算法，但不发布抓取到的 8.97 MB blob
  或相机身份字符串。`data/` 里的样本都是元数据或合成数据，并已标注。
* **没有开箱即用的漏洞利用**：exFAT 生成器产出的是给**你自己的**相机做验证的镜像，是 DoS 探针而非武器；
  写入路径的文档给出机制与字段布局，但不是一个"一键 patch 任意 S5M2X"的脚本。
* **没有针对他人设备的操作说明**。所有内容都以"自己的机身、自己的台面"为前提。

文中引用的 GPL 内核源码由松下公开；我们只引用路径、行号、用于评述的短片段和 diff。

---

## 十、披露与伦理

* 本项目是**机主自行实施**的研究，全程只接触自有硬件，不远程访问任何设备，不涉及第三方数据。
* 凡是与已知上游问题对应的发现，我们都会明确说明并给出修复链接：
  * **CVE-2023-4273**（exFAT 文件名长度）：上游 6.6 由
    [`d42334578eba`](https://github.com/torvalds/linux/commit/d42334578eba1390859012ebb91e1e556d51db49)
    修复。S5M2X 受影响，是因为它随附了 **staging 1.3.0**——该驱动在 5.7 被删除，永远不会有这个修复。
    我们的建议与上游一致：在 `exfat_get_uni_name_from_ext_entry()` 里限制名字总长度并校验
    `num_ext`，或迁移到 `fs/exfat`。
  * **CVE-2022-49560**、**CVE-2024-53147**、**CVE-2026-64296**、**CVE-2026-93828**：同一条
    "驱动被删 → 修复不会回移"逻辑，逐条对应到具体函数，见 [docs/06 §4](docs/06-exfat-vulnerability.md)。
  * `CONFIG_USB_MILBEAUT_DIRECT_IO` 是**厂商代码**，随松下的 GPL 源码发布，不是我们写的。
    我们描述它，是因为它在产品内核里且默认编译。它看起来像是一个没有移除的产线/测试设施；
    缓解办法就是关闭这个 Kconfig 符号。
* 如果你是厂商并希望协调披露，请开 issue。我们不会发布任何能把 DoS 升级成针对第三方的远程代码执行的内容。
* **配置导入路径**（`0x9422`）是厂商功能，不是经典漏洞，但它是一条**未文档化的持久化写入路径：只有
  1 字节加和校验、没有签名**。它还带着一条**写策略绕过**：相机自己的 `0x9403` 命令会拒绝（`0x201D`）的
  设置，通过 blob 导入就能被接受（[21](docs/21-config-write-bypass.md)）。我们的建议有两部分：对配置
  blob 签名或做 MAC、把导入限制在与导出相同的权限级别；**并且**在导入路径上施加与 `0x9403` 相同的逐字段
  写策略。我们记录它，是因为它就在出厂固件里，而且这条通道是机主能在自己机身上使用的最安全的写原语。

---

## 十一、贡献

带出处引用的纠错非常欢迎，尤其是：

* exFAT 溢出在**产品构建**下的精确栈帧布局（编译器 + defconfig + `objdump`）；
* 产品用的 `zImage`，或产品构建的精确 defconfig / 编译器；
* S5M2X 的 `psm` / `cam.fcgi` / `ptpip` 二进制——从 S5 继承的每个网络问题，离答案都只差一个二进制
  （[docs/19](docs/19-s5-userspace-reverse.md)）；
* 产品 DTS 是否启用了任何 `snrtos*` 节点；
* `0x9403` 拒绝的那些字段的**配置 blob 偏移映射**（改菜单 → 导出差分 → 定位偏移）——[docs/21](docs/21-config-write-bypass.md)
  已定位并验证五个、两个被证明不在 blob 里、一个仍未定位——或修正 [docs/17 §7](docs/17-config-export-import.md) 表中的任何一行；
* **一个读原语**——这是整局游戏的胜负手，见 [docs/12](docs/12-status-and-roadmap.md)；
* **负结果**——你试过并排除的方向，附带具体步骤和数据（格式见 [docs/13](docs/13-negative-results.md)）。

请保留证据等级；没有标注的结论会被当作 `[inferred]` 处理。

---

## 十二、许可

代码：**MIT**。文档：**CC BY-NC 4.0**（署名、非商业）。
详见 [LICENSE](LICENSE)。仅供研究，不提供任何担保；刷机有变砖风险，后果自负。
