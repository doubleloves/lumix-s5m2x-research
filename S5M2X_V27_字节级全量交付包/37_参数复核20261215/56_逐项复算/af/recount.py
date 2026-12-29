"""Count historical AF observations from saved measurement fields. No device access."""
import csv
import hashlib
import io
import json
import struct
import sys
from collections import Counter
from fractions import Fraction
from pathlib import Path

OUT = Path(__file__).resolve().parent
R = Path('work/round11')
P = Path('analysis/443-S5M2X_V27_交付包/37_参数复核20261215')
NA = 'NA'
counts = [['组','来源JSON','读取时刻','文件标签','口径','前次组','计数字段','原值','前值','本段','警示数']]
comp = [['组','指标','分子或值','分母','比值%','解释与限制']]
cache = {}


def readcsv(name):
    with (P / name).open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def compare(tag, metric, value, note, den=None):
    pct = f'{value/den*100:.3f}' if den else NA
    comp.append([tag, metric, value, den if den is not None else NA, pct, note])


def sha(data):
    return hashlib.sha256(data).hexdigest()


def group(tag, stem, keys, prev='', kind='单次读取'):
    name = stem + '.json'
    j = json.loads((R / name).read_bytes())
    f = j['fields'] if 'fields' in j else j['b1']['analysis']['fields']
    if 'raw_sha256' in j:
        assert sha(bytes.fromhex(j['raw_hex'])) == j['raw_sha256'], tag
    if prev:
        base, before, _ = cache[prev]
        assert base['timestamp'] < j['timestamp'] and base['version'] == j['version']
        kind = '累计求差'
    if 'diff' in j:
        # The later r6b JSON stores differences already. Verify the original pair.
        assert tag == 'r6b60' and prev == 'r6b30'
        old, diff = (bytes.fromhex(t['raw_hex']) for t in (base, j))
        cur = struct.pack('<128I', *((a+b) % 2**32 for a,b in zip(
            struct.unpack('<128I', old), struct.unpack('<128I', diff))))
        for buf, key in [(old, 'from'), (diff, 'delta'), (cur, 'cur')]:
            assert sha(buf) == j['diff'][key+'_raw_sha256']
        kind = '已差分，直接取值'
    stage = {}
    for k in keys.split():
        val = f[k]
        oldval = before[k] if prev else NA
        x = val-oldval if kind == '累计求差' else val
        assert type(x) is int and x >= 0, (tag,k)
        if not kind.startswith('剔除'):
            stage[k] = x
        counts.append([tag,name,j['timestamp'],j['mode'],kind,prev or NA,k,val,oldval,
                       stage.get(k, NA),len(j['warnings']) if 'warnings' in j else NA])
    cache[tag] = j, f, stage
    return stage


for tag in ('e1','e4'):
    a = group(tag,tag+'_read_v93b','fentry_target_total pas_pre_n pas_pass_n pas_fail_n')
    assert a['pas_pass_n'] + a['pas_fail_n'] == a['pas_pre_n']
    compare(tag,'PAS 失败',a['pas_fail_n'],'早期试验，两个工况分别计数',a['pas_pre_n'])
e = group('e4late','e4_read_v94','ce_s1_total ce_s2_total snap_total ring_hit_n ring_valid_n gate_ent_n')
assert (e['ce_s1_total']+e['ce_s2_total'],e['gate_ent_n']) == (7680,0)
compare('e4late','两处 CE 事件和',e['ce_s1_total']+e['ce_s2_total'],'与早期 E4 分时，入口计数为零')
group('r5bad','r5_read_60p','disp_h18_n disp_n gate_ent_n gate_ext_n',kind='剔除，子计数超过总数')
for tag,stem,prev in [('r460','r4_read_60p',''),('r430','r4_read_30p',''),
        ('r530','r5read_30p_clean',''),('r560','r5read_60p_clean','r530'),
        ('r5I','r5r60_sdm18',''),('r5II','r5r60_sdm18_nop',''),
        ('r5III','r5r60_sdm18_nop_dup','')]:
    keys = 'w20a_total w20a_nz_n gate_ent_n gate_ext_n gate_ext_ret0_n '
    keys += 'g33c440_n w20b_total w20b_nz_n' if tag.startswith('r4') else 'c440_n disp_n disp_h18_n disp_h5_n disp_ho_n'
    a = group(tag,stem,keys,prev)
    assert a['gate_ent_n'] == a['gate_ext_n'] == a['gate_ext_ret0_n']
    compare(tag,'W20A 非零',a['w20a_nz_n'],'计次，另站入口不能逐帧配对',a['w20a_total'])
    if 'disp_n' in a:
        compare(tag,'分发总数减分桶和',a['disp_n']-a['disp_h18_n']-a['disp_h5_n']-a['disp_ho_n'],'保留不同步差额')
    for station, rec in cache[tag][0]['records'].items():
        for i,item in enumerate(rec['records']):
            triple = '/'.join(str(item[k]) for k in ('S98','w20','w21'))
            compare(tag,f'{station} 留样{i+1} S98/w20/w21',triple,'A 同记录，无帧号，含累计窗口时不能专归末段')
        if tag.startswith('r5'):
            pairs = [(item['camD38'],item['camAA0']) for item in rec['records']]
            assert pairs == [(0,5),(0,5)]
            compare(tag,'D38/AA0 成对留样','、'.join(f'{x}/{y}' for x,y in pairs),'A 只确认留样，未记录菜单标签')
assert cache['r560'][2]['gate_ent_n'] == 8 and cache['r5III'][2]['w20a_nz_n'] == 1755
ac = 'cmd_h0 cmd_h1 cmd_h2 cmd_h3 req_h2 b04_tbl3_h1'
group('r6a60','r6a_read_60p',ac)
group('r6a30','r6a_read_30p',ac,'r6a60')
bc = 'c440_n c440_state18_n c548_disp18_n b6b0_h18 gate_ent_n gate_ext_n gate_ret0_n'
group('r6b30','r6b_read_30p',bc)
group('r6b60','r6b_read_60p',bc,'r6b30')
group('r6bI','r6b_read_60p_sdm18',bc)
for tag,stem,prev in [('m30','mini_read_30p',''),('m60','mini_read_60p','m30'),('mI','mini_read_60p_sdm18','m60')]:
    a = group(tag,stem,'b6b0_n b6b0_h18 b6b0_6f0_h0 b6b0_6f0_h1 b6b0_6f0_h2 b6b0_6f0_ho d434_n af50_prev0_to18_n',prev)
    h = sum(v for k,v in a.items() if '6f0_h' in k)
    compare(tag,'6F0=2 / 同直方图',a['b6b0_6f0_h2'],'采用同一组分桶和',h)
    compare(tag,'6F0=2 / 分发计数',a['b6b0_6f0_h2'],'异步分母，仅核历史算式',a['b6b0_n'])
    compare(tag,'直方图减分发计数',h-a['b6b0_n'],'不同计数窗口，不补齐')
a = group('m3','mini3_read_60p','s390_s98_h3 s860_n s860_s98_h2 s860_s98_h3 s860_w20_nz s860_w21_nz s860_pzero_ring_n s860_bfeq_n s860_dup_n s678_n s678_pzero_n a200_n')
assert (a['s860_n'],a['s860_s98_h3'],a['s860_w20_nz']) == (1145,1128,0)
for k in ['gate_ent_n','gate_ext_n','c440_n','b6b0_n','s860_w27','frame_id']:
    assert k not in cache['m3'][1]
    compare('m3',k,NA,'未采或原表无此字段，不能补零')
compare('m3','散焦返回、镜头动作',NA,'未采。A200 分桶不可用')
assert a['s860_s98_h2'] + a['s860_s98_h3'] == a['s860_n']
compare('m3','W20A 非零',a['s860_w20_nz'],'同站计数为零',a['s860_n'])
for k in ['s860_pzero_ring_n','s860_bfeq_n']:
    n,x,y = (a[key] for key in ['s860_n','s860_s98_h3',k])
    compare('m3','S98=3 与 '+k+' 交集界',f'{max(0,x+y-n)}–{min(x,y)}','假定同一批完整计数，不能恢复帧号')
for mode in ('30','60'):
    tag = 'm4'+mode
    a = group(tag,'mini4_read_'+mode+'p','s1_n s2_hit_n s2_valid_n s2_invalid_n s4_att_n s4_dedup_skip_n s5_ok_n s6_snap_n')
    assert a['s2_hit_n'] == a['s2_valid_n'] + a['s2_invalid_n']
    compare(tag,'有效 / 命中',a['s2_valid_n'],'两臂工况不同',a['s2_hit_n'])
    compare(tag,'有效 / 查询',a['s2_valid_n'],'含未命中',a['s1_n'])
kc = 'm5_n m5_key_eq_snap_n m6_hit_n m6_invalid_n m6_other_valid_n'
group('m5mix','mini5_read_60p',kc,kind='剔除，混合累计')
for tag,stem,prev in [('m5I','mini5_read_60p_clean',''),('m5II','mini5_read_60p_nop','m5I')]:
    a = group(tag,stem,kc,prev)
    compare(tag,'有效 / 命中',a['m6_hit_n']-a['m6_invalid_n'],'命中减无效，非相位准确率',a['m6_hit_n'])
for tag,stem,prev in [('m6II','mini6_read_60p',''),('m6III','mini6_read_60p_dup_nop','m6II')]:
    a = group(tag,stem,'v1_n v1_pzero_n v2_n v2_w20_nz v2_w21_nz v2_dup_n v2_s98_h3 v4_hit_n v4_invalid_n v5_f40w_n',prev)
    compare(tag,'环非空',a['v1_n']-a['v1_pzero_n'],'V1 分母',a['v1_n'])
    compare(tag,'W20 非零',a['v2_w20_nz'],'V2 分母',a['v2_n'])
    f = cache[tag][1]
    compare(tag,'末值 S98/W20/W21/dup','/'.join(str(f['v2_last_'+k]) for k in ['s98','w20','w21','dup']),'A 同站末次报告，非帧序列')
assert (a['v1_n'],a['v2_n'],a['v2_w20_nz']) == (1447,1416,1231)
for tag,stem,prev in [('pg60','postgate_read_60p',''),('pgAF','postgate_read_after_af','pg60')]:
    a = group(tag,stem,'p1_n p2_n p3_n p3_slot_nz p4_n p4_out80_main01 p4_out80_six p5_n p6_n p7_n b_cov_n b_skip_n b_empty_n',prev)
    f = cache[tag][1]
    compare(tag,'P2 末 B8',f['p2_sb8'],'A 无对应 AF 区域菜单值')
    compare(tag,'P7 次数',a['p7_n'],'同轮计数，无镜头归因')
    compare(tag,'P5 末 B0/D0/BC',f"{f['p5_sb0']}/{f['p5_sd0']}/{f['p5_sbc']}",'A 不拼接 P7 末值')
    compare(tag,'P7 末 B0/D0',f"{f['p7_sb0']}/{f['p7_sd0']}",'A 不拼接 P5 末值')
    compare(tag,'P4 主类',a['p4_out80_main01'],'事件占比',a['p4_n'])
    compare(tag,'P4 其他类',a['p4_n']-a['p4_out80_main01']-a['p4_out80_six'],'按互斥分类计算',a['p4_n'])
    compare(tag,'P6 / P5',a['p6_n'],'仅计数，排除全部 P6 数值字段',a['p5_n'])
    compare(tag,'P5 减 P6',a['p5_n']-a['p6_n'],'推算，假定双出口穷尽且同窗，非实发量',a['p5_n'])
    compare(tag,'P5 末 B0−D0',f['p5_sb0']-f['p5_sd0'],'A 同站末值不求差')
    compare(tag,'P7 末 B0−D0',f['p7_sb0']-f['p7_sd0'],'A 与 P5 不同时')
    compare(tag,'P7 末 D9/DA/DB','/'.join(str(f['p7_'+k]) for k in ['d9','da','db']),'A 方向及到位字段，非动作计数')
assert (a['p4_n'],a['p4_out80_main01'],a['p5_n'],a['p6_n']) == (2988,481,812,1)
g = group('prov','prov_read_60p','pb_n pb_n_sdm10 pb_n_sdm18 pbpass_n gw_n gw_n_sdm10 gw_n_sdm18 fe_n fe_n_sdm10 fe_n_sdm18 snap_n snap_ac_changes bld_n bld_key_changes q_n qh_n qv_n pa_n pa_ac_changes')
compare('prov','变化次数减总数',g['bld_key_changes']-g['bld_n'],'存在不一致，不能作为逐帧有效率')
compare('prov','FE 末 eSM',cache['prov'][1]['fe_esm'],'与 exit 另轮，未与传感器帧配对')
for tag,stem in [('ex60','exit_read_60p'),('exPreview','exit_read_60p_preview_noA1')]:
    a = group(tag,stem,'x1_n x2_n x2_nzero x3_n x4_n x6_n x6_nz560 x7_n x8_n x8_nz560 x9_n x12_n cov_n')
    f = cache[tag][1]
    rows = [f[f'cov_row{i}'] for i in range(19)]
    assert rows == [41]*19
    compare(tag,'内部格末次行和',sum(rows),'19 行各 41，未测画面几何或历帧覆盖',41*19)
    compare(tag,'X1 末 eSM/T0',f"{f['x1_esm']}/{f['x1_t0sdm']}",'历史测量，不能反推录像全程')
    compare(tag,'X6 / X1',a['x6_n'],'同轮不同站，不换算为镜头动作',a['x1_n'])
    compare(tag,'X6 减 X12',a['x6_n']-a['x12_n'],'观测窗口错开，不作漏发数')
    compare(tag,'X7 末 B0/D0/BC',f"{f['x7_sb0']}/{f['x7_sd0']}/{f['x7_sbc']}",'A 同站旧状态，缺同帧刷新顺序')
    compare(tag,'X8 非零',a['x8_nz560'],'X8 分母，X9 为读回',a['x8_n'])
    val = int(Fraction((f['x7_sb0']-f['x7_sd0'])*10, f['x7_sbc']))
    compare(tag,'X7 归一化重算',val,'向零截断，旧估计 '+str(cache[tag][0]['analysis']['x7']['s30_est'])+'，非镜头步数')
    assert val == {'ex60':0,'exPreview':-330}[tag]

photos = readcsv('07_照片/明细/samples.csv')
exposures = Counter((Fraction(r['exposure_s']),Fraction(r['aperture']),int(r['ISO'])) for r in photos)
photo_table = [['快门秒','光圈','ISO','行数']] + [[s,float(f),i,n] for (s,f,i),n in sorted(exposures.items())]
assert (len(photos),len(exposures)) == (16,9)
assert all(Fraction(*map(int,r['SOF'].split('×'))) == Fraction(3,2) for r in photos)
iso = readcsv('02_传感器/复算明细/iso.csv')
frac = readcsv('02_传感器/复算明细/fraction.csv')
sdm = readcsv('01_PD/03_原生SDM.csv')
esm = {int(r['eSM']):int(r['T0']) for r in readcsv('02_传感器/复算明细/esm.csv')}
af = {r['标签']:r for r in readcsv('15_对焦显示/AF汇总.csv')}
pd = readcsv('15_对焦显示/PD模式.csv')
assert [int(r['索引']) for r in pd] == list(range(7))
assert (len(iso),len({r['ISO'] for r in iso}),len(frac)) == (52,47,12)
assert (af['0x100001B']['非全零份数'],af['0x100001B']['长度']) == ('0','3120')
assert (int(af['0x1000012']['长度'])-4)//4 == 315
native = [r for r in sdm if r['h']=='1']
without = sum(r['字节8E']=='0' for r in native)
assert len(native)==10 and without==6
compare('原生表','h=1 且标志为零',without,'01_PD 原生表，不能单凭 h 判定 PAS',len(native))
for i in (42,46):
    r = next(row for row in sdm if int(row['id'])==esm[i])
    compare('原生表',f'eSM={i} 对应 T0/h/v',f"{esm[i]}/{r['h']}/{r['v']}",'02 传感器和 01_PD 原生静态表，独立于历史试验')
compare('显示','非零导出行数',int(af['0x1000012']['非全零份数']),'1264 B 的显示数据，非网格坐标',146)
compare('显示','相位帧非零导出行数',int(af['0x100001B']['非全零份数']),'仅 15 专题的导出批次',146)
compare('照片','不同曝光组合',len(exposures),'3:2 样本行，未含测光权重或同步帧号')
compare('照片','ISO 不同数值',len({r['ISO'] for r in iso}),'52 行，重复值不能唯一定位表项')

rid = list(csv.reader((OUT/'rid.csv').read_text(encoding='utf-8-sig').splitlines()))
assert rid[0] == ['rid','test','result','detail','source']
assert len(rid)==11 and {r[0] for r in rid[1:]} == set('AF5-0030 AF5-0015 AF5-0016 AF4-0334 AF4-0335 AF2-0007 AF-0013 AF2-0014 AF2-0015 AF4-0287'.split())
assert all(len(r)==5 and all(r) and r[2] in {'未决','吻合','限定','差异'} for r in rid[1:])
assert sys.argv[1:] in ([],['--check'])
for name,rows in [('counts.csv',counts),('comparison.csv',comp),('photos.csv',photo_table)]:
    text = io.StringIO(newline='')
    csv.writer(text,lineterminator='\n').writerows(rows)
    data = text.getvalue().encode('utf-8')
    if sys.argv[1:]:
        assert (OUT/name).read_bytes() == data, name
    else:
        (OUT/name).write_bytes(data)
print('PASS',len(cache),'JSON',len(counts)-1,'counters',len(comp)-1,'comparisons',len(exposures),'exposures',len(rid)-1,'RID')
