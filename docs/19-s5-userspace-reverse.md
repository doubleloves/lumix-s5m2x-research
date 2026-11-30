# 19 — S5 userspace: what the previous generation gave us (and what it did not)

*The S5's complete Linux user-space was extracted and read this day — `cam.fcgi`, `psm`, `ptpip`, lighttpd,
the init scripts, the menu XML. The point was never to port binaries across generations; it was to establish
what **does** transfer. Two results: the S5 has **no service-mode USB daemon at all**, so the S5M2X `0x2370`
implementation is a generational architecture change and cannot be recovered from S5; but S5 hands over
**protocol constants** (28 modes, 236 types, 16 service events, the factory TCP protocol) and one **hard
pre-auth overflow** in `ptpip` that is worth remembering.*

---

## 1. What was available

The S5 (MC801) update package contains two squashfs images, both extracted completely:

| Image | Size | Inodes | Files | Role |
|---|---:|---:|---:|---|
| `rootfs1` (stage-1) | 3,145,728 B | 555 | 488 | `/etc`, `/dev`, `/sbin/init`, bash and a minimal tool set, `nwa` |
| `rootfs2` (application) | 10,485,760 B | 437 | 371 | real `/bin`, `/lib`, `/usr/pvc/*`, lighttpd; mounted on `/mnt/rfs2` |

* squashfs 4.0, **LZO** compression, 128 KiB blocks; the last directory metadata block is **LZO with a
  dictionary** and standard `unsquashfs` fails on it — the extraction needed a custom decoder with a 32 KiB
  history prefix. `[code-proven]`
* 859 files scanned, **413 ELF binaries, all ARM32 EABI5 soft-float**; kernel 3.18.18.
* `init` is **sysvinit**, and only four `S??` scripts actually run at boot (`S02-mount`, `S03-modules`,
  `S10-ifup`, `S20urandom`). Everything else — lighttpd, network, Wi-Fi, USB — is started by a running process,
  not by the boot sequence.
* The user-space "master switch" is `nwa`, which mounts `rfs2`, starts `net`, and brings up Wi-Fi and
  lighttpd. `psm` (the `cam.cgi` command processor) is started from somewhere in that chain that could not be
  resolved statically.

Key binaries:

| Binary | Size | Role |
|---|---:|---|
| `psm` | 475,844 B | `cam.cgi` command processor: mode/type dispatch, settings, factory threads |
| `ptpip` | 44,712 B | PTP/IP gateway on **15740**, forked by `psm` on demand, not a boot service |
| `cam.fcgi` | 10,616 B | FastCGI front end: HTTP → 488-byte message → `/tmp/unix_sockstream_psm_cgi` |
| `link` | — | Wi-Fi state machine (wpa_cli/wifitest), including a factory test AP |
| `nws` | — | network helper; maps `/dev/mem` |

---

## 2. The negative that matters: no service-mode USB daemon

This is the result that closes a direction. The S5 has **no Linux-side implementation of the service-mode USB
personality**:

| Check | Result |
|---|---|
| Strings `2370` / `2382` / `2834` / `2372` in the 859-file string corpus | **0 hits in business binaries** (only a numeric table in `tc`) |
| `configfs` / `f_fs` / `functionfs` / `usb_gadget` / `UDC` in business binaries | **0 hits** (only the unused `usbgadget` shell script and `strace`'s syscall-name table) |
| `usbd` — the daemon `/etc/init.d/usbdevstart` wants to start | **does not exist in either image** |
| `dfs` — the daemon `mediastart` wants to start | **does not exist** |
| Any binary referencing `/etc/init.d/usbgadget` | **0** |
| PID constant location | only the default `0x2372` in the `usbgadget` script |

`[code-proven]` — this is a full-tree enumeration (555 + 437 inodes), not a sample.

**Conclusion: on S5 the USB device side (including service mode) belongs to the RTOS.** Linux is a client of
the RTOS notification layer (`ipcufs`, IPCU/ICSM shared memory). On S5M2X it is the opposite: `0x2370` is a
Linux **configfs + FunctionFS** gadget, and the `/dev/snrtos*` nodes are disabled in the product DTS. That is
a **generational architecture migration**, not a version difference — and it is why S5 cannot supply the
`0x2370` daemon's code. `[code-proven]` for the S5 side, `[code-proven]` + `[inferred]` for the contrast with
S5M2X ([10](10-ipc-surface.md), [11](11-service-mode.md)).

### 2.1 What S5 does offer on USB

An **unused** `usbgadget` script that documents Panasonic's configfs conventions: VID `0x04DA`, default PID
`0x2372`, `bcdUSB 0x0200`, `bcdDevice 0x0100`, gadget directory `/sys/kernel/config/usb_gadget/g1`,
`dwc3` + `libcomposite`, a `create_ffs()` branch that mounts FunctionFS on `/tmp/$InterfaceName` and loads
`usb_mem.ko`, `MaxPowerSS = 8`, and a debugfs `testmode` write. It has **no caller** and PID `0x2372` was never
enabled on S5, so it is a platform template. It still tells you what naming and descriptor conventions the
S5M2X gadget probably reuses — which is a lead for locating the 0x2370 daemon's configfs paths, not a
replacement for it.

---

## 3. What S5 did hand over: protocol constants

The code does not port; the vocabulary does. These are the assets worth taking:

| Asset | Size / count | Why it matters |
|---|---|---|
| `mode=` table | **28 modes** | 11 are absent from the public S5M2X list: `facteth`, `getprogress`, `playcmd`, `editcmd`, `speak`, `getlvsrcport`, `delcmd`, `wirelesstwin`, `exclusion`, `anmastcmd`, `set_thumb_prefetch_info` |
| `type=` table | **236 entries**, 237-slot loop | a **shared namespace** across `getinfo`/`getsetting`/`setsetting`/`camctrl`/`playcmd`/`speak`/`accctrl`; the same name means different things per mode |
| `NET_EVT_SERVICE_MENU_*` events | **16** | the service-menu action vocabulary, RTOS → Linux |
| Factory TCP protocol | 3 ports, 8-byte frames, 5 commands | [18](18-facteth-and-port-scan.md) |
| cam.cgi ↔ psm message | **488 bytes** (`0x1E8`) | fixed request/response structure, three reply types (inline / shared memory / file) |
| `senddata` upload cap | **61,460 bytes** (`0xF014`) | matches the S5M2X value observed independently — strong evidence of a shared code lineage |
| Error-string table | ~30 `err_*` | `err_battery`, `err_reject`, `err_fw_same`, `err_fw_old`, `err_lens_error`, `err_busy` — **identical** to the S5M2X strings |

The 16 service-menu events:

```
NET_EVT_SERVICE_MENU_EXE_FACTORY_SETTING      NET_EVT_SERVICE_MENU_STANDBY
NET_EVT_SERVICE_MENU_GET_MODEL_INFO_LIST      NET_EVT_SERVICE_MENU_ASSERT_RESET
NET_EVT_SERVICE_MENU_BACKUP_ADJUSTMENT        NET_EVT_SERVICE_MENU_GET_HISTORY
NET_EVT_SERVICE_MENU_DEVICE_TEST              NET_EVT_SERVICE_MENU_BACKUP_HISTORY
NET_EVT_SERVICE_MENU_EXE_CAMERA_ADJUST        NET_EVT_SERVICE_MENU_SET_MODEL_INFO
NET_EVT_SERVICE_MENU_SET_LAST_WATERPROOF_DATE NET_EVT_SERVICE_MENU_SET_BACKUP_FILE_NAME
NET_EVT_SERVICE_MENU_GET_BACKUP_FILE_NAME     NET_EVT_SERVICE_MENU_RESTORE_ADJUSTMENT
NET_EVT_SERVICE_MENU_GET_VERSION_INFO         NET_EVT_SERVICE_MENU_UPDATE_STATUS_CAMERA_ADJUST
```

Two of those are directly testable persistence indicators if a service channel is ever found:
`SET_LAST_WATERPROOF_TEST_DATE` writes a persistent date, and `GET_HISTORY` reads one. The others are the
factory actions the service menu performs — **read them, do not send them**.

Also transferred: the service gate itself, `/tmp/NETUTIL_Config_ServiceMode` (ASCII `"1"`), written by
`NETUTIL_SetConfigServiceModeEnable()` and consumed by the lighttpd init script. On S5 the service-mode
lighttpd config is **not shipped**, so the gate can be set but its consumer is gone — the same
"implementation retained, entry point removed" pattern that keeps recurring.

---

## 4. The `ptpip` pre-auth overflow (15740)

This is the hardest network-side memory-corruption candidate in the project, and it is entirely pre-auth.

### 4.1 Mechanism

`ptpip` is a 44,712-byte ARM32 ELF that `psm` forks and `exec`s on demand (`PsmEvt_PtpipFunction`, event
type 0 = start, type 1 = `kill(9)`); it is **not** a boot service. It listens on TCP **15740** and speaks
PTP/IP. Its Init Command Request handler (type 1, function `0x16DC8`) does this:

```
recv(fd, ctx->buf + 8,  16)                  ; GUID
len = packet_length                          ; client-controlled u32
recv(fd, ctx->buf + 0x18, len - 0x1C)        ; ◄ no upper bound
recv(fd, ctx->buf + 0x68, 4)                 ; version
```

`ctx->buf` is a **220-byte BSS buffer at `0x29414`** (`0x29414`–`0x294EF`, between `gSessionNum` and
`u_ptpip_reconnect_flag`). The name goes to `+0x18`, leaving **196 bytes**. The version field is then read at
`+0x68` — the designer assumed a name of `0x68 − 0x18 = 80` bytes, and **nothing enforces that assumption**.

| Quantity | Value |
|---|---|
| Safe name length | 196 bytes |
| Overflow threshold | `packet_length − 0x1C > 196` ⇒ **`packet_length > 224` (`0xE0`)** |
| With `length = 0x1000` | 4,068 bytes written |
| With `length = 0x10000` | 65,508 bytes written |

It is a **single packet, before any session, password or GUID check**. There is no stack canary (the target is
BSS) and the payload is arbitrary bytes, not a string. Overwritten globals in order:
`u_ptpip_reconnect_flag`, `semidPtpipStatus` (a SysV semaphore ID), the mutexes, `gPtpBaseInfo`, `gcComBuf`,
`gPtpipConMng`, `grComBuf`, up to the end of `.bss`. `[code-proven]` for the overrun and layout;
`[inferred]` for exploitability (no control-flow analysis was done).

The same unbounded pattern exists for the type-0 and type-3 handlers; type 6 (Operation Request) is bounded.

### 4.2 Reachability warnings

* **15740 does not listen in Wi-Fi AP mode.** The S5M2X port scan returned timeout/closed; the S5 code shows
  `ptpip` is started by an event, most likely **Tether or wired-LAN** scenarios. So the trigger requires the
  camera to be in the right mode, not just on the network.
* **The addresses are S5's.** S5M2X is aarch64/4.19 with a different `ptpip`; the buffer offset, the 220-byte
  size and the threshold are not guaranteed. What transfers is the *design bug* — `packet_length − 0x1C` used
  as a length with no cap.
* **Never test it with `length = 0x1000` first.** It is a guaranteed crash at best. A standard-length Init
  packet is the safe way to establish whether 15740 is listening at all.

---

## 5. S5's dangerous interfaces (context, not targets)

Recorded because they explain the generation's trust model; **none of them is an S5M2X finding**.

| Interface | Detail | Level |
|---|---|---|
| Serial console | `root::10933:0:99999:7:::` — **empty root password**; `getty` on `ttyAMA`; `pam_unix nullok`; no `securetty` | physical root shell |
| lighttpd on :80 | document root `/etc/www`, **no auth, no TLS, runs as root** | remote surface |
| `nws` | maps `/dev/mem`, runs `pkill`/`modprobe -r` | local privilege |
| `link` factory AP | `startRadioLawConnectAp`: `ssid "test_ap_movie"`, `key_mgmt NONE`, then `ifconfig wlan0 192.168.0.2` | open AP if triggered |
| `strace` present | 376 KB binary left in the retail image | debugging aid |
| No telnet/ssh/gdbserver | remote shell surface is zero | — |

The `.rodata` even keeps a commented-out lighttpd alias to `/root/` with a Shift-JIS note ("for debugging,
delete later"), and a commented `alias.url += ( "/root/" => "/")`. The entry was removed; the code around it
was not.

---

## 6. Two misreadings corrected

| Claim | Verdict | Evidence |
|---|---|---|
| `sh>%s` in `psm` is a command-injection sink | **false** | the only call site formats a **fixed** `"/etc/init.d/lighttpd start"` / `"… stop"`; `sh>%s` is a log prefix, not a command template |
| `NFS_mount` / `NFS_read` / `NFS_write` are cam.cgi modes | **false** | they are `libnfs` import symbols and internal `PsmCmd_NFS_*` wrappers reached by an RTOS event; the mode table has no `nfs` entry |

A third item is a **live-but-unreachable** finding, not a misreading: `cam.fcgi` contains a Host/Referer
validation function with `sprintf("http://%s:%s/", SERVER_NAME, SERVER_PORT)` into a **132-byte stack buffer**
and no length check — a header-driven stack overflow. In the S5 build **the function has no caller and no
pointer reference** (dead code). Whether S5M2X reconnected it is a one-packet test (send a 300-byte `Host:`),
and it is listed as an open direction in [20](20-remaining-directions.md).

---

## 7. Lessons that changed how the rest of the project was done

1. **"Which OS parses my bytes?" comes before "is there a bug?"** The SD exFAT overflow was real and
   unreachable because ThreadX, not Linux, owns the card ([13 §1](13-negative-results.md)). The S5/S5M2X USB
   split is the same lesson one layer up.
2. **Retail firmware removes entry points, not implementations.** `usbd`, `dfs`, `mfgdevstart`,
   `lighttpd_servicemode.conf` are all referenced and all absent. Look for the orphan that still has a
   caller — that is where the surface is.
3. **Protocol constants transfer; addresses do not.** The 28/236 tables and the 488-byte message are reusable;
   `0x16DC8`, `0x29414` and the S5 port numbers are not.
4. **A same-family reference implementation beats a fuzz corpus.** The S5 binary answered in an afternoon
   questions the S5M2X black box had resisted for days — which modes exist, what a factory service looks like,
   where the `X-LIGHTTPD-send-file` chain comes from.
5. **The most valuable S5 result was a negative**: "the `0x2370` code is not here" redirected effort back to
   the S5M2X kernel and FunctionFS path, which is where the answers actually are.

---

## 8. Links

* USB architecture contrast: [10 — IPC surface](10-ipc-surface.md), [11 — Service mode](11-service-mode.md)
* The factory service this generation exposes: [18 — `facteth` and the port scan](18-facteth-and-port-scan.md)
* The Wi-Fi control protocol both generations share: [08 — Wi-Fi cam.cgi](08-wifi-camcgi.md)
* The current state of the network-side candidates: [20 — Remaining directions](20-remaining-directions.md)
