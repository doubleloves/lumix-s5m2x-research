"""Offline structural checks only. Run from repository root with python -B."""
from pathlib import Path
from struct import unpack_from as get
from collections import Counter
from functools import lru_cache
import csv
import mmap
import capstone as cs
import numpy as np

if not __debug__:
    raise RuntimeError('Do not use -O')
here = Path(__file__).resolve().parent
work = Path('work')
path = work/'upd_tools/out/v27_plain'
master = here.parent/'裁定来源.csv'
with master.open(encoding='utf-8-sig', newline='') as f:
    allowed = {r['RID'] for r in csv.DictReader(f) if r['集合']=='主表' and r['此前判定']=='限定' and 'filefields/' in r['独立复算位置']}
with (here/'rid.csv').open(encoding='utf-8-sig', newline='') as f:
    rows = list(csv.DictReader(f))
ids = {r['rid'] for r in rows}
assert len(ids)==len(rows)==32 and ids == allowed
assert ids.isdisjoint('EXIF2-0194 MED-0894 MED-8044 MED-0897'.split())
assert all(list(r)==['rid','test','result','detail','source'] and all(r.values()) and r['result'] in ('吻合','差异','限定','未决') for r in rows)
app = (work/'compress_pr_app.bin').read_bytes()
pb = (path/'09_postboot3_r.bin').read_bytes()
tables = (path/'13_postboot3_r_2.bin').read_bytes()
decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
def op(data, pc):
    ins, = decoder.disasm(data[pc:pc+4],pc)
    return ins.mnemonic+' '+ins.op_str

# A64 BL imm26, with sign extension in units of 4 bytes.
words = np.frombuffer(app, dtype='<u4')
assert len(app)==36160000
indices = np.flatnonzero((words>>26)==37)
targets = indices+((words[indices]<<6).astype('i4')>>6)
for target,expected in [(0x99ad90,[0x4aa45c]),(0x4aa2c0,[0x3c6cf0]),(0x3c6b00,[0x3c95d8]),(0x3c9460,[0x3c9654]),(0x3c9610,[])]:
    assert list(indices[targets==target//4]*4)==expected
assert 0x11ca36000+0x3c6b00==0x11cdfcb00
def reaches(start, goal, end):
    # Treat calls as returning. Reject cycles, indirect jumps and early exits.
    active=set()
    @lru_cache(None)
    def walk(pc):
        if pc==goal:
            return True
        assert start<=pc<end and pc not in active
        active.add(pc)
        name,args=op(app,pc).split(' ',1)
        assert name not in ('ret','br','udf','blr')
        if name=='b' or name.startswith(('b.','cb','tb')):
            assert walk(int(args.rsplit('#',1)[1],0))
        if name!='b':
            assert walk(pc+4)
        active.remove(pc)
        return True
    assert walk(start)
reaches(0x3c6b00,0x3c6cf0,0x3c6e80)
reaches(0x4aa2c0,0x4aa45c,0x4aa568)
assert get('<Q',app,0x4abdf0)==get('<Q',app,0x4ac0a8)
def check(data, checks):
    for pc, expected in checks.items():
        assert op(data,pc)==expected,(hex(pc),op(data,pc))
check(app,{
    0x3c9464:'ldr w1, [x0, #8]',0x3c9468:'cmp w1, #4',0x3c9470:'b.ls #0x3c94b4',0x3c9474:'cmp w1, #6',
    0x3c947c:'b.lo #0x3c959c',0x3c95ac:'bl #0x3c6ea0',0x3c6ea8:'mov w0, #2',0x3c6eb8:'cbz x2, #0x3c6ecc',0x3c6ec8:'br x2',
    0x3c94b4:'cmp w1, #1',0x3c94b8:'b.eq #0x3c95b8',0x3c9644:'bl #0x12f780',0x3c966c:'bl #0x12f780',0x3c9674:'b #0x3c964c',
    0x3c6b44:'ldr w0, [x19, #0x490]',0x3c6dbc:'cmp w0, #8',0x3c6dc0:'b.eq #0x3c6b64',0x3c6b64:'strh w0, [x1, #0x24e]',
    0x3c6c10:'ldr w1, [x19, #0x46c]',0x3c6c14:'cbnz w1, #0x3c6de4',0x3c6de4:'ldr w0, [x19, #4]',0x3c6de8:'cbz w0, #0x3c6c60',
    0x3c6dec:'mov w3, #0x45d',0x3c6c18:'ldr w24, [x19, #0x4dc]',0x3c6c1c:'cmp w24, #0xa',0x3c6c20:'ccmp w24, #0x19, #4, ne',0x3c6e08:'bl #0x4fcd60',
    0x4aa530:'mov w25, #0x400',0x4aa560:'mov w25, #0x32d',0x4aa2fc:'mov w25, #0x285',0x4aa308:'mov w25, #0x200',
    0x4aa4f4:'strh w2, [x4, #8]',0x4aa50c:'strh w1, [x2, #0x18]',0x4aa514:'strh w0, [x1, #0x28]',
    0x4aa338:'bl #0x4abda0',0x4aa33c:'mov x20, x0',0x4abdb0:'mov w2, #0x128',0x4ac050:'mov w2, #0x128',
    0x4ac054:'mov x1, #0x68',0x4ac058:'umaddl x0, w0, w2, x1',0x99adbc:'bl #0x4ac040',0x99adcc:'ldr x19, [x0, #8]',
    0x29da20:'ldrh w0, [x19, #0x10]!',0x29da40:'strb w21, [x19, #2]'})
for tag,a,b in [(0x10f,0x1191e4,0x1192c8),(0x110,0x119284,0x119214),(0x111,0x1191f4,0x1192d8),(0x112,0x119294,0x119224)]:
    for pc,choice in [(a,2),(b,4)]:
        check(app,{pc-4:f'mov w1, #{choice}',pc:f'mov w0, #{tag:#x}',pc+4:'bl #0x29d9d0'})
check(pb,{
    0x4b8944:'bl #0x4c78b0',0x4c78e8:'mov w0, #0x55',0x4c78d8:'mov w23, #2',0x4c78f4:'str w0, [x21, #8]',0x4c78f8:'str w23, [x21, #0x18]',
    0x4b8968:'bl #0x4c8550',0x4b8974:'bl #0x4bbd40',0x4b89bc:'bl #0x4bbf40',0x4b89cc:'bl #0x4bc120',0x4ba200:'mov w1, #0x10',
    0x4bbda4:'bl #0x4bb2f0',0x4bbdc4:'bl #0x4bb2f0',0x4bbde4:'bl #0x4bb2f0',0x4bb268:'blr x5',0x4bb25c:'ldr w4, [x3, #8]',
    0x4bc020:'ldr w1, [x21, #0x244]',0x4bc024:'bl #0x4ca0c0',0x4bc010:'ldr w1, [x21, #0xdc]',0x4bbf88:'ldr x0, [x20, #0x40]',
    0x4c7a98:'ldr x3, [x1, #0xc8]',0x4c7aa0:'ldr x3, [x3, #8]',0x4c7aac:'ldrh w1, [x1]',0x4c4514:'cbz x0, #0x4c457c',0x4c4588:'str wzr, [x3, #4]',0x4c4590:'bl #0x4c40f0',
    0x4c46e0:'bl #0x4c40f0',0x4c47d8:'bl #0x4c40f0',0x4c4a78:'bl #0x4c40a0',0x4c411c:'ldrh w1, [x21, #2]',0x4c40c0:'ldrh w1, [x19, #2]',
    0x4c8114:'ldr w2, [x1, #0x14]',0x4c8118:'str w2, [x0, #0x34]',0x4bbeb4:'mov w2, #0x1800',0x4bbebc:'and w0, w0, #0xfffffe00',0x4bbed4:'and w2, w1, #0xfffffe00',
    0x4bc13c:'ldr x0, [x2, #0x98]',0x4bc144:'ldr x0, [x19, #0xa0]',0x4bc14c:'ldr w0, [x22, #0xab4]',0x4bc154:'add x22, x21, #0x30',0x4bc1a0:'ldr x0, [x19, #0x118]',0x4bc1a8:'ldr x0, [x19, #0x120]',0x4bc1b4:'ldr w1, [x22, #4]',0x4bc21c:'ldr w1, [x21, #0x20]'})

def table(pool,offset,count):
    assert get('<Q',pb,pool)[0]-0x121576000==offset
    entries=[get('<HHII4xQ',tables,offset+i*24) for i in range(count)]
    return {tag:(typ,n,v,fn-0x11f416000) for tag,typ,n,v,fn in entries}
raw=table(0x4c85b0,0x8a08d0,59)
sub=table(0x4c85b8,0x8a1158,6)
exif=table(0x4c85c0,0x8a0e58,32)
jmain=table(0x4c82f0,0x89eec0,19)
thumb=table(0x4c8318,0x89f088,8)
assert raw[0x64]==(4,1,0x40,0x4c4420) and sub[0x120]==(7,0,0x2d8,0x4c44e0)
assert 0x120 not in raw and 0x111 not in raw and 0x117 not in raw
assert raw[0x2e]==(7,0,0x98,0x4c5500) and raw[0x127]==(7,0,0x118,0x4c5500)
assert sub[0x124]==(7,0,0x108,0x4c5500) and raw[0x118]==(4,1,0x88,0x4c4420)
for t in (raw,jmain):
    assert [t[k][::3] for k in (0x10f,0x110,0x112)]==[(2,0x4c4690),(2,0x4c4790),(3,0x4c4a40)]
assert thumb[0x112]==raw[0x112] and [thumb[k][2] for k in (0x201,0x202)]==[0x48,0x50]

def directory(buf,offset,t,skip=()):
    n=get('<H',buf,offset)[0]
    items=[get('<HHII',buf,offset+2+12*i) for i in range(n)]
    assert [row[:2] for row in items]==[(tag,v[0]) for tag,v in t.items() if tag not in skip]
    return {row[0]:row[1:] for row in items}
def jpeg(buf,start):
    assert buf[start:start+4]==b'\xff\xd8\xff\xe1' and buf[start+6:start+16]==b'Exif\0\0II*\0'
    limit=start+4+get('>H',buf,start+4)[0]
    base=start+12
    directory(buf,base+8,jmain,(0x13e,0x13f,0x211,0x8825))
    off=get('<I',buf,base+10+15*12)[0]
    td=directory(buf,base+off,thumb)
    first=base+td[0x201][2]
    end=first+td[0x202][2]
    assert base < first < end <= limit
    assert buf[first:first+2]==b'\xff\xd8' and buf[end-2:end]==b'\xff\xd9'
with (work/'photos/P1074777.RW2').open('rb') as rf, (work/'photos/P1074903.JPG').open('rb') as jf, mmap.mmap(rf.fileno(),0,access=mmap.ACCESS_READ) as r, mmap.mmap(jf.fileno(),0,access=mmap.ACCESS_READ) as j:
    assert r[:8]==b'IIU\0\x18\0\0\0'
    header=get('<Q',pb,0x4ba218)[0]-0x121576000
    assert header>=0 and tables[header:header+16]==r[8:24]
    top=directory(r,24,raw)
    assert top[0x64][2]==0x684 and top[0x8769][2]==0xeda
    s=directory(r,0x684,sub)
    directory(r,0xeda,exif,(0xa500,))
    assert s[0x120]==(7,2048,0x6d2) and s[0x125]==(4,2,0xed2) and s[0x124][1:]==(0,0)
    assert get('<H',r,0x6da)[0]==89 and 0x6d2+2048==0xed2==0xeda-8
    assert top[0x2e]==(7,466711,0x1800) and top[0x127]==(7,4191744,0x73800)
    align=lambda v:(v+511)&~511
    assert 0x1800+align(466711)==0x73800 and 0x73800+align(4191744)==top[0x118][2]==0x472e00
    jpeg(j,0)
    jpeg(r,0x1800)
    assert r[0x73800:0x73804]==b'\xff\xd8\xff\xdb'
    pos=0x73802
    while r[pos+1]!=192:
        assert r[pos]==255 and r[pos+1]!=218
        pos+=2+get('>H',r,pos+2)[0]
    assert get('>HH',r,pos+5)[::-1]==get('<II',r,0xed2)==(6000,4000)
    eoi=r.rfind(b'\xff\xd9',0x73800,0x472e00)+2
    assert eoi-0x73800==4191269 and 0x472e00-eoi==475 and any(r[eoi:0x472e00])
print('PASS',len(ids),dict(Counter(r['result'] for r in rows)))
