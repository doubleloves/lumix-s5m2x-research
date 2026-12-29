"""Offline verification. Run from repository root with the project Python and -B."""
from collections import Counter
from itertools import combinations
from pathlib import Path
from struct import unpack_from as unpack
import csv
import capstone as cs
import numpy as np

if not __debug__:
    raise RuntimeError('Do not disable checks with -O')
here = Path(__file__).resolve().parent
root = Path.cwd()
work = root / 'work'
package = root / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215'
expected = dict(zip('EXIF2-0194 MED-0894 MED-8044 MED-0897 MISC-0119 EEPR-0085 EEPR-0086 VDSEM-0101 VDSEM-0103 VDSEM-0107'.split(),
                    '差异 差异 差异 未决 未决 未决 未决 限定 差异 差异'.split()))
with (here/'rid.csv').open(encoding='utf-8-sig', newline='') as f:
    rows = list(csv.DictReader(f))
assert len(rows) == 10 and {r['rid']:r['result'] for r in rows} == expected
assert all(list(r) == 'rid test result detail source'.split() and all(r.values()) for r in rows)
with (package/'全量逐项复核.csv').open(encoding='utf-8-sig', newline='') as f:
    refs = {r['RID']:r['工作流'] for r in csv.DictReader(f) if r['RID'] in expected}
assert refs == {k:('WF08' if k.startswith(('EXIF','MED')) else 'WF12' if k.startswith('MISC') else 'WF16') for k in expected}
assert (here/'README.md').is_file()

def component(v, name, twin=False):
    folder = work/(f'featurerm/s5m2_v{v+10}_plain' if twin else f'upd_tools/out/v{v}_plain')
    path, = folder.glob('??_'+name+'.bin')
    return path.read_bytes()

def num(data, pos, fmt='I'):
    return unpack('<'+fmt, data, pos)[0]

pb, data = component(27,'postboot3_r'), component(27,'postboot3_r_2')
app = (work/'compress_pr_app.bin').read_bytes()
decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
def instruction(blob, pc, target):
    i, = decoder.disasm(blob[pc:pc+4], pc)
    assert f'{i.mnemonic} {i.op_str}' == target, (hex(pc),i.mnemonic,i.op_str,target)

for src,dst in [(0x4b8490,0x4c7670),(0x4b84bc,0x4c8210),(0x4b84cc,0x4bbb90),(0x4bbbb4,0x4bb8c0),
                (0x4bb910,0x4c3b30),(0x4bb92c,0x4c3ba0),(0x4bb960,0x4bb560),
                (0x4bb588,0x4c3c80),(0x4bb5d4,0x4bb4b0),(0x4bb4d0,0x4ca150),
                (0x4bb5f4,0x4bb2f0),(0x4bb33c,0x4bb1f0),(0x4bb6c4,0x4c3fa0),
                (0x4c4370,0x4c40a0),(0x4b8968,0x4c8550),(0x4b8974,0x4bbd40),
                (0x4bbda4,0x4bb2f0),(0x4c5534,0x4c40f0)]:
    instruction(pb,src,f'bl #{dst:#x}')
for src,op in {
    0x4b8478:'add x3, sp, #0x280',0x4b84b8:'add x0, sp, #0x280',0x4b84c0:'add x0, sp, #0x280',
    0x4c7688:'mov x20, x3',0x4c76a4:'mov w0, #0x2a',0x4c76b0:'str w0, [x20, #8]',
    0x4c76b4:'mov w0, #2',0x4c76b8:'str w0, [x20, #0x18]',0x4c8210:'add x0, x0, #8',
    0x4c8214:'adrp x2, #0x4c8000',0x4ca154:'cmp w1, #2',0x4ca158:'b.eq #0x4ca17c',
    0x4ca180:'strb w0, [x2]',0x4ca184:'strb w0, [x2, #1]',0x4bb4dc:'ldrh w1, [x0]',
    0x4c8218:'ldr x2, [x2, #0x2f0]', 0x4c8224:'str x2, [x0, #0x28]',
    0x4c8234:'mov w2, #0x13', 0x4c8238:'str w2, [x0, #0x30]',
    0x4bb5e0:'add x0, x0, #0x18', 0x4bb22c:'mov w23, #0x18',
    0x4bb260:'ldr x5, [x3, #0x10]', 0x4bb268:'blr x5',
    0x4bb26c:'cbz w0, #0x4bb23c', 0x4bb23c:'add w21, w21, #0xc',
    0x4bb2a0:'sub w22, w0, w22',0x4bb3a4:'bl #0x4cb0e0',
    0x4c4330:'cbz w4, #0x4c43ac',0x4c43ac:'mov w0, #0x53',0x4c4488:'mov w0, #0x53',
    0x4ca168:'mov w0, #0x4d',0x4ca17c:'mov w0, #0x49',0x4bb4ec:'mov w1, #8',
    0x4c8570:'mov w2, #0x3b',0x4c5540:'str x0, [x22, #8]',0x4c5544:'str x19, [x20, w21, uxtw]'
}.items():
    instruction(pb,src,op)
for address, expected_bytes in [(0x4b9bf8,b'\xff\xd8'),(0x4b9c18,b'\xff\xe1'),(0x4b9c58,b'Exif\0\0')]:
    offset = num(pb,address,'Q')-0x121576000
    assert offset >= 0 and data[offset:offset+len(expected_bytes)] == expected_bytes
assert app[0x1dbaa60:0x1dbaa66] == b'Exif\0\0'
for pos,op in [(0xd81174,'mov w1, #0x19'),(0xd81180,'cmp w0, #4'),(0xd81184,'mov w0, #0x18'),
               (0xd81188,'csel w0, w0, w1, eq'),(0xd8118c,'strh w0, [x21, #8]')]:
    instruction(app,pos,op)

def descriptors(pointer, count, start):
    assert num(pb,pointer,'Q') - 0x121576000 == start
    entries = [unpack('<HHII4xQ',data,start+24*i) for i in range(count)]
    assert all(0x11f416000 <= e[4] < 0x11f416000+len(pb) and e[4]%4==0 for e in entries)
    return entries

def directory(buf, offset):
    n = num(buf,offset,'H')
    assert 0 < n <= 512 and offset+2+12*n <= len(buf)
    return [unpack('<HHII',buf,offset+2+12*i) for i in range(n)]

def compare(desc, entries, omitted=()):
    assert [d[0] for d in desc if d[0] in omitted] == list(omitted)
    assert [d[:2] for d in desc if d[0] not in omitted] == [e[:2] for e in entries]

main = descriptors(0x4c82f0,19,0x89eec0)
exif = descriptors(0x4c82f8,46,0x89f148)
note = descriptors(0x4c8300,197,0x89f598)
thumb = descriptors(0x4c8318,8,0x89f088)
raw = descriptors(0x4c85b0,59,0x8a08d0)
assert [(e[3],e[4]-0x11f416000) for e in raw if e[0] in (0x2e,0x127)] == [(0x98,0x4c5500),(0x118,0x4c5500)]
assert [e[4]-0x11f416000 for e in main if e[0] in (0x13e,0x13f,0x211,0x8825)] == [0x4c4310]*3+[0x4c4470]
rw = (work/'photos/P1074777.RW2').read_bytes()
jpg = (work/'photos/P1074903.JPG').read_bytes()
assert rw[:4] == b'IIU\0'
rawrows = directory(rw,num(rw,4))
compare(raw,rawrows)
def entry(rows, tag):
    e, = [r for r in rows if r[0] == tag]
    return e
assert entry(rawrows,0x2d)[3] == 8 and entry(rawrows,10)[3] == 14
secondary = directory(rw,entry(rawrows,0x64)[3])
assert entry(secondary,0x120)[3] == 0x6d2 and len(directory(rw,0x6da)) == 89
def preview(tag, offset, length):
    assert entry(rawrows,tag)[2:] == (length,offset)
    return rw[offset:offset+length]
small = preview(0x2e,0x1800,466711)
large = preview(0x127,0x73800,4191744)
assert large[:4] == b'\xff\xd8\xff\xdb' and large.rfind(b'\xff\xd9')+2 == len(large)-475
def dimensions(blob):
    assert blob[:2] == b'\xff\xd8'
    i=2
    while i+8 < len(blob):
        assert blob[i] == 255
        if blob[i+1]==192:
            return unpack('>HH',blob,i+5)[::-1]
        assert blob[i+1] != 218
        i += 2+unpack('>H',blob,i+2)[0]
assert list(map(dimensions,[jpg,small,large])) == [(6000,4000),(1920,1280),(6000,4000)]
headers=[]
for j in (jpg, small):
    assert j[:4]==b'\xff\xd8\xff\xe1' and j[6:16]==b'Exif\0\0II*\0'
    h = j[12:4+unpack('>H',j,4)[0]]
    headers.append(h[:0x2c4])
    assert num(h,4) == 8
    rows = directory(h,8)
    compare(main,rows,(0x13e,0x13f,0x211,0x8825))
    assert num(h,10+12*len(rows))==0x7838
    assert entry(rows,0x10f)[3]==8+2+12*len(main)+4==0xf2
    assert h[0xc2:0xf2] == bytes(48)
    assert entry(rows,0x8769)[3] == 0x2c4
    erows = directory(h,0x2c4)
    compare(exif,erows,(0xa500,))
    assert h[0x2c4+2+45*12+4:0x2c4+2+46*12+4] == bytes(12)
    maker = entry(erows,0x927c)[3]
    assert maker==0x5be and h[maker:maker+9]==b'Panasonic'
    compare(note,directory(h,maker+12))
    compare(thumb,directory(h,0x7838))
delta = [i for i,(a,b) in enumerate(zip(*headers)) if a!=b]
assert delta and all(0x120<=i<0x134 for i in delta)
print('PASS JPEG ×2: 15/19, 45/46, 197/197, 8/8. RAW 59/59. DNG selector only.')

for v in range(23,28):
    with (root/f'fw/S5m2XV{v}.bin').open('rb') as f:
        def record(index):
            f.seek(0x2ec+index*92)
            name,offset,size,logical,flags=unpack('<12s4I',f.read(28))
            return name.rstrip(b'\0'),offset,size,logical,flags
        if v==23:
            assert [record(i)[0] for i in (47,48)] == [b'raw_kizu_d',b'hm_d_nw_1st']
        else:
            assert record(49)==(b'grid_data',0x9ee7a00,0x240000,0x9fe0000,2)
            assert [record(i)[0] for i in (42,48,50)] == [b'lut2_data',b'raw_kizu_d',b'hm_d_nw_1st']
            assert all(record(i)[2]==65536 for i in range(43,49))
            f.seek(record(49)[1]+512)
            assert f.read(0x240000)==bytes(0x240000)
    a,b = [component(v,'eep_fix',t) for t in (False,True)]
    adj=component(v,'eep_adj')
    assert adj==component(v,'eep_adj',True) and adj[0x18843]==(255 if v==23 else 15)
    windows=[(0x5020,376),(0x2b00,16),(0x6130,12),(0x4a9d,1),(0x5007,1),(0xacf8,1),(0xb5a2,1),(0x1d044,2)]
    assert all(a[i:i+n]==b[i:i+n] for i,n in windows+[(0x5c28,2)])
    assert num(a,0x5c28,'H')==(0x5f5f if v==23 else 0x3232)
    if v==23:
        old=a
    else:
        assert unpack('<188H',a,0x5020)==(0x8000,)*92+(0,)*4+(0x8000,)*92
        assert [sum(j!=k for j,k in zip(a[i:i+n],old[i:i+n])) for i,n in windows]==[184,16,8,1,1,1,1,2]
        if v==24:
            baseline=a
            assert sum(j!=k for j,k in zip(old,a))==264
        assert all(a[i:i+n]==baseline[i:i+n] for i,n in windows)
print('PASS grid slot and twin version changes, 214 B in selected fields.')

for v in [*range(11,16),*range(20,28)]:
    assert component(v,'xtk')==bytes(131072)
    assert component(v,'eep_ow_a')==component(v,'eep_ow_b')
sources=[work/d for d in ('eeprom_sd','rom_backup','rom_backup/after_install')]
x, = {(d/'S5M2XX.bin').read_bytes() for d in sources}
assert len(x)==65536 and len(x.rstrip(b'\0'))==0x32d4
assert sum(any(x[i:i+64]) for i in range(0,len(x),64))==174
u=[(d/'S5M2XU.bin').read_bytes() for d in sources]
assert all(len(t)==131072 for t in u)
assert [sum(a[i:i+512]!=b[i:i+512] for i in range(0,len(a),512)) for a,b in combinations(u,2)] == [36,34,21]
assert [sum(a!=b for a,b in zip(t,component(27,'eep_ow_a'))) for t in u]==[7373,7449,7290]
print('PASS three U snapshots, one unique X, symmetric A/B.')

sizes=[(work/f'flashfault/fw/app_V{v}.bin').stat().st_size for v in (24,25,26)]
assert sizes==[36097920,36114560,36053504]
for v,diffs in [(24,[9967,28447,11777,36]),(25,[5077,11852,4534,108])]:
    for name,n in zip(('postboot1_r','postboot3_r','postboot5_r','postboot3_r_2'),diffs):
        a,b=[np.frombuffer(component(k,name),dtype='<u8') for k in (v,v+1)]
        assert a.shape==b.shape and np.count_nonzero(a.view('B')!=b.view('B'))==n
        if name.endswith('_2'):
            mask=a!=b
            assert mask.sum()==36
            for image,size in zip((a,b),sizes[v-24:v-22]):
                assert np.all((image[mask]>=0x11ca36000)&(image[mask]<0x11ca36000+size))
history=(root/'analysis/191-S5M2X固件全版本搜集.md').read_text(encoding='utf-8-sig')
assert all(phrase in history for phrase in ('MP4(Lite)','3.8K 29.97p 50Mbps','DMW-DMS1','部分 SD 卡组合','录制视频混入噪声'))
print('PASS version deltas. RID:',dict(Counter(expected.values())))
