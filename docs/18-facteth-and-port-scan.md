# 18 — `facteth`, the factory test service, and the port scan

*`mode=facteth` is the only mode in the S5 `psm` binary that raises internal event `0x42`, the factory
Ethernet test. The offline reverse ([code-proven]) says it starts an **unauthenticated TCP service on 5325**
and a UDP pair on 5326/5327, with fixed 8-byte command frames. On a retail S5M2X, in ordinary Wi-Fi AP mode,
the live test says **nothing starts**: `err_param`, ports closed, no outbound connection. This document
records both halves — the protocol, so it does not have to be reversed twice, and the negative result, so it
is not mistaken for a live path.*

---

## 1. What `facteth` is

In the S5 (MC801) `psm` — a 475,844-byte ARM32 ELF, the command processor behind `cam.cgi` — the mode table
has 28 entries. `facteth` is id `0x1C`, and its handler is the **only place in the whole binary that
produces event code `0x42`**:

```
GET /cam.cgi?mode=facteth
  → cam.fcgi (FastCGI) → 488-byte message → psm
  → PsmEvt_CgiRequest (0x37414), mode dispatch table 0x3759C, id 0x1C
  → PsmCmd_FactEther (0x17BA0)
      payload = the 0x1E8 request context
      event   = 0x42                      (mov r1,#0x42 @0x17BCC)
      callback= 0x17AA8                   (writes the HTTP result)
  → PsmReq_EvtpackSend (0x44808) → /tmp/unix_sockstream_psm_inside
  → psmmain
  → back in psm: dispatcher 0x3AA60 → 0x42D08
  → PsmEvt_ElcTestFunction (0x42D0C)
      event 0x3A → PsmCmdFact_UdpTestClient (0x19258) → pthread_create(0x190C4)
      event 0x3B → PsmCmdFact_UdpTestServer (0x1877C) → pthread_create(0x18014)
      event 0x3C → pthread_create(0x42900)  (raw socket / file read path, not analysed)
```

**The one unproven hop** is psmmain's `0x42 → 0x3A/0x3B/0x3C` translation. The `psmmain` implementation is
not in the extracted rootfs (the file is a 0-byte placeholder), so the evidence is: `facteth` is the only
producer of `0x42`, the factory subsystem is complete, and the request carries the **client IP string** —
exactly what the `0x3A` client branch needs. That is a strong chain, not a closed one. `[code-proven]` for
everything inside `psm`; `[inferred]` for the psmmain hop.

> Addresses are S5 (ARM32, Linux 3.18.18). They do **not** transfer to S5M2X (aarch64, 4.19). The protocol
> and the constants do — see [19](19-s5-userspace-reverse.md).

---

## 2. The service it would start

### 2.1 Ports

| Role | Port | Evidence |
|---|---|---|
| TCP control listener, `0.0.0.0` | **5325** (`0x14CD`) | `movw r3,#0xcd14` → `sin_port` @0x1809C; `bind` @0x180BC; `listen(fd, 5)` @0x180D4 |
| UDP local bind, server role | **5327** (`0x14CF`) | `movw r3,#0xcf14` @0x18148; `bind` @0x18160 |
| UDP peer, server role | **5326** (`0x14CE`) | `movw r3,#0xce14` @0x1817C |
| TCP peer, client role | 5325 | `connect` @0x18A30, up to 30 retries |
| UDP local bind, client role | 5326 | `bind` @0x189E8 |
| UDP peer, client role | 5327 | `sendto` @0x18970 |

`SO_REUSEADDR` is set, backlog is 5, and accepted sockets get `SO_LINGER {1,0}` (close with RST). None of
5325/5326/5327 is in Panasonic's official reserved-port list (80, 15740, 60606, 1900).

### 2.2 Frame formats

**TCP command/response — fixed 8 bytes:**

| Byte | Field |
|---|---|
| 0 | command |
| 1 | parameter 1 |
| 2 | parameter 2 |
| 3 | parameter 3 |
| 4–7 | zero (reserved) |

**UDP test packet — fixed 4 bytes:** the sequence number repeated four times (`seq = 5` → `05 05 05 05`).

### 2.3 Command dispatch (server role)

| cmd | Action | Reply |
|---|---|---|
| `0x01` | send 100 × 4-byte UDP packets to the client's 5326, 10 ms apart | TCP `0x02` |
| `0x03` | reply `0x04` first, then send 100 UDP packets | TCP `0x05` |
| `0x06` | record RSSI low/high thresholds, wait for cmd 7 | — |
| `0x07` | record packet count/threshold, wait for cmd 8 | — |
| `0x08` | UDP `select`/`recv` statistics (RSSI test) | TCP `0x09` |
| other | print `Tcp Cmd Recv : cmd = 0x%X`, close | — |

The whole thread is `socket ×2, setsockopt ×2, bind ×2, listen, accept, select, sendto, recv, usleep,
pthread_create`. **No `system`, no `popen`, no `fopen`/`write`, no flash or ioctl access, no authentication.**
It is a throughput/RSSI test service, not a command-execution backdoor. The danger it represents is
**exposure**, not capability: an undocumented, unauthenticated network service on a camera.

---

## 3. The live test: retail mode, Wi-Fi AP

Conditions: S5M2X V2.7, camera AP `192.168.54.1`, PC `192.168.54.10`, a valid `X-SESSION_ID` from the normal
`accctrl` handshake, read-only GETs plus **one** minimal POST.

### 3.1 Requests and responses

| Request | Response | Time | Reading |
|---|---|---|---|
| `GET /cam.cgi?mode=facteth` (no body) | HTTP 200, `<result>err_param</result>` | 21 ms | parameter error, the same code as "unknown mode" |
| `POST /cam.cgi?mode=facteth` + `<?xml …?><facteth></facteth>` | HTTP 200, `<result>err_critical</result>` | 757 ms | handler-level failure, and it invalidated the session |

`err_param` cannot distinguish "mode does not exist" from "mode gated". `err_critical` after the POST looked
like a `cam.fcgi` content-type failure rather than the factory handler executing, so the POST was not
repeated (one attempt only).

### 3.2 Ports before and after

| Port | Before | After | Verdict |
|---|---|---|---|
| 80/TCP | open (lighttpd) | open | control |
| 60606/TCP | open (UPnP ddd) | open | control |
| **5325/TCP** | closed (refused, 2.1 s) | **closed** | never opened |
| 5326/TCP | closed (refused) | closed | never opened |
| 5327/TCP | aborted (10053) | closed | never opened |
| 15740/TCP | timeout | closed | not listening in AP mode |
| 5326/UDP | no response | no response | inconclusive — Windows sends no ICMP |
| 5327/UDP | no response | no response | inconclusive |

### 3.3 Outbound check

A PC listener on TCP 5325 + UDP 5326 ran for **300 s** across the trigger: **0 accepts, 0 UDP packets**.
The PC firewall was confirmed open for the listener, so this is not a filtering artefact.

**Result: no form of the factory thread started — neither the client (camera connects out) nor the server
(camera listens).** `[observed]`

### 3.4 Why, most likely

The S5 rootfs provides the gate: `/tmp/NETUTIL_Config_ServiceMode`, an ASCII `"1"` file written by
`NETUTIL_SetConfigServiceModeEnable()` and read by the lighttpd init script and by factory paths. In retail
mode the file is not set (and the service-mode lighttpd config it selects is not even shipped). The most
likely explanation is that the `0x42` handler checks the same flag; the alternative is that the retail S5M2X
firmware removed the entry point. **Distinguishing the two requires entering service mode**, which was not
done in this test. `[inferred]`

---

## 4. The `X-LIGHTTPD-send-file` chain is real

The same session produced a positive structural result, independent of `facteth`.

```
GET /cam.cgi?mode=getinfo&type=allmenu
  → HTTP 200, 96 ms, Content-Type: text/xml, body = 455,470 bytes
  → <menuset model="S5M2X" version="2.0" date="20240930"> …
```

455 KB cannot travel through the 488-byte `cam.fcgi ↔ psm` message. It comes back through the **file-return
path**: `psm` answers with reply type 3 and a path, `cam.fcgi` emits `X-LIGHTTPD-send-file: <path>`, and
lighttpd (running as root, `allow-x-send-file = "enable"`) opens and sends the file. The client never sees
the header — lighttpd consumes it — which is exactly what the 455 KB body indicates.

The S5 reference implementation makes the mechanism explicit:

```
PsmCmd_GetinfoAllmenu (0x19660)
  reply type = 3
  strcpy(path, "/etc/menuxml/MC801_allmenu.xml")     ← compiled-in, model-selected from 11 files
```

So the chain **"session → psm → lighttpd sends an arbitrary rootfs file as root"** exists and is exercised
on every `allmenu` request. The only question is whether the **path** is ever influenced by a request
parameter. In the S5 code it is not: the model chooses one of 11 constant paths, and `type` is an exact-match
enum.

---

## 5. Path traversal: negative

| Request | Result |
|---|---|
| `getinfo&type=allmenu` | 200, 455,470 B — the fixed menu file |
| `getinfo&type=curmenu` | 200, 65,635 B — inline XML, not a file |
| `getinfo&type=lens` | 200, 114 B — comma-separated lens data |
| `getinfo&type=camsetting` | **connection reset after 4.1 s** |
| `getinfo&type=maininfo` | 200, `err_param` |
| `getinfo&type=connectioninfo` | **remote disconnect after 4.6 s** |
| `GET /../../../../etc/passwd` (direct to lighttpd) | 404 |
| `GET /%2e%2e/%2e%2e/%2e%2e/etc/passwd` | 404 |
| `GET /etc/passwd` | 404 |

**No `root:x:0:0`, no `/etc/shadow`, no file content.** `[observed]`

The traversal payload list (14 variants of `type=`, `value=`, `file=`, `path=`, `name=`) was **not completed**:
after the two `getinfo` types reset the connection the camera dropped its AP, and the test was stopped. That
is the one incomplete item in this document; the mechanism analysis, however, already says the path is a
model constant and `type` is exact-match, so the missing variants are unlikely to change the verdict.

**Unexplained anomaly:** `camsetting` and `connectioninfo` reliably reset the connection (4.1 s and 4.6 s).
That is not the `err_*` failure mode of a normal handler. It could be a longer processing path, a shared-memory
size mismatch, or a `cam.fcgi`/`psm` crash-reconnect. **Not explained; do not re-probe blind.** The session
and the camera recovered with a fresh handshake.

---

## 6. Side effects and recovery

| Effect | Detail |
|---|---|
| Session invalidated by the POST | `getstate` returned `err_critical`; a fresh `accctrl` handshake restored `ok` |
| Camera mode changed | `cammode` went `rec` → `play`; possibly the camera's own idle transition, but it followed the POST |
| AP dropped twice | once after the baseline scan, once after the `camsetting`/`connectioninfo` resets — both after ~5 min without camera-side input, consistent with auto power-off, not with the requests |
| Settings written | none |
| Firmware touched | none |
| Recovery | re-handshake; no reboot was required for this test |

No camera-side state was modified. The factory service was never started, so there was no port left open to
close.

---

## 7. Verdict and what would change it

**Retail S5M2X, Wi-Fi AP mode: `facteth` is inert.** No listener, no outbound connection, `err_param` only.

The result is bounded, and the boundary is worth stating precisely:

* **Gate not removed.** Service mode (`PLAY` + `AF-ON`) was not entered, so a service-mode check in the
  `0x42` handler would explain the negative. Retrying with `/tmp/NETUTIL_Config_ServiceMode = "1"` is the
  single experiment that would decide it.
* **Binary not the same.** The protocol was reversed from S5's 32-bit `psm`; S5M2X's `psm` is a different
  binary. The mode may be gone, renamed, or on a different port.
* **UDP is inconclusive.** Only TCP gives a clean "closed" on Windows; the UDP ports were never confirmed
  either way, though nothing was listening as far as the trigger behaviour goes.
* **Path traversal is closed for `allmenu`.** The send-file chain is real but its path is a constant; the
  remaining variants were not run.

If a future test does open 5325, the protocol above is the map: 8-byte frames, `cmd` in byte 0, `0x01`/`0x03`
for the UDP throughput test, `0x06`–`0x08` for RSSI. **Do not send those frames to a camera you do not own**;
and even on your own, note that the TCP protocol has **no stop command** — only an internal `0x3B` event joins
the thread, so a reboot is the only clean shutdown available from the outside.

---

## 8. Links

* The offline reverse in full: the S5 `psm` analysis summarised in [19 §4](19-s5-userspace-reverse.md)
* Service-mode gate and the `/tmp/NETUTIL_Config_ServiceMode` flag: [11](11-service-mode.md)
* The Wi-Fi control protocol this rides on: [08](08-wifi-camcgi.md)
* Why negative results are kept: [13](13-negative-results.md)
* What is still open on the network side: [20](20-remaining-directions.md)
