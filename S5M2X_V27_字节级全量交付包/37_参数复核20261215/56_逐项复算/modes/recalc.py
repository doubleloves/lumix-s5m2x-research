"""Offline only. Run from repository root using python -B."""
from pathlib import Path
from struct import unpack_from
from collections import Counter
import csv
import capstone

if not __debug__:
    raise RuntimeError('Assertions required')
here = Path(__file__).resolve().parent
app = Path('work/compress_pr_app.bin').read_bytes()
out = Path('work/upd_tools/out')
eep = (out/'v27_plain/18_eep_fix.bin').read_bytes()
va, fix = 0x11ca36000, 0x10f870000
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_LITTLE_ENDIAN)


def at(pc, text, data=app, bias=0):
    for want in text.split('|'):
        _, _, mn, args = next(md.disasm_lite(data[pc:pc+4], pc-bias))
        assert mn+' '+args == want, (hex(pc), want, mn, args)
        pc += 4


def mode():
    at(0x993368, 'ldrb w3, [x19, #0x1f9]|add x2, x19, #0x1b4|ldrb w1, [x19, #0x117]|ldrb w0, [x19, #0x10c]|bl #0x991790|str w0, [x28, #0xa74]')
    at(0x9917a8, 'and w20, w1, #0xff|mov x24, x2')
    at(0x991824, 'ldrh w4, [x24]')
    at(0x991844, 'mov w1, #0|cmp w4, #0x1e|b.ls #0x991868|mov w1, #1|cmp w4, #0x3c|b.ls #0x991868|mov w1, #2')
    at(0x9918ac, 'cbnz w6, #0x9919fc')
    at(0x9919fc, 'mov x0, #9|cbz w20, #0x991924|mov x0, #0xe|cmp w20, #1|b.ne #0x991924|cmp w1, #1|cset w0, hi|add w0, w0, #0xf|b #0x991924')
    at(0x991924, 'adrp x1, #0x991000|ldr x1, [x1, #0xa78]|ldr w20, [x1, x0, lsl #2]|cmp w20, #0x12')
    at(0x991944, 'mov w0, w20')
    tab = unpack_from('<Q', app, 0x991a78)[0]-va
    assert tab == 0x1d0b5d0
    values = unpack_from('<18I', app, tab)
    assert set(values) == set(range(9,17)) | {18}
    assert [values[15+(bucket>1)] for bucket in range(6)] == [16,16,18,18,18,18]
    print('selector', values)


def photo():
    at(0x3c94b4, 'cmp w1, #1|b.eq #0x3c95b8')
    at(0x3c95d8, 'bl #0x3c6b00')
    at(0x3c6b18, 'ldp x19, x22, [x0]|ldr w0, [x19]')
    at(0x3c6c18, 'ldr w24, [x19, #0x4dc]|cmp w24, #0xa|ccmp w24, #0x19, #4, ne')
    at(0x3c6cd8, 'mov x0, x19|bl #0x9949c0')
    at(0x3c6cf0, 'bl #0x4aa2c0')
    at(0x4aa45c, 'bl #0x99ad90')
    at(0x9949cc, 'mov x19, x0')
    at(0x9949f8, 'mov x5, #0|mov x4, #0|mov x3, x21|mov x2, x19|mov x1, #0|add x0, sp, #0x80|ldr x7, [x19, #0x450]|bl #0x992750|add x0, sp, #0x80|bl #0x99ad30|add x0, sp, #0x80|bl #0x803a20')
    at(0x99ad34, 'mov x2, #0xaf0|mov x1, x0')
    at(0x992764, 'mov x28, x0|mov x20, x1|mov x23, x5')
    at(0x992778, 'cmp x2, #0|cset w0, ne')
    at(0x992788, 'str x4, [sp, #0x70]|str x2, [sp, #0xb0]|str w0, [sp, #0xbc]')
    at(0x9927b0, 'cbz x20, #0x992e44')
    at(0x992e44, 'ldr x22, [sp, #0x70]|cbz x22, #0x993470')
    at(0x993470, 'cbz x23, #0x993530')
    at(0x993544, 'ldr x22, [sp, #0xb0]')
    at(0x993574, 'ldr w2, [x22, #0x4dc]')
    at(0x993588, 'str w2, [sp, #0x84]')
    at(0x992c10, 'ldr x0, [sp, #0x70]|cbz x0, #0x993320')
    at(0x993318, 'ldr x0, [sp, #0x70]|cbnz x0, #0x992c18|cmp x23, #0|ldr w0, [sp, #0xbc]|ccmp w0, #0, #0, eq|b.ne #0x9934d8')
    at(0x9934dc, 'str wzr, [x28, #0xa74]|b #0x992c2c')
    at(0x992cf4, 'ldr w0, [sp, #0x84]|bl #0x991ad0|fmov s0, #1.00000000|str w0, [x28, #0xab4]')
    at(0x991ad4, 'cmp w0, #0x18|str x30, [sp, #0x10]|b.ls #0x991b08')
    at(0x991af4, 'mov w19, #0|mov w0, w19')
    at(0x991b10, 'adrp x5, #0x991000|ldr x5, [x5, #0xdf8]|ldrh w5, [x5, w0, uxtw #1]|adr x6, #0x991b28|add x5, x6, w5, sxth #2|br x5')
    base = unpack_from('<Q',app,0x991df8)[0]-va
    assert base == 0x20c7930 and 0x991b28+4*unpack_from('<25h',app,base)[10] == 0x991d18
    at(0x991d54, 'cbz w2, #0x991dac|orr w19, w0, #0x700|mov w0, #0xc800|movk w0, #0xef, lsl #16|orr w19, w19, w0|b #0x991af8')
    at(0x991dac, 'ldrb w2, [x1, #0x9a0]|cbnz w2, #0x991d58|ldrb w1, [x1, #0x9a1]|cbnz w1, #0x991d58|b #0x991d5c')
    assert 0xefc800 & (1<<23)
    at(0x803a34, 'mov x19, x0')
    at(0x803b04, 'tbnz w0, #0x17, #0x803bd8')
    at(0x803bd0, 'ldr w0, [x19, #0xab4]|tbz w0, #0x17, #0x803b08')
    at(0x803c08, 'mov x0, x19')
    at(0x803c24, 'b #0x801c10')
    at(0x801c30, 'ldr w0, [x0, #0xa74]|tst w0, #0xfffffff7|b.ne #0x8021c4')
    at(0x801c48, 'mov w1, #9|adrp x0, #0x802000|ldr x0, [x0, #0xb98]|bl #0x82c9b0')
    tab=unpack_from('<Q',app,0x802b98)[0]-va
    assert [unpack_from('<Q',app,tab+16*j)[0]-fix for j in range(9)] == [0x16e20+j*132 for j in range(9)]
    print('op1 x2 non-null, mode=0, mask[10] bit23=1, CNR', hex(tab))


def blend():
    counts=Counter()
    for table, start, stride, field in [(0x1e8c208,0xeb40,58,9),(0x1e8c668,0xfd60,50,5),(0x1e8bda8,0x10d20,50,5)]:
        for i in range(70):
            key, value=unpack_from('<QQ',app,table+16*(i if i<63 else i-70))
            assert key==fix+start+stride*i and value==key+2
            y3,y4,x3=unpack_from('<HHH',eep,value-fix+2*field)
            assert y3==y4==(255 if i<63 else 0) and x3<255
            counts[y3,y4]+=1
    for pc,off in [(0x7f78ac,10),(0x7f9238,18)]:
        at(pc, f'ldrh w0, [x8, #{off:#x}]|ldrh w1, [x7, #{off:#x}]')
        at(pc+24, f'strb w0, [x19, #0x42]|ldrh w22, [x8, #{off+2:#x}]|ldrh w0, [x7, #{off+2:#x}]')
        at(pc+48, f'ubfx x22, x22, #0x1f, #8|ldrh w0, [x8, #{off+4:#x}]')
        at(pc+76, 'strb w4, [x19, #0x52]')
    at(0x7f7e28, 'ldrb w0, [x19, #0x42]|cmp w0, w22|b.eq #0x7f9574|ldrb w2, [x19, #0x52]|cmp w2, #0xff|b.eq #0x7f93f8|mov w1, #0xff|sub w1, w1, w2|sub w0, w22, w0')
    at(0x7f95c8, 'mov w0, #0|b #0x7f7ef0')
    at(0x7f7ef0, 'strh w0, [x19, #0x4c]')
    print('endpoint pairs',counts)


def gamma():
    for v in (11,12,13,14,15,20,21,22,23,24,25,26,27):
        folder=out/f'v{v}_plain'
        p,=folder.glob('*_eep_fix.bin')
        data=p.read_bytes()
        src=folder/'05_program.bin' if v<24 else Path(f'work/v11v27/apps/v{v}_app.bin')
        if v==25:
            src=Path('work/flashfault/fw/app_V25.bin')
        d=src.read_bytes()
        seq=app[0x81d768:0x81d77c]
        assert d.count(seq)==1
        pc=d.index(seq)
        bias=512 if v<24 else 0
        slot=pc+0x328
        page=(slot-bias)&~4095
        at(pc-80, f'adrp x0, #{page:#x}|ldr x0, [x0, #{slot-bias-page:#x}]|add x0, x0, #0x14, lsl #12',d,bias)
        assert unpack_from('<Q',d,slot)[0]==fix
        off=0x1446c if v<13 else 0x144ac
        at(pc-4, f'ldrh w0, [x0, #{off-0x14000:#x}]|cmp w0, #0x20|b.eq #{pc-bias+0xb8:#x}|strb w1, [x19, #2]',d,bias)
        at(pc+0xb8,'strb wzr, [x19, #2]',d,bias)
        assert unpack_from('<H',data,off)[0]==32
        assert unpack_from('<H',data,0x144ac)[0]==(16 if v<13 else 32)
        print(v,src,hex(pc),p.name,hex(off),'=32')


def sibling():
    offsets=Counter()
    for p in sorted(Path('work/af-global/w4b/eep').glob('MC8223_V*_eep_fix.bin')):
        data=p.read_bytes()
        shifts=[]
        for a,z in [(0x14480,0x144e0),(0xfd60,0x10b0c),(0x16e20,0x172c4)]:
            assert data.count(eep[a:z])==1
            shifts.append(data.index(eep[a:z])-a)
        offsets[tuple(shifts)]+=1
    assert offsets=={(0,0,0):6,(0,512,0):5,(-64,512,-64):3}
    print('MC8223 shifts GM, TDNR, CNR',offsets)


mode()
photo()
blend()
gamma()
sibling()
rows=[
('VLOG-0142','18 项选择器的实际输入分档','差异','经 0x9919FC 且 w20=1 时按 w1≤1 或 >1 取索引 15/16，回值 16/18。旧 36 §4.2 写 14/15。此表不产出 6、8、17，不能把读者分支直接当成菜单名。','work/compress_pr_app.bin@0x993368/0x9919FC/0x991924/0x1D0B5D0 | analysis/443-data/36-style-gamma/section.md §4.2'),
('VLOG-0143','RAW 文件 op1 的模式赋值和 CNR 条件','限定','CameraIFD 同路径经 0x994A14 以非空 x2、空 x4/x5 调构建器，0x9934DC 清 ctx+0xA74。记录+0x4DC=10 时掩码含 bit23，分派可进九节点 CNR。未证明 JPEG、RAW 像素处理或 mode 8 来源。','work/compress_pr_app.bin@0x3C6CDC/0x994A14/0x993320/0x9934DC/0x991D18/0x803BD4/0x803C24 | analysis/443-data/31-dng-cif/section.md §②'),
('NREEP-0088','相邻插值端点和末段斜率','限定','普通 hw9/10、另两套 hw5/6 进入 dest+0x42 和 w22，210 节点为 189 对 255/255 与 21 对 0/0。相等时写 +0x4C 斜率 0。前四偏移全零的旧说不适用于上述末段，仍不能命名 current/reference 方向。','work/compress_pr_app.bin@0x7F78AC/0x7F9238/0x7F7E28/0x7F95C8/0x7F7EF0 | work/upd_tools/out/v27_plain/18_eep_fix.bin@0xEB40/0xFD60/0x10D20'),
('GMYB-0054','早版独立 Yb 条件的同版对齐','差异','V1.1/1.2 实读 +0x1446C=32，同址 +0x144AC=16 是其他字段。V1.3 起实读 +0x144AC=32。13 版均走清 param[2]，排除 74 §2.6 的早版对照推断。硬件分发未决。','work/upd_tools/out/v11_plain/05_program.bin@0xB83094 | work/upd_tools/out/v12_plain/05_program.bin@0xB910F4 | analysis/443-data/74-gmyb/section.md §2.6')]
with (here/'rid.csv').open(encoding='utf-8-sig',newline='') as f:
    assert list(csv.reader(f)) == [['rid','test','result','detail','source'],*map(list,rows)]
print('PASS 4 mode checks')
