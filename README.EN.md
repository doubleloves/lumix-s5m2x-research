# LUMIX DC-S5M2X Research Knowledge Base

> Welcome — Bilibili: 醒目不醒目

Reverse engineering notes for the Panasonic LUMIX DC-S5M2X (MC8223X), primarily firmware V2.7: imaging, autofocus, simulation and read-only tooling. **Reorganised 2027-01-01: 18 maintained research topics replaced the sprawling active report tree. This is a public, sanitised derivative.**

[中文 README](README.md) · **[Topic index](docs/topics/INDEX.md)** · [Project implementations](docs/PROJECTS.md) · **[Brick-recovery series (Chinese)](救砖系列/README.md)** · [Historical research](docs/ARCHIVE.md)

## Key findings and scope

- No validated, deliverable software recovery path is documented after the accident. Do not repeat blind-flash key combinations or firmware packages. The exact failure point is unproven; neither “Linux is always required” nor “hardware recovery is 100%” is established. See [recovery boundaries](docs/topics/02-recovery.md).
- [FULL 1080p high-rate PDAF](docs/topics/06-pdaf.md): historical multi-mode hardware success records coexist with later offline cropping and phase-grid concerns. Treat phase operation, frame geometry, picture quality and endurance as separate acceptance criteria.
- [Emulator](docs/topics/04-emulator.md): boot and selected USB/storage paths are verified in particular versions; seven-line closure is not a full camera. Unified builds were not revalidated across every subsystem.
- [Native AF](docs/topics/07-native-af.md): writes/readback and replay do not by themselves establish real lens benefit. [CNR/PQ](docs/topics/10-image-quality.md): slot relations are conditional and do not establish an unconditional same-frame or fixed-delay model.

## Eighteen maintained topics

| Area | Public summaries |
|---|---|
| System, safety, method | [Architecture](docs/topics/01-system.md) · [Recovery](docs/topics/02-recovery.md) · [Debug safety](docs/topics/03-debug-safety.md) · [Methodology](docs/topics/18-methodology.md) |
| Emulation and video | [Emulator](docs/topics/04-emulator.md) · [Geometry](docs/topics/05-video-geometry.md) · [PDAF](docs/topics/06-pdaf.md) |
| AF and AI | [Native AF](docs/topics/07-native-af.md) · [In-camera AI](docs/topics/08-ai-recognition.md) · [External AI](docs/topics/09-external-ai.md) |
| Images and algorithms | [CNR/PQ](docs/topics/10-image-quality.md) · [ARRI LogC3](docs/topics/11-arrilogc3.md) · [HDR](docs/topics/12-hdr-compute.md) |
| Engineering and publishing | [Linux/OH](docs/topics/13-linux-oh.md) · [Lumix-Core](docs/topics/14-lumix-core.md) · [Wireless/NAS](docs/topics/15-wireless-nas.md) · [Hardware](docs/topics/16-hardware-evidence.md) · [Tools/publishing](docs/topics/17-tools-publishing.md) |

Each summary states applicability, support and counterexamples, withdrawn explanations and remaining boundaries. These are Chinese-language summaries with English navigation; linked project READMEs have their own level of English coverage.

## Projects and history

- [Project index](docs/PROJECTS.md): eight top-level implementations remain in place (Google Camera, stabilisation, OpenHarmony, native AF, AI recognition, ARRI LogC3, Lumix-Core and CamTop). A standalone PDAF tool remains available. The entries identify local code and documented limits, not a blanket release guarantee for every build.
- **[Historical research files restored](docs/ARCHIVE.md):** the former public reports, full delivery bundle and FULL1080p experiment data/logs have been restored and sanitised for public browsing. Eighteen topics remain the maintained interpretation of current findings and caveats. Private archives, raw firmware, keys/credentials, per-camera EEPROM dumps and third-party material without confirmed public permission are not included.
- This repository is a public archive and reading derivative; historical reports, logs and samples remain research snapshots rather than a second source of current conclusions. Access and execution limits remain in force.

## Safety and maintenance

Content is for offline study and understanding scope. It is not permission to test on a faulty camera, write flash or deploy an untested patch. Camera operation remains paused. See each topic for the distinction between CPU models, firmware emulation, readback and actual hardware behaviour.

Changelog: see [中文 README](README.md#维护者更新日志). The detailed previous English history is preserved in Git history. `README.zh-CN.md` is a compatibility redirect to the maintained Chinese README.

[Back to top](#lumix-dc-s5m2x-research-knowledge-base)
