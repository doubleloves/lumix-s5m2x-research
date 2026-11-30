# LUMIX DC-S5M2X 逆向研究

面向 **Panasonic LUMIX DC-S5M2X**（平台代号 **MC8223X**，Milbeaut **SC2006A** / pvc04v，
4× Cortex-A53，Linux 4.19.124 + ThreadX RTOS）**V2.7 固件**的逆向记录、格式文档与工具集。

[English README](README.md)

---

## 一、这是什么

本仓库记录对 S5M2X 固件及其攻击面的**独立、机主自行实施**的拆解：更新包如何构造、flash 如何布局、
松下公开的 GPL 内核源码里到底改了什么、从 PC / 存储卡 / USB 设备能触达哪些接口。
研究停在**写入原语**——把任意明文写到任意 flash 地址，并已在实机双向验证——但**尚未拿到代码执行**。

这里没有任何"破解别人相机"的内容。所有步骤都在作者自己的机身上完成，绝大多数只读或完全可回滚，
有破坏性的步骤都单独标注了风险。

**当前进度：L1 / L5。**

```
L0  下载并解包固件                          ✅
L1  任意 flash 明文写入（任意地址）          ✅  ← 我们在这里
L2  执行自定义代码                          ❌
L3  任意内存读取（读原语）                  ❌
L4  完整解密固件                            ❌
```

> **核心结论：** 在 MC8xxx 这一代，真正的瓶颈不是"能不能写"，而是"写什么"——我们已经能往 flash 任意位置写
> 明文，但读不到现有内容，所以无法做 read-modify-write。所有剩余的路径（Direct I/O 后门、IPC、exFAT、LDB）
> 本质上都在追同一个目标：**一个读原语**。

---

## 二、成果速览

```
✅  固件容器完全解析            （头 / 92 字节目录 / CRC32 / 签名字段）
✅  任意 flash 明文写入          （实机验证，正向 + 回滚）
✅  内核全树 diff                （对比原生 4.19：新增 273 / 修改 236 / 删除 11）
✅  发现 USB 主机侧 Direct I/O 后门（厂商代码，默认编译进内核）
✅  发现 SD 卡 exFAT 内核栈溢出  （7.6 KB 可控；SD 路径不可达，见 docs/13）
✅  PTP 能力面完全测绘          （151 个对象，无隐藏项）
✅  Wi-Fi cam.cgi 会话打通      （1140 个菜单项、1053 个可写设置）
❌  六个候选代码执行方向全部排除 （SD/USB exFAT、fuzzing、LDB、IPC、服务模式）
❌  尚未拿到代码执行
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

**2026-11-30 已排除的方向——详见 [docs/13](docs/13-negative-results.md)**

| ❌ 方向 | 结果 | 详情 |
|---|---|---|
| SD 卡 exFAT 溢出 | 漏洞真实，但卡片由 ThreadX 解析，Linux 驱动根本不运行 | [13 §1](docs/13-negative-results.md) |
| U 盘 exFAT | 相机拒绝外来文件系统，先格式化 | [13 §2](docs/13-negative-results.md) |
| Wi-Fi `cam.cgi` fuzzing | 1,560 个请求，0 个 5xx / `err_*` / 超时 | [13 §3](docs/13-negative-results.md) |
| LDB journal `index` | 回放真实存在，但 index 有边界检查 | [13 §4](docs/13-negative-results.md) |
| Linux↔RTOS IPC | 漏洞真实，但都在禁用节点或仅本地路径之后 | [13 §5](docs/13-negative-results.md) |
| 服务模式 / `pvc_mass_storage` | 3 端点 SuperSpeed composite，不是 2 端点 gadget | [13 §6](docs/13-negative-results.md) |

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

## 四、我们试过并排除的方向

六个看起来像代码执行路径的方向，2026-11-30 全部核查过（能在机身上做探针的就上机，其余核对出厂源码），
全部是死路。完整记录（假设、具体步骤、数据、失败原因、对后来者的教训）在
[docs/13](docs/13-negative-results.md)。

| 方向 | 原本的预期 | 实际结果 |
|---|---|---|
| SD 卡 exFAT | 插卡时触发 7.6 KB 内核栈写 | 相机用 ThreadX 解析卡，Linux 驱动根本不运行 |
| U 盘 exFAT | 走 USB 主机路径到达同一个解析器 | 相机拒绝外来文件系统，先格式化 |
| Wi-Fi `cam.cgi` | 手写 HTTP 服务器崩溃 | 1,560 个畸形请求：0 个 5xx、0 个 `err_*`、0 个超时 |
| LDB journal `index` | 23 位 index 被当作写偏移 | 回放真实存在，但 index 有边界检查或被安全拒绝 |
| Linux↔RTOS IPC | 从 PTP / USB / Wi-Fi / SD 打到内核原语 | 漏洞真实，但都在禁用节点或仅本地路径之后 |
| 服务模式 / `pvc_mass_storage` | 主机 SCSI → 任意 DMA | 3 端点 SuperSpeed composite，不是 2 端点 gadget |

每个方向都有真实的 bug 或真实的代码路径，但都死在**可达性**上。在这台产品上，"漏洞存在"到"漏洞可利用"
之间的距离，是用操作系统归属、准入策略和 device-tree 的 `status` 字符串来衡量的，不是用 exploit
mitigation。这是今天最有价值的发现，也是为什么剩余路线图只剩一个真正的目标：读原语。

---

## 五、与公开工作的对比

| 机型 | 平台 | 公开状态 | 与本项目的关系 |
|---|---|---|---|
| **DC-S5M2X** | MC8223X | **空白**：没有解密、没有自制固件、没有工具、没有公开文档 | 就我们所知，本仓库是第一份公开材料 |
| **DC-S5** | MC801 | **Luminol** 自定义固件框架：SD 卡插件层、3D LUT、解除录制限制、DevLink。AES 密钥公开（`1943…5c2c`），`program` 已完全解密 | 比我们走得远得多——但 SoC（Venus pvc03v / Cortex-A7 / Linux 3.18）和代码库都不同，技术可借鉴、二进制不可复用 |
| **DC-S5M2** | MC8223 | 只有 **LumX** 项目（部分分析），无密钥、无自制固件 | 同代平台，卡在同一堵墙：AES 密钥不在固件里 |
| **DC-S1M2** | MC8243 | 两个研究仓库（williamwu1234、Siegfried82），无 AES 密钥、无 PTP 读内存。有价值的产出是 `0x9421` 配置 dump 流程和"死路清单" | 我们更靠前：有任意 flash 写入、内核全树 diff、PTP 全量测绘。**他们的 FunctionFS F1/F2 结论不适用于 S5M2X**，见 [docs/04](docs/04-kernel-diff.md) |
| **DC-GH2** | — | `ptool`：纯软件修改（码率/功能） | 老一代、保护弱，不可类比 |

**为什么 MC8xxx 比 S5 难：** S5 的五轮 AES 密钥明文躺在 `program` 里；MC8xxx 的密钥**不在**固件里
（试过 469 个 EEPROM 候选，全部失败），所以所有 MC8xxx 项目都停在"解不开 `program`"。
S5M2X 的特殊之处在于：我们**根本不需要那把密钥**，写入路径绕过了它。

**关于负结果：** DC-S1M2 的两个仓库公开了一份"死路清单"，是与此最接近的先行工作。我们的六条负结果是
独立、实机验证的：确认了 IPC / 服务模式这一类死路，并新增了四个公开 MC8xxx 工作没有覆盖的方向
（SD/USB exFAT 归属、`cam.cgi` fuzzing、LDB journal 回放）。一个经过验证的"不行"是可以复用的结果，
也是本仓库最能帮后来者省时间的部分。

---

## 六、仓库结构

```
.
├── README.md                 英文主文档
├── README.zh-CN.md           本文件
├── LICENSE                   代码 MIT，文档 CC BY-NC 4.0
├── docs/                     14 篇技术文档（英文）
│   ├── 01-firmware-container.md    UPD 容器逐字段
│   ├── 02-flash-layout.md          flash 映射、启动链、明文判定
│   ├── 03-arbitrary-flash-write.md 任意写入的方法与两次验证
│   ├── 04-kernel-diff.md           内核全树 diff 与高危原语排序
│   ├── 05-direct-io-backdoor.md    USB 主机侧物理 DMA
│   ├── 06-exfat-vulnerability.md   staging exFAT 栈溢出
│   ├── 07-ptp-capabilities.md      PTP 对象模型与 151 对象图
│   ├── 08-wifi-camcgi.md           Wi-Fi 控制协议
│   ├── 09-mediadb-format.md        LDB（.B00/.D00）格式
│   ├── 10-ipc-surface.md           Linux↔RTOS mailbox / ipcufs
│   ├── 11-service-mode.md          服务模式，0x2370 与 0x2834
│   ├── 12-status-and-roadmap.md    账本、缺口、优先级
│   ├── 13-negative-results.md      六条被排除的方向与教训
│   └── 14-what-worked.md           项目赖以成立的六项成果
├── tools/
│   ├── updfmt/    UPD 解析 / 校验 / 重打包
│   ├── ptp/       最小 PTP 客户端 + 能力树解码器
│   ├── exfat/     恶意 exFAT 生成器 + 离线验证器
│   └── pico/      RP2040 U 盘模拟器（记录相机写盘）、UF2 转换
└── data/          小样本（容器头、记录布局、能力描述符、LDB 块头）
```

---

## 七、如何复现

风险是累积的。**不要跳级。** 这台相机没有已知的恢复通道：写坏 bootloader 或 `program` 入口就是变砖。

| 级别 | 做什么 | 风险 | 可回滚 |
|---|---|---|---|
| **0** | 解析你自己下载的官方更新包：`tools/updfmt/upd.py info/list/verify` | 无（纯离线） | — |
| **1** | 只读 USB：枚举 PTP、dump 能力树（`tools/ptp`）、读 Wi-Fi 菜单 | 无 | — |
| **2** | 可逆设置：`ROM BACKUP → DSC→SD`（只导出），对比五个 `.TXT` | 低 | 是 |
| **3** | 写 policy 字节：改 `S5M2XF.TXT`（`Hc00` 行第 14 个值 → `0001`），再 `SDALL→DSC(FORCE)`；重新导出确认。用原始文件写回即可恢复 | 中 | 是（前提：原始文件已备份） |
| **4** | 自制安装包 + 重定向 `logical`。只在你有把握恢复的区域内做，且必须先备份目标区域 | **高** | 是（仅当该区域不在启动路径上） |
| **5** | 任何触碰 `program` / loader / bootloader 的操作 | **变砖** | **否** |

字段偏移、命令与预期输出见 [docs/03](docs/03-arbitrary-flash-write.md)。工具本身不会对硬件做任何写入。

**任何 3 级及以上操作之前：** 导出全部五个 EEPROM 区域、存两份、再做一张全卡镜像。

---

## 八、这里刻意不包含什么

* **没有任何固件二进制**：没有 `.bin` 更新包、没有解密组件、没有 `program`、没有内核 `zImage`。
  一是版权，二是这个仓库给一个哈希比给 90 MB 更有用。
* **没有任何从相机提取的私有数据**：没有 LDB 内容、没有序列号、没有 EEPROM dump、没有 Wi-Fi 凭据。
  `data/` 里的样本都是元数据或合成数据，并已标注。
* **没有开箱即用的漏洞利用**：exFAT 生成器产出的是给**你自己的**相机做验证的镜像，是 DoS 探针而非武器；
  写入路径的文档给出机制与字段布局，但不是一个"一键 patch 任意 S5M2X"的脚本。
* **没有针对他人设备的操作说明**。所有内容都以"自己的机身、自己的台面"为前提。

文中引用的 GPL 内核源码由松下公开；我们只引用路径、行号、用于评述的短片段和 diff。

---

## 九、披露与伦理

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

---

## 十、贡献

带出处引用的纠错非常欢迎，尤其是：

* exFAT 溢出在**产品构建**下的精确栈帧布局（编译器 + defconfig + `objdump`）；
* 产品用的 `zImage`，或产品构建的精确 defconfig / 编译器；
* 产品 DTS 是否启用了任何 `snrtos*` 节点；
* **一个读原语**——这是整局游戏的胜负手，见 [docs/12](docs/12-status-and-roadmap.md)；
* **负结果**——你试过并排除的方向，附带具体步骤和数据（格式见 [docs/13](docs/13-negative-results.md)）。

请保留证据等级；没有标注的结论会被当作 `[inferred]` 处理。

---

## 十一、许可

代码：**MIT**。文档：**CC BY-NC 4.0**（署名、非商业）。
详见 [LICENSE](LICENSE)。仅供研究，不提供任何担保；刷机有变砖风险，后果自负。
