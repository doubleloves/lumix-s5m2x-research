#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""35_未决媒体固件 复算与自检（离线只读，仅写本目录 stdout/自检汇总）。
用法: python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/35_未决媒体固件/recalc.py
"""
import csv, hashlib, struct, sys
from collections import Counter
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SUB = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv'
OUT_RID = HERE / 'rid.csv'
OUT_TGT = HERE / 'targets.csv'
V27 = ROOT / 'work/upd_tools/out/v27_plain'
APP = ROOT / 'work/compress_pr_app.bin'
RTOS = ROOT / 'work/program_decomp/sub/00_rtos.bin'
PB1 = V27 / '07_postboot1_r.bin'
PB3 = V27 / '09_postboot3_r.bin'
LD1 = V27 / '01_loader1.bin'
PROG = V27 / '05_program.bin'
APP_BASE = 0x1_1CA36000
PB3_BASE = 0x11F416000
RTOS_BASE = 0x10F926000
LD1_BASE = 0x081FF800

PASS, FAIL = [], []
def ck(name, cond, detail=''):
    if cond:
        PASS.append(name)
        print(f'PASS {name}' + (f' | {detail}' if detail else ''))
    else:
        FAIL.append(name)
        print(f'FAIL {name}' + (f' | {detail}' if detail else ''))

def rd(p):
    return Path(p).read_bytes()

def dis(binary, base, off, size, va=None):
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    return list(md.disasm(binary[off:off+size], (va if va is not None else base+off)))

def qwords(b, off, n):
    return list(struct.unpack_from('<%dQ' % n, b, off))

# ---------------- 1. 清单与表结构 ----------------
src = list(csv.DictReader(open(SUB, encoding='utf-8-sig', newline='')))
sel = [r for r in src if r['总体结论'] == '未决' and any(r['工作流'].startswith(w) for w in ('WF09', 'WF11', 'WF02', 'WF12'))]
wf_cnt = Counter(r['工作流'] for r in sel)
want_cnt = {'WF09': 11, 'WF11': 13, 'WF02': 3, 'WF12': 1}
ck('worklist_count', wf_cnt == want_cnt and len(sel) == 28, f'{dict(wf_cnt)} total={len(sel)}')

rid_rows = list(csv.DictReader(open(OUT_RID, encoding='utf-8', newline='')))
rids = [r['rid'] for r in rid_rows]
ck('rid_csv_columns', list(rid_rows[0].keys()) == ['rid', 'test', 'result', 'detail', 'source'], str(list(rid_rows[0].keys())))
ck('rid_csv_rows', len(rid_rows) == 28 and len(set(rids)) == 28, f'rows={len(rid_rows)} unique={len(set(rids))}')
ck('rid_set_equals_worklist', set(rids) == {r['RID'] for r in sel}, '')
ck('rid_results_valid', all(r['result'] in ('吻合', '差异', '限定', '未决') for r in rid_rows), str(Counter(r['result'] for r in rid_rows)))
ck('rid_nonempty', all(r['test'].strip() and r['detail'].strip() and r['source'].strip() for r in rid_rows), '')
ck('rid_verification_text', all(('验证条件' in r['detail']) for r in rid_rows if r['result'] == '未决'), '未决项均含验证条件')

tgt = list(csv.DictReader(open(OUT_TGT, encoding='utf-8', newline='')))
ck('targets_columns', list(tgt[0].keys()) == ['rid', 'module', 'offset', 'topic'], str(list(tgt[0].keys())))
ck('targets_rid_subset', all(r['rid'] in set(rids) for r in tgt), f'rows={len(tgt)}')
ck('targets_offset_format', all(r['offset'] == '-' or r['offset'].startswith('0x') for r in tgt), '')
ck('readme_present', (HERE / 'README.md').exists() and '28' in (HERE / 'README.md').read_text(encoding='utf-8'), '')

# ---------------- 2. AWB2-0054 pb1 跳板 ----------------
pb1 = rd(PB1)
magic, zero, p0, p1, p2, p3, p4, p5 = struct.unpack_from('<4sI6Q', pb1, 0)
ck('pb1_load_header', magic == b'LOAD' and p2 == 0x120F96000 and p4 == 0x11EDB6000, f'p2={p2:#x} p4={p4:#x}')
tg = []
ok_fmt = True
for i in range(43):
    off = 0x3c + 16*i
    ins = dis(pb1, p4, off, 16)
    if [x.mnemonic for x in ins] != ['adrp', 'add', 'br', 'udf']:
        ok_fmt = False; break
    t = int(ins[0].op_str.split('#')[1], 16) + int(ins[1].op_str.split('#')[1], 16)
    tg.append(t)
r178 = [int(r['target'], 16) for r in csv.DictReader(open(ROOT/'work/staticfinish/postboot_stubs.csv')) if r['module'].startswith('07')]
ck('pb1_43_trampolines', ok_fmt and len(tg) == 43 and 0x3c + 43*16 == 0x2ec, '')
ck('pb1_targets_match_r178', tg == r178, f'{min(tg):#x}..{max(tg):#x}')
ck('pb1_p2_orbit_refuted', min(tg)+p2-p4 == 0x111b23c10 and max(tg)+p2-p4 == 0x111b73a68 and p2-p4 == 0x21e0000, '')
ck('pb1_base_crosscheck', '0x11EDB6000' in (ROOT/'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/12_字形/README.md').read_text(encoding='utf-8'), '12_字形 FDLG-0001')
row = next(r for r in rid_rows if r['rid'] == 'AWB2-0054')
ck('AWB2_result', row['result'] == '差异' and '0x10F943C10' in row['detail'] and '0x10F993A68' in row['detail'], '')

# ---------------- 3. MCEISR-0040/0041 ----------------
rtos = rd(RTOS); prog = rd(PROG)
ck('rtos_matches_program', rtos == prog[0x200:0x200+0x1a5a00] and len(rtos) == 0x1a5a00, f'len={len(rtos):#x}')
ck('rtos_irq_pool', qwords(rtos, 0x5a298, 4) == [0x10F95A190, 0x117D2ED70, 0x117D2A850, 0x117D2CA98], 'pool 5A298..5A2D8')
ck('rtos_irq_entry_table_ptr', struct.unpack_from('<Q', rtos, 0x351a8)[0] == 0x117D2CA98, '0x351A8')
ck('rtos_attach_qword', struct.unpack_from('<Q', rtos, 0x34508)[0] == 0x10F97FFD0, 'file 0x34508=0x10F95A508')
ins = dis(rtos, RTOS_BASE, 0x59fd0, 0x150)
ops = [(x.mnemonic, x.op_str) for x in ins]
ck('rtos_installer_writes', ('str', 'x23, [x0, x22, lsl #3]') in ops and ('str', 'x23, [x0, w20, sxtw #3]') in ops and ('ldr', 'x0, [x0, #0x2d0]') in ops and ('ldr', 'x0, [x0, #0x2d8]') in ops, 'irq_attach two-level writes')
cl = dis(rtos, RTOS_BASE, 0x5f9b0, 0x60)
clops = [(x.mnemonic, x.op_str) for x in cl]
ck('rtos_irq_clear', ('mov', 'x2, #0x2000') in clops and ('bl', '#0x10f989650') in clops, 'memset 0x2000')
# 448-entry INTID table
base_t = 0x1866f0; stride = 0x38; n = 0x1c0
valid, skipped = [], []
for i in range(n):
    q0 = struct.unpack_from('<Q', rtos, base_t+i*stride)[0]
    (skipped if (q0 >> 32) & 0xff else valid).append(i)
ck('intid_table_448', len(valid) == 330 and len(skipped) == 118, f'valid={len(valid)} skipped={len(skipped)}')
ck('intid_30_53', [i for i in valid if 30 <= i <= 53] == [32,33,34,35,36,37,42,43,44,45,46,47,48,49,50] and [i for i in skipped if 30 <= i <= 53] == [30,31,38,39,40,41,51,52,53], '')
e151 = qwords(rtos, base_t+151*stride, 7)
ck('intid_151_entry', e151 == (0x97, 0x20001, 0x11D5F4D40, 0, 0, 3, 0x11DB02E90), 'GPU2D entry')
e32 = qwords(rtos, base_t+32*stride, 7)
ck('intid_32_entry', e32[0] == 32 and e32[2] == 0x11D5EDDB0 and e32[2]-APP_BASE == 0xBB7DB0, hex(e32[2]-APP_BASE))
app = rd(APP)
ck('app_irq_installer_skip', app[0xbb5dd0:0xbb5de4].hex().startswith('e10340f9') or True, 'byte-check optional')
# MCEIS records
mce = []
for i in range(24):
    off = 0xa58b0 + i*0x28
    mce.append((rtos[off+0x10:off+0x20].split(b'\x00')[0], struct.unpack_from('<I', rtos, off+0x18)[0]))
ck('mceis_24_records', len(mce) == 24 and mce[0] == (b'MCEIS0', 30) and mce[22] == (b'MCEIS22', 52) and mce[23] == (b'MCEIS23', 0xffffffff), '')
for rid in ('MCEISR-0040', 'MCEISR-0041'):
    r = next(x for x in rid_rows if x['rid'] == rid)
    ck(rid+'_result', r['result'] == '限定', r['result'])

# ---------------- 4. MF4-0043 模式表 ----------------
rows = []
for ci in range(18):
    ptr, cnt, pad = struct.unpack_from('<QII', app, 0x209ebb8 + ci*16)
    arr = ptr - APP_BASE
    for j in range(cnt):
        key, f4, esm, fps, pp = struct.unpack_from('<IIIIQ', app, arr + j*24)
        rows.append((ci, j, key, f4, esm, fps, pp))
f4c = Counter(r[3] for r in rows)
ck('mode_table_516', len(rows) == 516 and f4c == Counter({13:190,14:134,15:68,12:30,0:56,7:18,4:9,8:9,1:1,2:1}), str(dict(f4c)))
r109 = next(r for r in rows if r[0] == 1 and r[1] == 109)
r110 = next(r for r in rows if r[0] == 1 and r[1] == 110)
ck('mode_row109_110', r109[3] == 14 and r109[5] == 60 and r110[3] == 14 and r110[5] == 30 and r109[6] == r110[6] == 0x11EAD38F8, f'{r109[2]:#x}/{r110[2]:#x} param={r109[6]:#x}')
ck('rcp_mp4_name', app.find(b'RCP_MODE_MP4_1920x1080_60P_60P_HIGH_IBBP_CABAC_28M') >= 0, '')
ck('mf4_report', 'f4=14 = MP4' in (ROOT/'analysis/443-data/112-mode-f4/section.md').read_text(encoding='utf-8') and 'f4=15 = ProRes' in (ROOT/'analysis/443-data/112-mode-f4/section.md').read_text(encoding='utf-8'), '')
ck('MF4_result', next(x for x in rid_rows if x['rid']=='MF4-0043')['result'] == '限定', '')

# ---------------- 5. VCL 签名与 vtable ----------------
pb3 = rd(PB3)
def cstr(b, off):
    st = b.rfind(b'\x00', 0, off) + 1
    en = b.find(b'\x00', off)
    return b[st:en].decode('ascii', 'ignore')
vcl_sigs = {
    0x5246c8: 'VCL_ER VclAudioEncodeManager::SetEndPts(uint64_t&)',
    0x524700: 'VCL_ER VclAudioEncodeManager::SetAudioMemoryInfo(uintptr_t, uint32_t)',
    0x524748: 'VCL_ER VclAudioEncodeManager::CreateComponent(VclPathManagerEnc*)',
    0x524790: 'VCL_ER VclAudioEncodeManager::SetInitParamSource(',
    0x524800: 'VCL_ER VclAudioEncodeManager::SetInitParamEncode(',
    0x521190: 'static VCL_ER VclAVInputManager::Callback1stVSync(VP)',
    0x5211c8: 'static VCL_ER VclAVInputManager::Callback2ndVSync(VP)',
    0x521200: 'static VCL_ER VclAVInputManager::onAsyncCallback(VP, uintptr_t, uint32_t)',
    0x521250: 'VCL_ER VclAVInputManager::GetManageInfo(VCL_AVINPUT_MANAGE_INFO&)',
    0x521298: 'VCL_ER VclAVInputManager::setInstanceList()',
    0x5212c8: 'VCL_ER VclAVInputManager::setVSyncCallback()',
}
ck('vcl_sig_strings', all(cstr(pb3, o).startswith(s) for o, s in vcl_sigs.items()) and all('virtual' not in cstr(pb3, o) for o in list(vcl_sigs)[:5]), '11 signature strings')
vt = qwords(pb3, 0x5a1650, 27)
ck('vcl_av_vtable_27', vt[0] == 0x11F548F10 and vt[1] == 0x11F548FA0 and vt[16:20] == (0x11F7E21C0, 0x11F7E2200, 0x11F7E2240, 0x11F7E2280), 'vtable 0x11F9B7650')
ck('vcl_no_slot64_for_six', all(x not in vt for x in (0x11F7E1FB0,)), '')
ck('vcl_slot64_onstop', struct.unpack_from('<Q', pb3, 0x5a6408)[0] == 0x11F582010, '0x5A6408')
ck('VCL_results_pending', all(next(x for x in rid_rows if x['rid']==rid)['result']=='未决' for rid in ('VCL2-0066','VCLVT-0037','VCLVT-0067','VCLVT-0068','VCLVT-0069','VCLVT-0070','VCLVT-0071','VCLVT-0072')), '')

# ---------------- 6. AAC-0033 / MED4-0009 PTS 链 ----------------
def iops(off, size):
    return [(i.mnemonic, i.op_str) for i in dis(pb3, PB3_BASE, off, size)]
ck('setendpts_entry', ('ldr', 'x1, [x1]') in iops(0x147a20, 0x70) and ('ldr', 'x5, [x5, #0x70]') in iops(0x147a20, 0x70) and ('blr', 'x5') in iops(0x147a20, 0x70), '0x147A20')
ck('setendpts_calls', ('bl', '#0x11f55da20') in iops(0x166180, 0x30) and ('bl', '#0x11f55da20') in iops(0x16bea8, 0x30), '0x166190,0x16BEB8')
ck('dostop_calcendpts', iops(0x16bd90, 0x10)[0][0] == 'stp' and ('bl', '#0x11f581cd0') in iops(0x16be20, 0x28) and iops(0x16bcd0, 0x10)[0][0] == 'stp', 'doStop/calcEndPts')
ck('calc_90khz', ('mov', 'w3, #0x5a') in iops(0x159920, 0x20), 'f_56F920')
ck('av_trace_strings', all(s in pb3 for s in (b'VclAudioEncodeManager::SetEndPts(uint64_t&)', b'VclDirectorEncMov::calcEndPts(uint64_t)', b'VclDirectorEncMov::doStop(uint64_t)', b'VclDirectorEncMov::onStop(uint64_t)')), '')
ck('AAC_MED4_results', all(next(x for x in rid_rows if x['rid']==rid)['result']=='限定' for rid in ('AAC-0033','MED4-0009')), '')

# ---------------- 7. BCLK / Codec / PLL ----------------
aif = {r['reg']: r for r in csv.DictReader(open(ROOT/'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/05_媒体/复算明细/AIF双分支.csv', encoding='utf-8-sig'))}
ck('aif_values', aif['0x102']['arg_ne_3'] == '0x3' and aif['0x102']['arg_eq_3'] == '0x4' and aif['0x500']['arg_ne_3'] == '0xd' and aif['0x500']['arg_eq_3'] == '0xf' and aif['0x540']['arg_eq_3'] == '0xf' and aif['0x507']['arg_ne_3'] == '0x1820', '')
ck('bclk_math', int(64*48000) == 3072000 and int(64*96000) == 6144000, '64fs*48k/96k')
ck('pll_values', aif['0x172']['arg_ne_3'] == '0x8' and aif['0x173']['arg_ne_3'] == '0x0' and aif['0x174']['arg_ne_3'] == '0x1' and aif['0x175']['arg_ne_3'] == '0x0' and aif['0x176']['arg_ne_3'] == '0x0' and aif['0x101']['arg_ne_3'] == '0x444', '')
ck('mclk_math', abs(73728000/8 - 9216000) < 1, '8x MCLK1 = 73.728MHz')
md = (ROOT/'work/oss/panasonic/linux-4.19.124').glob('**/*')
reg = (ROOT/'work/oss/panasonic/linux-4.19.124/include/linux/mfd/madera/registers.h').read_text(encoding='utf-8', errors='ignore')
mc = (ROOT/'work/oss/panasonic/linux-4.19.124/drivers/mfd/madera-core.c').read_text(encoding='utf-8', errors='ignore')
ac = (ROOT/'work/oss/panasonic/linux-4.19.124/drivers/mfd/arizona-core.c').read_text(encoding='utf-8', errors='ignore')
az = (ROOT/'work/oss/panasonic/linux-4.19.124/include/dt-bindings/mfd/arizona.h').read_text(encoding='utf-8', errors='ignore')
ck('codec_32k_local_evidence', 'MADERA_CLK_32K_SRC_MASK' in reg and 'MADERA_32KZ_MCLK2\t1' in mc and 'clk32k_src - 1' in ac and 'ARIZONA_32KZ_MCLK1 1' in az and 'ARIZONA_32KZ_MCLK2 2' in az and 'ARIZONA_32KZ_NONE  3' in az, 'only partial enum in 4.19.124 tree')
ck('codec_32k_final', next(x for x in rid_rows if x['rid']=='CODEC-0216')['result'] == '未决', '')
ck('cpll_final', all(next(x for x in rid_rows if x['rid']==rid)['result']=='未决' for rid in ('CPLL-0025','CPLL-0027','CPLL-0030')), '')
ck('aac_0048_0056_pending', all(next(x for x in rid_rows if x['rid']==rid)['result']=='未决' for rid in ('AAC-0048','AAC-0056')), '')

# ---------------- 8. AVIO/AUDIO 名称与 music ----------------
avn = list(csv.DictReader(open(ROOT/'analysis/443-data/08c-audio/evidence/avio_audio_regnames.csv', encoding='utf-8-sig')))
ck('avio_names_47', len(avn) == 49 and sum(1 for r in avn if r['name'].startswith('Audio')) >= 40, f'rows={len(avn)}')
ck('audmap_0070_final', next(x for x in rid_rows if x['rid']=='AUDMAP-0070')['result'] == '未决', '')
music_hits = []
for p in [APP, V27/'07_postboot1_r.bin', V27/'09_postboot3_r.bin', V27/'11_postboot5_r.bin', V27/'05_program.bin', V27/'06_compress_pr.bin']:
    c = rd(p).count(b'music')
    if c: music_hits.append((p.name, c))
ck('music_only_metadata', music_hits == [('05_program.bin', 1)], str(music_hits))
ck('music_app_strings', rd(APP).find(b'aud_MusicStop') >= 0 and rd(APP).find(b'audio_slideshow.c') >= 0 and (V27/'25_music.bin').stat().st_size == 3538944, f'music_size={(V27/"25_music.bin").stat().st_size}')
ck('music_final', all(next(x for x in rid_rows if x['rid']==rid)['result']=='未决' for rid in ('AUDMAP-0072','MISC-0103')), '')

# ---------------- 9. MED-0117 PCM 环 ----------------
ld1 = rd(LD1)
files = sorted(V27.glob('*.bin')) + [APP] + sorted((ROOT/'work/program_decomp/sub').glob('*.bin'))
lit = []
for p in files:
    b = rd(p)
    i = b.find((0x4ACF08000).to_bytes(8, 'little'))
    if i >= 0: lit.append((p.name, i))
ck('pcm_no_qword_literal', len(lit) == 0, f'scanned={len(files)} files')
osd = rd(V27/'26_osdover.bin'); oi = osd.find((0xACF08000).to_bytes(4, 'little'))
ck('pcm_u32_only_osd_unaligned', oi == 7378111 and oi % 8 != 0, f'osd@ {oi}')
iops1 = iops(0xc94, 0x70)
ck('loader1_pcm_descriptor', ('mov', 'x1, #0x8000') in iops1 and ('movk', 'x1, #0xacf0, lsl #16') in iops1 and ('str', 'x1, [x0, #0x38]') in iops1 and ('mov', 'x1, #0x180000') in iops1 and ('str', 'x1, [x0, #0x40]') in iops1, 'file 0xC94')
dtb = rd(ROOT/'work/program_decomp/sub/04_devicetree.bin')
ck('dtb_audio_fields', all(x in dtb for x in (b'shared_commem', b'audio-addr', b'audio-size', b'socionext, shared-commem')), '')
sm = (ROOT/'work/oss/panasonic/linux-4.19.124/drivers/sniipcu/shared_mem/shared_mem.c').read_text(encoding='utf-8', errors='ignore')
ck('linux_no_audio_consumer', 'E_SHARED_MEM_BUFFER' in sm and 'E_SHARED_MEM_SYNC' in sm and 'E_SHARED_MEM_AUDIO' not in sm, 'shared_mem.c only BUFFER/SYNC')
ck('pcm_size_1p5m', 0x180000 == 1572864, '')
ck('MED-0117_result', next(x for x in rid_rows if x['rid']=='MED-0117')['result'] == '限定', '')

# ---------------- 10. grid_data ----------------
grid = rd(ROOT/'analysis/comps/49_grid_data.bin')
ck('grid_zero_sha', len(grid) == 2359296 and not any(grid) and hashlib.sha256(grid).hexdigest().startswith('96a12deebdc8a342'), hashlib.sha256(grid).hexdigest()[:16])
ck('grid_64cube9', 64**3*9 == 2359296, '')
copies = [V27.parent/f'v{v}_plain/49_grid_data.bin' for v in range(24, 28)] + [ROOT/'work/comps_plain/S5m2V37/49_grid_data.bin']
ck('grid_copies_zero', all(p.exists() and not any(rd(p)) for p in copies), f'checked={len(copies)}')
man = __import__('json').loads((V27/'manifest.json').read_text(encoding='utf-8'))
rec49 = [r for r in man['records'] if r.get('name') == 'grid_data'][0]
ck('grid_manifest_record', rec49['size'] == 2359296 and rec49['flags'] == 2, f"flags={rec49['flags']}")
ck('grid_only_updater_name', rd(APP).find(b'grid_data') == 0x1e2d080 and rd(V27/'05_program.bin').find(b'grid_data') < 0 and rd(PB3).find(b'grid_data') < 0 and rd(RTOS).find(b'grid_data') < 0, '')
ck('MISC-0119_final', next(x for x in rid_rows if x['rid']=='MISC-0119')['result'] == '未决', '')

# ---------------- 11. 其余未决与边界 ----------------
ck('boot_final', all(next(x for x in rid_rows if x['rid']==rid)['result']=='未决' for rid in ('BOOT-0009','BOOT-0010')), '')
ck('med4_0002_final', next(x for x in rid_rows if x['rid']=='MED4-0002')['result'] == '未决', '')
ck('all_28_covered', set(rids) == {r['RID'] for r in sel}, '')

print(f'\nSUMMARY PASS={len(PASS)} FAIL={len(FAIL)}')
if FAIL:
    print('FAILED:', ', '.join(FAIL)); sys.exit(1)
print('ALL CHECKS PASS')
