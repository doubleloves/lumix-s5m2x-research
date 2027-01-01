# R13 · Wi-Fi 应用层配对协议（`mode=accctrl`）

本章记录 S5M2X 在 Wi-Fi/AP 模式下，官方 App 与相机之间那套「应用层鉴权」协议。
这是 `report/reference/wifi-ap-surface.md`（R12）里那条 `401`/`err_critical` 背后的东西。

**证据两侧**：

| 侧 | 来源 | 等级 |
|---|---|---|
| App 侧 | `Panasonic+LUMIX+Sync_2.0.17_APKPure.apk`，SHA-256 `6986e22f92c9d7a468ee56e948a6e1960128989a8bd90013231b9a27ab10e377` | **O**（jadx 0.8.0 反编译） |
| 相机侧 | `psm` 的 `accctrl` 分类 + `PsmCmd_AccctrlPwAuth`/`PsmCmd_PwLessAccessGetKey` 字符串 | **O**（字符串与反汇编） |
| 相机侧行为 | 实测 `mode=accctrl` → `err_param`，其余 `mode` → `err_critical` | **O**（实机） |

## R13.1 协议全貌

四个子请求，全部是**明文 HTTP GET**：

```
GET /cam.cgi?mode=accctrl&type=req_acc_g
GET /cam.cgi?mode=accctrl&type=req_acc&value=<uuid>&value2=<deviceName>
GET /cam.cgi?mode=accctrl&type=req_acc_e&value=<enc uuid>&value2=<enc deviceName>
GET /cam.cgi?mode=accctrl&type=req_acc_can
```

（`req_acc_can` 见 `com.panasonic.jp.service.c;->c(String)`。`req_acc` / `req_acc_e`
见 `com.panasonic.jp.service.c;->f(...)`，`req_acc_g` 见 `B5.a;->U()`。）

**注意：`value`/`value2` 不是 SSID 和密码，是 App 的实例 UUID 与设备名。**
这套协议做的是**设备注册/配对**，不是口令认证。

### R13.1.1 URL 是怎么拼出来的

`B5.n;->c(String mode, String type, String value, String value2)`：

```java
"/cam.cgi?"
+ ("mode=%s"   % mode)    // 非 null 才追加
+ ("&type=%s"  % type)
+ ("&value=%s" % value)
+ ("&value2=%s" % value2)
```

`B5.a;->m(buf, type, value, value2)` 固定传 `mode="accctrl"`。

## R13.2 两段式握手

`com.panasonic.jp.service.c;->u(u5.c camera, d.a mode)`：

```java
String deviceName = prefs("com.panasonic.jp.lumixsync.privatekey")
                        .getString("LUMIXSync.Network.Name", Build.MODEL);
String uuid = l.y(ctx);      // 本机 UUID
String name = l.d0(deviceName);
if (mode == d.a.Encrypt) {
    int key = this.d.U();               // GET req_acc_g
    if (key == -1) return {"encrypt_key_failure"};
    uuid = N5.o.b(uuid, key);           // XOR 混淆
    name = N5.o.b(deviceName, key);
}
return {uuid, name};
```

`com.panasonic.jp.service.d$a` 的四个枚举常量：`Normal`、`ConnectSettingNormal`、
`ConnectSettingDMS`、`Encrypt`。只有 `Encrypt` 走 `req_acc_e`，其余走 `req_acc`。

所以：

| 模式 | 请求 | 字段 |
|---|---|---|
| `Normal` / `ConnectSettingNormal` / `ConnectSettingDMS` | `req_acc` | UUID、设备名**明文** |
| `Encrypt` | `req_acc_g` 取 key → `req_acc_e` | UUID、设备名 **XOR 混淆** |

## R13.3 「加密」是什么

`N5.o;->b(String str, int key)`：

```java
if (key == 0) key = -1875740628;          // 0x9032782C
while (len(str) % 4 != 0) str += (char) 255;   // 0xFF 填充
for (每 4 个字符) {
    v  = be32(4 chars);
    x  = v ^ key;                          // 32 位重复 XOR
    sw = bswap32(x);                       // 字节序翻转
    out += String.format("%08x", sw);
}
```

**这是可逆的 32 位重复 XOR 加字节翻转，不是加密。** 密钥由同一通道
（`req_acc_g`，明文 HTTP）下发，因此：

- 不具备机密性：监听 HTTP 即可同时拿到 key 与密文。
- 不具备认证性：任何人都能自己算出一组合法字段。
- 真正起作用的是相机侧的配对确认（`req_acc` 之后相机屏幕是否要用户确认），
  以及 `psm` 对非 `accctrl` 请求的门禁——不是这层混淆。

默认密钥 `0x9032782C` 在相机返回 0 时使用；它与 `psm` 里
`<passwordlen>%d</passwordlen><security>%s</security><encryption>%s</encryption>`
那组字段的对应关系**未闭合（U）**：`psm` 侧的 `req_acc` 解析点尚未定位。

## R13.4 回复格式

`B5.a;->a0(String url, String arg)` 与 `c;->f(...)` 共同定义了逗号分隔回复：

| 下标 | 含义 | 观察到的取值 |
|---:|---|---|
| `[0]` | 状态 | `ok`、`err_param`、`err_reject`、`err_non_support` |
| `[1]` | 密钥（仅 `req_acc_g`） | 16 进制字符串，`Integer.parseInt(s, 16)` |
| `[2]` | 通道 | `upload`、`upload_bt`、`transfer` |
| `[3..]` | 附加 | 未展开（U） |

`[2] == "transfer"` 时 App 置内部标志 `c.t = true`。

## R13.5 与相机实测的对照

实机 `DC-S5M2X`，AP 模式，PC `192.168.54.10` → 相机 `192.168.54.1`，2026-12-05，零凭据。

| 实测请求 | 响应 | 判定 |
|---|---|---|
| `?mode=accctrl`（无 type） | XML `err_param` | 通过门禁，缺 `type` |
| **`?mode=accctrl&type=req_acc_g`** | **纯文本 `ok,2f575f15`** | **相机无凭据下发密钥**（O） |
| `?mode=accctrl&type=req_acc_can` | XML `err_param` | 通过门禁，`req_acc_can` 也要参数（U） |
| `?mode=getinfo&type=capability` | `err_critical` | 非 `accctrl`，被门禁拒绝 |
| `?mode=getinfo&type=camsetting` | `err_critical` | **App 真实使用的 URL 常量**，同样被拒 |
| `?mode=getstate` | `err_critical` | 同上 |
| `?mode=getinfo` + `Authorization: Basic dGVzdDp0ZXN0` | `err_critical` | 门禁与密码无关 |

### R13.5.1 第二轮探针（2026-12-05，脚本 `lumix_probe.ps1`）

| 请求 | 响应 | 判定 |
|---|---|---|
| `type=req_acc_g` ×3 | `ok,60c39f53`（三次相同） | **密钥在一次会话内稳定**；与首轮 `2f575f15` 不同 → **跨会话轮换** |
| `type=req_acc_g&value=x` / `&value2=y` | 仍 `ok,60c39f53` | 额外参数被忽略 |
| `type=req_acc_can&value=x` | **`ok`**（XML） | `req_acc_can` 只要求 `value` |
| `type=req_acc_can` | `err_param` | 缺 `value` |
| `type=req_acc&value=x` | `err_param` | `req_acc` 还要 `value2` |
| `type=bogus` | **`err_param`**（非 `err_critical`） | 门禁只看 `mode`，`type` 在门禁之后才校验 |

端口状态（手机 App 已断开时）：

| 端口 | 状态 |
|---|---|
| 80 | 开 |
| 554 | **开** |
| 15740 | **拒绝**（首轮 App 连接时曾开） |

`15740` 的开关随 App 连接状态变化，印证 R12 的「服务由事件拉起、非常驻」。

两个额外确认：

1. **`accctrl` 的回复不是 XML，是逗号分隔纯文本** —— 与 R13.4 的
   `B5.a;->a0` / `c;->f` 解析方式一致（`ok,<hex>`）。其余 `mode` 返回
   `<camrply><result>…</result></camrply>`。这反过来印证了 `accctrl` 走的是
   独立的回复通道。
2. **密钥是无凭据下发的**：`req_acc_g` 不带任何字段、不需要登录、不需要
   `Authorization`，直接给 `ok,2f575f15`。这坐实了 R13.3 的判断——那层
   XOR 混淆不提供任何机密性，因为密钥对任何人可得。

结论与 `psm` 反汇编一致：门禁放行 `accctrl`（类型 23）是因为它是配对入口，
其余模式要求已建立的凭据。这与实机 `err_param` / `err_critical` 的二分完全吻合。

## R13.6 复现

```bash
python3 tools/vr/repro/lumix_cam_cgi_auth.py
```

输出固定行：

```
VERDICT: accctrl encoding is a reversible 32-bit XOR + byteswap -> True
```

脚本提供 `encode` / `decode` / `url_key` / `url_request` / `url_cancel` /
`parse_reply`，并含已知答案自检（`encode("ABCD", 0x12345678) == "3c157653"`、
多组 round-trip、填充边界、回复解析）。不发起任何网络请求。

## R13.7 未解项

| # | 问题 | 等级 |
|---:|---|---|
| 1 | `psm` 侧 `req_acc` / `req_acc_g` 的解析点与状态机 | U |
| 2 | ~~`err_param` 缺的是 `type` 还是别的参数~~ **已闭合**：`type=req_acc_g` 直接返回 `ok,2f575f15` | **O** |
| 3 | `[3..]` 字段含义、`upload_bt` 与 `transfer` 的差别 | U |
| 4 | `req_acc` 成功后相机是否要用户在机身确认 | U |
| 5 | `req_acc_can` 的触发时机与所需参数（实测缺参数返回 `err_param`） | U |
| 6 | 混淆密钥与 `psm` 的 `<security>`/`<encryption>` 字段的映射 | U |

## R13.8 RTSP 554：首个无凭据可达入口

`rtsp` 二进制（`report/12-vulnerability-review.md` §12.3.1.x 里逐字符白名单那一段）
在 AP 模式下**默认监听 554，且 `OPTIONS` 不需要任何凭据**：

```
-> OPTIONS rtsp://192.168.54.1/ RTSP/1.0 / CSeq: 1
<- RTSP/1.0 200 OK
   CSeq: 1
   Connection: Keep-Alive
   Public: OPTIONS, DESCRIBE, SETUP, PLAY, PAUSE, GET_PARAMETER, TEARDOWN
```

这是本库第一条「Wi-Fi 上无需凭据就能与相机协议栈对话」的实测证据。
`OPTIONS` 本身只暴露方法集合，但 `Public` 列出的 7 个方法意味着
`DESCRIBE`/`SETUP`/`PLAY`（取流）与 `GET_PARAMETER`（读参数）都在同一端口上，
**鉴权是否覆盖它们尚未测**（U）。

对应复现脚本：`lumix_rtsp_probe.ps1`（只发 `OPTIONS` 与 `DESCRIBE`，不发
`SETUP`/`PLAY`，因此不会启动任何流）。

## R13.9 RTSP 554 完全无鉴权（实测，2026-12-05）

对 8 个候选 URL 各发一次 `OPTIONS` 与一次 `DESCRIBE`，**全部返回 200**：

| 请求 URL | OPTIONS | DESCRIBE |
|---|---|---|
| `rtsp://192.168.54.1/` | 200 | **200 + SDP 503 B** |
| `/live`、`/live/`、`/stream`、`/live/stream`、`/cam`、`/h264`、`/media/video1` | 200 | **200 + 同一份 SDP** |

返回的 SDP 与请求路径无关，是**固定模板**：

```
v=0
o=- 1 1 IN IP4 192.168.54.1
s=Media Presentation
e=NONE
c=IN IP4 0.0.0.0
b=AS:128
t=0 0
a=control:*
a=range:npt=now-
m=video 0 RTP/AVP 98
b=AS:0
a=framerate:0.0
a=control:trackID=1
a=rtpmap:98 H264/90000
a=fmtp:98 packetization-mode=1
a=h264-esid:201
m=audio 0 RTP/AVP 99
a=control:trackID=2
a=rtpmap:99 mpeg4-generic/48000/2
a=fmtp:99 streamType=5; profile-level-id=2; mode=AAC-hbr; config=1190; ...; bitrate=128000
a=h264-esid:101
```

三条判定（O）：

1. **任何路径都返回同一份 SDP** —— 服务端不做路径校验，匹配是通配的。
2. **`DESCRIBE` 没有 `WWW-Authenticate` 头** —— R13.1 里 `psm` 的鉴权门禁**不覆盖 RTSP 的 554 端口**。
3. `Content-Base` 把请求路径原样回显（如 `/live/stream` → `rtsp://192.168.54.1/live/stream/`），说明请求 URI 被直接拼进响应头。

SDP 里的 `a=framerate:0.0`、`b=AS:0`、`m=video 0`（端口 0）说明这是**模板而非当前会话状态**；真正取流需 `SETUP` 协商传输参数。

### 为什么这条重要

`rtsp` 二进制（`/usr/pvc/bin/rtsp`）是 `report/12-vulnerability-review.md` §12.3.1.x 中
逐字符白名单审计过的那个进程。现在确认：**它的请求解析路径在 Wi-Fi 上无凭据可达**。
因此该二进制里任何请求解析缺陷，威胁等级都从「需要配对」升为「同网段任何人」。

### 仍未测（U）

- `SETUP` / `PLAY` 是否也免鉴权 —— 会真正启动视频流，属状态改变，需单独授权。
- `GET_PARAMETER` 能读哪些参数（可能泄露设置）。
- 请求 URI 长度/字符集边界（`Content-Base` 回显说明 URI 直接进响应缓冲）。

## R13.10 `accctrl` 与 `wirelesstwin` 的分派差异（静态，2026-12-05）

### 模式表（已用 `FUN_004354d0` 的循环反推验证）

`FUN_004354d0(query)` @ `0x4354d0`：用 `FUN_00435300(query, "mode", buf, 0x18)` 取出
`mode=` 的值，然后 `x19 = 0x484000 + 0x168 + 0x38 = 0x4841A0`，循环 `w20 = 0..0x1c`
（`cmp w20,#0x1d`，共 29 项），每项 `strcmp(buf, [x19+8])`；命中后
`ldr w0, [0x484168 + w20*0x10 + 0x38]` 返回**类型号**；无命中返回 `8`。

表布局：基址 `0x4841A0`，stride `0x10`，`[+0] = u32 类型号`，`[+8] = char* 名字`。

| 索引 | 类型号 | 名字 |
|---:|---:|---|
| 20 | 0x15 | camctrl |
| **21** | **0x16** | **wirelesstwin** |
| **22** | **0x17** | **accctrl** |
| 23 | 0x18 | set_thumb_prefetch_info |

因此鉴权门里的 `cmp w0,#0x17` 就是 `accctrl` —— 与实测「`mode=accctrl` 放行、
其余 `err_critical`」一致。**`wirelesstwin` 没有任何免密特例。**

### 两个 handler 的行为对照（O）

| | `wirelesstwin` | `accctrl` |
|---|---|---|
| 类型号 | `0x16` (22) | `0x17` (23) |
| 免密 | 否 | **是（门内唯一特例）** |
| 子类型 | `0x10003` / `0x10004` | `0xaa`–`0xaf`（`req_acc` … `req_acc_e`） |
| 动作 | 无线双联状态机 | 设备配对握手 |
| 全局状态 | `0x4e0ec9`（运行位）、`0x4b8328`（计数）、`0x4b832c`、`0x4e0ec8` | 密码缓冲 `0x4e0be8`（32 B） + 配对表 |
| 异步投递 | `0x44ffd8` / `0x44ff78`，回调 `0x450110` / `0x450b20` | 无 |
| 内存读写原语 | 无 | 无 |

`wirelesstwin` 两个子命令：

- `0x10004` → `0x450470`：`strb #1 → [0x4e0ec9]`（置运行位）、`str wzr → [0x4b8328]`（清计数）、
  `0x44ffd8(0, req, sub, 0x450110)` 投递 worker。
- `0x10003` → `0x450320`：`strb wzr → [0x4e0ec9]`（清运行位）、`cmp [req+0x10], #5`、
  `bl 0x453e20`、`str wzr → [0x4b832c]`、尾跳 `0x44ff78(...)`。

`accctrl` 子分发（`0x4374a8` 起）：`bl 0x436a40` 取子类型后清零 352 B 栈缓冲
（`x29+0x50 .. +0x1b0`），再按子类型取值到三个 0x80 缓冲：

- `0xac`（`req_acc_a`）→ `FUN_004485f8(req, chan, s1@+0x50, s2@+0xd0, s3@+0x150, w24)`
- `0xaf`（`req_acc_e`）→ `FUN_00448b20(req, chan, s1@+0x50, s2@+0xd0, w24)`
- `0xab`（`req_acc_can`）→ `0x437cf0`；`0xad`（`req_acc_c`）→ `0x437c98`

### 结论

两者的差异不在「功能多寡」，而在**信任层级**：`accctrl` 是唯一被允许在无凭据状态下
执行的 mode，因为它必须服务于「还没配对的设备」；`wirelesstwin` 是普通相机功能，
必须过密码门。

`accctrl` 内部能做的仅限于配对表与 32 B 密码缓冲（见 C3），不触碰任何内存访问原语。


## R13.11 配对状态的真实形状：3 槽表 + 鉴权模式枚举（静态，2026-12-05）

前文把「免密」写成一个布尔判断，实际是**两个条件叠加**。

### 鉴权模式枚举 `0x4B9770`

```asm
0x414350: adrp x1,#0x4b9000 ; str w0,[x1,#0x770]   ; 写
0x414360: adrp x0,#0x4b9000 ; ldr w0,[x0,#0x770]   ; 读
0x414368: ret
```

`FUN_00448068` @ `0x448068` 先读它：

| 枚举值 | `FUN_00448068` 结果 |
|---:|---|
| `2` | 直接返回 `0`（不查配对表） |
| `1` | 继续查配对表 |
| 其它 | 返回 `0` |

即**枚举 1 才是「免密模式可用」的开关**，2 表示强制密码。

### 配对表 `0x4B9748`：3 个槽，stride `0xC`

`0x4142D8(mac)` → `0x413E78(mac)` 逐槽比对：

```asm
0x413e78: adrp x1,#0x4b9000
0x413e7c: add  x3,x1,#0x748        ; 0x4b9748
0x413e84: ldr  w2,[x0]             ; 查询 MAC 前 4 字节
0x413e88: ldr  w3,[x3,#4]          ; 槽 0 MAC 前 4 字节
0x413e8c: cmp  w3,w2  -> b.eq 0x413ee0
...
0x413ef0: mov x0,#0   (槽 0 命中)
0x413f18: mov x0,#1   (槽 1 命中)
0x413ed8: mov x0,#2   (槽 2 命中)
0x413ebc: mov w0,#-1  (全部未命中)
0x413ef4: add x1,x1,#0x748
0x413ef8: add x0,x0,x0,lsl #1
0x413efc: ldr w0,[x1,x0,lsl #2]    ; 返回 槽[i].word0
```

槽布局：`+0` = u32 **策略字**，`+4..+9` = 6 字节 MAC，stride `0xC`。
槽 0 在 `0x4B9748`，槽 1 在 `0x4B9754`，槽 2 在 `0x4B9760`。

因此 `FUN_00448068` 的完整语义是：

```
auth_mode = *(u32*)0x4B9770
if auth_mode != 1: return 0
mac  = NETUTIL_GetMacAddrFromIp(ip)
hit  = lookup(mac) in table[3] @ 0x4B9748   // 未命中 -> 0xFFFFFFFF
return (hit == 0xFFFFFFFF)                  // 0x4480cc cmn / 0x4480d0 cset eq
```

**只有「鉴权模式 == 1」且「查表结果为 `0xFFFFFFFF`」时返回 1。** 查表结果有两种来源：
MAC 三槽全不命中，或命中的槽 policy 字本身是 `0xFFFFFFFF`。

> **本段已被 R13.13 更正。** 原表述「MAC 必须命中某槽且该槽 policy 为 `0xFFFFFFFF`」
> 与实际代码相反，详见 R13.13「更正一/更正二」。

### 配对请求把记录交给谁

`req_acc_a` / `req_acc_e` 组装记录后的两步：

- `0x458410(w0)`：`w0 <= 0x13` 时返回 `*(u32*)(0x4E9138 + w0*4)` —— 读 20 项状态数组。
- `0x468EC8(w0, rec)`：`rec[0x208] = 0x41D030()`、`0x422270(w0)`、`0x468DE8(rec)` —— 投递到记录处理路径。

### 结论：配对到底解锁什么

**只有 `accctrl` 一个 mode，而且还要上面三个条件同时成立。** 其余 28 个 mode
无论是否配对、配对多少次，都仍然需要 HTTP 密码（或来自 `127.0.0.1`）。

### 未完成（U）

- `0x4B9748` 三个槽的写入者（即配对记录最终落到槽位的那一步）尚未定位；
  当前只确认了读取侧与判定语义。
- `0x4B9770` 鉴权模式枚举的写入者未定位，因此「枚举 1 由相机菜单哪一项触发」未知。

## R13.12 两个写入者已定位（静态，2026-12-05）

R13.11 标注的两项「未定位」现已闭合。

> **本节的槽表写入者归属已被 R13.18 更正。** `0x413F20` 不是写者，它是**列表发布器**
> （读三槽、组消息码 `0x301D`/`0x301E`、`0x422270` 投递）。真正的写者是 `0x413FE8`。
> 下面「清空分支」的地址仍然有效，但它在 `0x413FE8` 内。

### 写入者一：配对槽表 `0x4B9748`

`FUN_0x413F20(w_index)` @ `0x413F20`（帧 `0x220`）是唯一写者。两条分支：

**清空分支**（`0x4140E0`–`0x4140F8`）：把三个槽的策略字全部置 `0xFFFFFFFF`、MAC 清零。

```asm
0x4140e0  mov w1,#-1
0x4140e4  stur xzr,[x0,#4]        ; 槽 0 MAC
0x4140e8  str  w1,[x22,#0x748]    ; 槽 0 policy = 0x4B9748
0x4140ec  str  w1,[x0,#0xc]       ; 槽 1 policy
0x4140f0  str  xzr,[x0,#0x10]     ; 槽 1 MAC
0x4140f4  str  w1,[x0,#0x18]      ; 槽 2 policy
0x4140f8  stur xzr,[x0,#0x1c]     ; 槽 2 MAC
```

**更新分支**（`0x4140A0`–`0x4140C8`）：

```asm
0x4140a0  add x23,x23,x23,lsl #1   ; idx*3
0x4140b0  umaddl x0,w20,#0xc,x1    ; x0 = 4 + idx*0xC
0x4140b4  str w20,[x22,x23,lsl #2] ; 槽[idx].policy = w20
0x4140b8  ldr w2,[x19]             ; 记录 MAC[0..3]
0x4140c0  str w2,[x22,x0]
0x4140c4  ldur w0,[x19,#2]         ; 记录 MAC[2..5]
0x4140c8  stur w0,[x1,#2]
```

注意：**清空后的默认策略字就是 `0xFFFFFFFF`**，而 `FUN_00448068` 判定条件正是
`policy == 0xFFFFFFFF`。因此空槽（MAC 全零）天然满足策略条件，只是 MAC 永远匹配不上。

### 写入者二：鉴权模式枚举 `0x4B9770`

唯一写者 `0x414350` @ `0x414350`（`str w0,[x1,#0x770]`），10 个调用点，按写入值分组：

| 写入值 | 调用点 | 上下文 |
|---:|---|---|
| **2** | `0x4406cc`、`0x4476b4`、`0x4477d4`、`0x4478f0`、`0x447c94`、`0x44815c` | 全都紧跟 `bl 0x413f20`（写槽）之后，即**登记设备后立刻置 2** |
| **1** | `0x4481d4`、`0x450dd4` | 见下 |
| **0** | `0x448234`、`0x450190` | 清零/复位路径 |

> **本小节已被 R13.14 更正。** 原写「`[x19+0x10]==1` → 写槽 0 → 枚举置 1」是**错**的：
> `0x4481D0` 的 `mov w0,#1` 属于 MODE 0/2 的落点，MODE 1 走的是 `0x448234`（置 0）。
> 以 R13.14 的 MODE→枚举表为准。

`0x4E0EC8` 是与该枚举配套的标志字节（此前被误挂到 `wirelesstwin` 名下，已纠正）。

### 语义推断（I，非 O）

- 模式 **2** 由「登记设备」路径设置，且总跟在写槽之后 → 更像「**已登记、仍需密码**」。
- 模式 **1** 只在两处设置，其中一处取决于 `[x19+0x10] == 1`（连接类型枚举）→
  更像「**当前会话允许免密**」。
- 模式 **0** 是复位。

这条推断**未经实机验证**：要确认「模式 1 什么时候出现」，需要在相机上开启/关闭
网络鉴权并观察 `0x4B9770`，属于需要真机写操作的动作，未执行。

### 仍未定位（U）

- `[x19+0x10]` 那个连接类型枚举的取值来源（`0x448204` 所在函数的入参）。
- 三个槽的**容量上限**是写死的 3（`0x413E78` 只比三槽），是否有换出策略未查。

## R13.13 对抗式复核：两条主张被推翻（2026-12-05）

独立复核（48 次工具调用，模型 `temp/gpt-6-astra`）对 R13.10–R13.12 的九条主张给出
6 CONFIRMED / 2 WRONG / 1 范围外。两条 WRONG 已逐条验证并改正。

### 更正一：`FUN_00448068` 的返回条件写反了

原写「MAC 命中槽且 policy == `0xFFFFFFFF` 才返回 1」。实际代码：

```asm
0x4480b8  bl  NETUTIL_GetMacAddrFromIp   ; (ip, mac@sp+0x28)
0x4480bc  tst w0,#0xff
0x4480c0  b.eq 0x4480d8                  ; 取不到 MAC -> 走日志，保留 w19=1
0x4480c4  add x0,x29,#0x28
0x4480c8  bl  0x4142d8                   ; 槽表查找
0x4480cc  cmn w0,#1                      ; 与 -1 比较
0x4480d0  cset w19,eq                    ; w19 = (结果 == -1) ? 1 : 0
```

`cmn w0,#1` 置 Z 当且仅当 `w0 == 0xFFFFFFFF`，因此 `cset w19,eq` 是
**「查表结果 == -1 时返回 1」**，与「是否命中槽」无关。

前置条件未变：

```asm
0x448078  bl 0x414360 ; cmp #2 ; b.eq 0x448090  -> 返回 0
0x448084  bl 0x414360 ; cmp #1 ; b.eq 0x4480a8  -> 继续
```

### 更正二：槽表查找返回 policy 字，步长 0xC

```asm
0x413e7c  add x3,x1,#0x748       ; 槽 0：policy @ 0x4B9748，MAC @ 0x4B974C
0x413e94  add x4,x3,#0x10        ; 槽 1：policy @ 0x4B9754，MAC @ 0x4B9758
0x413ea8  add x4,x3,#0x1c        ; 槽 2：policy @ 0x4B9760，MAC @ 0x4B9764
0x413ebc  mov w0,#-1 ; ret       ; 三槽全不命中
0x413ef0  mov x0,#0   (槽0命中)
0x413f18  mov x0,#1   (槽1命中)
0x413ed8  mov x0,#2   (槽2命中)
0x413ef8  add x0,x0,x0,lsl #1    ; x0 *= 3
0x413efc  ldr w0,[x1,x0,lsl #2]  ; 0x4B9748 + idx*0xC -> 读 policy 字
```

返回值是**命中槽的 policy 字**，不是槽号；步长 `0xC` 由 `add x0,x0,x0,lsl #1` 与
`lsl #2` 合成。

### 更正三：`accctrl` 没有 `0xaa` 分支

`0x4374A8` 实测：`cmp #0xad` → `b.eq 0x437C98`；`cmp #0xab` → `b.eq 0x437CF0`；
`cmp #0xac` → 继续；`b.hi 0x4377B0` 处理 >`0xad` 的部分。

R13.10 表中 `0xaa = req_acc` 无对应分支，`req_acc` 实际落在 `0xab`。
`wirelesstwin` 已核实为 `0x5d / 0x5f / 0xa9`（`0x43727C`：`cmp #0x5f → 0x437BA0`、
`cmp #0xa9 → 0x437B44`、`cmp #0x5d → bl 0x450530`）。

### 语义重新表述（I，仍未实机验证）

事实层：`auth_mode==1` 且查表得 `0xFFFFFFFF` 时返回 1；`0x413F20` 更新分支写入的
policy 字来自寄存器 `w20`，不是 `0xFFFFFFFF`。

两种读法都能解释代码，尚未区分：

- **读法 A（豁免未登记设备）**：返回 1 = 免密。未登记 MAC 查表得 -1，所以免密；
  登记后 policy 变成非 `-1`，反而失去豁免。
- **读法 B（返回值语义相反）**：1 = 「需要密码」。则未登记设备才是被要求密码的一方，
  登记后 policy 置非 `-1` 即豁免。

区分办法：真机上对同一 MAC 分别在「未登记」「已登记」状态下读 `0x4B9770` 与三槽
policy 字，并观察 `getinfo` 是否仍回 `err_critical`。属真机写操作，未执行。

## R13.14 `PsmCmd_PwLessSetting` 全解：免密在 2.7 里是死代码（2026-12-05）

### 模块自名（字符串可证）

| VA | 字符串 | 角色 |
|---|---|---|
| `0x48E968` | `PsmCmd_PwlessAccessDeny` | 门禁 `FUN_00448068` @ `0x448068` |
| `0x48E980` | `PsmCmd_PwLessSetting` | 设置处理器 `0x448100` |
| `0x48EAE0` | `PSM:%08u %s: MODE=%d\n` | MODE 日志格式 |
| `0x48EFD0` | `PsmEvt_PwLessAccessFunction` | 事件分发 `0x44ACDC` |

### `0x448100` 的函数形状

```asm
0x448100  sub sp,sp,#0x230        ; 固定帧
0x448104  stp x29,x30,[sp]
0x448108  mov x29,sp
0x448110  cbz x0,#0x448278        ; arg0 == NULL -> 断言，返回 2
0x448120  mov x19,x0              ; x19 = arg0 = 0x200 字节消息载荷
0x448128  mov w22,w1              ; arg1 = 出站消息类型
0x448190  mov x2,#0x200
0x448198  bl  memcpy              ; 拷 0x200 出载荷
```

载荷**恰好 0x200 字节**，`[x19+0x10]` 是其中的 MODE 字段。

### MODE → 配对槽 → 枚举（**更正后的正确表**）

```asm
0x448130  ldr w20,[x19,#0x10]
0x448134  cmp w20,#1
0x448138  b.eq 0x448210          ; MODE 1
0x44813c  cbz w20,0x4481d0       ; MODE 0
0x448140  cmp w20,#2
0x448144  b.eq 0x4481d0          ; MODE 2
0x448148  cmp w20,#3
0x44814c  b.ne 0x448240          ; 其它 -> 断言，返回 1
```

| MODE | 配对槽动作 | `0x4B9770` |
|---:|---|---:|
| 0 | 无 | **1**（`0x4481d4 bl 0x414350`）|
| 1 | `0x448214 bl 0x413f20(0)` 重建槽 0 列表 + 清零三槽 | **0**（`0x448234`）|
| 2 | 无 | **1**（`0x4481d4`）|
| 3 | `0x448154 bl 0x413f20(1)` 槽 1 列表 | **2**（`0x44815c`）|

共用尾部 `0x448160`：清 `0x4E0BE0` 起 0x28 字节；把 MODE 发布到全局
`0x4B80BC`（`0x44817c str w4,[x3,#0xbc]`，全二进制唯一写者，7 个读点）；
回包 `copy+4 = 1`、`copy+0xc = 状态`（0 正常 / 1 未知 MODE / 2 NULL 入参）。

### 决定性事实：`0x448100` 没有可达调用者

- 全 `.text` 扫描 `b/bl/blr/br`：**唯一调用点 `0x44AD2C bl 0x448100`**。
- 该调用点位于 `0x44ACDC`（`PsmEvt_PwLessAccessFunction`），且被条件 `0x44ACF0 cmp w1,#0x2e`
  门控 —— 只有载荷 `[0] == 0x2E` 才进。
- `0x44ACDC` 本身**零引用**：无 `b/bl/blr/br` 指向它，无 `adrp+add/ldr/str` 物化其地址，
  全文件 u32/u64 原始字节搜索 0 命中。同方法在别处能找到 `.init_array` 指针 `0x404760`
  和 `pthread_create` 传入的 `0x44AD48`，说明地址取用机制本身正常。

即：**设置枚举为 1 的唯一代码路径位于一段孤立代码中，本构建不可达。**

推论（**O**，直接由上面三条推出）：`0x4B9770` 的 10 个写入点里，能写 1 的只有
`0x4481D4`（MODE 0/2，不可达）与 `0x450DD4`（`0x450B88` 工厂路径，可达性未查）；
写 2 的路径（登记设备后）会让门禁在 `0x44807C cmp #2` 处直接返回 0。
因此**配对成功不能获得免密访问**，与独立复核的 Q5 = NO 一致。

### 仍未证明（U）

- `0x450DD4` 所在 `0x450B88` 工厂路径的可达性。
- MODE 0/1/2/3 的业务名称（只有映射关系可证，无对应字符串）。
- 门禁返回值 1 的语义（allow / needs-pairing）——需要真机在同一 MAC 的登记前后读
  `0x4B9770` 与三槽 policy 才能定。
- `0x44ACDC` 缺失引用的成因（编译期禁用的注册，还是名称查表式注册）——静态无法区分。

## R13.15 第二条置 1 路径可达 —— R13.14 结论需修正（2026-12-05）

R13.14 写「设置枚举为 1 的唯一路径位于孤立代码」。**这句话只对 `PsmCmd_PwLessSetting`
成立，对整机不成立。** `0x450DD4` 那条路径是可达的。

### 回调函数 `FUN_0x450B20`

`0x450B20` 无直接 `bl` 调用者，但**被取地址传入消息队列**：

```asm
; 站点一：0x450320 内
0x450380  adrp x3,#0x450000
0x450390  add  x3,x3,#0xb20      ; x3 = 0x450B20
0x45039c  b    #0x44ff78

; 站点二：0x450B20 自身内（自我重注册）
0x450d10  adrp x3,#0x450000
0x450d18  add  x3,x3,#0xb20
0x450d20  bl   #0x44ff78
```

`0x44FF78` 是消息打包/投递器：

```asm
0x44ff78  sub sp,sp,#0x440
0x44ff7c  mov x4,x3            ; 第 4 参 -> x4（回调）
0x44ff8c  mov w1,#0x6012       ; 消息码
0x44ffa4  bl  0x4691f8         ; 组装
0x44ffb0  bl  0x44fe70         ; 打包
0x44ffb4  mov w0,#2
0x44ffb8  bl  0x458410         ; 投递事件类型 2
0x44ffc0  bl  0x468ec8         ; 入队
```

### 置 1 的触发条件

```asm
0x450d90  bl  0x414360     ; 读枚举 0x4B9770
0x450d94  cbz w0,#0x450dd0 ; == 0 时
0x450dd0  mov w0,#1
0x450dd4  bl  0x414350     ; 枚举 := 1
0x450dd8  mov w0,#1
0x450ddc  strb w0,[x23,#0xec8]  ; 0x4E0EC8 := 1
```

即：**回调运行时若枚举仍为 0，就把它翻成 1。** 这是一次运行期开关，不依赖
`PsmCmd_PwLessSetting`。

### 注册链（可达）

`0x450320` ← `0x453900`。`0x450320` 逻辑：

```asm
0x450320  stp x29,x30,[sp,#-0x30]!
0x450344  cbz x19,#0x450440        ; 入参非空
0x45034c  ldr w0,[x19,#0x10]
0x450358  strb wzr,[x1,#0xec9]     ; 0x4E0EC9 := 0
0x45035c  cmp w0,#5
0x450360  b.eq #0x450418           ; 状态 5 另行处理
0x450368  bl  #0x453e20
0x450370  cbnz w0,#0x4503a0        ; 失败 -> 日志
0x450390  add x3,x3,#0xb20         ; 成功 -> 注册回调
```

### 修正后的结论

| 路径 | 写入点 | 可达性 |
|---|---|---|
| `PsmCmd_PwLessSetting` MODE 0/2 | `0x4481D4` | **不可达**（`0x44ACDC` 零引用）|
| 回调 `FUN_0x450B20` | `0x450DD4` | **可达**（`0x453900`→`0x450320`→`0x44FF78` 码 `0x6012`）|
| 登记设备后 | `0x4406CC` 等 6 处 | 可达，但写 2，门禁直接返回 0 |

因此：**免密开关本身不是死代码**，它是一个运行期回调在连接建立后翻开的。
R13.14 的「死代码」判断只适用于 `PsmCmd_PwLessSetting` 这个命名命令通道。

### 仍未证明（U）

- 消息码 `0x6012` 的消费者：谁在收到该消息后真正调用 `x4` 回调。`0x4691F8`/`0x44FE70`/
  `0x458410`/`0x468EC8` 的消费侧未追。
- `0x453E20` 的返回语义（`0x450370 cbnz w0` 把非 0 当失败）。
- 枚举为 1 之后门禁仍需查表结果为 `0xFFFFFFFF`，而登记会把 policy 写成非 `-1`。
  两者能否同时成立，取决于「先登记还是先置 1」的时序，**未实机验证**。

## R13.16 消息码 `0x6012` 已解出：LVDP 电路打开（2026-12-05）

R13.15 遗留的「谁消费 `0x6012`」已闭合。

### 事件名

`0x6012` 在事件名映射函数里被翻译为字符串：

```asm
0x464c18  mov w1,#0x6012
0x464c1c  cmp w0,w1
0x464c20  b.eq 0x465fb8
0x465fb8  adrp x0,#0x49b000
0x465fc0  ret          ; 返回 0x49BD38
```

| 消息码 | 字符串 VA | 名称 |
|---:|---|---|
| `0x6012` | `0x49BD38` | **`NET_EVT_FNC_LVDP_CIRCUIT_OPEN`** |
| `0x6013` | `0x49BD58` | `NET_EVT_FNC_LVDP_CIRCUIT_CLOSE` |
| `0x6014` | `0x49C3D8` | `NET_EVT_DLNA_DEVSEARCH` |

即回调 `FUN_0x450B20` 是 **LVDP 电路打开事件的处理函数**。

### 投递机制

消息节点 0x420 字节，回调指针存在 `+0x400`：

```asm
0x469110  ldr x4,[x19,#0x400]    ; 取回调
0x469114  str xzr,[x19,#0x400]   ; 一次性，取走即清空
0x469118  cbz x4,#0x4691f0       ; 无回调 -> 跳过
0x469120  mov x2,x19             ; 第 3 参 = 节点本体
0x469124  add x1,x19,#0x200      ; 第 2 参 = 载荷
0x46912c  mov w0,x20
0x469130  blr x4                 ; 调用
```

`0x4691F8`（组装）先 `0x469230 mov x2,#0x420` + `0x469238 bl memset` 清 0x420 字节，
再写入消息码与回调。`0x44FF78` 是其中一个打包器：`0x44ff8c mov w1,#0x6012`。

### 已闭合的完整触发链

```
LVDP 电路打开 (NET_EVT_FNC_LVDP_CIRCUIT_OPEN / 0x6012)
  -> 0x469130 blr x4  (回调 = FUN_0x450B20)
    -> 0x450d90 bl 0x414360        读 0x4B9770
    -> 0x450d94 cbz w0,#0x450dd0   若为 0
      -> 0x450dd4 bl 0x414350      0x4B9770 := 1
      -> 0x450ddc strb w0,[x23,#0xec8]   0x4E0EC8 := 1
```

**结论：建立 LVDP 连接这一动作本身会把免密枚举置为 1。**

### 第二个订阅者的存在

`0x435100` 也构造 `0x6012` 消息，但它不走 `0x44FF78`，而是直接填栈帧：

```asm
0x43511c  mov w0,#0x6012
0x43512c  str w0,[x29,#0x230]      ; 消息码
0x435140  adrp x1,#0x435000
0x435144  add x1,x1,#0            ; 回调 = 0x435000
0x435150  str x1,[x29,#0x430]     ; 即节点 +0x400
0x435158  bl 0x458410             ; 投递
```

说明 `0x6012` 可以有多个回调，`FUN_0x450B20` 只是其中一个。`0x435000` 的行为未追。

### 仍未证明（U）

- 「先登记还是先置 1」的时序。枚举为 1 后门禁仍需查表结果为 `0xFFFFFFFF`；登记会把
  policy 写成非 `-1`。两者能否同时成立只有实机能定。
- `0x435000` 回调的副作用。
- `0x453E20` 返回语义（`0x450370 cbnz w0` 视非 0 为失败）。

## R13.17 追到底：免密判定的完整语义与唯一生效条件（2026-12-05）

### 门禁返回值的语义（最后一块拼图）

主门 `0x436CB4`：

```asm
0x436cac  cbz  w0,#0x436e54      ; 先比对特殊串（x1 = 0x474598）
0x436cb0  mov  x0,x24            ; x24 = req+0x10，即客户端 IP 字符串
0x436cb4  bl   0x448068          ; PsmCmd_PwlessAccessDeny(ip)
0x436cb8  cbz  w0,#0x436da0      ; 返回 0 -> 走密码校验
0x436cbc  mov  x0,x23
0x436cc0  bl   0x4354d0          ; mode 名 -> 类型号
0x436cc4  cmp  w0,#0x17
0x436cc8  b.eq #0x436dcc         ; 类型 0x17 (accctrl) -> 放行
0x436ce8  mov  w2,w21
0x436cec  mov  w0,#1             ; 其它类型 -> 构造错误回复
```

因此 **`0x448068` 返回 1 = 免密码放行，但放行后仅 `accctrl` 能通过；
其它 mode 一律在 `0x436CEC` 被拒。**

### 十个写入点的可达性（含指针注册）

`0x4B9770` 的写入函数多数没有直接 `bl` 调用者，而是被 `adrp+add` 取地址后当回调注册：

| 写入函数 | 写入点 | 注册位置 | 注册者 |
|---|---|---|---|
| `0x440530` | `0x4406CC` | `0x4409A4` | `0x440778` |
| `0x4475F0` | `0x4476B4` | `0x4487CC` | `0x448100` |
| `0x447710` | `0x4477D4` | `0x448904` | `0x448100` |
| `0x447868` | `0x4478F0` | `0x44836C` | `0x448100` |
| `0x447C08` | `0x447C94` | `0x448CA4`、`0x448E54` | `0x448A38` |
| `0x448100` | `0x44815C`/`0x4481D4`/`0x448234` | 直接调用 `0x44AD2C` | `0x44ACDC`（**零引用**）|
| `0x450110` | `0x450190` | `0x450264`（自注册）、`0x4504A8` | `0x450470` |
| `0x450B20` | `0x450DD4` | `0x450390`、`0x450D18` | `0x450320` / 自身 |

### 唯一能写 1 的两处

| 写入点 | 条件 | 可达性 |
|---|---|---|
| `0x4481D4` | MODE = 0 或 2 | **不可达**（`0x44ACDC` 零引用，见 R13.14）|
| `0x450DD4` | `0x4B9770 == 0` | **可达**：LVDP 电路打开回调（R13.16）|

其余七处写 2 或 0。

### 最终判定条件

免密放行成立需要**同时**满足：

```
1. 0x4B9770 == 1                 <- 只有 LVDP 电路打开才会发生
2. lookup(mac) == 0xFFFFFFFF     <- MAC 不在三槽内，或命中槽 policy 仍为 -1
3. 请求的 mode 必须是 accctrl
```

而 `0x413F20` 的更新分支会把 policy 写成非 `-1`，登记路径又会把 `0x4B9770` 置 2，
**两件事都让条件 1 或 2 失效**。

推论（**I，未实机验证**）：登记过的设备拿不到免密；免密只覆盖「LVDP 已打开 + 该 MAC
未登记」这一种组合，且只能用于 `accctrl`。

### 可只读验证的预测

| 步骤 | 预期 |
|---|---|
| 不连 LUMIX Sync，直接 `getinfo` | `err_critical`（已实测）|
| 不连 LUMIX Sync，`accctrl&type=req_acc_g` | `ok,<hex>`（已实测）|
| 连上 LUMIX Sync（触发 LVDP open）后再 `getinfo` | 若本条目成立则应变为正常返回 |
| 同上，但该 MAC 已登记 | 应仍为 `err_critical` |

第三、四行是区分「免密读法 A / 读法 B」的判决性测试，且**全部为只读请求**，
不需要写 `0x4B9770`。

## R13.18 槽表写者更正：policy 字存的是槽号（2026-12-05）

### `0x413F20` 是发布器，不是写者

```asm
0x413f38  and w19,w0,#0xff        ; 入参 = 索引
0x413f44  cbz w19,#0x413fd8       ; idx==0 -> 消息码 0x301E
0x413f54  mov w1,#0x301d          ; 否则消息码 0x301D
0x413f68  ldr w1,[x0,x2]          ; 遍历三槽读 policy
0x413f70  cmn w1,#1
0x413f74  b.eq 0x413fa8           ; policy==-1 的槽跳过
0x413f94  str w6,[x9,x1]          ; 拷贝 MAC 进消息
0x413f98  stur w5,[x4,#2]
0x413fb8  bl 0x458410
0x413fc0  bl 0x422270             ; 投递，不写表
```

用途：把当前登记的设备列表打包成消息发给别人（`0x301D` 列表 / `0x301E` 单条）。
R13.12 把 `str w1,[x22,#0x748]`（`0x4140E8`）算在它名下，实际那属于 `0x413FE8`。

### 真正的写者：`0x413FE8(idx, mac*)`

```asm
0x413fec  cmp x1,#0                ; mac 非空
0x413ff0  ccmp w0,#2,#2,ne         ; idx <= 2
0x414000  b.hi 0x414158            ; 越界 -> 错误
0x41401c  ldr w1,[x0,#0x24]        ; 0x4B976C = 已登记计数
0x414024  cbz w1,#0x4140e0         ; 计数为 0 -> 清空全表
0x414030  add x21,x23,x23,lsl #1
0x414038  lsl x21,x21,#2           ; idx*0xC
0x414040  ldr w0,[x24,x21]         ; 槽[idx].policy
0x414044  cmn w0,#1
0x414048  b.eq 0x414078            ; 空槽 -> 添加
0x41407c  bl 0x413e78              ; 查 MAC 是否已存在
0x414080  cmn w0,#1
0x414084  b.ne 0x41404c            ; 已存在 -> 返回 1
0x414090  ldr w0,[x1,#0x24]
0x414094  add w0,w0,#1
0x414098  str w0,[x1,#0x24]        ; 计数 +1
0x4140b0  umaddl x0,w20,#0xc,#4
0x4140b4  str w20,[x22,x23,lsl #2] ; 槽[idx].policy = w20
0x4140b8  ldr w2,[x19]
0x4140c0  str w2,[x22,x0]          ; MAC[0..3]
0x4140c4  ldur w0,[x19,#2]
0x4140c8  stur w0,[x1,#2]          ; MAC[2..5]
```

关键：`0x414008 mov w20,w0` 把**入参索引**保存进 `w20`，所以

> **`槽[idx].policy` 写入的就是槽号本身（0 / 1 / 2），永远不是 `0xFFFFFFFF`。**

清空分支（计数为 0 时）：

```asm
0x4140e0  mov w1,#-1
0x4140e8  str w1,[x22,#0x748]      ; 槽0 policy = -1
0x4140ec  str w1,[x0,#0xc]         ; 槽1 policy = -1
0x4140f4  str w1,[x0,#0x18]        ; 槽2 policy = -1
0x4140e4/0x4140f0/0x4140f8         ; 三槽 MAC 清零
```

### 修正后的完整语义（O）

```
槽布局（stride 0xC）：+0 u32 policy，+4..+9 六字节 MAC
0x4B976C = 已登记设备数
policy == -1        -> 空槽
policy == 0 / 1 / 2 -> 已占用，值等于槽号

lookup(mac): 命中 -> 返回该槽 policy(0/1/2)；未命中 -> -1
gate: enum==1 且 lookup==-1   -> 返回 1（免密，仅放行 accctrl）
```

因为已占用槽的 policy 恒为 0/1/2（非 -1），**一旦某 MAC 被登记，它就不可能再让
`lookup == -1` 成立**，也就拿不到免密。R13.17 的推论因此得到代码级支持：

> 免密只覆盖「`0x4B9770 == 1` 且该 MAC 未登记」的组合。

这也解释了设计意图：未配对设备需要能免密调用 `accctrl` 完成配对；配对完成后
（policy 变为槽号、枚举被置 2）就必须走密码。

### 仍为 I 的部分

`0x4B9770` 何时等于 1 —— 目前唯一的可达路径是 LVDP 电路打开回调 `FUN_0x450B20`
（R13.16）。实机两次尝试均未让 15740 端口打开，因此该路径**尚未在真机上确认触发**。

## R13.19 真机配对实测：`req_acc_e` 真在登记，但门禁不认（2026-12-06）

### 实测记录

客户端 IP `192.168.56.1`，电脑连相机热点执行，全只读上下文（唯一写入是相机 RAM 里的设备表）。

```
encoder self-check: ABCD/0x12345678 -> 3c157653   (与设计向量一致)
req_acc_g          -> ok,32a84bd3
uuid               -> 7f52848b-1d92-4f54-a47a-a9eedbc0bf90
encode(uuid)       -> e17ece05b1739c0aea2f991fb57f8500b2669c07fe2a9f06b62e9153e328ca56e372ce50
encode(name)       -> 9818ed76fe1be766e51df97cfe0ce175b124da422cb45757
req_acc_e          -> ok_under_research,S5M2X-3664C3,remote,open
req_acc_e (again)  -> ok_under_research,S5M2X-3664C3,remote,open
req_acc_g (again)  -> ok,32a84bd3            (密钥未被清)
getinfo/camsetting -> err_critical
getinfo/capability -> err_critical
getinfo/deviceinfo -> err_critical
getstate           -> err_critical
getsetting         -> err_critical
getlvsrcport       -> err_critical
req_acc (plain)    -> err_param
```

### 从回复里读出的三件事（O）

`req_acc_e` 的回复不是简单 `ok`，而是四段逗号分隔：

| 字段 | 值 | 含义 |
|---|---|---|
| `[0]` | `ok_under_research` | 成功码。`0x482868`，与 `ok_no_need`（`0x482858`）并列，都是通用返回码 |
| `[1]` | `S5M2X-3664C3` | **机身序列号**，首次取得 |
| `[2]` | `remote` | 连接角色（远端）|
| `[3]` | `open` | 会话状态 |

即：**配对确实成功了，相机认可了这次登记，并回传了机身标识。**

### 但门禁阈值没动（O）

配对后 6 个 mode 仍全部 `err_critical`。结合 R13.18 的代码结论：

```
gate(ip): enum==1 && lookup(mac)==-1  -> 免密
```

`req_acc_e` 登记会把该 MAC 的槽 `policy` 写成槽号（0/1/2），使 `lookup != -1`；
同时把 `0x4B9770` 置 2。**两个条件都被破坏**，所以门禁必然拒绝。实测与静态结论一致。

### 明文 `req_acc` 返回 `err_param` 的原因（O）

`0x448818` 的 `req_acc_a` 要求四个字符串参数（`value`/`value2`/`value3` 三条 + 上下文），
`req_acc` 只带两条，因此在 `0x435B20` 读 `value2` 之后、读 `value3` 时失败。
`req_acc` 不是「明文版」，它是 `req_acc_a` 的别名，需要三个参数。

### 新增可用的确定性事实

| 事实 | 级别 |
|---|---|
| `req_acc_e` 是有效的登记通道，返回机身序列号 | **O** |
| 配对不会清 `0x4E0BE0` 密钥缓存 | **O** |
| 配对不导致断链 / 重枚举 | **O** |
| 配对后仍无法访问任何非 `accctrl` mode | **O** |
| 机身序列号 `S5M2X-3664C3`（本机）| **O** |

### 仍未解

- 门禁要达到 `enum==1` 且 `lookup==-1`，只能靠「未登记」——登记反而关闭免密。
  这意味着**免密通道对已登记设备永久关闭**，`accctrl` 免密只是为了首次配对。
- 是否存在另一条把 `enum` 置 1 且不动槽表的路径：目前只有 LVDP 回调，实机未触发。

## R13.20 双方交互字段全表（静态提取，2026-12-06）

### 请求侧：psm 实际解析的查询参数名

用 `adrp+add` 反查所有传入 `FUN_00435300(req, name, buf, len)` 的字符串：

| 参数名 | 字符串 VA | 读取函数 |
|---|---|---|
| `mode` | `0x46EA08` | `0x4354D0` |
| `type` | `0x47DE38` | `0x436A40` |
| `value` | `0x47D228` | `0x435A48` |
| `value2` | `0x4876D8` | `0x435B20` |
| `value3` | `0x4877A8` | `0x436B38` |

**只有这五个。** 没有 `session`、没有 `token`、没有 `id`、没有 `Authorization`。
`accctrl` 的全部子命令只用 `value`/`value2`（`req_acc_a` 额外用 `value3`）。

### 回复侧：`<camrply>` 的字段名（按出现次数）

| 字段 | 次数 | 用途 |
|---|---:|---|
| `<result>` | 55 | 主结果码 |
| `<camcmd>` | 45 | 相机命令回执 |
| `<state>` | 9 | 状态 |
| `<sdcardstatus>` / `<sd_memory>` | 7 | 存储卡 |
| `<version>` | 6 | 固件版本 |
| `<temperature>` | 6 | 温度 |
| `<cammode>` | 6 | 拍摄模式 |
| `<batt>` / `<batttype>` | 6 / 4 | 电池 |
| `<productinfo>` / `<modelname>` | 3 / 3 | 产品信息 |
| `<comm_proto_ver>` | 3 | **协议版本** |
| `<ssid>` / `<passwordlen>` | 2 / — | 网络设置 |
| `<livestream>` | 4 | 流状态 |
| `<progress>` / `<total_content_number>` | 3 / 2 | 传输进度 |

### `accctrl` 回复的四段结构（实测对照代码）

```
req_acc_e -> ok_under_research , S5M2X-3664C3 , remote , open
              [0] 状态码          [1] 序列号      [2] 角色  [3] 会话状态
```

`[0]` 的成功码集合（`0x482858` / `0x482868` 起连续）：

| 码 | 含义 |
|---|---|
| `ok` | 通用成功 |
| `ok_no_need` | 成功，无需操作 |
| `ok_under_research` | 成功，功能标注为「研究中」（本机实际返回）|
| `ok_under_research_no_msg` | 同上，不带消息 |
| `ok_shoot_mode_changed` | 成功，拍摄模式已切换 |
| `ok_stop_motion_differ` | 成功，但定格动画状态不同 |
| `ok_unable_mot_conv` | 成功，但无法转换动作 |
| `query_ok_getcurmenu` | 查询成功 |

`[2]` 的取值：`remote`（远端）/ `local`。
`[3]` 的取值：`open` / `close`。

### 完整错误码表（`<result>` 可取的值）

`err_acc`、`err_already_connected`、`err_battery`、`err_busy`、`err_critical`、
`err_db`、`err_fw`、`err_fw_old`、`err_fw_same`、`err_id_noregist`、`err_id_same`、
`err_lens_error`、`err_media`、`err_no_data`、`err_no_media`、`err_non_support`、
`err_noremain`、`err_others_requesting`、`err_param`、`err_position`、`err_protected`、
`err_reject`、`err_retry`、`err_sdcard_access`、`err_sdcard_write_protected`、
`err_sysytem_error`（原文如此，拼写错误在固件里）、`err_temperature`、`err_title`、
`err_unsuitable_app`、`err_user_refused`。

其中 `err_critical` 是门禁拒绝的专用返回，不是通用错误。

### 密码鉴权路径（为什么不是 HTTP Basic）

psm 中与 HTTP 鉴权相关的只有这些符号：

| 符号 | 说明 |
|---|---|
| `PsmUtil_CheckPassword` | 校验函数 |
| `PsmUtil_CheckUserName` | 校验函数 |
| `PsmUtil_CheckValidString` | 字符集白名单 |
| `PsmCmd_AccctrlPwAuth` | 认证命令 |
| `PsmCmd_AccctrlPwChange` | 改密命令 |
| `PsmCmd_PwLessAccess*` | 免密族（6 个）|
| `NET_EVT_UPDATE_HTTPD_AUTH_SETTING` | 通知 lighttpd 更新鉴权设置 |

**psm 不导入 `base64`、不导入任何 hash 库、不出现 `Authorization`/`realm`/`nonce` 字面量。**
所以密码不是走 HTTP Basic/Digest 头部，而是走 **`accctrl` 的 `req_acc`/`req_acc_a` 包内字段**，
由 psm 用 `PsmUtil_CheckPassword` 自行比对（密码由 App 经 `passwordlen` 字段给出长度）。

### 会话表 `0x4E0768`

```asm
0x4e0768  +0  链表头（密码记录，stride 0x20，key 为密码字符串）
0x4e0770  +8  byte：密码已设置标志
0x4e0774  +0xc int：已存条目数（上限 3，见 0x4410f8 的 csinc/cmp）
0x4e0778  +0x10 int：当前会话 id
```

`0x440FC8` 是「取或建会话」：`strlen(pw) > 0xF` 直接拒绝（`0x440D8C cmp x0,#0xF`），
说明**密码长度上限 15 字符**。

### 因此 App 的解死锁方式（I，由字段推出，未实测）

1. 首次连接：`req_acc_g` 拿密钥 → `req_acc_e` 登记（明文不经网）
2. 用户输入相机显示的 Wi-Fi 密码
3. 后续请求把密码放进 `accctrl` 的 `value`/`value2` 字段，由 `PsmUtil_CheckPassword` 校验
4. 校验通过后写入会话表 `0x4E0768`，得到 `[2]=remote,[3]=open`

即 App 从不依赖「免密」，它一直走密码字段；免密只是给**配对那一刻**用的。

## R13.21 Wi-Fi 侧真实可达面：52 条 fastcgi 路由，443 未启（2026-12-06）

### 决定性的配置证据

`/etc/lighttpd.conf`（默认启动）只把 `/cam.cgi` 交给 cam.fcgi：

```
fastcgi.server = ( "/cam.cgi" => ( ... "bin-path" => "/etc/www/cam.fcgi" ... ) )
```

`/etc/lighttpd_json_ssl.conf`（**另一份配置，默认不启动**）有 **52 条** fastcgi 路由，
全部指向同一个 `cam.fcgi`（本节早期写作「87 条」，已在 R13.25 更正为 52 条
fastcgi 路由 + 5 条非 fastcgi 规则，共 57 条路径规则）：

| 组 | 路由 |
|---|---|
| 认证 | `/auth` |
| 媒体 | `/media/gallery/current-sd`、`count`、`info`、`thumbnail`、`image`、`/media/burst/info` |
| LUT | `/lut/info`、`file`、`send-prepare`、`send`、`abort-send`、`rename`、`delete`、`rearrange` |
| 预览 | `/preview/scene-setting`、`start`、`stop`、`pause`、`resume`、`seek`、`get-preview-state` |
| 固件 | `/firmware/send-prepare`、`send`、`abort-send` |
| 遥控 | `/remote/get-setting`、`set-setting`、`get-state`、`camcmd`、`camctrl`、`get-lvport`、`start-stream`、`stop-stream` |
| 传输 | `/media/transfer/count`、`info`、`notify`、`/auto-transfer/get-content-info` |
| 流程 | `/flow/assist/setSwitch`、`sdCard/status`、`device/number`、`lens/information`、`record/info`、`status/setValue`、`xml/start`、`xml/control`、`xml/send`、`playback/ready`、`start`、`ctrl`、`position` |
| 帧编辑 | `/frame/start-edit`、`ctrl-edit` |

### 谁启动它

`/etc/init.d/lighttpd` 有三个入口：`start`（用 `lighttpd.conf`）、
`start_json`（用 `lighttpd_json_ssl.conf`）、`start_ssl`（用 `lighttpd_ssl.conf`）。
`/etc/init.d/network` 里的启动循环**整段被注释掉**，所以开机不会自动启动任何一份。

`psm` 里有字符串 `%s start_ssl`、`%s start`、`%s start_json` 和
`/etc/init.d/lighttpd`，即**由 psm 按需重启 lighttpd 切换配置**。
同时 psm 调用 `/etc/init.d/make_cert_server` 生成
`/tmp/lighttpd/RCA/rca.pem`、`rca.key`。

`lighttpd_json_ssl.conf` 里 `ssl.engine = "enable"`，`ssl.pemfile = "/tmp/server.pem"`，
禁用 TLS 1.0/1.1/SSLv2/SSLv3。

### 实测结果（2026-12-06）

| 探测 | 结果 |
|---|---|
| 80 端口 `/auth`、`/remote/*`、`/media/*`、`/flow/*`、`/firmware/send` | 全部 **404** |
| 80 端口 `/cam.cgi?mode=accctrl&type=req_acc_g` | `200 OK` + `ok,<hex>` |
| 443 / 8443 HTTPS 任意路径 | 连接失败（未启动） |
| 50001 | TCP 可连，**发送任何字节立即被 RST，零响应** |
| 50000 / 50002 | 连接被拒 |

### 结论（O）

1. **REST 面存在但未激活。** 52 条 fastcgi 路由写在配置里，需要 psm 执行
   `/etc/init.d/lighttpd start_json` 才生效，当前相机没有触发这一步。
2. **`/auth` 是唯一登录入口**，且只在 `start_json` 配置下可达。（`start_json` 的
   可达性见 R13.22，已从此前的「不可达」更正为「可达」。）
3. **50001 不是 HTTP。** psm 里 `http://%d.%d.%d.%d:50001%s` 出现在
   `ObjIdStr/UriStr` 上下文，是 psm 拼给客户端的**对象 URL**（DLNA/相册取图），
   不是监听端口。它在传输启动前不服务。
4. 相机 80 端口对 `/cam.cgi` 返回的安全头（`X-Frame-Options: deny`、
   `X-XSS-Protection: 1; mode=block`、`X-Content-Type-Options: nosniff`）
   来自 `cam.fcgi` 自身，不是 lighttpd 配置。

### 仍未解（U）

- psm 在什么条件下调用 `start_json`。`PsmEvt_MngExeCmdChkResult` 等
  管理事件是候选，但未定位到触发条件。
- `lighttpd_json_ssl.conf` 的 `ssl.pemfile = "/tmp/server.pem"` 由
  `make_cert_server` 生成，其 CN/SAN 是否包含 `.lumix.local` 未查。

## R13.22 工具缺陷更正：`start_json` 其实可达（2026-12-06）

### 之前那条结论是错的，原因是解析器提前截断

`0x469EE0`（`start_ssl`）与 `0x469FD0`（`start_json`）曾被判「无调用者、不可达」。
**这个判断基于有缺陷的反汇编，现已推翻。**

缺陷：Capstone 默认在遇到无法解码的数据时**停止输出**。psm 的 `.text`
（`0x4042A0`..，大小 `0x68AB4`）中间夹着数据字节，于是：

| 设置 | 解出指令数 | 最后地址 |
|---|---:|---|
| `skipdata=False`（旧脚本）| 305 | `0x404760` |
| `skipdata=True`（修正后）| 107,181 | `0x46CD50` |

旧脚本只看了 `.text` 的 **0.3%**，所有超过 `0x404760` 的调用关系都不可见。

### 修正后的调用链（O）

```
0x43FA08  消息分派器（首行 0x43fa14 cbz x1 / 0x43fa20 ldr w2,[x1]）
  0x43FED0  cmp w2,#0x4B
  0x43FED4  b.ne 0x4404F4        ; 不是 0x4B 就走别的分支
  0x43FEDC  bl  0x46A1B8
    -> 0x46A1D8  cmp w2,#0x4B ; b.ne 0x46A1D8 ; 0x46A1D4 b 0x46A0B8
    -> 0x46A0B8  ldr w0,[x1,#0x10] 取子类型
       0x46A0DC  cmp w0,#2 ; b.eq 0x46A178  -> 0x469FD0  start_json
       0x46A0E4  cmp w0,#3 ; b.eq 0x46A158  -> 0x469D20  重启前处理
       0x46A0EC  cmp w0,#1 ; b.eq 0x46A168  -> 0x469EE0  start_ssl
       0x46A0F4  其它                        -> 0x469280  普通 start
```

`0x469EE0` / `0x469FD0` 各有 1 个直接调用者 `0x46A16C` / `0x46A17C`，
`0x46A0B8` 的调用者是 `0x46A1D4`（在 `0x46A1B8` 内），
`0x46A1B8` 的调用者是 `0x43FEDC`（在 `0x43FA08` 内）。

`0x43FA08` 的调用者三个：`0x457038`（`FUN 0x456F9C`）、
`0x4572A8`（`FUN 0x45720C`）、`0x4574D8`（`FUN 0x4573AC`）。

### 因此

**`start_json` / `start_ssl` 是可达的**，条件是收到一条 `payload[0] == 0x4B`
的消息，且 `payload[0x10]` 为 2（json）或 1（ssl）。

这直接推翻了 R13.21「REST 路由无法激活」的表述 —— 路由表能被激活，
问题只剩下「谁能投递这条 0x4B 消息」。

### 仍未定位（U）

- 谁投递 `payload[0] == 0x4B` 的消息。候选函数 `0x467020`（`FUN 0x467020`）
  在 `0x4670A4` / `0x467140` 两处 `bl 0x422270` 投递，但其消息类型来自入参 `w0`，
  与 payload[0] 的 0x4B 不是同一字段，需要继续追 `payload[0x10]` 的赋值点。
- `0x43FA08` 的三个直接调用者 `0x456F9C` / `0x45720C` / `0x4573AC` 自身无直接调用者，
  是否经指针表注册未查。

### 教训（写进方法文档）

所有 AArch64 静态扫描必须 `md.skipdata = True`，否则遇到数据字节即静默截断。
本次因此产生过一个错误结论，已作废。

## R13.23 指针表检索结果：202 个烘焙函数指针，RTOS 消息派发已定位（2026-12-06）

R13.22 遗留「三个上层函数是否经指针表注册」已闭合。

### 检索方法

`.rodata`（`0x46CD68`+`0x35210`）与 `.data`（`0x4B3638`+`0x52B8`）逐 8 字节扫描，
凡值落在 `.text`（`0x4042A0`..`0x46CD54`）内者即为烘焙函数指针。

共 **202 处**，集中在：

| 表基址 | 条目数 | 指向 |
|---|---:|---|
| `0x489D98`–`0x489FE0` | 62 | `0x40A350`–`0x40BFE8` 一片、`0x44A158`–`0x44ACA8` 一片 |
| `0x48A010`–`0x48A0B0` | 21 | `0x42AAC8`–`0x42B970` |
| `0x4B7F20`–`0x4B80B0` | 26 | `0x43E238`–`0x43EFB0`，stride **`0x10`** |
| `0x4B8358`–`0x4B8858` | 89 | `0x456ED0`/`0x456F98`/`0x4570E8`/`0x457208`/`0x4572D0`/`0x4573A8`/`0x457508`/`0x4575E0`/`0x4576E8`/`0x4577C8`/`0x457860`/`0x457960` |

### 关键发现：`0x456F98` 等就是 R13.22 里"无调用者"的三个函数

`0x4B8430` → `0x456F98`、`0x4B83D8` → `0x457208`、`0x4B8380` → `0x4573A8`。

这三个正是 `0x457038` / `0x4572A8` / `0x4574D8` 的宿主函数（R13.22 中判断
「无直接调用者、无 adrp 取址」）。**它们由 `.data` 指针表注册，因此是可达的。**

`0x456F98` 函数头（注意比 `0x456F9C` 早 4 字节，`stp` 之前有一条 `sub sp`）：

```asm
0x456f98  sub sp,sp,#0x230
0x456f9c  stp x29,x30,[sp]
0x456fa4  ldr w3,[x0,#0x10]     ; 消息子类型
0x456fac  cmp w3,#0
0x456fb0  ldr x19,[x0,#8]
0x456fb4  b.le 0x457020
```

### 因此 `start_json` 完整可达路径

```
.data 表 0x4B8430 -> 0x456F98 (RTOS 消息处理)
  0x457038  bl 0x43FA08 (消息分派)
    0x43FED0  cmp w2,#0x4B
    0x43FEDC  bl 0x46A1B8
      0x46A0DC  payload[0x10]==2 -> 0x469FD0  start_json
                                 -> 0x469EE0  start_ssl  (==1)
                                 -> 0x469280  普通 start (其它)
                                 -> 0x469D20  重启前处理 (==3)
```

**结论（O）：`start_json` 经 `.data` 指针表注册、由 RTOS 消息 `payload[0]==0x4B`
触发，可达。** 52 条 fastcgi 路由与 `/auth` 因此有激活路径（计数见 R13.25）。

### 另一条 pthread 线索

`0x44AF80`（无调用者、无 adrp 取址）在 `0x44B09C` 取 `0x44AD48` 作
`pthread_create` 的启动函数（`0x44b0a8 bl pthread_create`）。`0x44AF80` 自身
无引用；`0x44AD48` 是 `PsmEvt_PwLessAccessFunction` 同族线程体，其入口
`0x44ad80 movz w2,#0x6032` 投递消息码 `0x6032`。

### 仍未定位（U）

- `0x4B8358` 起的 89 项表由哪个循环消费（只找到零散 `adrp 0x4b8000 + add`
  读取点，未找到统一遍历循环）。
- `0x44AF80` 的注册点（`.data` 与 `.rodata` 均无指针）。

## R13.24 15 条 IPC 通道表全解：`start_json` 的触发者已定位（2026-12-06）

R13.23 遗留「89 项表由谁遍历」已闭合。它不是 89 项，是 **15 行 × 0x58 字节**。

### 表结构与遍历循环

`.data` 基址 `0x4B8338`，stride **`0x58`**，15 行，最后一行 `0x4B8860` 的 `+0x18 == 0`
作终止符。

遍历循环在 `0x404494`（`_start` 之后的初始化函数，`0x4042AC` 起）：

```asm
0x404494  adrp x23,#0x4b8000
0x404498  add  x0,x23,#0x338        ; x0 = 0x4B8338
0x40449c  mov  x19,x0
0x4044a0  ldr  x0,[x0,#0x18]        ; 路径指针，0 则终止
0x4044a4  cbz  x0,#0x4044d4
0x4044a8  ldr  x1,[x19,#0x20]       ; 槽 A（可选）
0x4044b4  blr  x1
0x4044b8  ldr  x1,[x19,#0x28]       ; 槽 B（可选）
0x4044c4  blr  x1
0x4044c8  add  x19,x19,#0x58        ; 下一行
0x4044cc  ldr  x0,[x19,#0x18]
0x4044d0  cbnz x0,#0x4044a8
```

第二轮循环（`0x4044F0`）用 `+0x30` / `+0x38`，第三轮（`0x404590`）用
`+0x40` / `+0x48` / `+0x50`。

### 15 条通道

| # | unix socket 路径 | +0x20 | +0x28 | +0x30 | +0x38 | +0x40 | +0x48 | +0x50 |
|---:|---|---|---|---|---|---|---|---|
| 0 | `psm_cgi` | `0x457960` | – | – | `0x457508` | `0x457860` | `0x4573A8` | `0x4572D0` |
| 1 | `psm_inside` | `0x457960` | – | – | – | `0x4577C8` | `0x457208` | – |
| 2 | `psm_lvdp` | `0x457960` | – | – | `0x457508` | `0x4576E8` | **`0x456F98`** | `0x456ED0` |
| 3 | `psm_dlna` | `0x457960` | – | `0x4570E8` | `0x457508` | `0x4576E8` | **`0x456F98`** | `0x456ED0` |
| 4 | `psm_overnat` | `0x457960` | – | `0x4570E8` | `0x457508` | `0x4576E8` | **`0x456F98`** | `0x456ED0` |
| 5 | `nwa` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 6 | `nws_psm` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 7 | `psm_picmate` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 8 | `psm_ustream` | – | – | `0x4570E8` | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 9 | `psm_lldpd` | `0x457960` | – | `0x4570E8` | `0x457508` | `0x4576E8` | **`0x456F98`** | – |
| 10 | `ptpip` | `0x457960` | – | `0x4570E8` | `0x457508` | `0x4576E8` | **`0x456F98`** | `0x456ED0` |
| 11 | `psm_rtp` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 12 | `psm_rtsp` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 13 | `psm_rtmp` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |
| 14 | `psm_frameio` | – | `0x4575E0` | – | `0x457508` | – | **`0x456F98`** | `0x456ED0` |

每行另有 `+0x00 = 0xFFFFFFFF`、`+0x08` = 运行时 BSS 结构指针（如 `0x4E8FF8`）、
`+0x10` = 该通道线程数（`psm_cgi` 为 5，其余 1–3）。

### 结论：`0x456F98` 是「收消息」钩子，13/15 条通道都挂它

`+0x48` 槽在 15 行中有 **13 行**都是 `0x456F98`。它是统一的消息接收处理入口，
内部 `0x456FA4 ldr w3,[x0,#0x10]` 取子类型、`0x457038 bl 0x43FA08` 进分派。

因此 `start_json` 的触发条件（**O**）：

```
某个 IPC 客户端（以上 15 条 unix socket 中任意一条，除 psm_cgi / psm_inside
两个走不同钩子的）把 payload[0]==0x4B 的消息投给 psm
  -> +0x48 钩子 0x456F98
  -> 0x457038 bl 0x43FA08
  -> 0x43FED0 cmp w2,#0x4B 命中
  -> 0x43FEDC bl 0x46A1B8 -> 0x46A0B8
  -> payload[0x10]==2 -> 0x469FD0 -> system("/etc/init.d/lighttpd start_json")
```

`psm_lvdp` 这条通道也挂了 `0x456F98`，说明 **LVDP 进程可以把 `start_json`
指令送到 psm**。

### 仍未确认（U）

- 15 条通道各自能否被 Wi-Fi 侧触发。`psm_cgi` 由 `cam.fcgi`
  （`/tmp/unix_sockstream_psm_cgi`）驱动，但它的 `+0x48` 槽是 `0x4573A8` 而非
  `0x456F98`，走的是另一套分派（`0x43FA08` 的其他分支）。
- payload `[0]==0x4B` 且 `[0x10]==2` 的消息由哪个对端进程构造。

## R13.26 手机连接顺序（APK 证据，2026-12-06）

本节只记录 LUMIX Sync 2.0.17 APK 的静态证据，不把一次 HTTP 返回值解释成连接成功。
APK：`Panasonic+LUMIX+Sync_2.0.17_APKPure.apk`，SHA-256
`6986e22f92c9d7a468ee56e948a6e1960128989a8bd90013231b9a27ab10e377`。

### 已确认的 URL 基址

`B5.a` 的两个构造函数都执行：

```java
this.f731n = String.format("http://%s", str);
```

`u5.c` 枪举对象的 `f29278b` 是相机 IP；因此该版本 App 的 CGI 基址是
`http://<相机 IP>`，默认端口 80。`u5.c.e()` 只从 `f29280d` 取冒号后的字符串，
作为 `B5.a` 的第二个内部参数；它不会改变 `f731n` 的 HTTP 基址。

### `service.c.w()` 的请求顺序

`com.panasonic.jp.service.c.w(u5.c, boolean)` 的代码顺序是：

1. `new B5.a(cVar.f29278b, cVar.e())`；
2. `A(cVar)`；
3. 等待 200 ms；
4. 调用 `L("raw_img_send", "enable"/"disable", null)`；
5. `x()`：`GET /cam.cgi?mode=getinfo&type=capability`，要求解析状态 `ok`；
6. `v()`：`GET /cam.cgi?mode=getinfo&type=allmenu`，要求状态 `ok`；
7. `A()`：`GET /cam.cgi?mode=getinfo&type=curmenu`，要求返回对象；
8. 根据 `cVar.i()` 进入镜头信息分支，或调用 `F(null, 3, 10)`，即
   `GET /cam.cgi?mode=getstate`；
9. 初始化 DLNA，并返回 `ok`。

`A(cVar)` 不是 `/cam.cgi` 请求。它在 `cVar.f29283g.f()` 中查找
`ConnectionManager`，要求 `q5.g.a()` 以 `http` 开头，然后调用
`DlnaWrapper.d(...)` 创建事件订阅。当前脚本只把这个边界打印出来，没有伪造一个
未经 APK 证实的 CGI 请求。

配对和 HTTP 会话是前置步骤：`service.c.y()` 选择已发现的 `u5.c`，根据
`next.f29283g.i()` 选择 `Normal` 或 `Encrypt`，执行 `req_acc` 或 `req_acc_e`，
然后才调用 `q()` → `w()`。App 后续 HTTP 请求使用配对返回的第 5 字段作为
`X-SESSION_ID`；`err_busy` 才会按 App 逻辑重试。

### 可复现脚本

`lumix.py connect-sequence` 已按上述证据实现：

```text
python lumix.py connect-sequence --session-id TOKEN
```

默认是 dry-run，不联网、不发送 `req_acc_g`，只打印四个已确认的读取 URL。
执行读取流程时必须显式加 `--execute`：

```text
python lumix.py connect-sequence --execute --session-id TOKEN
```

只有明确需要重新配对时才加 `--pair --uuid UUID`；它才会发送
`req_acc_g` 与选定的 `req_acc`/`req_acc_e` 请求：

```text
python lumix.py connect-sequence --execute --pair \
  --uuid APP_UUID --name DEVICE_NAME --auth-mode encrypt
```

`raw_img_send` 是 App 中唯一已确认的设置请求。脚本默认跳过它；若要按 APK
请求发送，必须额外指定 `--raw-img-send enable` 或 `--raw-img-send disable`。
脚本不会猜测镜头分支，也不会把 `err_critical` 判定为密码结果。

### 当前证据边界

这条链已经明确了手机“如何发起连接”和每个 CGI 请求的顺序；它还没有证明
PC 仅凭一个 token 就能完成 App 的发现、UPnP 订阅和 DLNA 初始化。若脚本在
`capability` 前返回错误，应记录原始响应，再继续从 APK 的发现对象和会话头部查，
不能用该错误反推密码。

## R13.25 REST 面 404 的根因是配置未加载，不是鉴权失败（2026-12-06）

R13.21 把原因归结为「REST 面存在但未激活」，R13.24 定位了 `start_json` 的
触发钩子。本节把两件事合并成一条可验证的因果链，并**更正两处计数**：
路由不是 87 条，`psm` 侧的表也不是 87 项。

### 更正一：`lighttpd_json_ssl.conf` 有 52 条 fastcgi 路由，不是 87

按 `"<path>" =>` 精确提取，config 内共 57 条路径规则，其中 **52 条**带
`bin-path = /etc/www/cam.fcgi`（`bin-path` 出现 52 次，`fastcgi.server`
只有 1 个块，块内 52 项）。剩余 5 条不是 fastcgi：

| 路径 | 性质 |
|---|---|
| `/<root>/` | 静态目录 |
| `/server-status` | lighttpd mod_status |
| `/server-config` | lighttpd mod_status |
| `/buggy/` | 静态（调试残留） |
| `/asdhas/` | 静态（调试残留） |

### 更正二：`psm` 侧的路由表是 50 项

`.rodata` 基址 `0x4_4740F8`，stride `0x10`，**50 项**，`+0` 为路径字符串指针、
`+8` 为序号（`0x2`..`0x32`）：

| idx | 路径 | idx | 路径 | idx | 路径 |
|---:|---|---:|---|---:|---|
| 0 | `/media/gallery/current-sd` | 17 | `/preview/stop` | 34 | `/media/transfer/info` |
| 1 | `/media/gallery/count` | 18 | `/preview/pause` | 35 | `/media/transfer/notify` |
| 2 | `/media/gallery/info` | 19 | `/preview/resume` | 36 | `/flow/sdCard/status` |
| 3 | `/media/burst/info` | 20 | `/preview/seek` | 37 | `/flow/device/number` |
| 4 | `/media/gallery/thumbnail` | 21 | `/preview/get-preview-state` | 38 | `/flow/record/info` |
| 5 | `/media/image` | 22 | `/firmware/send-prepare` | 39 | `/flow/assist/setSwitch` |
| 6 | `/lut/info` | 23 | `/firmware/send` | 40 | `/flow/status/setValue` |
| 7 | `/lut/file` | 24 | `/firmware/abort-send` | 41 | `/flow/xml/start` |
| 8 | `/lut/send-prepare` | 25 | `/remote/get-setting` | 42 | `/flow/xml/control` |
| 9 | `/lut/send` | 26 | `/remote/set-setting` | 43 | `/flow/xml/send` |
| 10 | `/lut/abort-send` | 27 | `/remote/get-state` | 44 | `/flow/playback/ready` |
| 11 | `/lut/rename` | 28 | `/remote/camcmd` | 45 | `/flow/playback/start` |
| 12 | `/lut/delete` | 29 | `/remote/camctrl` | 46 | `/flow/playback/ctrl` |
| 13 | `/lut/rearrange` | 30 | `/remote/get-lvport` | 47 | `/flow/playback/position` |
| 14 | `/auto-transfer/get-content-info` | 31 | `/remote/start-stream` | 48 | `/frame/start-edit` |
| 15 | `/preview/scene-setting` | 32 | `/remote/stop-stream` | 49 | `/frame/ctrl-edit` |
| 16 | `/preview/start` | 33 | `/media/transfer/count` | | |

这张表**没有遍历循环**：全文件扫描 `adrp 0x474000 + add` 命中 0 次，也没有任何
qword 指向 `0x4740F8`。只有两个按序号取值的 getter：
`FUN_0x42BB80`（`add #0x9B8` → `0x4749B8`）与 `FUN_0x42BBD8`（`add #0x918` → `0x474918`）。
外部引用只有 `0x484208 → 0x474918`、`0x4842E8 → 0x474928`、`0x484328 → 0x4749B8` 三处。
即这些路径字符串是**按序号查表**用的字面量，不是 lighttpd 前缀匹配的副本。

### `start_json` 的完整触发链（O）

R13.24 只到「某进程投 `payload[0]==0x4B`」；本段补上事件语义。

```
0x456F98            IPC 收消息钩子（13/15 条通道的 +0x48 槽）
0x457038  bl 0x43FA08
0x43FED0  cmp w2,#0x4B        ; 消息类型
0x43FED4  b.ne 0x4404F4
0x43FEDC  bl 0x46A1B8
0x46A1C8  cmp w2,#0x4B        ; 二次确认
0x46A1D4  b 0x46A0B8
0x46A0D8  ldr w0,[x1,#0x10]   ; 子类型
0x46A0E0  b.eq 0x46A178       ; == 2
0x46A17C  bl 0x469FD0         ; start_json
0x469FEC  ldrb w20,[x19,#0x14] ; 是否先重启
0x469FF4  ldr  w0,[x19,#0x18]
0x469FF8  cmp  w0,#2
0x469FFC  b.eq 0x46A050       ; == 2 -> 0x41CD18(3)
0x46A000  bl   0x41CD18(1)    ; 否则记状态 1
0x46A024  bl   0x404110       ; sprintf(buf,"%s start_json","/etc/init.d/lighttpd")
0x46A02C  bl   0x403C60       ; system(buf)
```

`0x41CD18` 只做一件事：`str w0,[0x4B_4BA8C8]` —— 写 lighttpd 状态字。
`0x469FD0` 的两个字符串：`0x4A_4A1210 = "%s start_json"`、
`0x46D_46D508 = "/etc/init.d/lighttpd"`。

同一分派器的兄弟分支（子类型 → 函数）：

| `payload[0x10]` | 目标 | 行为 |
|---:|---|---|
| 1 | `0x469EE0` | `system("/etc/init.d/lighttpd start_ssl")` |
| 2 | `0x469FD0` | `system("/etc/init.d/lighttpd start_json")` |
| 3 | `0x469D20` | 重启前处理（先 `0x41CD08` 读状态，`1`/`3` 直接返回） |
| 其它 | `0x469280` | `system("/etc/init.d/lighttpd start")` |

### `0x9002` 的事件语义

`psm` 事件名表里 `0x9002` 查到的字符串是 **`NET_EVT_BKK_STATE_SND_PLAY`**
（`0x465F2C` → `0x49C_49C2F0`）。同族事件：

`NET_EVT_BKK_DISCONNECT`、`NET_EVT_BKK_STATE_SND_LIVEVIEW`、
`NET_EVT_BKK_STATE_SND_PLAY`、`NET_EVT_BKK_STATE_SND_DISCONNECT`、
`NET_EVT_BKK_RECEIVE_JPEG`、`NET_EVT_BKK_START_PLAYING_LIVEVIEW`、
`NET_EVT_BKK_STOP_PLAYING_LIVEVIEW`。

即 `start_json` 对应的是**「回放/取流开始」**这一状态跃迁，而不是「配对成功」或
「HTTP 登录成功」。

### 阴性证据：`0x9002` 没有任何 Linux 侧生产者

对 rootfs 内全部用户态二进制（`psm`、`nws`、`link`、`dlna`、`rtp`、`rtsp`、
`rtmp`、`frameio`、`ptpip`、`picm`、`lvdp`、`bt`、`btapp`、`linuxutil`、`uha`、
`usbd`）逐个扫描：

- 以 `u32` 小端出现的 `0x9002`：只有 `psm` 自己 1 处（文件偏移 `0x771F0`，
  属于事件名映射表，不是消息构造）；
- `NET_EVT_BKK_*` 字符串：只有 `psm` 含；
- `movz wN,#0x9002` 指令：只有 `psm` 的 `0x464C90`（事件名查表入口）。

`link` 里的 `movz w2,#0x4B`（`0x40AD6C`）是 `LinkWlanLib::setCountry` 的
ISO 国家码 `'K'`（`0x4B`），与消息类型无关。`dlna` 的 `movz w0,#0x4B`
（`0x48F7DC`、`0x48F800`）是 `nce_upnp_recv.c` 的收包日志调用，子类型分别是
`4` 和 `3`，没有 `2`。

### App 侧也从不下发 REST 路径（O）

LUMIX Sync 2.0.17 反编译（`B5.n.c`）是**唯一**的 URL 构造器，只有四个参数：

```java
String s = "/cam.cgi?";
if (mode   != null) s = "/cam.cgi?" + String.format("mode=%s",   mode);
if (type   != null) s = s + String.format("&type=%s",   type);
if (value  != null) s = s + String.format("&value=%s",  value);
if (value2 == null) return s;
return s + String.format("&value2=%s", value2);
```

APK 内 `/media/gallery/info`、`/remote/get-state`、`/flow/*`、`/preview/*`、
`/lut/*`、`/auth` 全部 **0 命中**。App 出现的 `mode` 只有：
`getinfo`、`getstate`、`getsetting`、`setsetting`、`camcmd`、`camctrl`、
`startstream`、`stopstream`、`accctrl`、`capture`、`focus`、`format`、
`poweroff`、`playback`、`rec`、`thumbnail`、`transfer`；**没有 `wirelesstwin`、
没有 `getlvsrcport`**。

### 结论（O）

REST 面 404 的根因是 **`lighttpd_json_ssl.conf` 未加载**，不是鉴权失败：

1. 默认 `lighttpd.conf` 只有 `/cam.cgi` 一条 fastcgi 路由，任何 `/lut/*`、
   `/remote/*`、`/media/*`、`/flow/*` 都会被 lighttpd 直接 404，请求根本
   到不了 `cam.fcgi`，更到不了 `psm`；
2. 加载 `lighttpd_json_ssl.conf` 的唯一入口是 `psm` 执行
   `/etc/init.d/lighttpd start_json`，而它由 `0x9002`
   （`NET_EVT_BKK_STATE_SND_PLAY`，「开始回放/取流」）触发；
3. `0x9002` 在 Linux 用户态无任何生产者，因此它只能由 RTOS 经 ICC 转发，
   或由 `psm` 自身状态机合成 —— 两者都要求真实取流已经发生；
4. 官方 App 从不请求这些 REST 路径，它只用 `/cam.cgi` 的四参数形式。

推论：**用 HTTP 手工探测永远看不到这些路由，除非先让相机真正进入取流状态**
（手机 App 连上并开始实时取景 / 回放）。配对成功、密码正确、token 携带正确，
这三件事都不足以把它们变活。

### 仍未解（U）

- `0x9002` 的生产者是 RTOS 侧哪个函数（需翻 `11_postboot5_r.bin` 的 ICC
  消息表）。
- 相机密码在 `cam.cgi` 上的真实承载格式。已实测 23 种标准载体（URL 参数 6 种、
  `Authorization` 头 12 种、`POST /auth` 5 种）全部返回 `err_critical`；
  `cam.fcgi` 的 `HTTP_AUTHORIZATION` 读取函数 `FUN_0x402A18` 只做
  `strlen <= 0x1F` 检查后 `FCGI_printf`，**无 Base64 / Digest 解码**，
  说明它期望的格式与标准 HTTP 认证不同。
- 配对得到的第 5 字段 token（实测 `B275BE7FB374ED7F`）不是 `cam.cgi`
  的凭据：`0x441190` 查的是会话表 `0x4E0774`，配对只写 MAC 三槽表
  `0x4B9748`，两处不连通。

## R13.27 BLE 广播名与 BLE→Wi-Fi 下发通道（APK + 固件，2026-12-06）

### 广播名的真实结构

`LH5.g.onScanResult(int, ScanResult)`（`/tmp/labx/com.panasonic.jp.lumixlab.apk`，
jadx 0.8.0，APK SHA-256 `6ba873110d201675a905f7dac39bcda3291674e7440a484d6d5bd1a78447115f`）
对广播名做**尾部两字节**解析：

```java
byte[] bytes = deviceName.getBytes();
int i15 = bytes.length - 2;              // 尾部两字节起点
byte b10 = bytes[bytes.length - 1];      // 机型索引
byte b11 = bytes[i15];                   // 分隔符，必须 0x0A
String strA = J0.a(b10);                 // 机型索引 -> platform code
if (10 != b11 || TextUtils.isEmpty(strA)) { return; }
...
String shown = deviceName.substring(0, i15);
```

| 位置 | 值 | 含义 |
|---|---|---|
| `[0 .. n-3]` | `S5M2X-3664C3` | 相机自报名，与 HTTP `req_acc_e` 的 `value2` 同源 |
| `[n-2]` | `0x0A` | 分隔符，硬编码 `10 != b11` 判定 |
| `[n-1]` | 机型索引 | `J0.<clinit>` 的 `I0.a` 字段 |

`J0.<clinit>` 的机型表（`Lcom/panasonic/jp/lumixlab/util/J0;`，`HashMap<Byte, I0>`）：

| idx | model | platform |
|---:|---|---|
| 1 | `DC-S9` | `MC8259` |
| 2 | `DC-GH7` | `MC5231` |
| 3 | `DC-S5M2` | `MC8223` |
| **4** | **`DC-S5M2X`** | **`MC8223X`** |
| 5 | `DC-G9M2` | `MC5229` |
| 6 | `DC-S1M2ES` | `MC8241` |
| 7 | `DC-S1M2` | `MC8243` |
| 8 | `DC-S1RM2` | `MC8244` |
| 9 | `DC-L10` | `DC3261` |
| 10 | `DC-S1M2NT` | `MC8266` |

所以 S5M2X 的广播名原始字节尾部应为 `0A 04`。这解释了 Android 蓝牙系统列表里
名字显示异常：末尾挂着换行符 + 一个不可打印字节，App 自己 `substring` 掉后才显示。

### 扫描结果为什么"连接了但列表空"

`onScanResult` 第一道闸门外加一次单向关闭：

```java
if (!LlcApplication.getContext().isAllowBleScanning()) { return; }
...
LlcApplication.getContext().setAllowBleScanning(false);   // 命中后关闭
```

命中分支不再自动恢复，只有失败分支才 `setAllowBleScanning(true)`。因此
"GATT 已连、列表为空"意味着连接成功路径走完而闸门未重开，不是设备被过滤掉。

### 扫描过滤器

`LH5.j.j()` 只按服务 UUID 过滤，不按名字：

```java
ScanFilter.Builder()
  .setServiceUuid(ParcelUuid.fromString("054ac620-3214-11e6-ac0d-0002a5d5c51b"))
```

`onScanResult` 额外要求厂商数据 key = `58`（`0x3A`）、长度 6 字节，
且首字节为 `0x00` 或 `0x03`（`0x03` 分支走 `h(jVar, ...)` 的另一条连接路径）。

### 相机侧 `bt` 的 UUID 家族

`/tmp/rfs0/usr/pvc/bin/bt`（121.5 KB，entry `0x401d30`）：

| VA | UUID | 代码引用 |
|---|---|---|
| `0x413350` | `054ac620-3214-21e6-ac0d-0002a5d5c51b` | **有**（`0x401fc0`/`0x406ddc`/`0x406f28`） |
| `0x4179d0` | `054ac620-3214-11e6-ac0d-0002a5d5c51b` | qword @ `0x42cd38` |
| `0x4179f8` | `1d74afe0-3214-11e6-8ab4-0002a5d5c51b` | qword @ `0x42cd50` |
| `0x417a20` | `34738720-3214-11e6-b66b-0002a5d5c51b` | qword @ `0x42cd68` |
| `0x417a48` | `5ae57260-3214-11e6-979e-0002a5d5c51b` | qword @ `0x42cd80` |
| `0x417a70` | `6b005f20-3214-11e6-a5ac-0002a5d5c51b` | qword @ `0x42cd98` |
| `0x417a98` | `054ac620-3214-11e6-0001-0002a5d5c51b` | qword @ `0x42cdb0` |
| `0x417ae8`…`0x417c50` | 10 个随机 4-4-4-4-12 UUID（特征值） | 指针表 `0x42cdc8`+ |

`11e6` 与 `21e6` 是同一前缀的两个变体：APK 只认 `11e6`，固件有代码引用的是 `21e6`。
两者同时在固件里，说明广播用哪一个是运行期按模式选的（U：选择点未定位）。

### BLE → Wi-Fi 下发通道（这是两条链的接点）

`bt` 的特征值名字表（VA `0x4139c0` 起，每项 8 字节指针）：

| 特征名 | VA | 语义 |
|---|---|---|
| `CMN_SSID` | `0x413e08` | 目标 AP SSID |
| `CMN_WIFI_PASSWORD` | `0x413e18` | 目标 AP 密码 |
| `CMN_WIFI_PASSWORD_APS` | `0x413e30` | AP 模式密码（APS = access point settings） |
| `WIFI_CONNECT_TYPE` | `0x413ed8` | 连接类型 |
| `WIFI_CONNECT_TYPE_RESULT` | `0x413ef0` | 连接结果回读 |
| `WIFI_SSID` | `0x413f10` | 当前 SSID |
| `WIFI_STATE` | `0x413f20` | Wi-Fi 状态 |
| `LCAPP_SET_WIFI_BAND` | — | 频段设置（LUMIX Lab） |
| `LCAPP_SET_WIFI_SECURITY` | — | 加密方式设置 |
| `LS_SSID` / `LS_AP_PASSWORD_APS` | `0x414218` / `0x414220` | LUMIX Sync 侧 SSID 与 AP 密码 |
| `IMG_IP_ADDRESS` | `0x413f70` | 相机上报自身 IP |

对应的写通路常量（同二进制）：

```
NET_DATA_BT_WRITE_MODE_WIFI_SSID
NET_DATA_BT_WRITE_MODE_WIFI_CONNECT_TYPE
NET_DATA_BT_WRITE_MODE_LS_SSID
NET_DATA_BT_WRITE_MODE_LS_AP_PASSWORD
NET_DATA_BT_WRITE_MODE_LS_SERVER_URL
NET_DATA_BT_WRITE_MODE_LCAPP_SET_WIFI_BAND
NET_DATA_BT_WRITE_MODE_LCAPP_SET_WIFI_SECURITY
NET_DATA_BT_WRITE_MODE_LCAPP_ACTION_MODE
NET_DATA_BT_WRITE_MODE_ACTION_MODE
NET_DATA_BT_WRITE_MODE_IMAGE_SET_SETTING
NET_DATA_BT_WRITE_MODE_TIME_INFO
NET_DATA_BT_WRITE_MODE_GEOTAG
```

以及事件名的值侧集合 `btevt_bt2net_value_*`（`wifi_connect_type`、`wifi_band`、
`wifi_security`、`ls_action`、`lcapp_action_mode`、`action_mode`、`time_info`、
`img_trans_set_setting`、`remote_control_act`、`gps_info`、`off_on`、
`one_level_setting`、`cloud_*`）。

**结论（O）**：BLE 是**控制面**，Wi-Fi 是**数据面**。手机通过 BLE 特征写入
SSID/密码/频段/安全方式，相机据此把 Wi-Fi 切到对应模式；SSID 与密码不进 BLE
广播，所以广播里看不到 Wi-Fi 凭据。

这与实机观察一致：BLE 连上后 App 显示"已连接"，但此时相机 Wi-Fi 还没起 AP，
80 端口自然打不开；要等 BLE 下发完 SSID/密码、相机切到 `WIFI_STATE` 就绪后，
`http://192.168.54.1` 才可用。

### 复现工具

`ble_scan.py`（仓库根目录，读只读扫描）：校验广播名尾部 `0x0A + 机型索引`、
厂商数据 key `0x3A` 与长度 6、服务 UUID 是否含 `054ac620-3214-11e6-ac0d-0002a5d5c51b`。
`--connect` 只枚举 GATT 服务与特征属性，不写入。

```bash
python ble_scan.py --install     # 一次性装 bleak
python ble_scan.py -t 20         # 扫描 20 秒并逐设备判定
python ble_scan.py -t 20 --connect
```

### 真机广播实测（2026-12-06，Windows `ble_scan.py`）

```
51:95:AB:A5:7E:56  rssi=-36  S5M2X-3664C3
raw name bytes : 53 35 4D 32 58 2D 33 36 36 34 43 33 0A 04   (14 B)
separator      : 0x0A OK
model code     : 4 (0x04) -> DC-S5M2X / MC8223X
mfg 0x3A       : 00 26 EF 33 79 7B   (6 B)
service uuids  : ['054ac620-3214-11e6-ac0d-0002a5d5c51b']
```

四条判定全部命中，`R13.27` 的名字布局从静态推断升为 **O 级真机确认**。

厂商数据 `0x3A` 六字节的用途（O，`onScanResult` 的 `z14 == false` 分支）：

```java
byte[] bArr3 = new byte[4];
System.arraycopy(bArr, 2, bArr3, 0, 4);          // bArr[2..5] = EF 33 79 7B
if (bArr3.equals(I5.d.b(getPtpCameraPublicBTAddress()))) { ... }
```

- `bArr[0]` = `0x00` 或 `0x03`，选择连接分支（`0x03` 走另一条 `h(...)` 路径）；
- `bArr[1]` = `0x26`，本次实测值，语义未定位（U）；
- `bArr[2..5]` = 相机 BT 公网地址的一部分，用于与手机侧记录的地址比对认机。

### GATT 枚举在 Windows 侧未返回服务（U）

同一次运行 `--connect` 后打印 `connected: True` 但服务列表为空。可能原因（未验证）：
WinRT 对未绑定设备不做完整服务发现、相机在手机 App 占用时限制 GATT、或 bleak 版本行为差异。
`ble_scan.py` 已加入 `get_services()` / `client.services` 双路径回退与 3 s 重试；
用 `-a <地址>` 可跳过扫描直接连，便于单独复测。

### R13.27.1 GATT 全表：12 个服务，UUID 与固件记录一一对应（2026-12-06）

真机 `ble_scan.py -a ... --dump` 枚举到 **12 个服务**，与 `bt` 二进制 `.data` 中的 12 条
service 记录**数量与 UUID 完全一致**（无缺无多）。每条记录布局：`+0` service UUID 指针、
`+0x0C` 特征数、`+0x10` 特征表指针；特征表 stride `0x18`：`+0` UUID 指针、`+8` properties、
`+0xC` max len、`+0x14` 事件名索引（指向 `0x4139C0` 名字表）。

properties 位：`0x02`=READ、`0x08`=WRITE、`0x10`=NOTIFY、`0x20`=INDICATE。

#### 服务 1：`054ac620-3214-11e6-ac0d-0002a5d5c51b`（主控制，9 特征）

| UUID | props | 事件名 |
|---|---|---|
| `03e23a31-a54c-40fa-a668-de9acdc910bb` | READ | `NET_EVT_BT_STOP_CONNECT` |
| `bb5d2a8c-5d3b-43ad-bfc3-470cad55c1ca` | WRITE | `UNKNOWN` |
| `7b61774f-efb4-44c6-a66d-c69e3b384c4a` | WRITE | `NET_EVT_TYPE_REQUEST` |
| `e182ec40-3213-11e6-ab07-0002a5d5c51b` | WRITE | `NET_EVT_TYPE_NOTIFYEXIT` |
| `e182ec41-3213-11e6-ab07-0002a5d5c51b` | NOTIFY | `CMN_INITIAL_INFORM` |
| `e182ec42-3213-11e6-ab07-0002a5d5c51b` | NOTIFY | `CMN_CLIENT_DLNA_UUID` |
| `e206a5c0-3214-11e6-afe4-0002a5d5c51b` | READ | `CMN_CLIENT_DLNA_UUID_APS` |
| `c97cf1a5-3c03-4290-8c1b-9e74b9500f54` | READ | `CMN_CLIENT_FRIENDRY_NAME_APS` |
| `e182ec43-3213-11e6-ab07-0002a5d5c51b` | NOTIFY | `CMN_CAMERA_STATUS` |

真机读 `03e23a31` 得 `52 79 00 3A`（4 B）。

#### 服务 2：`34738720-3214-11e6-b66b-0002a5d5c51b` —— **Wi-Fi 凭据就在这里**

| UUID | props | len | 事件名 |
|---|---|---|---|
| `ead55e60-3216-11e6-a42e-0002a5d5c51b` | WRITE | 16 | **`CMN_SSID`** |
| `4cf487c0-32a7-11e6-a50d-0002a5d5c51b` | NOTIFY | 17 | **`CMN_WIFI_PASSWORD`** |

#### 服务 3：`5ae57260-3214-11e6-979e-0002a5d5c51b`

| UUID | props | len | 事件名 |
|---|---|---|---|
| `0d6f1880-3217-11e6-a4cb-0002a5d5c51b` | WRITE | 16 | **`CMN_WIFI_PASSWORD_APS`** |
| `18345be1-3217-11e6-b56c-0002a5d5c51b` | NOTIFY | 17 | `CMN_REQUEST_ACTION_NOTIFICATION` |
| `18345be0-3217-11e6-b56c-0002a5d5c51b` | WRITE | 16 | `CMN_MAC_ADDR` |

#### 服务 4：`1d74afe0-3214-11e6-8ab4-0002a5d5c51b`

| UUID | props | 事件名 |
|---|---|---|
| `daff1bc0-3216-11e6-91c8-0002a5d5c51b` | WRITE | `CMN_ACTION_MODE_RESULT` |
| `37701b80-32a7-11e6-bb83-0002a5d5c51b` | NOTIFY | `CMN_CONNECTION_TEST_PHASE` |

#### 服务 5：`6b005f20-3214-11e6-a5ac-0002a5d5c51b`

| UUID | props | 事件名 |
|---|---|---|
| `48669da0-3217-11e6-b08d-0002a5d5c51b` | NOTIFY | `GPS_ACTION_NOTIFICATION` |
| `da989c59-2c9c-44a4-9cf0-0fd005a8973f` | NOTIFY | `TIME_INFORMATION` |
| `e1392720-3215-11e6-a035-0002a5d5c51b` | READ | `TIME_ACTION_NOTIFICATION` |
| `96c82c33-e3b4-4e80-9327-15364827d281` | WRITE | `CAMSETTING_MAKER` |
| `a31a7a87-9c47-4da1-a740-853bb603c511` | NOTIFY | `CAMSETTING_MODEL` |
| `c37c7e8d-f484-49c8-acd3-edd2607e5094` | READ | `FACT_READ_TEST` |

#### 服务 6：`054ac620-3214-11e6-0001-0002a5d5c51b`（云端）

`054ac621`/`054ac622`/`054ac623` 均 READ，对应 `CLOUD_STOP_CONDITION`、`CLOUD_SEND_DATA_SIZE`、`CLOUD_GEOTAG_OMIT`。

#### 服务 7：`7be5faae-475b-11e7-a919-92ebcb67fe33`

`7be5fd56` WRITE = `CLOUD_SENDING_NUMBER_INFO`；`7be5fe6e` NOTIFY = `CAMSETTING_CONNECTION`。

#### 服务 8：`a2e506df-0af2-4e06-a538-c70d42ec73f7`（LUMIX Sync 专段，11 特征）

`31257262`R `FACT_WRITE_TEST`、`56819e6e`R `FACT_TEST_RESULT`、`b611ace0`W `REMOTE_CTRL_ACT`、
`8aa7f657`W `REMOTE_CTRL_ACT_RESULT`、`550d3642`R `IMG_SET_SETTING`、`2c8225fa`R `IMG_SET_SETTING_RESULT`、
`ab43993f`R `IMG_GET_SETTING`、`f052836b`W `LS_CAM_INFO`、`60d5527b`W `LS_GET_QUALITY`、
`721e4ef1`W `LS_SET_QUALITY`、`d009f95f`N `LS_SERVER_URL`。

#### 服务 9：`1fe71b85-8344-4e6a-bf1a-ac7acdb3f8af`（最大，49 特征）

含 Wi-Fi 与 LUMIX Lab 全段：`7644371c`W `LS_CURRENT_SSID`、`6c875728`N `LS_SSID`、
`52f8c131`N `LS_AP_PASSWORD_APS`、`30185b4a`N `LS_ACTION`、`d6bbd828`R `LS_RESULT`、
`ca1b02cb`N `LCAPP_CAM_WIFI_STATE`、`c289b6a4`W `LCAPP_ACTION_MODE`、`39a02c41`W `LCAPP_ACTION_MODE_RESULT`、
`f665a6cb`R `LCAPP_SD_SLOT`、`e1e91dde`W `LCAPP_CAM_FW_VER`、`1be8a9e3`R `LCAPP_LENS`、
`36f99090`W `LCAPP_LENS_FW_VER`、`56e01cb5`R `LCAPP_CAM_OPERATION`、
`0b29969b`N `LCAPP_READ_WIFI_BAND`、`72ef8930`W **`LCAPP_SET_WIFI_BAND`**、
`e3285094`N `LCAPP_CAM_DESTINATION`。

#### 服务 10：`c45be1ff-0fbb-4371-8504-388a677d3f9b`（17 特征）

`e9bfd033`N `LCAPP_FINGERPRINT`、`7afc0b33`W **`LCAPP_SET_WIFI_SECURITY`**、
`93df901e`W `LS_CURRENT_SSID`、`52a10a01`N `LCAPP_REMOTE_CTRL_ACT_RESULT`、
`f0bb880b`W `LCAPP_CAM_FW_VER`、`84d38fa4`W `LCAPP_LENS_FW_VER`、`32a3e835`R `LCAPP_SD_SLOT`。

#### 服务 11：`2d706c31-b224-4e95-8e09-9154f0299ab2`（FLOW 段，11 特征）

`b574512c`W `FLOW_CLIENT_APP_INFO`、`81051134`W `LCAPP_FUNCTION_LEVEL`、
`7ea88137`W `LAB_IMG_TRANS_NOTIFY`、`2d4c0286`W `LAB_IMG_TRANS_ACTION`、
`37e627ae`W `LAB_LS_ACTION_RESULT`、`e4105b30`N **`FLOW_CAM_WIFI_STATE`**。

#### 服务 12：`054ac620-3214-21e6-ac0d-0002a5d5c51b`（固件里唯一有代码引用的 `21e6` 变体）

| UUID | props | 事件名 |
|---|---|---|
| `00000001-3215-11e7-ac0d-0002a5d5c51b` | READ | `CLOUD_STOP_REASON` |
| `00000002-3215-11e7-ac0d-0002a5d5c51b` | WRITE | `CLOUD_INTERRUPT` |
| `00000003-3215-11e7-ac0d-0002a5d5c51b` | READ\|WRITE | `CLOUD_CONNECT_SSID_BLOCK` |

### BLE → Wi-Fi 的确切请求路径（O）

手机要让相机连上指定 Wi-Fi AP，写的是服务 2 的两个特征：

```
write ead55e60-3216-11e6-a42e-0002a5d5c51b  <- SSID        (CMN_SSID)
write 4cf487c0-32a7-11e6-a50d-0002a5d5c51b  <- 密码        (CMN_WIFI_PASSWORD)
write 0d6f1880-3217-11e6-a4cb-0002a5d5c51b  <- AP 模式密码  (CMN_WIFI_PASSWORD_APS)
write 72ef8930-887b-47b2-bab0-a2cbbd657300  <- 频段        (LCAPP_SET_WIFI_BAND)
write 7afc0b33-e1c0-4e6d-8d33-ee3708dc4d61  <- 加密方式    (LCAPP_SET_WIFI_SECURITY)
notify ca1b02cb-0cdd-42fb-aba4-a4212e019ffb <- Wi-Fi 状态  (LCAPP_CAM_WIFI_STATE)
notify e4105b30-928d-4619-853a-06e0bd2b3f7a <- FLOW 侧状态 (FLOW_CAM_WIFI_STATE)
```

写特征的 `max len` 全部是 16 B，notify 是 17 B（1 B 事件 + 16 B 数据），
即**单次写入最多 16 字节**——SSID/密码超过 16 B 需分包，这与 `CMN_CLIENT_FRIENDRY_NAME`
等字段的分块模式一致。

时序（由特征职责推出，非实测）：BLE 连上 → 写 SSID/密码/频段/加密 →
相机起 Wi-Fi 并 `FLOW_CAM_WIFI_STATE` 回报就绪 → 手机转向 `http://<相机 IP>` 走
`accctrl` 配对 → 之后才是 REST/cam.cgi。**BLE 阶段 80 端口必然还没开。**

### 与实测的偏差说明

- 真机 `--dump` 在读到服务 1 的 `e206a5c0` 时返回 `GATT Protocol Error 0x80`，
  随后链路断开，后续 READ 全部 `Not connected`。这是相机对未授权 READ 的主动拒绝，
  不是脚本问题；`ble_scan.py` 已改为断链后自动重连再继续。
- 相机 BLE 地址会变（首测 `51:95:AB:A5:7E:56`，再测 `6C:B2:37:8E:E8:B7`），
  脚本按名字布局回退匹配，不依赖地址。

### R13.27.2 事件名全表 0x00–0x69 与 notify 分组（O，静态）

`bt` 名字表 `0x4139C0` 共 106 项（index `0x00`–`0x69`），完整读出：

| 段 | index | 归属 |
|---|---|---|
| 通用事件 | `0x00`–`0x06` | `NET_EVT_BT_STOP_CONNECT`、`NET_EVT_BT_NOTIFY_BARCODE`、`UNKNOWN`、`NET_EVT_BT_DETECT_UNAUTHORIZED_ACCESS`、`NET_EVT_TYPE_REQUEST`、`NET_EVT_TYPE_REPLY`、`NET_EVT_TYPE_NOTIFYEXIT` |
| 公共控制 | `0x07`–`0x14` | `CMN_INITIAL_INFORM`、`CMN_CLIENT_DLNA_UUID(_APS)`、`CMN_CLIENT_FRIENDRY_NAME(_APS)`、`CMN_CAMERA_STATUS`、`CMN_ACTION_MODE(_RESULT)`、`CMN_CONNECTION_TEST_PHASE`、`CMN_SSID`、`CMN_WIFI_PASSWORD`、`CMN_WIFI_PASSWORD_APS`、`CMN_REQUEST_ACTION_NOTIFICATION`、`CMN_MAC_ADDR` |
| GPS / 时间 / Wi-Fi | `0x15`–`0x1C` | `GPS_INFORMATION`、`GPS_ACTION_NOTIFICATION`、`TIME_INFORMATION`、`TIME_ACTION_NOTIFICATION`、`WIFI_CONNECT_TYPE(_RESULT)`、`WIFI_SSID`、`WIFI_STATE` |
| 图片传输 | `0x1D`–`0x1F` | `IMG_TRANSFER_NOTIFICATION`、`IMG_IP_ADDRESS_NOTIFICATION`、`IMG_IP_ADDRESS` |
| Picmate | `0x20`–`0x27` | `PICM_ID`、`PICM_PASSWORD`、`PICM_ACCESS_NUMBER`、`PICM_DAC` 及 `_APS` 四件套 |
| 云 | `0x28`–`0x2E` | `CLOUD_STOP_CONDITION`、`CLOUD_SEND_DATA_SIZE`、`CLOUD_GEOTAG_OMIT`、`CLOUD_STOP_REASON`、`CLOUD_INTERRUPT`、`CLOUD_CONNECT_SSID_BLOCK`、`CLOUD_SENDING_NUMBER_INFO` |
| 相机设定 | `0x2F`–`0x34` | `CAMSETTING_CONNECTION`、`CAMSETTING_MAKER`、`CAMSETTING_MODEL`、`FACT_READ_TEST`、`FACT_WRITE_TEST`、`FACT_TEST_RESULT` |
| 遥控 / 图片设定 | `0x35`–`0x39` | `REMOTE_CTRL_ACT(_RESULT)`、`IMG_SET_SETTING(_RESULT)`、`IMG_GET_SETTING` |
| LUMIX Sync | `0x3A`–`0x44` | `LS_CAM_INFO`、`LS_GET_QUALITY`、`LS_SET_QUALITY`、`LS_SERVER_URL`、`LS_SSID_BLOCK`、`LS_CONNECT_SSID_BLOCK`、`LS_CURRENT_SSID`、`LS_SSID`、`LS_AP_PASSWORD_APS`、`LS_ACTION`、`LS_RESULT` |
| LUMIX Lab | `0x45`–`0x59` | `LCAPP_CAM_WIFI_STATE`、`LCAPP_CLIENT_APP_INFO`、`LCAPP_ACTION_MODE(_RESULT)`、`LCAPP_AUTO_TRANS_MODE/NOTIFY`、`LCAPP_SD_SLOT`、`LCAPP_SD_REMOVED`、`LCAPP_GPS_ACTION_NOTIFY`、`LCAPP_GPS_SETTING`、`LCAPP_TIME_INFOMATION`（原文拼写）、`LCAPP_TIME_ACTION_NOTIFY`、`LCAPP_CAM_FW_VER`、`UNKNOWN`、`LCAPP_LENS`、`LCAPP_LENS_FW_VER`、`UNKNOWN`、`LCAPP_CAM_OPERATION`、`LCAPP_READ_WIFI_BAND`、`LCAPP_SET_WIFI_BAND`、`LCAPP_CAM_DESTINATION` |
| Lab 指纹 / 安全 | `0x5A`–`0x60` | `LCAPP_FINGERPRINT`、`LCAPP_SET_WIFI_SECURITY`、`LCAPP_REMOTE_CTRL_ACT_RESULT`、`LCAPP_FUNCTION_LEVEL`、`LAB_IMG_TRANS_NOTIFY`、`LAB_IMG_TRANS_ACTION`、`LAB_LS_ACTION_RESULT` |
| Flow | `0x61`–`0x63` | `FLOW_CAM_WIFI_STATE`、`FLOW_CLIENT_APP_INFO`、`FLOW_ACTION_MODE_RESULT` |
| DJI 兼容 | `0x64`–`0x69` | `DJI_ACTION_MODE`、`DJI_APERTURE`、`DJI_SHUTTER_SPEED`、`DJI_ISO`、`DJI_RECORDING_STATUS`、`DJI_CLIENT_APP_INFO` |

`0x52`、`0x55` 两项在名字表里字面就是 `UNKNOWN`；`0x02` 同样是 `UNKNOWN`，
但它在服务 1/9/10/11 中都是第一个 WRITE 特征（16 B），是请求帧入口而非独立语义。

#### notify / indicate 特征共 25 个（去重 UUID）

服务 1：`e182ec41` `CMN_INITIAL_INFORM`、`e182ec42` `CMN_CLIENT_DLNA_UUID`、
`e182ec43` `CMN_CAMERA_STATUS`

服务 2：`4cf487c0` `CMN_WIFI_PASSWORD`

服务 3：`18345be1` `CMN_REQUEST_ACTION_NOTIFICATION`

服务 4：`37701b80` `CMN_CONNECTION_TEST_PHASE`

服务 5：`48669da0` `GPS_ACTION_NOTIFICATION`、`da989c59` `TIME_INFORMATION`、
`a31a7a87` `CAMSETTING_MODEL`

服务 7：`7be5fe6e` `CAMSETTING_CONNECTION`

服务 8：`d009f95f` `LS_SERVER_URL`

服务 9：`dcba3a74` `LS_SSID_BLOCK`、`6c875728` `LS_SSID`、
`52f8c131` `LS_AP_PASSWORD_APS`、`30185b4a` `LS_ACTION`、`ca1b02cb` `LCAPP_CAM_WIFI_STATE`、
`437e6512` `LCAPP_CLIENT_APP_INFO`、`289270d6` `LCAPP_AUTO_TRANS_MODE`、
`16726c35` `LCAPP_TIME_INFOMATION`、`21bd7079` `UNKNOWN(0x55)`、
`0b29969b` `LCAPP_READ_WIFI_BAND`、`e3285094` `LCAPP_CAM_DESTINATION`

服务 10：`e9bfd033` `LCAPP_FINGERPRINT`、`52a10a01` `LCAPP_REMOTE_CTRL_ACT_RESULT`

服务 11：`e4105b30` `FLOW_CAM_WIFI_STATE`

#### 长度约束（O，来自特征记录 `+0xC`）

- 所有 WRITE 特征 `max len = 16`
- 所有 NOTIFY 特征 `max len = 17`
- `03e23a31`（服务 1 的 READ）、`e206a5c0`、`c97cf1a5` 等 READ 特征 `max len = 1`

即 notify 帧是 **1 B 事件码 + 16 B 数据**，write 帧是 **纯 16 B 数据**（无事件码）。
这解释了为何同一事件既可能是 WRITE 又可能是 NOTIFY：写入时事件码由特征 UUID 隐含，
推送时事件码要显式带上。

#### 订阅实测：链路可以建立但相机不主动推送（O）

真机 2026-12-06：`--notify` 成功订阅 **19 个** notify 特征（6 个被相机以
`INVALID_HANDLE` 拒绝），监听 30 秒，**收到 0 个数据包**。
说明 NOTIFY 通道是"响应式"的——必须先用 WRITE 发请求，相机才回 notify；
仅仅订阅不会得到任何主动状态广播。

同期 `--dump` 实测：43 个 READ 特征中，读第一个就被相机以
`GATT Protocol Error 0x80` 拒绝并断开链路，后续读全部失败。这说明 READ 权限
不是按 GATT 属性字声明的，而是相机在 ATT 层按连接状态动态判定。

### R13.27.3 BLE 写白名单：`0x80` 的确切来源（静态 + 实测，2026-12-06）

早期实测 `ble_scan.py --probe-write` 对 7 个 WRITE 特征发零帧，全部返回
`GATT Protocol Error 0x80` 并断链。根因已定位到固件里的一个**事件码白名单函数**。

#### 白名单函数 `0x406B70`（O）

```asm
0x406b70  cmp  w0, #0x3f
0x406b74  b.eq 0x406ba0        ; -> return 1
0x406b78  b.ls 0x406b98
0x406b7c  cmp  w0, #0x5b
0x406b80  b.eq 0x406ba0        ; -> return 1
0x406b84  cmp  w0, #0x62
0x406b88  b.eq 0x406ba0        ; -> return 1
0x406b8c  mov  w0, #0          ; -> return 0
0x406b90  ret
0x406b98  cmp  w0, #4
0x406b9c  b.hi 0x406b8c        ; >4 -> return 0
0x406ba0  mov  w0, #1
0x406ba4  ret
```

允许写入的事件码只有 **`0x00`–`0x04`、`0x3F`、`0x5B`、`0x62`**，其余一律返回 0。
四个调用点：`0x4093A0`、`0x40B1EC`、`0x40BD28`、`0x40C4B4`（`0x40C4B4` 是尾调用 `b 0x406b70`）。

#### 拒绝分支做了什么（O）

写路径 `0x40AE98` 在 `0x40B1EC` 调白名单，返回 0 时走 `0x40B1F8`：

```asm
0x40b1f8  bl   0x402d10
0x40b204  adrp x0, #0x416000
0x40b208  add  x0, x0, #0xf00       ; 0x416F00 = "BT:%08u [%s] Auth not complete"
0x40b20c  bl   0x401ae0            ; 日志
0x40b210  ldr  w0, [x29, #0x6c]
0x40b214  mov  w1, #1
0x40b218  strb w1, [x21, #0x2a9]   ; 置断开标志
0x40b21c  bl   0x4046c8            ; 投消息 0x10014 -> 拆链
0x40b220  b    0x40afe0            ; 返回 2
```

即：**事件码不在白名单 → 记 `Auth not complete` → 主动断开链路**。客户端看到的就是 ATT `0x80` + 链路消失。

`0x4046C8` 的内部：`mov w0, #0x1014; movk w0, #1, lsl #16` = 消息码 **`0x00010014`**，
`mov w1, #0; mov w2, #0; mov w3, #0`，然后 `bl 0x406a88`（消息分配）→ `bl 0x4027b0`（投递）。

同类判定在 NUS 型入口 `0x409398` 也有一份（`0x408FA0 cbz w0, 0x409398`，
`0x4093A0 bl 0x406b70`，失败后 `0x4093DC strb w1, [x3, #0x2a9]` + `0x4093E0 bl 0x4046c8` + 返回 2）。
`0x2A9` 字节是"写被拒/需断开"标志，`0x2AA` 是"已授权"标志。

#### 白名单与实际 WRITE 特征的交集（O）

12 个 GATT 服务共 11 个 WRITE 特征带 `+0x08` 属性，其中**落在白名单内的只有 8 个**：

| UUID | 事件码 | 事件名 | 在白名单 |
|---|---|---:|---|
| `bb5d2a8c-5d3b-43ad-bfc3-470cad55c1ca` | `0x02` | `UNKNOWN` | ✔ |
| `7b61774f-efb4-44c6-a66d-c69e3b384c4a` | `0x04` | `NET_EVT_TYPE_REQUEST` | ✔ |
| `bff12e7f-5944-4eb6-a90f-48d8786157ea` | `0x02` | `UNKNOWN` | ✔ |
| `05a797b6-9c2f-4d18-99a7-fa61a3880bfe` | `0x04` | `NET_EVT_TYPE_REQUEST` | ✔ |
| `590c62be-4cf4-46bd-ab2e-9952806a7241` | `0x02` | `UNKNOWN` | ✔ |
| `b0e6a62d-cbf4-4598-be0d-5039acdd3279` | `0x04` | `NET_EVT_TYPE_REQUEST` | ✔ |
| `debf4e9b-535f-453a-a9e3-0c37beba40b7` | `0x02` | `UNKNOWN` | ✔ |
| `19cecebe-6830-4ed9-8b4c-e32030fd3fe3` | `0x04` | `NET_EVT_TYPE_REQUEST` | ✔ |
| `ed8b1352-5aa7-4155-b7c9-521292dd1932` | `0x3F` | `LS_CONNECT_SSID_BLOCK` | ✔（业务阻断） |
| `7afc0b33-e1c0-4e6d-8d33-ee3708dc4d61` | `0x5B` | `LCAPP_SET_WIFI_SECURITY` | ✔（业务阻断） |
| `b574512c-d67a-4d74-9de9-78a0db3d93d3` | `0x62` | `FLOW_CLIENT_APP_INFO` | ✔（业务阻断） |

**上一轮 probe 的 7 个目标全部不在白名单**：`LCAPP_CAM_FW_VER`(0x51)、`LCAPP_LENS_FW_VER`(0x54)、
`LS_CAM_INFO`(0x3A)、`LS_GET_QUALITY`(0x3B)、`CAMSETTING_MAKER`(0x30)、`CMN_MAC_ADDR`(0x14)，
以及唯一可读的 `NET_EVT_BT_STOP_CONNECT`(0x00)。所以那次探测是**必然全拒**，不能作为"写通道关闭"的证据。

#### 修正后的实测（2026-12-06，`ble_scan.py --probe-write`）

`ble_scan.py` 已改为从静态表生成目标、写前自检白名单，并加"连续两次被拒即停"保护。

| 操作 | 结果 |
|---|---|
| `write bb5d2a8c` 16 B 零帧 | **接受**，3 s 内无 notify |
| `write bb5d2a8c` 10 B 零帧（单发，另一次会话） | **接受**，链路保持 24 s 稳定 |
| `write 7b61774f` 16 B 零帧 | **接受**，无 notify |
| `write 7b61774f` 10 B 零帧 | 链路在后续写入时断开 |

结论：**白名单事件码写入不再触发 `0x80`**，`0x80` 已确认不是 payload 问题。但**订阅的 19 个 NOTIFY 特征始终零回包**，
即使写入被接受。说明写白名单只是第一道闸，**业务响应还依赖 `0x2AA` 授权字节为真**（见 `0x408F90`/`0x40B044`：
`ldrb w0,[x3,#0x2aa]; cmp w1,#4; cset w1,eq; orr w0,w0,w1; cbz w0,<拒绝>`）。

`0x2AA` 的置位点在 `0x4096F0`、`0x409C08`、`0x40A558`、`0x40A588`，四处都在
`0x408E74` / `0x409C9C` 两个函数内，且都在 `bl 0x403068` 之前。`0x403068` 是
**拿到连接句柄后的一次性初始化**：`bl 0x402d10`（取日志时间）→ 两次 `bl 0x401ae0`（打日志，
行号 `0x370`/`0x373`）→ `mov w0, #0x1005; movk w0, #1, lsl #16`（消息码 `0x00011005`）→
`bl 0x406a88`（分配）→ `str x0, [0x42DEF0]`；后续 `str w1,[x2,#0x10]` 存事件号，`bl 0x4027b0` 投递。
即 **`0x2AA` 由"向相机申请授权"这一步置位，该步的消息码是 `0x00011005`**，触发条件与 App 侧的
连接建立流程绑定（U：尚未定位谁发这条消息、以及它的前置条件）。

#### 脚本侧结论

- `ble_scan.py` 的 `WRITE_EVENT_WHITELIST` / `WRITE_EVENT_BY_UUID` / `PROBE_TARGETS` 已按上述静态表重建，
  写前同时校验白名单、业务阻断词与 GATT 属性。
- 复现：`python ble_scan.py -t 15 --probe-write --write-wait 3`。
  需要**手机 App 完全断开且蓝牙关闭**，否则相机只接受一个 central。
- 断言边界：**白名单只解决 `0x80`，不解决零回包。** 零回包的根因是 `0x2AA` 未置位，
  而置位依赖 `0x00011005` 消息，尚未定位其生产者（U）。
