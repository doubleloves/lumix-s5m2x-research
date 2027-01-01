"""只读核验。--emit 首次生成本目录中尚不存在的结果表。未载入项目脚本。"""
import csv, hashlib, io, json, re, struct, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
emit = sys.argv[1:] == ['--emit']
assert sys.argv[1:] in ([], ['--emit']) and __debug__
tables = {}
def tab(name, columns, rows):
    target = HERE / (name+'.csv')
    data = [columns.split()] + list(rows)
    assert all(len(r)==len(data[0]) for r in data), name
    out = io.StringIO()
    csv.writer(out,lineterminator='\n').writerows(data)
    raw=out.getvalue().encode('utf-8-sig')
    if emit and not target.exists():
        with target.open('xb') as f: f.write(raw)
    assert target.read_bytes()==raw, name
    tables[name]=len(data)-1

def S(x): return '/'.join(map(str,x))
def hx(x): return '0x%X'%x
def H(x): return hashlib.sha256(x).hexdigest()[:16]
def u(data,i,fmt='I'): return struct.unpack_from('<'+fmt,data,i)[0]
def multi(data,i,fmt):return struct.unpack_from('<'+fmt,data,i)
src=ROOT/'analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md'
lines=src.read_bytes().splitlines(True)
chapter=b''.join(lines[51597:52705])
assert H(chapter)=='ebd6f53d7de70997' and len(chapter)==123045
text=chapter.decode()
heads={m[1]:i for i,x in enumerate(text.splitlines(),51598) if (m:=re.match(r'^##+ (119\.[0-9.]+) ',x))}
assert len(heads)==131
sources=[('443 章119',H(chapter),len(chapter),'51598–52705 行，含末行终止符')]
def source(path):
    data=(ROOT/path).read_bytes()
    sources.append((path,H(data),len(data),'文件级，仅抽核影像相关字段'))
    return data
def probe(v,stem='read',mode='60p'):
    return json.loads(source(f'work/s9port/probe/v{v}/{stem}_v{v}'+(f'_{mode}' if mode else '')+'.json'))

app=source('work/compress_pr_app.bin')
assert H(app)=='75a4946f2b762f0b'
sdm=[]
for i in range(24):
    k,p=multi(app,0x20c4320+16*i,'QQ')
    assert k==i
    p-=0x11ca36000
    flags=app[p+0x8a:p+0x90]
    px=multi(app,p+0x90,'5H')
    assert px[2]==2 and px[3] in (4,6,12) and px[4]==0
    sdm.append((i,hx(p),*multi(app,p+0x24,'2H'),*flags,*px,S(multi(app,p+0x9e,'7H')),S(multi(app,p+0xac,'7H')),'119.13.1/33.3/34.1 原生，未套用361'))
assert [x[0] for x in sdm if x[8]]==[1,12,13,23]
assert [x[0] for x in sdm if x[6] and not x[8]]==[0,7,8,11,18,19,20,22]
tab('03_原生SDM','id app文件偏移 h v 字节8A 字节8B 字节8C 字节8D 字节8E 字节8F 起点0 起点1 H间隔 V0间隔 V1间隔 out1七个u16 out2七个u16 适用范围',sdm)
g=[multi(app,0x1500cf8+i*20,'5I') for i in range(10)]
cases=[('361+T0',6064,0),('SDM23窗口1336候选',334,334),('A0模型',334,334),('A2模型',72,72)]
rows=[]
for case,a,b in cases:
    for k,g40,g48,c3,c4 in g:
        w=[6064//(4*(1+v)) for v in (g40,g40,g48,g48)]
        # 9D65CC–DC + 9D6648–50。当前8-bit、512 B分支强制奇数块。
        plain=[(x+511)//512*512 for x in w]
        st=[((x+511)//512 | 1)*512 for x in w]
        h=[a,b,a,b]
        sizes=[x*y for x,y in zip(st,h)]
        n=sum(sizes)
        assert (n>2**22)==(case=='361+T0')
        rows.append((case,k,g40,g48,c3,c4,S(w),S(st),S(h),S(sizes),n,hx(n),f'{n/2**20:.5f}',2**22-n,'超限' if n>2**22 else '容量内',S(plain),sum(x*y for x,y in zip(plain,h)),'119.13.1–3。假定四通道且rectW=6064，未证明实际档位'))
tab('04_十档容量','场景 K G40 G48 列3 列4 W四路 行距B H四路 四路字节 需求B 十六进制 MiB 余量B 容量判定 对照普通对齐行距B 未补奇数块对照B 边界',rows)
assert rows[2][10]==rows[0][10]==12419072 and rows[2][16]==9314304

v74=probe(74,mode='30p')
v90,v91,v92=[probe(i) for i in (90,91,92)]
stage=probe(92,'stage','')
pre=stage['v91_residual']
assert pre['cave_intact'] and len(pre['v91_only_active'])==6 and all(pre['anchors_active'].values())
start=bytes.fromhex(pre['pre_hole_v91']['raw_hex'])
end=bytes.fromhex(v92['v91_anchors']['raw_hex'])
assert all(u(r,i*64)==0xf9a1+i for i in range(4) for r in (start,end))
assert v74['lr']['gate_lr_file']==[0x388384]*4 and v74['counts']==dict(h1_pdgate=1894,h2_pathb=0)
obs=[]
def check(version,d,layout):
    blob=bytes.fromhex(d['raw'])
    assert not d['blind']
    for group,names in layout.items():
        for item in names.split():
            off,key,*length=item.split(':')
            pos=int(off,16)
            val=u(blob,pos,'Q' if length else 'I')
            assert d['fields'][key]==val,(version,key)
            obs.append((version,group,hx(pos),key,'u64' if length else 'u32',val,hx(val),'原始块与fields一致，单次末值按各自采样时点解释'))
check('v90',v90,{'119.2 前置':'4:pblm_total c:pblm_pass 44:cec_c1_total 48:cec_c1_last 4c:cec_c2_total 50:cec_c2_last c4:statpas_total','119.2 后续':'60:af_gate_total 84:cee_c1_total 8c:cee_c2_total a0:slot_total b8:af_main_total bc:af_main_last_lr_lo e0:publish_total'})
check('v91',v91,{'119.2 组':'4:a5_total 14:a5_g40 18:a5_g48 1c:a5_f0c 20:a5_f28 28:a5_g1c10 30:a5_g2ok_n 38:a5_lr_video_n','119.3.3 调用1':'44:c1_pre_total 48:c1_ret_total 4c:c1_last 50:c1_product:q 58:c1_a 5c:c1_b 60:c1_c 64:c1_d 68:c1_ctx:q','119.3.3 调用2':'84:c2_pre_total 88:c2_ret_total 8c:c2_zero_n 90:c2_last 98:c2_product:q a0:c2_a a4:c2_b a8:c2_c ac:c2_d b0:c2_post_a b4:c2_post_b b8:c2_post_c bc:c2_post_d','119.3.2 分流':'c4:path_total c8:path_ctx:q d0:path_w4 d4:alt_total dc:statpas_total e8:pblm_total ec:pblm_pass f4:pblm_a2a3 f8:pblm_b2b3 fc:path_begin_in_lo'})
check('v92',v92,{'119.10 PATH':'4:path_total 8:path_ctx_lo c:path_product_lo 10:path_record_lo 14:path_ctx0 18:path_w4 1c:rec_c98 20:rec_ca4 24:rec_cb0 28:rec_cbc 2c:rec_1c6c 30:rec_1c68','119.10 产品':'44:fentry_total 4c:call80b_total 54:fill_call_total 58:fill_call_w4 5c:fill_cpy_total 60:fillcpy_record_lo 64:fillcpy_w4 68:fillcpy_pre_gate','119.10 End与流':'84:end_total 88:end_gate_nz 8c:end_record_lo 90:end_gate_last c4:ctx_wr_total c8:ctx_wr_ctx_lo cc:ctx_wr_product_lo d0:ctx_wr_proc_id d4:ctx_wr_record_lo','119.11.1 容量与入口':'104:pas_gate_total 108:pas_addr:q 110:pas_size 114:pas_limit 144:flags_total 148:flags_u32 14c:flags_taken_n 184:gate_total 188:gate_c98_zero_n 18c:gate_ca4_zero_n'})
tab('05_计数原始块','版本 位置 raw内偏移 字段 类型 十进制 十六进制 核验',obs)
delta=[]
for key,off in [('c1_pre',0x44),('c1_ret',0x48),('c2_pre',0x84),('c2_ret',0x88),('c2_zero',0x8c),('旧PATH',0xc4),('alt',0xd4),('StatPas',0xdc),('pblm',0xe8),('pblm_pass',0xec)]:
    a,b=u(start,off),u(end,off)
    delta.append((key,hx(off),a,b,b-a,'v91布局。起点与终点跨越主计数窗口，非同步帧'))
tab('06_旧计数差分','旧计数器 u32偏移 v92前值 v92后值 差额 统计限制',delta)
assert [r[4] for r in delta]==[1031]*4+[185,138,0,3826,1135,1135]
assert multi(end,0xa0,'4I')==multi(end,0xb0,'4I')==(4,8,4,8)
f=v92['fields']
assert u(end,0x98,'Q')==f['path_product']==f['path_record']+0x1c68
assert f['path_record']==0x117b74398+3*0x22b8
assert f['gate_total']-f['gate_c98_zero_n']-f['gate_ca4_zero_n']==893==f['path_total']==f['flags_taken_n']
assert f['fentry_total']==f['fill_call_total']==f['fill_cpy_total']==f['end_gate_nz']==47
assert f['pas_gate_total']==893*4 and f['pas_limit']==4096*334
assert u(start,0x90)==u(end,0x90)==0
ring=json.loads(source('work/run_802/out/pre.json'))
assert ring['ring_index']==5 and len(ring['ring'])==8
for i,r in enumerate(ring['ring']):
    assert r['hdr']==0x11e55d10+0x288*i and r['size']==int(r['tag'],16)==2**22
    assert int(r['addr'],16)==0x45f6a1800+0x400080*i
assert int(ring['ring'][6]['addr'],16)==f['pas_addr']
rows=[]
for i,ch in enumerate((0,1,0,1,2,3,2,3)):
    st=(1536,1536,512,512)
    offset=sum(st[:ch])*334+(i//2%2)*st[ch]
    end_excl=offset+332*st[ch]+(1516 if ch<2 else 505)
    assert offset%32==0 and end_excl<=0x14e000
    rows.append((i,ch,i//2%2,st[ch],167,hx(offset),hx(f['pas_addr']+offset),hx(end_excl),'119.18/21/32 静态重算，以v92末槽为算例'))
tab('07_八条带','unit 通道 行奇偶 通道行距B 行数 槽内偏移 示例首地址 末数据后偏移 条件',rows)
assert rows[-1][6]=='0x460FC6100'
with (ROOT/'work/photos/P1074777.RW2').open('rb') as photo:
    photo.seek(0x301e)
    block=photo.read(0x6000)
assert [i for i in range(0,len(block)-2,2) if u(block,i,'H')==0xb64]==[0xb02]
assert multi(block,0xb02,'2H')==(0xb64,0x50)
sources.append(('work/photos/P1074777.RW2',H(block),len(block),'仅统计[0x301E,0x901E)片段摘要，键0xB64位于片内0xB02'))
af=[multi(app,0x1148ae8+8*i,'I4B') for i in range(9)]
assert [row[0] for row in af]==list(range(9)) and [x[2] for x in af]==[0,0,0,1,1,1,0,0,0]
tab('08_AF状态表','状态98 表内加4 表内加5初始w20 表内加6 表内加7 分支限制',[(i,*r[1:],'119.37。取表后还有重算、状态7分支、条件清零及mode5特例') for i,r in enumerate(af)])
assert multi(app,0x1500ce0,'6I')==(4,0,0,6,5,4)
assert multi(app,0x14f4df0,'28H')[18:26:7]==(800,1800)
assert 2*(20+41*19*8)==0x30d8 and 0xaeac+0x30d8==0xdf84 and 0xdf86+41*19<=0xe2b8
assert [u(app,0x209e810+4*k) for k in (30,34,42,46,52,66)]==[13,1,18,7,65535,13]
tab('09_证据指纹','本地资料 SHA256前16 参与摘要字节 范围',sources)
if not emit:
    def manual(name):
        data=list(csv.reader((HERE/name).read_text(encoding='utf-8-sig').splitlines()))
        assert all(len(r)==len(data[0]) and all(v.strip() for v in r) for r in data),name
        tables[name]=len(data)-1
        return data[1:]
    sec=manual('01_逐节裁决.csv')
    assert {r[0] for r in sec}==set(heads)
    assert all(heads[r[0]]<=int(r[1])<=52705 for r in sec)
    gate=manual('02_门表裁决.csv')
    target={m[1] for m in re.finditer(r'^\| ([A-FS]\d+(?:-E5)?) ',''.join(l.decode() for l in lines[51730:51797]),re.M)}
    assert {r[0] for r in gate}==target and len(gate)==len(target)
    assert all(lines[int(r[1])-1].decode().startswith('| '+r[0]+' ') for r in gate)
    other=manual('10_未决观测.csv')
    assert len(set(r[0] for r in other))==17
    rid=manual('rid.csv')
    index={r[0] for r in csv.reader((src.parents[1]/'05_数据/deep_rows_v2.csv').read_text(encoding='utf-8-sig').splitlines()) if r}
    assert len({x[0] for x in rid})==len(rid) and all(r[0] in index and r[2] in ('吻合','差异','限定','未决') for r in rid)
    targets=manual('targets.csv')
    assert len(set((r[1],int(r[2],16)) for r in targets))==len(targets)
    assert all((r[0] in index or r[0][1:] in heads) and r[1] in ('app','rtos','pb1') and int(r[2],16)%4==0 for r in targets)
    for p in HERE.iterdir():
        if p.suffix in ('.csv','.md'):
            assert not re.search(r'[a-fA-F0-9]{32}|(?:\d+\.){3}\d+|https?://|--apply',p.read_text(encoding='utf-8-sig')),p.name
print('核验通过',tables)
