"""Read-only camera image checks, from repository root, with Python -B."""
from pathlib import Path
from struct import unpack_from
import csv
import json
import capstone as cs

if not __debug__:
    raise RuntimeError('Run without -O')
here = Path(__file__).resolve().parent
work = Path('work')
app = (work/'compress_pr_app.bin').read_bytes()
other = (work/'af-global/w4b/apps/S5M2_V37_app.bin').read_bytes()
dis = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_LITTLE_ENDIAN)


def at(buf, pos, text):
    for i, expected in enumerate(text.split('|')):
        pc = pos + 4*i
        _, _, m, arg = next(dis.disasm_lite(buf[pc:pc+4], pc))
        assert (m+' '+arg).strip() == expected, (hex(pc), expected, m, arg)


def q(buf, pos):
    return unpack_from('<Q', buf, pos)[0]


def name(pos, expected):
    offset = q(app, pos)-0x11ca36000
    assert offset > 0 and app.startswith(expected, offset), hex(pos)


def raw():
    at(app, 0xcd2110, 'ldr w0, [x20, #8]')
    for index, branch, text in [(23,0xcd2ae4,b'STL_RCM_RAW_DECODE'),
                                (24,0xcd2934,b'STL_DNG_RAW_ENCODE'),
                                (25,0xcd2928,b'STL_DNG_RAW_DECODE')]:
        off = 0xe88+8*(index-23)
        at(app, 0xcd21c8+8*(index-23), f'cmp w0, #{index:#x}|b.eq #{branch:#x}')
        at(app, branch, f'adrp x0, #0xcd2000|ldr x5, [x0, #{off:#x}]|b #0xcd237c')
        name(0xcd2000+off, text+b'\0')
    at(app, 0xcd237c, 'adrp x0, #0xcd3000|ldr x3, [x0, #0x50]')
    name(0xcd3050, b'status: %s, prefab_id: %s')
    at(app, 0xd811a8, 'ldrh w0, [x21, #8]|cmp w0, #0x18')
    at(app, 0xd811c0, 'b.eq #0xd81488')
    at(app, 0xd814ac, 'cmp w6, w0, lsl #1|b.eq #0xd811dc')
    at(app, 0xd811f4, 'b.ls #0xd81bf0')
    at(app, 0xd81c10, 'b.ls #0xd81264')
    at(app, 0xd81264, 'ldr x21, [x20, #0xcf0]|mov x0, x21|bl #0xcc8520')
    at(app, 0xcc8550, 'ldr x0, [x19, #0x318]|ldr x1, [x19, #0x320]|ldr x0, [x0, #0x38]|ldr x1, [x1, #0x20]|b.eq #0xcc8680')
    at(app, 0xcc8680, 'bl #0xabd4e0')
    at(app, 0xabd514, 'stp x0, x1, [x3, #0x48]|str w2, [x3, #0x98]')
    assert q(app,0xabd530)==q(app,0xabda78)
    at(app, 0xd813b4, 'cbz w0, #0xd81930')
    at(app, 0xd81938, 'ldr x21, [x20, #0xcf0]')
    at(app, 0xcc88b8, 'adrp x0, #0xcc8000|ldr x3, [x0, #0x960]')
    name(0xcc8960, b'CE_RAW_Start()')
    for buf, worker, start, driver, enc in [(app,0xd81174,0xcc8840,0xabd7b0,0x10b2fa0),
                                           (other,0xd73754,0xcbbe20,0xab0d90,0x1092580)]:
        at(buf, worker, 'mov w1, #0x19|ldr x0, [x21, #0x320]|ldr w0, [x0, #0x18]|cmp w0, #4|mov w0, #0x18|csel w0, w0, w1, eq|strh w0, [x21, #8]')
        at(buf, worker+0x7e0, f'mov x0, x21|bl #{start:#x}')
        at(buf, start+12, f'ldrh w0, [x0, #8]|cmp w0, #0x18|cset w0, ne|bl #{driver:#x}')
        for site, target, op in [(0x28,0x128,'cbnz'),(0xc4,0x18c,'cbz'),(0x1b8,0x288,'cbz'),
                                 (0x148,0x214,'cbz'),(0x240,0x2b0,'cbz')]:
            at(buf, driver+site, f'{op} w0, #{driver+target:#x}')
        at(buf, driver+0x298, f'bl #{enc:#x}|cbnz w0, #{driver+0xdc:#x}|bl #{enc+0x160:#x}')
        at(buf, driver+0x2bc, f'bl #{enc+0xc0:#x}|b #{driver+0x29c:#x}')
        at(buf, enc+0x30, 'and w0, w0, #0xfffffbff|str w0, [x19, #4]')
        at(buf, enc+0xe8, 'orr w0, w0, #0x400|str w0, [x19, #4]')
        assert {q(buf, enc+delta) for delta in (0xb8,0x158,0x1b8,0x248)} == {0x16450000}
        print('RAW', hex(worker), hex(start), hex(driver), hex(enc), hex(enc+0xc0))
    for pc, reg, off in [(0x10b2fb0,'x1',0x58),(0x10b3068,'x1',0xf8),(0x10b3104,'x0',0x158)]:
        at(app, pc, f'adrp {reg}, #0x10b3000|ldr x19, [{reg}, #{off:#x}]')
    at(app, 0x10b3028, 'adrp x0, #0x10b3000|ldr x0, [x0, #0x50]')
    at(app, 0x10b30cc, 'adrp x0, #0x10b3000|ldr x0, [x0, #0xf0]')
    at(app, 0x10b3160, 'adrp x0, #0x10b3000|ldr x1, [x0, #0x1e8]')
    at(app, 0x10b31cc, 'adrp x0, #0x10b3000|ldr x0, [x0, #0x1f8]')
    name(0x10b3050, b'sdk:IM_RAW_Ctrl_Enc ')
    name(0x10b30f0, b'sdk:IM_RAW_Ctrl_Dec ')
    name(0x10b31f8, b'sdk:I:IM_RAW_Stop : JDSRAW3A ')
    # Independent RCM status reader, with a different peripheral window.
    at(app,0xcc8e70,'bl #0x10c4a00|mov w20, w0|cbz w0, #0xcc8ee0')
    at(app,0xcc8ec0,'adrp x0, #0xcc9000|ldr x3, [x0, #0x338]')
    name(0xcc9338,b'IM_STAT_RCM_Get_Status Error.')
    at(app,0x10c4a04,'mov x1, #0x44e4|movk x1, #0x1728, lsl #16|mov x2, #0x4414|movk x2, #0x1728, lsl #16|ldr w1, [x1]|ldr w2, [x2]')
    at(app,0xcc90d0,'bl #0x10c42f0')
    at(app,0x10c4310,'mov x2, #0x44f8|movk x2, #0x1728, lsl #16|str w1, [x2]')


def grid():
    def slots(path, count):
        records=json.loads((work/path/'manifest.json').read_text())['records']
        assert len(records)==count
        return {r['name']:r['size'] for r in records if r['name'] in ('grid_data','lut_data','lut2_data')}
    v=slots('upd_tools/out/v27_plain',58)
    assert v.pop('grid_data')==0x240000
    assert v==slots('af-global/w4a/g9m2_v27',55)=={'lut_data':0x220000,'lut2_data':0x860000}
    assert slots('afcompare/s1r2_v16_full',61)=={'lut_data':0x860000}
    second=(work/'unpacked_s1r2/app/app.bin').read_bytes()
    for buf,base,site,pool,fn in [(app,0x11ca36000,0x3ffad4,0x3ffba0,0x400150),
                                  (second,0x11d3d6000,0x44469c,0x4447d0,0x444d80)]:
        at(buf,site,f'adrp x0, #{pool & ~4095:#x}|ldr x1, [x0, #{pool & 4095:#x}]')
        assert buf.startswith(b'avio_get_lut MONW 9Grid -> 17Grid interpolation Set',q(buf,pool)-base)
        at(buf,site+16,f'mov x1, x23|ldr x0, [sp, #0x60]|bl #{fn:#x}')
        for off,reg in [(0x218,4),(0x25c,13),(0x26c,16)]:
            at(buf,fn+off,f'cmp w{reg}, #0x11')
        at(buf,fn+0x2d0,'ret')
    # Same instruction words except page address and constant-pool offsets.
    for i in range(0,181*4,4):
        a=unpack_from('<I',app,0x400150+i)[0]
        b=unpack_from('<I',second,0x444d80+i)[0]
        if i in (0x10,0x18,0x28,0x274):
            assert a&0x9f00001f==b&0x9f00001f and a&0x9f000000==0x90000000
        elif i in (0x14,0x1c,0x2c,0xf4,0xf8,0x278,0x280):
            assert a&0xffc003ff==b&0xffc003ff and a&0xffc00000==0xf9400000
            assert ((a>>10)&4095)-((b>>10)&4095)==0x3d0//8
        else:
            assert a==b,hex(i)
    print('MONW 9→17: 181 words, 11 address differences')


def rectangles():
    cases={'upd_tools/out/v27_plain':1280,'featurerm/s5m2_v37_plain':1280,
           'af-global/w4a/g9m2_v27':1280,'s5_all':1024,'s9unpack/extract':800,
           'afcompare/s1r2_v16_full':1600,'s1m2e_base/decrypted/S1M2':1600,
           's1m2e_base/decrypted/S1M2E':1600}
    for path,width in cases.items():
        f,=(work/path).glob('??_eep_fix.bin')
        buf=f.read_bytes()
        rows=[unpack_from('<8H',buf,0x1e600+16*i) for i in range(5)]
        for row,(w,h) in zip(rows,[(720,480),(width,width*3//4),(1920,1080),(1280,720),(3840,2160)]):
            for x,y,r,s in (row[:4],row[4:]):
                assert (x*2+r,y*2+s)==(w,h), (path,row,w,h)
        assert tuple(2*x for x in rows[2])==rows[4]
        for loc in (0x1ea08,0x1ea68):
            assert unpack_from('<4H',buf,loc)==(0,width,0,width*3//4)
        if width==1600:
            assert rows[1][2::4]==(1408,1200)
        print(path,width,rows[1])


with (here/'rid.csv').open(encoding='utf-8-sig',newline='') as f:
    rows=list(csv.DictReader(f))
assert len(rows)==3 and all(list(r)=='rid test result detail source'.split() and all(r.values()) for r in rows)
assert {r['rid']:r['result'] for r in rows}=={'MED-0897':'差异','MISC-0119':'未决','EET-0066':'限定'}
raw()
grid()
rectangles()
print('PASS 3/3')
