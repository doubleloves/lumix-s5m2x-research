# S5M2X 服务模式与 Postboot 解密链研究

> 日期：2026-11-30  
> 目标：把固件研究从“主 program 找 key”修正到“服务模式 + postboot/UART/JTAG”。  
> 原则：只读、先离线、不刷机、不拆机、不写 flash。

---

## 1. 为什么路线要改

S5（一代）项目 `yis2014/Lumix_S5` 的实测结论：

```text
主核 program：
  SHA-256 + ECDSA 验签
  不解密机身载荷

postboot / 引导程序：
  才做 AES 解密
  AES key 不在主核 program
  也不在服务模式 RAM 的常规扫描结果里
```

他们已经有：

- P-256 ECDSA 验签绕过；
- 服务模式 RAM 读写；
- 完整 RAM 扫描；
- 仍未拿到机身载荷 key。

对 S5M2X 的推论：

> 继续在 `program` 里找 key 希望不大；key 更可能在 postboot/硬件 AES 引擎。  
> 需要服务模式/早期 postboot/UART/JTAG 才能接近。

---

## 2. S5 服务模式已知事实

来自 S5 项目/社区：

| 项目 | 值 |
|---|---|
| USB PID（服务模式） | `04DA:2370` |
| 正常模式 | `04DA:2382` |
| 进入组合（S5） | 关机；右转轮 P 档；左转轮单拍；按住 PLAY + AF-ON 开机 |
| 读 opcode | `0x5c`，1 KiB/次 |
| 写 opcode | `0x9c`，16-bit halfword |
| 用途 | 临时 RAM 读写、验签补丁、OSD 写屏 |
| 持久性 | RAM，重启失效；拔电池清空 |

**注意：S5M2X 是否同样适用未验证。**

---

## 3. S5M2X 服务模式假设

可能性：

1. S5M2X 沿用同一套服务模式组合键；
2. PID 可能不是 `2370`；
3. 内存读/写 opcode 可能不同；
4. 新一代可能有额外锁/签名。

验证顺序（有相机且备份后）：

1. 先不使用写操作；
2. 试组合键，观察 USB PID；
3. 只读枚举 DeviceInfo/端点；
4. 不发送未知写命令；
5. 失败立即重启/拔电池恢复。

**没有备用机身/恢复方案，不进入这一步。**

---

## 4. Postboot 解密链（基于 S5 的推论）

S5：

```text
升级包
  → 主核：验签 metadata
  → postboot：AES 解密/写 NAND
```

S5M2X 可能：

```text
UPD 包
  → 主核/loader：验签（P-256 ECDSA?）
  → postboot：AES 解密
  → 写 flash
```

关键问题：

- S5M2X 的 postboot 代码在哪个物理地址？
- 是否使用硬件 AES（Venus/SoC crypto）？
- key 是 OTP/eFuse 派生，还是 postboot 常量？
- 是否有 UART console/boot log？

这些都需要：
- 解密后的 postboot，或
- RAM/NAND dump，或
- UART boot log。

---

## 5. 三条硬件路线

### 5.1 UART（优先，成本低）

S5 DTB 线索：

```text
console=ttyAMA,115200
```

S5M2X 可能类似。

目标：

- 抓 boot log；
- 看 postboot 版本、验签点、解密模块；
- 找 shell/调试输出。

风险：拆机、找测试点；不写入。

### 5.2 JTAG/SWD

目标：

- halt at boot；
- dump RAM；
- 找 postboot key/解密函数；
- 甚至 RAM patch（不写 flash）。

风险：SoC 文档/引脚；可能熔断。

### 5.3 Flash 只读

目标：

- 判断 flash 里是密文还是明文；
- 找 postboot/OTP/key 分区；
- 完整备份。

风险：拆焊/eMMC BGA；只读夹具。

---

## 6. 服务模式只读检查清单（未来有相机时）

1. 备份 SD/设置；
2. 记录正常模式 PID；
3. 试进入服务模式，记录 PID；
4. 只读 DeviceInfo；
5. 只读内存（若已知安全地址）；
6. 不写、不刷、不 reset；
7. 异常立即断电重启；
8. 记录所有命令/响应。

---

## 7. 当前不能做的事

- 不能确认 S5M2X 服务模式组合键；
- 不能确认 PID/opcode；
- 不能读 postboot；
- 不能拿 key；
- 不能刷任何东西。

---

## 8. 下一步（离线）

1. 整理 S5/S5M2X 服务模式差异问题清单；
2. 研究 S5 的 postboot 分析方法，提炼可迁移步骤；
3. 继续找 S5M2X 旧固件包（V2.6/V2.1）做同机型差分；
4. 研究 UART/JTAG 所需硬件与备份流程；
5. 不进行任何相机写操作。

---

## 9. 结论

> **S5M2X 的固件 key 大概率在 postboot/硬件 AES，而不是主 program。**  
> 下一步主线是 **服务模式只读 + postboot/UART/JTAG**；  
> 没有备份/恢复能力前，不进入硬件写阶段。

---

## 10. 本轮新增只读探针

新增：

- service_mode_probe.py（旧引用的原文/文件未随公开树展开）)

作用：

- 只枚举 `VID 04da`；
- 打印 PID/总线/描述符；
- 识别：
  - `2370` 服务模式（S5 类，S5M2X 未验证）；
  - `2382` 正常 PC(Tether)；
  - `2384` LUMIX Flow（S5M2X 已见）；
- **不打开 PTP、不写、不升级**。

本机测试：

```text
no Panasonic USB device (VID 04da)
```

说明当前相机未连接；连接后可直接确认处于正常模式还是服务模式。

## 11. 当前基线哈希

```text
99180a1738d74d0d0062e146dd0f239f65cb5bca6b49a8d2a1a94a8018d93ffa  S5m2_V37.bin
58603257c06c35da637af82f4a433faeaf82aaefc58021658d23ceb81721474a  S5m2XV27.bin
fb2190c273ed37f026bd8e143d3edf336a7ba2862aa1247562f1786f1d1b3ead  panasonic-aes5
```

## 12. 下一步安全动作

1. 有相机时：
   - 正常模式先跑 `service_mode_probe.py`，记录 PID；
   - 不进入服务模式，直到备份/恢复方案就绪。
2. 离线：
   - 继续找 S5M2X 旧版固件；
   - 整理 UART/JTAG 硬件清单；
   - 研究 S5 的 postboot 分析方法。
3. 不写、不刷、不拆。

---

## 13. 硬件阶段参考清单（不采购/不执行，仅准备）

| 阶段 | 器材 | 用途 | 风险 |
|---|---|---|---|
| UART | CH340/CP2102 USB-TTL（1.8V/3.3V 电平转换） | boot log | 接错电压/引脚 |
| 测量 | 万用表、显微镜、细漆包线、防静电手环 | 找 TX/RX/GND | 短路 |
| 拆机 | 热风枪、助焊剂、撬棒、螺丝刀 | 后盖/主板 | 失保/损坏 |
| JTAG | J-Link OB / OpenOCD 兼容 | halt/dump RAM | 熔断/接错 |
| Flash | CH341A + SOP8 夹子；eMMC 转接座 | 只读 dump | 写保护/拆焊 |
| 恢复 | 备用同型号机身 | 唯一保险 | 成本 |

**红线：**

- 没有备用机身/编程器回写能力，不做写入；
- 先只读，后写入；
- 不拔电池前确认无写入；
- 每一步先拍照/备份。

## 14. 当前公开资料缺口

- S5M2X 服务模式组合键/ PID/ opcode；
- S5M2X postboot 物理地址/解密入口；
- S5M2X UART 测试点/波特率；
- S5M2X ECDSA 公钥/验签函数地址；
- S5M2X 平台 AES key。

这些都需要实机/硬件阶段才能补齐。
