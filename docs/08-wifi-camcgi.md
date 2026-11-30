# 08 鈥?Wi-Fi control channel: `cam.cgi`

*The camera's HTTP control protocol, as used by LUMIX Sync. Documented here because it exposes a much
larger settings surface than PTP does 鈥?including recording formats the official spec does not list.*

---

## 1. Discovery

```
SSDP   UDP 239.255.255.250:1900
       ST  urn:schemas-upnp-org:device:MediaServer:1
  ->   http://<camera-ip>:60606/Lumix/Server0/ddd
```

The device description carries the useful flags:

| Field | Example | Meaning |
|---|---|---|
| `friendlyName` | `S5M2X-XXXXXX` | name + last 6 of something |
| `X_CamCapability` | `00000001` | bit 0 set 鈫?**encrypted pairing handshake required** |
| `X_PTPPortNo` | `15740` | PTP/IP port (not used in this work) |
| `X_AdditionalFunction` | `CPRemoteView` | remote-view capability |

Connection setup on the camera: `Wi-Fi 鈫?New connection 鈫?Remote shooting 鈫?Via network`, camera and PC on
the same AP. `[observed]`

---

## 2. Pairing

The handshake is a two-step challenge, then a session header on every request.

```
1. GET /cam.cgi?mode=accctrl&type=req_acc_g
   -> ok,<8 hex chars>                        (nonce)

2. GET /cam.cgi?mode=accctrl&type=req_acc_e
        &value=<hex(device UDN without "uuid:")>
        &value2=<hex(device name)>
   first time:  ok_under_research,<name>,remote,open     (camera shows a confirmation dialog)
   after allow: ok,<name>,remote,open,<SESSION_ID>

3. every subsequent request:
   X-SESSION_ID: <SESSION_ID>

4. keepalive: mode=getstate every 1鈥? s; otherwise the session expires and returns err_critical
```

Notes:

* The variant that works is "hex-encoded UDN + hex-encoded name". A hash-based variant exists in the app
  but is not needed.
* The camera remembers the UUID: the first connection requires a physical confirmation on the rear screen;
  later connections from the same UUID pass in about a second.
* If the screen shows `ok_under_research鈥, the session is not usable until someone presses "allow"; the
  request times out after ~120 s.

`[observed]`

---

## 3. Endpoints that matter

All under `/cam.cgi?`:

| Purpose | Request |
|---|---|
| state / keepalive | `mode=getstate` |
| capability blob (~6.5 KB) | `mode=getinfo&type=capability` |
| full menu dictionary (~455 KB) | `mode=getinfo&type=allmenu` |
| current menu state (~1016 items) | `mode=getinfo&type=curmenu` |
| lens info | `mode=getinfo&type=lens` |
| read a setting | `mode=getsetting&type=<cmd_type>` 鈫?`<settingvalue type="value">鈥 |
| write a setting | `mode=setsetting&type=<cmd_type>&value=<value>` |
| dual-parameter write | `鈥?value=<a>&value2=<b>` |
| shooting/playback mode | `mode=camcmd&value=recmode` / `playmode` |

---

## 4. The menu dictionary

`allmenu` is the single most useful artefact: **1140 menu items, 1053 of them writable, across 53
`cmd_type`s**.

| `cmd_type` | Items | | `cmd_type` | Items |
|---|---:|---|---|---:|
| `videoquality` | 382 (191 unique values) | | `recmode` | 28 |
| `photostyle` | 96 | | `bracket_exposure_step` | 18 |
| `drivemode` | 64 | | `aspectratio` | 12 |
| `sensitivity_db` | 55 | | `af_auto_parts` | 12 |
| `iso` | 50 | | `slow_quick` | 11 |
| `pictsize` | 46 | | `lightmetering`, `afmode` | 8 each |
| `shtrspeed_angle` | 44 | | `quality` | 5 |
| `whitebalance` | 32 | | `videoformat` | 4 |
| `exposure` | 31 | | 30+ others | 鈥?|
| `videoquality_filter` | 29 | | | |

Values are human-readable names, e.g.
`prores_30p_1939mbps_5_8k_17_9_422_hq`, `mov_30p_400mbps_4k_10bit`.

The 191 unique `videoquality` values break down as MOV 122, ProRes 42, MP4 13, MP4 Lite 2, HDMI 12 鈥?a
cross-model superset. What the camera actually *offers* is the intersection with the current body state,
visible in `curmenu` (`enable="yes|no"`).

---

## 5. Hidden recording formats

The official specification lists MOV / MP4 / MP4 Lite / ProRes. The camera's `videoformat` menu has seven
entries:

| Family | Menu enabled | Writable | Available qualities | Note |
|---|---|---|---:|---|
| `mov` | yes | 鉁?| 56 | 鈮?600 Mbps without an SSD |
| `prores` | yes | 鉁?| 6 | FHD only (422 HQ / 422 脳 24/30/60p) |
| `mp4` | yes | 鉁?| 34 | includes mp4ed/mp4hevc variants in the menu |
| `mp4lite` | yes | 鉁?| 1 | 3.8K 30p 50 Mbps |
| **`mp4ed`** | yes | 鉁?| **23** | **not in the spec**: 100鈥?00 Mbps 10-bit, FHD/4K/C4K |
| **`avchd`** | no | 鉁?(accepted) | 1 | **not in the spec**: 60i 17 Mbps |
| `mp4hevc` | no | 鈿狅笍 `ok` then ignored | 鈥?| present in the menu, no effect |

This is direct evidence of a firmware capability surface that the product documentation and the companion
app do not expose. It is also a reminder that `ok` from `setsetting` does not mean the value was applied 鈥?always read back.

`[observed]`

---

## 6. Media thresholds are not feature locks

Requests that exceed the current medium are answered `ok` and then **silently downgraded or ignored**:

| Request | Response | Read-back |
|---|---|---|
| `videoquality=mov_60p_800mbps_4k_422_10bit` | ok | `mov_30p_150mbps_4k_420_10bit` |
| `videoquality=prores_30p_1939mbps_5_8k_17_9_422_hq` | ok | unchanged |
| `videoformat=mp4hevc` | ok | unchanged |

800 Mbps MOV and non-FHD ProRes require an external SSD; the S5M2X has one USB-C port, so those modes
cannot be combined with USB tethering. Confirmed independently by `curmenu` marking them
`enable="no"`. `[observed]`

---

## 7. The menu filter (a second write primitive)

`videoquality_filter` is dual-parameter and write-only (no `getsetting`):

```
mode=setsetting&type=videoquality_filter&value=<filter>&value2=<choice>
```

| filter | choices |
|---|---|
| `framerate` | all / 120p / 60p / 48p / 30p / 24p / 50p / 25p / 100p / c48p / c24p |
| `pictsize` | all / 6k / 6k_17_9 / 5_9k / 5_8k_17_9 / a4k / c4k / 4k / fhd |
| `compression` | all / 422_10i / 422_10l / 420_10l / 422_hq / 422 |
| `proxy` | all / enable / disable |

Measured effect (MOV baseline: 56 available qualities): `framerate=60p` 鈫?12, `pictsize=c4k` 鈫?15,
`compression=422_10l` 鈫?15, `proxy=enable` 鈫?36. **No filter ever increases the set** 鈥?this is menu
visibility, not a feature unlock. All filters were restored to `all` and the menu returned to exactly 56
items. `[observed]`

---

## 8. Security assessment

* The service is a small HTTP server, almost certainly C, reachable on the local network after pairing.
  Pairing requires one physical confirmation, after which the UUID is remembered indefinitely 鈥?the
  screenshot-free path from "same LAN" to "authenticated session" is short.
* The request grammar is string-based (`mode=`, `type=`, `value=`), with values up to 455 KB in responses.
  This is a prime fuzzing target: malformed `cmd_type`, over-long `value`, duplicate parameters, and
  boundary `value2` cases. **Fuzzed on 2026-11-30:** 1,560 requests across 5 modes 脳 12 types 脳 26 payloads
  produced 1,200 `ok`, 120 脳 HTTP 431, 240 脳 HTTP 400, and **zero** 5xx / `err_*` / timeouts; the session
  survived throughout ([13 搂3](13-negative-results.md)).
* Earlier ad-hoc malformed requests produced an error string or a dropped session (`err_critical`),
  recoverable by re-handshaking; the systematic campaign produced neither. No memory corruption was
  observed in either case.
* Hidden formats (`mp4ed`, `avchd`) suggest dead code paths in the recording stack 鈥?another reason to
  treat the format string as untrusted input.
* The channel can also change camera state (rec mode, settings). There is no destructive capability in the
  protocol as documented here 鈥?no file write, no firmware write.

The campaign was grammar-aware: replay of valid requests with one mutated field at a time, session
re-establishment between attempts, a keepalive every 100 requests. It is a clean negative result 鈥?the
front end rejects malformed requests before dispatch and silently ignores malformed values that pass 鈥?which
is valuable in itself ([13 搂3](13-negative-results.md)). The next fuzzing target should be the PTP binary
container, not more `cam.cgi` values.

---

## 9. Minimal client (read-only)

```python
import hashlib, re, requests

BASE = "http://%s:60606/cam.cgi"

def handshake(ip, udn, name):
    s = requests.Session()
    nonce = s.get(BASE % ip, params={"mode": "accctrl", "type": "req_acc_g"}).text.split(",")[1]
    r = s.get(BASE % ip, params={
        "mode": "accctrl", "type": "req_acc_e",
        "value":  udn.replace("uuid:", "").encode().hex(),
        "value2": name.encode().hex(),
    }).text
    sid = r.strip().split(",")[-1]
    s.headers["X-SESSION_ID"] = sid
    return s

def menu(s):
    return s.get(BASE % ip, params={"mode": "getinfo", "type": "allmenu"}).text

def getstate(s):                      # keepalive
    return s.get(BASE % ip, params={"mode": "getstate"}).text
```

The `nonce` returned by `req_acc_g` is not used arithmetically in the variant that works; it is a
freshness token echoed by the app. Treat the session ID as a bearer token.

---

## 10. Comparison with PTP

| Capability | USB PTP | Wi-Fi `cam.cgi` |
|---|---|---|
| Session | `0x9102 [0x00010001]` | encrypted-ish handshake + `X-SESSION_ID` |
| Read settings | `0x9402` | `getsetting` |
| Write settings | `0x9403`, `0x9415` | `setsetting` (**works for `0x06` objects where PTP refuses**) |
| Full menu | `0x9108` capability tree | `allmenu` (1140 items) |
| Recording format | read-only (`0x201D` on write) | **writable** |
| Latency | low | HTTP round-trip |
| Reachability | cable | same LAN + first-time screen confirmation |

The two channels expose the same object model but different write permissions. For format/quality work the
Wi-Fi path is strictly better; for everything else PTP is faster and needs no pairing.

---

## 11. Open questions

1. Is `mp4ed` actually recordable, or only selectable? (Requires a sacrificial card and a recording test.)
2. Does `avchd` produce a valid AVCHD tree, or a broken one?
3. Is the session ID bound to the client UUID/IP, or is it a pure bearer token? (A second host reusing an
   ID would answer this 鈥?and is a security-relevant question.)
4. What is the timeout/expiry policy? `getstate` every 1鈥? s keeps it alive; the actual TTL is unknown.
5. Is there an unauthenticated endpoint? The `ddd` document is served without a session; the `cam.cgi`
   handlers are not. The `cam.cgi` value surface was fuzzed (1,560 requests, no fault 鈥?[13 搂3](13-negative-results.md));
   the `ddd` document and HTTP methods remain untested.
