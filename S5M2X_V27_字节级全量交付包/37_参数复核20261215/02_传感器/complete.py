"""增量核对已有输出与本地反编译证据，幂等合并专题条目，不重新执行 review.py。"""
from pathlib import Path
from collections import Counter
from struct import unpack_from
import csv,re
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
PACK=ROOT/'analysis/443-S5M2X_V27_交付包'
NATIVE=ROOT/'work/check443_1215/native/app'
def load(p):
    with p.open(encoding='utf-8-sig',newline='')as f:return list(csv.DictReader(f))
def save(p,headers,records):
    with p.open('w',encoding='utf-8',newline='')as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(headers.split());w.writerows(records)
master={r['rid']:r for r in load(PACK/'05_数据/master_rows.csv')if r['workflow']in ('WF05','WF07')}
table=HERE/'rid.csv'
old=load(table);cols='rid test result detail source';assert list(old[0])==cols.split()
rows={tuple(r.values())for r in old};assert len(rows)==len(old)
app='work/compress_pr_app.bin'
rom=(ROOT/app).read_bytes();ep=(ROOT/'work/upd_tools/out/v27_plain/18_eep_fix.bin').read_bytes()
def note(keys,method,res,msg,source):
    for k in keys.split():
        assert k in master;rows.add((k,method,res,msg,source))
def ref(x):return app+'@'+x
def decomp(ids,o,tests,result,msg):
    f=NATIVE/f'0x{o:X}.c';s=f.read_text(encoding='utf-8');assert all(t in s for t in tests),(f,tests)
    note(ids,'函数伪代码与原始指令互证',result,msg,ref(hex(o))+' + '+str(f.relative_to(ROOT)))
def raw(o):return unpack_from('<Q',rom,o)[0]
assert [raw(j)for j in (0x83e858,0x83e940,0x83e9a8,0x83e9b0)]==[0x116e602c8,0x116e602c4,0x116e602c4,0x116e602c0]
note('SEN-0010 SEN4-0047','取四个字面量及 str 目标','限定','0x83E830/928/984/990 分别写地址 0x116E602C8/C4/C4/C0。原主表多处是基本块起点，未复验失败时序',ref('0x83E828..0x83E9B0'))
decomp('SEN-0016',0x1010ff0,['param_1 != 0','param_1 != 1','param_2[2]'],'限定','0x1010FF0 首参区分0、1、其它，配置第三个指针供后级。类块首字=1不能直接证明实机接口选择')
decomp('SEN-0017',0x1089190,['0x38','0x3c','0x40','0x44','0x48','0x50'],'限定','输出+4/38/3C/40/44/48为32位，+50为64位，未见此函数写+0')
decomp('SEN4-0186',0x73d560,['0x81','0x2000','11da3b370'],'吻合','每对 u16 组帧 81、地址高、地址低、值低字节，按4字节累积。0x73DC0C 调用，0x11DA3B370 收口')
decomp('SEN5-0007',0x983630,['0x8a','0x8b','0x8c','0x8d','0x8e'],'限定','五次独立字节拷贝，索引2/4 取+8C/+8E，后者另被0x34D870取用')
decomp('SEN4-0043',0x9839b0,['0x9e,0xe','0xac,0xe'],'限定','按两个源首址各拷14 B，旧 A0..BB 把首字换成位于末尾的+BA')
decomp('SEN5-0065',0x9838d0,['0x96','0x4bc0','0x4bc8'],'限定','0x9838D0 第二组只取+90..96四个半字。0x9837E0 才取五个。+4BC0 静态0，条件覆盖未观测')
decomp('SEN5-0078',0x8cdec0,['0x188da','11cf32d40','param_6[1] = xVar4'],'限定','除常规8个区域，5/6/7/0xF/0x12 可经 0x4FCD40 条件分流。静态+188DE=0x0480，其bit7为1，该条件支路不放行')
decomp('SEN4-0066',0x9823d0,['0x18','0x10','return 1;'],'限定','先比较键再判断 mode24。常规未命中时也写回终止下标，必须同时判返回码')
decomp('SEN4-0067',0x9829a0,['0x46','0x3c','param_4 + 0x14'],'差异','末端单字节写参数以半字寻址 +0x14 即字节偏移+0x28，印证输出40 B口径不足')
decomp('SEN5-0067',0xa13770,['param_3[9]','param_3[10]','param_3[7]'],'限定','0xA13978/9C 两次 udiv 后 madd。仅部分分支使用 payload[9]/[10] 相减，且受半尺度与边界处理影响')
decomp('SEN5-0070',0xa9fd50,['0x40 < uVar1','*param_5 = param_1;'],'吻合','周期大于64返回2。周期非零且第4参非零时按低16位位置余数移位并合并，正常写回64位')
decomp('SEN5-0071 AF4-0029',0xa23b40,['param_2[8]','param_2[0xd]'],'限定','确认主分支 +20..34 六个 u32，+38 有 strb 清零证据，不能合计为七个同宽几何值')
decomp('AF4-0068',0x374450,['0x818','0x10) != 0','iVar2 = 0;'],'差异','伪代码末门双重解引用，位4为1时清候选返回值，和0x3745EC csel一致')
decomp('AF4-0041',0x37de40,['0x96b8','0x6c','0x10'],'差异','从当前游标倒查16项，遇同帧无效槽即返回空，不继续找同号旧帧')
assert unpack_from('<H',ep,0x188de)[0]==0x480 and unpack_from('<H',ep,0x4bc0)[0]==0
loc='443交付包 17_ISP页、11_真机服务模式/page_16003000.bin'
for group,want in [('17_ISP页',[3050,3042,3004,2052]),('11_真机服务模式',[2032,2028,2008,1376])]:
    data=(PACK/group/'page_16003000.bin').read_bytes();assert [unpack_from('<I',data,j)[0]for j in(16,100,128,160)]==want
    assert unpack_from('<I',(PACK/group/'page_16000000.bin').read_bytes(),0x224)[0]==1
    assert not any((PACK/group/f'page_{x}.bin').is_file()for x in ['1600e000','1600E000','16022000','16024000'])
note('SEN5-0057','逐页解四个 u32','吻合','+10/+64/+80/+A0 为3050/3042/3004/2052 与2032/2028/2008/1376',loc)
note('SEN5-0058','跨层尺寸勾稽','限定','3042+8=3050、2028+4=2032。两档为h2/h3，未得h1实测。垂直合计2052/1376未唯一定位到某单一模式',loc)
note('SEN5-0059','存档页 +224','限定','两份 u32 都是1，可排除此位单独区分两种已采状态。h1无对照','443交付包 17_ISP页、11_真机服务模式/page_16000000.bin')
note('SEN5-0060 SEN5-0080','核查已保存页的覆盖域','未决','两批均无 1600E000 页，AFPB 区 +800 不能从这些页复核，缺页不等于寄存器零','443交付包 17_ISP页、11_真机服务模式')
note('SEN5-0061','存档覆盖和地址算术','未决','0x16024004−0x16022004=0x2000，两批未含两页，真实字段值不明','443交付包 17_ISP页、11_真机服务模式')
assert all(k in master and r in ('限定','吻合','差异','未决') and all([m,d,s])for k,m,r,d,s in rows)
targets=load(HERE/'targets.csv')
status=[]
for x in targets:
    p=NATIVE/(x['offset']+'.c');status.append([x['rid'],x['offset'],x['topic'],p.is_file(),p.stat().st_size if p.is_file()else 0])
save(HERE/'复算明细/native_index.csv','rid offset topic has_same_entry bytes',status)
if rows!=set(map(tuple,(r.values()for r in old))):save(table,cols,sorted(rows))
ids={r[0]for r in rows};print('行',len(rows),'RID',len(ids),Counter(master[k]['workflow']for k in ids),Counter(r[2]for r in rows),'伪代码同入口',sum(r[3]for r in status))
print('未覆盖 WF05',sorted(k for k,r in master.items()if r['workflow']=='WF05'and k not in ids))
