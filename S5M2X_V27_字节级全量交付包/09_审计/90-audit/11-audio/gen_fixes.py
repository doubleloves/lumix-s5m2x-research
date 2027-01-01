# -*- coding: utf-8 -*-
"""Generate WF11 audio audit fixes.csv (AUD-11).

Reads old values from 00-base/master_rows.csv, writes row-level proposed fixes.
Does NOT modify any source file.
"""
import csv
import os

ROOT = r"<workdir>"
MASTER = os.path.join(ROOT, "analysis", "443-data", "00-base", "master_rows.csv")
OUT = os.path.join(ROOT, "analysis", "443-data", "90-audit", "11-audio", "fixes.csv")

master = {r["rid"]: r for r in csv.DictReader(open(MASTER, encoding="utf-8-sig"))}

FIX = []  # (rid, new_meaning, action, reason, evidence, new_conf)


def add(rid, new, action, reason, evidence, conf):
    FIX.append((rid, new, action, reason, evidence, conf))


# ---------- 1) AVIO base (already correct: verify) ----------
add("AUD2-0001",
    master["AUD2-0001"]["meaning"],
    "verify",
    "已核：反汇编与地址扫描一致，无需改动",
    "09h-audio/evidence/dis_avio_adu.log:35（0x11CE11EA0 mov x0,#0xE200000）；"
    "09h-audio/evidence/scan_app_avio_regs.log:2（0x3DBEA0 首次命中）；"
    "05-media/section.md §9.5 §2",
    "◆")

# ---------- 2) old MED4 flow rows ----------
add("MED4-0002",
    "ADC 位于 Cirrus Codec 内部（模拟前端 ANALOG_VOL 组：Mic_Charge_Pump_1/Input_Enables/HPF_Control/IN1L-R/IN2L-R/ADC_Digital_Volume）；"
    "采样率不是固定值，由 AVIO_AUDIO_Rec_Init(SampleFreq,BitDepth) 从设置传入，支持 24/32/44.1/48/96/192 kHz 六档；"
    "位深 16-bit→2 B、24-bit→4 B 容器（24-in-32）。静态无法钉死某次录制的实际 ADC 速率（运行时可配）",
    "annotate",
    "原行『采样率/位深待定』可细化为『运行时由设置决定』；ADC 无独立可配寄存器名",
    "05-media/section.md §9.5 §6/§7.3；09h-audio/rows.csv AUD2-0236/AUD2-0251；"
    "08c-audio/evidence/group_regmap.csv（ANALOG_VOL 1–11）",
    "○")

add("MED-0029",
    "AAC 编码链已定位：VclAudioEncodeManager 0x5246C8（SetEndPts/SetAudioMemoryInfo/CreateComponent）、"
    "StcCodecIfEncMovVclAAC 0x5536C0（MOV 封装 11 方法）、码率表 convAudioBitrate 0x14AD10、"
    "采样率 convAudioSamplingRate 0x14AF30、编码间隔 getAudioEncodeInterval 0x5253C0。"
    "A/V 同步仅有 AudioVDSyncControl 名字锚点（file 0x1538BB0），其寄存器偏移未映射，同步时钟源仍 ○",
    "fix",
    "原行『具体时钟/表地址待定位』已解决（AAC 表/函数地址）；仅同步时钟源仍 gap",
    "05-media/section.md §9.5 §7.1；09h-audio/evidence/dis_pb3_bitrate.log:1-191；"
    "08c-audio/section_r3.md §7.2（AudioVDSyncControl）",
    "◆")

add("MED4-0003",
    "I2S 串行总线由 Codec AIF1/AIF2 提供：Format 0x504/0x544=2（标准 I2S，1-bit 延迟）、"
    "BCLK_Ctrl 0x500/0x540=0xD→0xF、Frame_Ctrl 0x507/0x508/0x547/0x548=0x1820、Tx/Rx_Enables=3（2×立体声）。"
    "主/从由 AVIO 名字表 AudioClockOutEnable(0:Slave,1:Master) 指示可配，但该名字未映射到寄存器偏移；"
    "BCLK/MCLK 具体分频需 Cirrus datasheet 或实测，静态未钉死",
    "annotate",
    "原行『时钟主机待定』：可确认 Codec 侧 AIF 寄存器已配置，但主从位/分频比无法静态解码",
    "05-media/section.md §9.5 §6.1/§8 未决#2；09h-audio/rows.csv AUD2-0233/AUD2-0234/AUD2-0235；"
    "08c-audio/section_r3.md §7.2",
    "○")

# ---------- 3) 10 codec register groups ----------
grp = {
    "MED5-0001": ("CLOCK", 11, "0x153A680", "FLL_Control_2…FLL_Control_8/FLL_Control_1/Clock_32k_1/System_Clock_1/DSP_Clock_1",
                  "写者 file 0x3DFF00（VA 0x1_1CE15F00），11 条写（0x172=8…0x120=0x444）"),
    "MED5-0002": ("INTERFACE", 25, "0x153A8D0", "Sample_rate_1/AIF1_*/AIF2_*",
                  "写者 file 0x3DFF00，38 个调用点（36 个立即数 + 2 个寄存器取值）；Sample_rate_1 0x102=3→4、BCLK 0x500/0x540=0xD→0xF"),
    "MED5-0003": ("PORT", 14, "0x153ADA0", "GPIO2/8/9/11/13/14/15_CTRL_1/2（0x1702–0x171D）",
                  "本镜像未捕获写序列，仅 dump 读回"),
    "MED5-0004": ("ROUTE1", 25, "0x153B058", "HPLP1-4MIX/DSP2*/AIF1TX/AIF2TX/EQ3MIX/OUT1L/OUT1R/OUT4L/FX_Ctrl2",
                  "组内地址 0x900–0xE01（按 dump 读回顺序 ◇）"),
    "MED5-0005": ("ROUTE2", 20, "0x153B528", "EQ1_1/EQ1_2/EQ2_1/EQ2_2 + EQ1MIX/EQ2MIX 输入源/音量（0xE10/E11/E26/E27 + 0x880–0x88F）",
                  "写者为 file 0x3E0170，67 次写覆盖其中 19/20 项"),
    "MED5-0006": ("ANALOG_VOL", 11, "0x153B908", "Mic_Charge_Pump_1/Input_Enables/HPF_Control/IN1L-R/IN2L-R/ADC_Digital_Volume_1L-2R",
                  "地址 0x200/0x300/0x30C/0x310–0x31D；写者含 0x3E14EC/0x3E16B4/0x3E1820/0x3E1930/0x3E19E0/0x3E1B68"),
    "MED5-0007": ("LHPF", 8, "0x153BB38", "HPLPF1_1…HPLPF4_2（0xEC0–0xECD）",
                  "本镜像未捕获 LHPF 组写序列，仅 dump 读回"),
    "MED5-0008": ("HP_GAIN", 4, "0x153BCD0", "Output_Enables_1/Output_Volume_Ramp/DAC_Digital_Volume_1L/1R（0x400/0x409/0x411/0x415）",
                  "写者 0x3E05E0/0x3E0620/0x3E0930/0x3E0C90/0x3E1C80；另行 0x748CF0 写 0x2xx 段不在 145 名字表内（见 MED-1054）"),
    "MED5-0009": ("SP_GAIN", 1, "0x153BDB0", "DAC_Digital_Volume_4L（dump 地址 0x409）",
                  "0x748CF0 另写 0x1A06=0x15/0x1AC0=7，这两个地址不在 145 名字表内，归组未证（见 MED-1054）"),
    "MED5-0010": ("DRC1_EQ3", 26, "0x153BE00", "DRC1_ctrl1-5 + EQ3_1…EQ3_21（0x429/0xE80–0xE84/0xE3C–0xE4F）",
                  "本镜像仅捕获 0x429=0x300 两次（写者 0x3E0930/0x3E1C80）；0xE80–0xE4F 未捕获写序列"),
}
for rid, (name, cnt, hdr, names, extra) in grp.items():
    new = (f"外部 Audio IC（Cirrus SmartCodec，◇ 具体料号）寄存器组 {name}：组标题串 file {hdr}；"
           f"组内 {cnt} 个 CRUS_ADR_* 名（{names}）；{extra}。"
           "控制帧为 32-bit 地址+数据的 SPI 形态，不存在 7-bit I2C 地址；名称↔地址按 dump 读回顺序配对（◇）")
    add(rid, new, "fix",
        "原行『具体 I2C 地址/寄存器号未定』错误：控制总线非 I2C，组内寄存器数与名字/地址区间已定；补 name/addr/writer",
        "08c-audio/section_r3.md §3.2/§3.3/§4.2；08c-audio/evidence/codec_groups.csv；"
        "08c-audio/evidence/group_regmap.csv；09h-audio/section_r3.md §4/§5",
        "◆")

# ---------- 4) MED-1051: wrong group label ----------
add("MED-1051",
    "0x3E0170 不是 ANALOG_VOL/LHPF 写者，而是 ROUTE2（EQ1/EQ2）组写者：67 次写覆盖 "
    "0xE10=0x6319、0xE11=0x6300、0xE26=0x6319、0xE27=0x6300（EQ1_1/EQ1_2/EQ2_1/EQ2_2 系数）与 "
    "0x880–0x88E（EQ1MIX/EQ2MIX 输入源/音量，0x880=EQ1MIX_Input_1_Source）。"
    "按 dump 读回顺序的 145 名字↔地址表，这些地址属 ROUTE2 组（20 项中的 19 项），不属 ANALOG_VOL/LHPF",
    "fix",
    "原行把 0x880–0x88E 与 0xE10/E11/E26/E27 归入 ANALOG&VOL/LHPF，与名字↔地址表冲突；writes 次数 67 已验证",
    "08c-audio/evidence/group_regmap.csv（ROUTE2 1–20）；08c-audio/evidence/codec_read_calls.csv（dump 顺序 0xE10…0x88F）；"
    "08c-audio/evidence/group_writers.csv（ROUTE2=0x3E0170/67 写）；08c-audio/section_r3.md §3.2/§3.3",
    "◇")

# ---------- 5) 25 AUDIO_API string rows ----------
api = {
    "MED5-0011": ("vAUDIO_init", "0x1_1CE02B60", "file 0x3CCB60", ""),
    "MED5-0012": ("AUDIO_HeadPhoneChange(use_h_phone)", "0x1_1CE070F8", "file 0x3D10F8", "另 0x1_1CE07120"),
    "MED5-0013": ("AUDIO_HeadPhoneSetVolume(volume)", "0x1_1CE071CC", "file 0x3D11CC", ""),
    "MED5-0014": ("AUDIO_MicSocket_Set(type)", "0x1_1CE06E10", "file 0x3D0E10", "另 0x1_1CE06E80"),
    "MED5-0016": ("AVIO_AUDIO_SetAutoGainControl(enable)", "0x1_1CE06D50", "file 0x3D0D50", ""),
    "MED5-0017": ("AVIO_AUDIO_SetExtMicType(type)", "0x1_1CE06E10", "file 0x3D0E10", ""),
    "MED5-0018": ("AVIO_AUDIO_SetHFRMovieControl(enable)", "0x1_1CE06650", "file 0x3D0650", "另 0x1_1CE06730"),
    "MED5-0019": ("AVIO_AUDIO_SetHdmiAudioOut(fs,bit,ch)", "0x1_1CE067E0", "file 0x3D07E0", "另 0x1_1CE06850"),
    "MED5-0020": ("AVIO_AUDIO_SetHdmiSoundOutput(on)", "0x1_1CE06850", "file 0x3D0850", ""),
    "MED5-0021": ("AVIO_AUDIO_SetInputfromDMS(enable)", "0x1_1CE06650", "file 0x3D0650", ""),
    "MED5-0022": ("AVIO_AUDIO_SetInputfromXLR(enable)", "0x1_1CE06600", "file 0x3D0600", "另 0x1_1CE06650"),
    "MED5-0023": ("AVIO_AUDIO_SetLensNoiseCancelEnable(enable)", "0x1_1CE065C0", "file 0x3D05C0",
                  "另 0x1_1CE065E0/0x1_1CE06600"),
    "MED5-0024": ("AVIO_AUDIO_SetMicButtonLED", "0x1_1CE0754C", "file 0x3D154C", ""),
    "MED5-0025": ("AVIO_AUDIO_SetNoSoundHdmi(on)", "0x1_1CE06960", "file 0x3D0960", "另 0x1_1CE06970"),
    "MED5-0026": ("AVIO_AUDIO_SetSdiAudioGain(gain)", "0x1_1CE06970", "file 0x3D0970",
                  "另 0x1_1CE069D0/0x1_1CE069F0"),
    "MED5-0027": ("AVIO_AUDIO_SetSdiSoundOutput(on)", "0x1_1CE06970", "file 0x3D0970", "另 0x1_1CE069D0"),
    "MED5-0028": ("AVIO_AUDIO_SetSoundOnRecEnable(enable)", "0x1_1CE069D0", "file 0x3D09D0",
                  "另 0x1_1CE069F0/0x1_1CE06A20"),
    "MED5-0029": ("AVIO_AUDIO_SetWindCutMode(use_ext_mic,windcut)", "0x1_1CE06F00", "file 0x3D0F00", ""),
    "MED5-0030": ("AVIO_AUDIO_SetRec4ch", "0x1_1CE06C80", "file 0x3D0C80", ""),
    "MED5-0031": ("AVIO_AUDIO_SetHeadphone_out", "0x1_1CE06A90", "file 0x3D0A90", ""),
    "MED5-0032": ("AVIO_AUDIO_SuspendRecMuteOff", "0x1_1CE071CC", "file 0x3D11CC", "另 0x1_1CE072C0"),
    "MED5-0033": ("AVIO_AUDIO_SetMicLevel(type,level)", "0x1_1CE1AE70", "file 0x3E4E70", ""),
    "MED5-0034": ("AVIO_AUDIO_MicLevel_Set_MonType(mon_type)", "0x1_1CE1BBBC", "file 0x3E5BBC",
                  "另 0x1_1CE1BBF0"),
    "MED5-0035": ("AVIO_AUDIO_mon_out_start(SampleFreq,BitDepth,out_ch_num,base_adr,buf_size,page_size,func)",
                  "0x1_1CE1D0B0", "file 0x3E70B0", ""),
}
for rid, (name, va, fo, note) in api.items():
    new = (f"音频 API 字符串 {name}；已验证 xref → 函数入口 {va}（{fo}）"
           + (f"，{note}" if note else "")
           + "。函数只做策略/参数编排，真正 Codec 寄存器写在 CRUS/AIF 路径")
    add(rid, new, "fix",
        "原行『函数入口地址待反汇编 xref；○』已可由 xref_verified.csv 的 ADRP→LDR→池 qword 链确定",
        "08c-audio/evidence/xref_verified.csv；08c-audio/section_r3.md §7.1b；05-media/section.md §9 表（AVIO_AUDIO_* 51 条）",
        "◆")

add("MED5-0015",
    "音频 API 字符串 AUD_MusicControl(Event:%d)（file 0x1530E20）；458 条已验证 xref 中 0 命中，函数入口未定位（○）。"
    "消费者线索：audio_slideshow.c 0x1_1DF73760、aud_MusicStop 0x1_1DF7377C、audio_soundplay_data.c 0x1_1DF73AC0 附近；"
    "music 组件四段 8-bit unsigned PCM（48 kHz/单声道 ◇）",
    "annotate",
    "不是所有 API 都能定位：此条 xref 为空，保留 ○ 并给出消费者侧线索",
    "08c-audio/evidence/xref_verified.csv（0 命中）；05-media/section.md §9.6 §6.3；"
    "09h-audio/evidence/find_pb3_aac_xref.log（AAC 相关 xref 范围）",
    "◆")

# ---------- 6) music consumer ----------
add("MISC-0103",
    "music 消费者已定位到 app 音频模块：AUD_MusicControl 字符串 0x1_1DF66E24、audio_slideshow.c 0x1_1DF73760、"
    "aud_MusicStop() 0x1_1DF7377C、audio_soundplay_data.c 0x1_1DF73AC0 附近；music 为四段 8-bit 无符号 PCM"
    "（48 kHz/单声道为强推断 ◇），不在更新器组件名表内。NAND 读取/资源加载函数仍未定位（gap ○）",
    "annotate",
    "原行『候选是 app AVIO 音频子系统或 RTOS 资源加载』可收敛到具体 app 模块；NAND 读取函数仍是 gap",
    "05-media/section.md §9.6 §6.3；05-media/rows.csv MISC-0092…MISC-0099",
    "○")

# ---------- 7) codec bus rows ----------
add("MED-1078",
    "Codec 控制帧 = 4 B 大端地址（bit31=R/W）+2/4 B 数据（总 6/8 B），是 Cirrus 32-bit SPI 地址帧；"
    "app 内无 0xE005xxx I2C 直写，IOS device 0xC 是设备号、不是 I2C 地址 ⇒ 7-bit I2C 从地址问题为 N/A。"
    "物理总线最终由 IOS 设备表决定（◇，表在 RTOS BSS 运行时初始化）",
    "fix",
    "原行仍按『I2C 从地址未定』表述；09h 已把 7-bit 地址判为 N/A（帧形态 ◆）",
    "09h-audio/section_r3.md §4.1/§4.3；08c-audio/section_r3.md §5.1/§6.2；"
    "08c-audio/evidence/codec_write_calls.csv；08c-audio/evidence/adrp_add_pairs.csv",
    "◆")

add("MED-1079",
    "Codec 控制帧已确认为 32-bit 地址+数据的 SPI 形态（◆）；IOS 传输函数 0x1_1D229D50 所在页含 peri_spi_api.c 描述符"
    "（file 0x1E8BA80），但 IOS 设备 0xC 的物理总线/片选/时钟配置在 RTOS BSS 运行时初始化，静态不可读 ⇒ 物理层为 SPI 仍 ◇",
    "fix",
    "原行是『可能为 SPI』的候选；帧形态已升级为 ◆，物理层仍 ◇",
    "09h-audio/section_r3.md §4.1/§4.2；08c-audio/section_r3.md §5.2/§6.3；"
    "08c-audio/evidence/facts.json key_strings",
    "◇")

# ---------- 8) AAC rows ----------
add("MED4-0007",
    "AAC 编码参数已定位：码率表 convAudioBitrate(file 0x14AD10) 覆盖 0x20–0x3000 共 22 个枚举 + 默认，"
    "返回值=kbps×1000（32k–12.288 Mbps）；采样率 6 档 24/32/44.1/48/96/192 kHz（0x14AF30）；"
    "录制格式由 XML <ProxyAudioCodec> 选 AAC/LPCM；AIF 双声道 Tx=3（0x519/0x559），AAC 声道数由 OriginalChannel 决定（◇）",
    "fix",
    "原行『码率/声道待定』已由码率表/采样率表/设置 XML 解决；声道数只到设置层，未在编码器入口钉死",
    "05-media/section.md §9.5 §7.2/§7.3/§7.4；09h-audio/evidence/dis_pb3_bitrate.log:1-191；"
    "09h-audio/rows.csv AUD2-0245…AUD2-0255",
    "◆")

add("MED4-0009",
    "A/V 同步：AAC 编码间隔 getAudioEncodeInterval 0x5253C0，封装由 StcCodecIfEncMovVclAAC 0x5536C0 管理；"
    "AVIO 名字表另有 AudioVDSyncControl(file 0x1538BB0) 指示音频/视频同步控制存在，但未映射到寄存器偏移；"
    "具体同步时钟源（VD/音频时钟/PTS 基）静态未钉死（gap ○）",
    "annotate",
    "原行只有一个『时钟源待定』；补编码间隔与同步控制名字锚点，仍保留 gap",
    "05-media/section.md §9.5 §7.1；08c-audio/section_r3.md §7.2；"
    "08c-audio/evidence/avio_audio_regnames.csv",
    "○")

add("AUD2-0252",
    "VclAvfwLib::convAudioFrameInputSize/OutputSize 为 AAC 帧输入/输出尺寸函数；符号串位于 postboot3 "
    "file 0x525320/0x525378，函数体已内联、入口未单独定位（○）；同区 getAudioEncodeInterval 0x5253C0 已定位。"
    "帧尺寸具体数值仍待反编译/实测（gap）",
    "annotate",
    "原行已注明内联未定位，补同区已定位函数与 file 偏移，保留 gap",
    "05-media/section.md §9.5 §7.1；09h-audio/evidence/dis_pb3_bitrate.log；"
    "work/unpacked/others/09_postboot3_r/strings.txt:16801-16803",
    "◇")

# ---------- 9) AVIO format names / stale base ----------
add("AUD2-0241",
    "AVIO Audio 名字表确有 49 项（含 AudioDataIn/OutFormat(Bit/Format/Fs)、AudioClockControl、"
    "AudioClockOutEnable(0:Slave,1:Master)），但未找到 (地址,名字) 配对表，49 项与 0x0E2001xx 偏移未一一映射；"
    "只能证明名字存在，不能断言实际控制位/默认主从。AUD2-0002 把 0x0E200100 等同于 AudioClockControl 亦未证",
    "downgrade",
    "原行『说明 AVIO 侧同时有输入/输出格式与主从时钟控制位』超出证据（名字≠已映射寄存器），降 ○",
    "05-media/section.md §9.5 §8 未决#1；08c-audio/section_r3.md §7.2；"
    "08c-audio/evidence/avio_audio_regnames.csv；08c-audio/evidence/codec_regnames.csv（无配对表）",
    "○")

add("MED-1100",
    "【旧结论作废】AVIO Audio MMIO 基址已定位 = 0x0E200000（AUD2-0001/AUD2-0011）：app audio_get_adu_reg"
    "(file 0x3DBEA0) 用 mov x0,#0xE200000 直接读；旧扫描只覆盖 0x3CE000–0x3DA000 的字面量池，漏掉 movz/movk 构造。"
    "主控窗 0x0E200100–0x0E200260、数据窗 0x0E200400–0x0E2007FC、通道子块 +n*0x1000",
    "fix",
    "原行『AVIO 基址未定』已被 09h 推翻；标为作废并指向新证据",
    "09h-audio/evidence/dis_avio_adu.log:35；09h-audio/evidence/scan_app_avio_regs.log:2；"
    "05-media/section.md §9.5 §2",
    "◆")

# ---------- 10) volume / default params ----------
add("MED4-0012",
    "音量/静音输出路径已定位到 file 0x748CF0（直调 AudioICIf_SendData，不经 CRUS_WriteReg）："
    "0x2D3=3、0x293=7、0x2A3=0x1103、0x2C6=0、0x200=5、0x213=0x484、0x218=0xE7、0x219=0xE7、"
    "0x1A06=0x15、0x1AC0=7；另有 0x7493CC 写 0x2A3=0x1102/0x1103。策略 API AUDIO_HeadPhoneSetVolume→0x1_1CE071CC。"
    "这些 0x2xx/0x1Axx 寄存器不在 145 名字表内，音量语义为 ◇",
    "fix",
    "原行『寄存器待定』已可给出具体地址/值；语义只到输出路径，标 ◇",
    "08c-audio/section_r3.md §4.2；08c-audio/evidence/codec_write_calls.csv（func 0x748CF0）；"
    "08c-audio/evidence/xref_verified.csv（HeadPhoneSetVolume）",
    "◇")

add("MED4-0013",
    "常见/默认视频音频参数：48 kHz（convAudioSamplingRate 枚举 0）、16-bit（2 B 容器；24-bit 用 4 B，24-in-32）、"
    "2ch（Codec AIF Tx_Enables=3 双声道）；码率默认档未在静态钉死（128 kbps 为典型候选 ◇）；"
    "高码率/高采样可到 192 kHz、12.288 Mbps（LPCM 192k/32bit/2ch）",
    "annotate",
    "原行『◇ 待实测确认』可拆成已证的三项默认值与仍待实测的码率默认档",
    "05-media/section.md §9.5 §6.2/§7.2/§7.3；09h-audio/rows.csv AUD2-0236/AUD2-0250/AUD2-0251",
    "◇")

# ---------- 11) extra: group-writer attribution / unit overclaims ----------
add("MED-1050",
    "时钟组+接口组初始化函数 CRUS_Initialize(file 0x3DFF00)：11 次 CLOCK 写 + 38 次 INTERFACE 写（AIF1/AIF2 两套）。"
    "两轮重配为 Sample_rate_1 0x102=3→4、BCLK_Ctrl 0x500/0x540=0xD→0xF；具体 Hz 映射（是否 48k↔96k/192k）未证，"
    "需 Cirrus datasheet（◇）",
    "downgrade",
    "审计发现（非原 50 条清单）：『含采样率 48/96/192 重配』是单位未钉死的推断，应降 ◇",
    "05-media/section.md §9.5 §6.1（未给 Hz）；09h-audio/rows.csv AUD2-0233；"
    "08c-audio/evidence/crus_write_groups.csv",
    "◇")

add("MED-1052",
    "0x3E1060/0x3E10C4/0x3E1120 等写者按 dump 名字表属 ROUTE1（混音路由）：0x900/0x980/0x9A0=HPLP/DSP2/AUX mix 输入源，"
    "0x890=EQ3MIX，0x680/0x688/0x6B0=OUT mix，0x700/0x708/0x740/0x748=AIF TX mix，0xE01=FX_Ctrl2；"
    "不是『模拟音量/输入选择/EQ3/LHPF』",
    "fix",
    "审计发现（非原 50 条清单）：行内组语义与 145 名字↔地址表冲突",
    "08c-audio/evidence/group_regmap.csv（ROUTE1 1–25）；08c-audio/evidence/codec_read_calls.csv；"
    "08c-audio/evidence/group_writers.csv",
    "◇")

add("MED-1053",
    "0x400/0x409/0x411/0x415/0x429 按名字表分别是 HP_GAIN（Output_Enables_1/Output_Volume_Ramp/"
    "DAC_Digital_Volume_1L/1R）与 DRC1_EQ3（0x429=DRC1_ctrl1），不是 ROUTE1/HPLP1MIX；"
    "写者 0x3E05E0/0x3E0620/0x3E0930/0x3E0C90/0x3E1C80",
    "downgrade",
    "审计发现（非原 50 条清单）：『0x400 为 HPLP1MIX_INPUT_1_SOURCE 类路由』与名字表冲突，降 ◇",
    "08c-audio/evidence/group_regmap.csv（HP_GAIN 1–4；DRC1_EQ3 1）；"
    "08c-audio/evidence/group_writers.csv；08c-audio/evidence/codec_read_calls.csv",
    "◇")

add("MED-1054",
    "0x748CF0 直写 0x2D3/0x293/0x2A3/0x2C6/0x200/0x213/0x218/0x219/0x1A06/0x1AC0（不经 wrapper）；"
    "其中 0x200 按名字表=Mic_Charge_Pump_1(ANALOG_VOL)，其余 0x2xx/0x1Axx 不在 145 名字表内，"
    "是否 HP/SP 增益寄存器未证（归组 ◇/○）；0x400 才是 Output_Enables_1",
    "fix",
    "审计发现（非原 50 条清单）：『0x200=Output_Enables_1』错误（0x400 才是），0x2xx 归组无名字依据",
    "08c-audio/evidence/group_regmap.csv（ANALOG_VOL 1；HP_GAIN 1–4）；"
    "08c-audio/evidence/codec_write_calls.csv（func 0x748CF0）",
    "◇")

add("MED-1055",
    "0x300/0x30C/0x310–0x31D 按名字表属 ANALOG_VOL（Input_Enables/HPF_Control/IN1-2/ADC_Digital_Volume），"
    "0x700/0x708/0x740/0x748 属 ROUTE1（AIF1TX/AIF2TX mix），均非 DRC1_EQ3；"
    "DRC1_EQ3 实际只捕获到 0x429=0x300（写者 0x3E0930/0x3E1C80），0xE80–0xE84/0xE3C–0xE4F 未捕获写序列",
    "downgrade",
    "审计发现（非原 50 条清单）：组语义与名字↔地址表冲突，降 ◇",
    "08c-audio/evidence/group_regmap.csv（ANALOG_VOL 2–11；ROUTE1 9–12；DRC1_EQ3 1–26）；"
    "08c-audio/evidence/group_writers.csv",
    "◇")

add("AUD2-0002",
    "0x0E200100 是 AVIO 复位/使能总开关：写 0→延时 0x69B3→写 1（◆）；但它与 AudioClockControl 的对应未证——"
    "名字表里 'AudioClockControl' 与 'AudioClockOutEnable(0:Slave,1:Master)' 是两条独立字符串，"
    "且 49 个 AVIO 名字均未映射到 0x0E2001xx 偏移（◇）",
    "downgrade",
    "审计发现（非原 50 条清单）：把 0x0E200100 等同于带主从后缀的 AudioClockControl，属名字混用",
    "08c-audio/section_r3.md §7.2；08c-audio/evidence/avio_audio_regnames.csv；"
    "09h-audio/evidence/dis_avio_srst.log；05-media/section.md §9.5 §8 未决#1",
    "◇")

add("AUD2-0232",
    "ROUTE2 组写序列已捕获：file 0x3E0170 写 67 次，覆盖 0xE10/E11/E26/E27（EQ1_1/1_2/2_1/2_2）与 "
    "0x880–0x88E（EQ1MIX/EQ2MIX 输入源/音量），即 ROUTE2 组 20 项中的 19 项；"
    "此前『未捕获/仅表驱动』结论作废",
    "fix",
    "审计发现（非原 50 条清单）：与 group_writers.csv 的 ROUTE2=0x3E0170/67 写直接冲突",
    "08c-audio/evidence/group_writers.csv（ROUTE2 行）；08c-audio/evidence/group_regmap.csv；"
    "08c-audio/section_r3.md §3.2",
    "◇")

add("AUD2-0233",
    "CRUS_Initialize(file 0x3DFF00) 对 AIF1/AIF2 各写两套配置：Sample_rate_1(0x102)=3 再 4、"
    "BCLK_Ctrl(0x500/0x540)=0xD 再 0xF，属同一次初始化内的两档重配（◆ 写序列）；"
    "但枚举 3/4、0xD/0xF 对应的具体采样率/分频比未证，不能断言 48k↔96k（需 Cirrus datasheet）",
    "downgrade",
    "审计发现（非原 50 条清单）：『完成 48k↔96k 两档重配』是单位/枚举未钉死的推断，降 ◇",
    "05-media/section.md §9.5 §6.1/§8 未决#2；08c-audio/evidence/crus_write_groups.csv；"
    "09h-audio/rows.csv AUD2-0039…AUD2-0074",
    "◇")

# ---------- write ----------
with open(OUT, "w", encoding="utf-8", newline="") as f:
    w = csv.writer(f)
    w.writerow(["rid", "field", "old", "new", "action", "reason", "evidence", "confidence"])
    seen = set()
    for rid, new, action, reason, evidence, conf in FIX:
        assert rid in master, rid
        assert rid not in seen, "dup rid " + rid
        seen.add(rid)
        old = master[rid]["meaning"]
        w.writerow([rid, "meaning", old, new, action, reason, evidence, conf])
print("wrote", OUT, "rows", len(FIX))
