"""Offline verification. Run with python -B, without -O, from project root."""
from collections import Counter, defaultdict
from pathlib import Path
import csv
import hashlib
import re
from struct import iter_unpack, unpack_from, pack
import capstone as cs

if not __debug__:
    raise RuntimeError('Assertions must be enabled')
here = Path(__file__).resolve().parent
out = Path('work/upd_tools/out')
plain = out/'v27_plain'
app = Path('work/compress_pr_app.bin').read_bytes()
rt = Path('work/unpacked/rtos/rtos.bin').read_bytes()
eep = (plain/'18_eep_fix.bin').read_bytes()
base, fix, ow = 0x11CA36000, 0x10F870000, 0x10F810000
assert (len(app), len(rt), len(eep)) == (36160000, 1726976, 131072)
dis = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_LITTLE_ENDIAN)


def at(pos, expected):
    for i, text in enumerate(expected.split('|')):
        pc = pos + 4*i
        _, _, name, args = next(dis.disasm_lite(app[pc:pc+4], pc))
        assert f'{name} {args}'.strip() == text, (hex(pc), text, name, args)


def q(pos):
    return unpack_from('<Q', app, pos)[0]


def signature(buf):
    return hashlib.sha256(buf).hexdigest()[:16]


def table_checks():
    small, r6 = eep[0xea68:0xeb40], eep[0x1e400:]
    assert (signature(small), signature(r6)) == ('85029b36b5149555', 'df679ffb4c0257c1')
    assert unpack_from('<8H', small) == (4,1,0,14,0,14,0,57344)
    assert [p for p in range(0xea68, 0xeb40, 2) if eep[p:p+4] == pack('<HH',0xff00,768)] == [0xeaa6,0xeab2,0xeb22,0xeb2e]
    assert [q(0x1e90958+i*8)-fix for i in range(14)] == [0xe800+88*j+d for j in range(7) for d in (0,2)]
    assert 0xe800 + 7*88 == 0xea68 and q(0x1e909c8) == fix+0x14000
    assert sum(bool(x) for x in r6)==595 and not any(eep[0x1ed40:])
    for i, size in enumerate([(720,480),(960,640),(1440,960),(960,640),(2880,1920)]):
        x,y,w,h,cx,cy,cw,ch=unpack_from('<8H',eep,0x1e600+16*i)
        assert (w,h)==size and (cx-x,cy-y,cw,ch)==(w//16,h//16,7*w//8,7*h//8)
    for version in (11,12,13,14,15,20,21,22,23,24,25,26,27):
        path, = (out/f'v{version}_plain').glob('*_eep_fix.bin')
        old = path.read_bytes()
        assert len(old)==len(eep) and old.count(small)==1
        assert old.find(small)==0xea68+0x200*(version<22) and old[0x1e400:]==r6
        print(version, path.name, hex(old.find(small)), signature(small), 'R6', signature(r6))
    for a,stride,field in [(0xeb40,58,10),(0xfd60,50,6),(0x10d20,50,6)]:
        records = [unpack_from('<HH',eep,a+i*stride+2+2*field) for i in range(70)]
        assert [v[0] for v in records] == [255]*63+[0]*7
        print('BLDOF4?',hex(a),Counter(x for x,y in records),'adjacent first table', [y for x,y in records[:7]])


def pointers(data, start):
    # Search u64 LE at every byte position. Search fixed high bytes, then filter low 16 bits.
    pat = b'|'.join(re.escape(pack('<Q',start+d)[2:]) for d in [0,0x10000])
    for m in re.finditer(pat, data):
        site = m.start()-2
        if site>=0:
            yield site, unpack_from('<Q',data,site)[0]-start


def pointer_checks():
    ptr = [(i*8,v-fix) for i,(v,) in enumerate(iter_unpack('<Q',rt)) if fix<=v<fix+len(eep)]
    assert len(ptr)==645 and len({v for _,v in ptr})==592
    pages=defaultdict(list)
    for i,v in ptr:
        pages[v//4096].append(v)
    for page,vs in sorted(pages.items()):
        print('RTOS',hex(page*4096),len(vs),len(set(vs)),hex(min(vs)),hex(max(vs)))
    assert {k:len(v) for k,v in pages.items()} == {6:28,20:2,21:6,22:5,26:580,27:22,28:2}
    assert [dict(ptr)[0x1372d8+8*i] for i in range(12)] == [0x14ef2+658*i for i in range(12)]
    ranges = [(0xea68,0xeb40),(0xeb40,0x11ce2),(0x12c40,0x14b94),(0x1e400,0x20000)]
    for name, data in [('rtos',rt), ('app',app)]:
        hits = list(pointers(data,fix))
        counts=[sum(a<=v<b for i,v in hits) for a,b in ranges]
        print(name,'all alignments',len(hits),'aligned',sum(i%8==0 for i,v in hits),'EA68/3DNR/R2Y/R6',counts)
        assert not counts[0] and not counts[-1]
        if name=='rtos':
            assert not any(counts)
    other = [(i,v) for i,v in pointers(app,ow) if v>=0x1e400 and not i%8]
    assert sorted(v for _,v in other)==sorted(list(range(0x1f0c0,0x1f110,16))*2)
    print('ow_a',[(hex(i),hex(v)) for i,v in other])
    groups = {'components': sorted(plain.glob('*.bin')), 'Image':[Path('work/unpacked/kernel/Image')],
              'roots':[p for n in (0,1) for p in Path(f'work/unpacked/rootfs{n}/tree').rglob('*') if not p.is_symlink() and p.is_file()]}
    assert [len(v) for v in groups.values()]==[58,1,707]
    for name,paths in groups.items():
        for path in paths:
            assert not any(0xea68<=v<0xeb40 or 0x1e400<=v<0x20000 for i,v in pointers(path.read_bytes(),fix)),path
        print(name,len(paths),'nonempty',sum(p.stat().st_size>0 for p in paths),'bytes',sum(p.stat().st_size for p in paths))


def control_checks():
    # Check both success paths in control-flow order. In particular, the instruction
    # at E438 is on the knee arm, not a definition reaching E63C on de-knee.
    at(0xa3de6c,'ldrb w26, [x25, #0x32]|cmp w26, #1|b.eq #0xa3e37c')
    at(0xa3e37c,'ldrb w1, [x22, #0xc]|cmp w1, #1|b.eq #0xa3de78')
    at(0xa3de7c,'ldrb w22, [x25, #0x2c]|cmp w22, #1|b.eq #0xa3e428')
    for fun, pcs, field, regs in [(0x107af00,(0xa3e394,0xa3e648,0xa3e740),0x50,(27,26,26)),
                                   (0x107b170,(0xa3e434,0xa3e5f0,0xa3e714),0x70,(26,22,22))]:
        for n,pc in enumerate(pcs):
            src=('#0',f'w{regs[1]}','#2')[n]
            at(pc-12,f'mov w1, {src}|mov w0, w23|ldr x2, [x25, #{field+8*n:#x}]|bl #{fun:#x}|mov w{regs[n]}, w0')
            if n<2:
                at(pc+8,f'cbz w0, #{pcs[n+1]-12:#x}')
        at(fun+0x74,f'cmp w1, #1|b.eq #{fun+0x220:#x}|cbz w1, #{fun+0x208:#x}|cmp w1, #2|b.eq #{fun+0x1b4:#x}|cmp w1, #3')
    assert q(0x107b160)==q(0x107b3d0)==0x16a40000
    assert q(0xe89268)==q(0x109d350)==q(0x10b13d8)==q(0x10b1468)==0x16300000
    assert app.startswith(b'IO_R2Y[0].F_R2Y.CNTL\0',q(0xe89270)-base)
    at(0x109d284,'adrp x0, #0x109d000|ldr x2, [x0, #0x350]|sxtw x20, w19|lsl x1, x20, #0x13')
    at(0x109d2a0,'str wzr, [x2, x1]')
    at(0x10b1398,'adrp x0, #0x10b1000|ldr x0, [x0, #0x3d8]|ubfiz x19, x19, #0x13, #8|ldr w1, [x0, x19]|mov w2, #1|bfi w1, w2, #8, #2|str w1, [x0, x19]')
    at(0x10b142c,'adrp x1, #0x10b1000|ldr x2, [x1, #0x468]|ubfiz x0, x0, #0x13, #8|ldr w1, [x2, x0]|and w1, w1, #0xfffffcff|str w1, [x2, x0]')
    at(0x81ea50,'ldr w0, [x0, #0xa74]|tst w0, #0xfffffff7|b.ne #0x81ed08|cbz w3, #0x81ee74')
    for pc,slot,target,n in [(0x81eec0,0x650,0x11e8c6c88,5),(0x81ee80,0x658,0x11e8c6d48,7),(0x81ea6c,0x660,0x11e8c6cd8,7)]:
        assert q(0x81f000+slot)==target
        at(pc-8,f'mov w1, #{n}|adrp x0, #0x81f000|ldr x0, [x0, #{slot:#x}]')
    for pc in (0x820068,0x8210c8):
        for k in (0,1):
            at(pc+24*k-16,f'mov w3, #{k}')
            at(pc+24*k,'bl #0x81ea20')
    print('LTM success paths 0/1/2, CNTL and R2Y map load sites verified')


def sro_wnr():
    assert q(0x803fc8)==0x110c83000
    at(0x803a6c,'mov w21, #0x9a00|umull x21, w20, w21|add x2, x21, #0x100')
    at(0x803a94,'ldr x27, [x23, #0xfc8]')
    at(0x803ab8,'add x2, x27, x2')
    at(0x803ad0,'bl #0x808c80')
    at(0x808c90,'mov x19, x2')
    at(0x808ca8,'tbnz w1, #2, #0x808cc0|tbnz w1, #9, #0x808ce4')
    at(0x808ccc,'add x1, x19, #0x100|mov x0, x20|str w22, [x19, #0x104]|bl #0x818ec0')
    at(0x808cf4,'mov x0, #0x2400|add x1, x19, x0|mov x0, x20')
    at(0x808d10,'b #0x8114f0')
    at(0x811504,'mov x28, x1|mov x19, x2|mov x11, #-0x2500|add x1, x1, x11')
    at(0x8115b4,'add x20, x28, #0x900')
    at(0x811820,'add x20, x28, #0x768')
    assert 0x100+0x2400+0x768==0x2c68 and 0x2500+0x900==0x2e00
    assert q(0x81bea0)==fix and q(0x81bee0)==fix+0xe000
    assert app.startswith(b'pq_pro_sro.c\0',q(0x81bea8)-base)
    assert q(0x81bec0)==base+0x1e90958
    at(0x818ed0,'mov x19, x1')
    at(0x81920c,'ldr w0, [x26, #0xab4]|tbz w0, #7, #0x819910')
    at(0x819218,'add x21, x19, #0x4c8|ldr w0, [x26, #0xa74]|tst w0, #0xfffffff7|str x27, [sp, #0x40]|b.ne #0x819ab8')
    at(0x819ae0,'adrp x0, #0x81b000|str x0, [sp, #0x60]|ldr x0, [x0, #0xea0]|add x0, x0, #0xe, lsl #12')
    at(0x819b04,'ldr x0, [sp, #0x60]|ldr x0, [x0, #0xea0]|add x0, x0, #0xe, lsl #12')
    at(0x819b30,'ldrh w1, [x0, #0xa68]|str w1, [x21, #0xb8]')
    at(0x819b98,'adrp x0, #0x81b000|ldr x0, [x0, #0xec0]|bl #0x82c9b0')
    at(0x819f18,'ldr w0, [x26, #0xa74]|sub w0, w0, #1|cmp w0, #4|ldr x0, [sp, #0x60]|ldr x8, [x0, #0xea0]|add x8, x8, #0xe, lsl #12|b.ls #0x81a250')
    for pc,off in [(0x819f3c,0xaa6),(0x819f84,0xab2),(0x81a258,0xb22),(0x81a2a0,0xb2e)]:
        at(pc,f'ldrsh w1, [x8, #{off+2:#x}]|ldrsh w0, [x8, #{off:#x}]|bl #0x4ce910')
        assert unpack_from('<2h',eep,0xe000+off)==(-256,768)
    print('EA68 -> SRO dest+0x580 = slot+0x780. WNR/ELF -> slot+0x2C68/0x2E00')
    assert q(0x814468)==fix
    at(0x8123b4,'ldrb w0, [x21, #8]|sub w0, w0, #0xf|and w0, w0, #0xff|adrp x5, #0x814000|cmp w0, #1|b.hi #0x81245c|ldr x0, [x5, #0x468]|add x0, x0, #0x12, lsl #12')
    for j in range(17):
        w='w1' if j<16 else 'w0'
        at(0x8123d4+8*j,f'ldrb {w}, [x0, #{0x5d0+j:#x}]|strh {w}, [x20, #{0x7c+2*j:#x}]')
    at(0x812624,'str wzr, [x20, #0x34]')
    for j in range(18):
        pc=0x812760+32*j
        steps=list(dis.disasm_lite(app[pc:pc+32],pc))
        if j in (5,8,11,14,17):
            assert steps[1][2]=='tbnz' and steps[2][2]=='add'
            steps[1],steps[2]=steps[2],steps[1]
        assert [t[2] for t in steps]==['mul','add','tbnz','lsr','mov','cmp','csel','strh'],hex(pc)
        assert '#0x200' in steps[1][3] and '#0xa' in steps[3][3] and '#0x3fff' in steps[4][3]
        assert steps[-1][3].endswith(f'[x20, #{0x9e+12*(j%3)+2*(j//3):#x}]')
    print('WNR matrix first path 3 x 6, style 15/16 byte inputs',list(eep[0x125d0:0x125e1]))


def other_checks():
    for i,(name,src,dest) in enumerate([(b'LUTL',0x16484a80,0x16c8d000),(b'LUTE',0x16488a80,0x16c8e000),(b'LUTT',0x16480a80,0x16c8c000)]):
        ptr,flag,a,b,c=unpack_from('<5Q',app,0x11499c8+40*i)
        assert app.startswith(name+b'\0',ptr-base) and (flag,a,b,c)==(int(i==0),src,src+20,dest)
    assert q(0x3c7278)==q(0x3c3998)==q(0x3c3b40)==0x115ca5bd0 and app.count(pack('<Q',q(0x3c7278)))==221 and not rt.count(pack('<Q',q(0x3c7278)))
    at(0x3c3970,'adrp x0, #0x3c3000|ldr x0, [x0, #0x998]|ldr w1, [x0, #4]|cbnz w1, #0x3c398c|mov w1, #1|str w1, [x0, #4]')
    at(0x3c3a78,'adrp x0, #0x3c3000|ldr x0, [x0, #0xb40]|mov w1, #6|str w1, [x0]')
    at(0x3c3a8c,'adrp x0, #0x3c3000|ldr x0, [x0, #0xb40]|str wzr, [x0]')
    for pc,s in [(0x3c724c,'w2, [x3, #0x248]'),(0x3c7264,'w0, [x3, #0x24a]'),(0x3c726c,'w0, [x3, #0x24c]')]:
        at(pc,'strh '+s)
    assert q(0x81da90)==fix and unpack_from('<H',eep,0x144ac)==(32,)
    at(0x81d764,'ldrh w0, [x0, #0x4ac]|cmp w0, #0x20|b.eq #0x81d820')
    at(0x81d820,'strb wzr, [x19, #2]')
    at(0x803b34,'cmp w20, #0x108|b.eq #0x803e80')
    at(0x803ea0,'mov x25, #0x108|adrp x23, #0x803000|b #0x803a8c')
    at(0x803b00,'tbnz w0, #0x16, #0x803b8c')
    at(0x803bcc,'bl #0x82aac0')
    at(0x82ab48,'bl #0x823df0')
    assert q(0x803fe0)==q(0x803fc8)+0x108*0x9a00+0x6898
    at(0x823e2c,'adrp x21, #0x827000')
    assert q(0x827ae8)==fix and eep[0xc140:0xc142]==b'\0\0'
    at(0x82427c,'ldr x1, [x21, #0xae8]|add x1, x1, #0xc, lsl #12|ldrh w1, [x1, #0x140]|tbnz w1, #1, #0x825be8')
    at(0x803a80,'mov x1, #0x6438|add x26, x21, x1')
    at(0x803ae4,'add x2, x20, x26|mov x0, x19|ldr w1, [x27]|bl #0x805650')
    at(0x8035c4,'mov x3, #0x64c0|umaddl x1, w0, w1, x3')
    at(0x8053d8,'add x1, x19, #0xaa|mov w0, w22|bl #0x107a2d0|add x19, x19, #0x136|cbnz w0, #0x805500|mov x1, x19|mov w0, w22|bl #0x107a8d0')
    p=0xbfd398
    assert app.count(app[p:p+73*8])==13 and app.startswith(b'UNKNOWN\0',q(p+73*8)-base)
    assert app.startswith(b'STL_SEN\0',q(p)-base) and app.startswith(b'CMN_RSZ_1CORE\0',q(p+72*8)-base)
    at(0xbfd004,'adrp x0, #0xbfd000|ldr x2, [x0, #0x470]|b #0xbfc1c8')
    at(0x7f76e4,'ldr w0, [x25, #0xa74]|cmp w0, #0xc|b.eq #0x7f879c|b.ls #0x7f82f0')
    at(0x7f82f0,'cmp w0, #9|b.eq #0x7f8924|b.ls #0x7f885c')
    at(0x7f885c,'cmp w0, #6|b.eq #0x7f8924')
    at(0x801c30,'ldr w0, [x0, #0xa74]|tst w0, #0xfffffff7|b.ne #0x8021c4')
    at(0x801c48,'mov w1, #9|adrp x0, #0x802000|ldr x0, [x0, #0xb98]|bl #0x82c9b0')
    assert [q(q(0x802b98)-base+8*i)-fix for i in range(18)]==[0x16e20+0x84*j+d for j in range(9) for d in (0,2)]
    assert q(q(0x802bd0)-base)==fix+0xd800
    at(0x802090,'ldr w0, [x22, #0xa74]|tst w0, #0xfffffff7|b.eq #0x802280')
    at(0x8020ac,'ldrh w2, [x0, #0x71e]')


def media():
    files=sorted(Path('work/videos').glob('*.M*'))+sorted(Path('work/sdcard_backup/LUMIX_20261209/DCIM/106_PANA').glob('*.MP4'))
    assert len(files)==6
    for path in files:
        with path.open('rb') as f:
            while f.tell()<path.stat().st_size:
                start=f.tell()
                n,kind=unpack_from('>I4s',f.read(8))
                if n==1:
                    n,=unpack_from('>Q',f.read(8))
                assert 8<=n<=path.stat().st_size-start
                if kind==b'moov':
                    buf=f.read(start+n-f.tell()).lower()
                    assert b'v-log' not in buf and b'vlog' not in buf
                    color=re.findall(b'colr(ncl[cx])(.{6})',buf,re.S)
                    assert color==({ 'P1061690':[(b'nclc',pack('>3H',1,1,1))], 'P1074915':[(b'nclx',pack('>3H',1,1,1))]}.get(path.stem,[]))
                    print(path.name,'moov color',[(tag,unpack_from('>3H',v)) for tag,v in color])
                    break
                f.seek(start+n)
            else:
                raise ValueError('no moov')


if __name__=='__main__':
    table_checks()
    control_checks()
    sro_wnr()
    other_checks()
    media()
    pointer_checks()
    ids=set('NREEP-0040 NREEP-0088 NREEP-0092 EET-0066 WGT-0001 LTC-0091 R2YTAB-0067 WNRC-0013 WNRC-0030 DRCP-0013 MCS-0027 B2-0102 GMYB-0054 NC2-0047 PIPE-0029 VLOG-0113 VLOG-0142 VLOG-0143'.split())
    with (here/'rid.csv').open(encoding='utf-8-sig') as fd:
        reader=csv.DictReader(fd)
        assert reader.fieldnames=='rid test result detail source'.split()
        rows=list(reader)
    assert len(rows)==len(ids)==18 and {r['rid'] for r in rows}==ids
    assert all(len(r)==5 and all(r.values()) and r['result'] in {'限定','差异','吻合','未决'} for r in rows)
    print('PASS 18',Counter(r['result'] for r in rows))
