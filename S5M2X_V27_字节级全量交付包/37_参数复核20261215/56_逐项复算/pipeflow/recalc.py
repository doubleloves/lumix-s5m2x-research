"""V27 image pipeline. Local file offsets, little endian, Capstone 5."""
import csv
import io
import struct
import sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64

out = Path(__file__).resolve().parent
app = 'work/compress_pr_app.bin'
b = (next(d for d in out.parents if (d / app).is_file()) / app).read_bytes()
base = 0x11CA36000
cs = Cs(CS_ARCH_ARM64, 0)
assert len(b) == 36160000 and __debug__
rows = []


def unpack(p, fmt):
    return struct.unpack_from('<' + fmt, b, p)


def q(p):
    return unpack(p, 'Q')[0]


def name(p):
    a = q(p) - base
    assert 0 <= a < len(b)
    return b[a:b.index(0, a, a + 160)].decode('ascii')


def ins(p):
    _, _, m, s = next(cs.disasm_lite(b[p:p+4], p))
    return m + ' ' + s


def check(p, *ops):
    for op in ops:
        assert op == ins(p), (hex(p), op, ins(p))
        p += 4


def imm(p):
    return int(ins(p).split('#')[-1].rstrip(']'), 0)


def emit(rid, test, detail, refs):
    rows.append([rid, test, '未决', detail, app + '@' + refs])


def display():
    check(0x1026414, 'mov x1, x2', 'mov w0, w23', 'bl #0x1064f00')
    check(0x1064f00, 'cmp x1, #0', 'ccmp w0, #2, #2, ne', 'b.hi #0x1065114')
    check(0x1064f10, 'mov w3, w0')
    check(0x1064f50, 'mov x28, x1')
    check(0x1064fd4, 'bfxil x22, x28, #0, #0x20')
    check(0x1064f24, 'adrp x2, #0x1065000', 'ldr x24, [x2, #0x1d8]',
          'lsl x21, x3, #0xe', 'add x24, x24, x21', 'ldr w2, [x24, #0xa94]',
          'tbnz w2, #0, #0x10650f8', 'ldr w2, [x24, #0xa80]', 'tbnz w2, #0x10, #0x10650f8')
    check(0x1064f8c, 'ldr w0, [x24, #0xa94]', 'orr w0, w0, #1', 'str w0, [x24, #0xa94]')
    check(0x1064fa8, 'add x26, x28, #8', 'adrp x0, #0x1065000', 'ldr x10, [x0, #0x1f0]',
          'mov x28, #0', 'mov x24, #0x3800', 'ldr x3, [sp, #0x78]', 'add x27, x10, x3, lsl #5')
    check(0x1064fe8, 'ldr w1, [x0, #0xa94]', 'bfi w1, w22, #1, #3', 'str w1, [x0, #0xa94]')
    check(0x1065004, 'ldurh w0, [x26, #-8]', 'ldr w1, [x27, x28, lsl #2]', 'cmp w1, w0',
          'csel w1, w1, w0, ls', 'ldr w0, [sp, #0x74]', 'cmp w0, #1', 'b.eq #0x106517c',
          'cmp w0, #2', 'b.ne #0x1065120')
    check(0x1065098, 'ldr w0, [x23, #0xa94]', 'and w0, w0, #0xfffffffe', 'str w0, [x23, #0xa94]')
    check(0x1065150, 'add x4, x4, #3, lsl #12', 'str w0, [x12, x4, lsl #2]')
    check(0x1065194, 'mov x2, #0x3400')
    check(0x10651a8, 'add x11, x2, w3, uxtw', 'str w0, [x12, x11, lsl #2]')
    check(0x1065054, 'add x11, x24, w3, uxtw', 'str w0, [x12, x11, lsl #2]')
    ctrl, caps, mem = q(0x10651d8), q(0x10651f0)-base, q(0x10651f8)
    assert (ctrl, mem) == (0x16480000, 0x16c80000)
    slots = [3 << 12, imm(0x1065194), imm(0x1064fb8)]
    totals = []
    for ch, (load, mask, reg, loop) in enumerate([(0x1065130,0x1065148,25,0x1065168),
            (0x106518c,0x10651a4,19,0x10651c0), (0x1065038,0x1065050,23,0x106506c)]):
        check(load, 'ldr x12, [x0, #0x1f8]')
        check(mask, f'bfxil w0, w{reg}, #0, #0x1e')
        check(loop, 'add x28, x28, #1', 'add x26, x26, #0x10', 'cmp x28, #8', 'b.ne #0x1064fc8')
        pos = 0x11499c8 + ((ch+2) % 3)*40
        a = ctrl + (ch << 14)
        assert unpack(pos+16, '3Q') == (a+0xa80, a+0xa94, mem+slots[ch]*4)
        limits = unpack(caps+ch*32, '8I')
        totals.append(sum(limits))
        print(name(pos), ch, hex(a), hex(mem+slots[ch]*4), limits, sum(limits))
    assert caps == 0x22543e8 and totals == [729,4913,729]
    emit('B2-0102','DISP 三路 LUT 分步寻址和分组上限',
         '0x1064F00 按 ch=0/1/2 组合出 LUTT/LUTL/LUTE 全部地址。+A80 检 bit16，+A94 读写 bit0 与组号 bits1–3。8 组各按 min(输入长度,上限) 写低30位，上限合计 729/4913/729。未见直接读取描述符，不能由两控制地址间距认定连续五字段。',
         '0x102641C/0x1064F00/0x1064FEC/0x1065058/0x1065154/0x10651AC/0x22543E8')


def nodes():
    assert q(0x803fc8) == q(0x8035e8) == 0x110c83000
    check(0x803a80,'mov x1, #0x6438','add x26, x21, x1')
    check(0x803ae4,'add x2, x20, x26','mov x0, x19','ldr w1, [x27]','bl #0x805650')
    check(0x805658,'mov x19, x2')
    check(0x8058ac,'ldr w0, [x0, #0xab4]', 'tbz w0, #0x13, #0x8056b4')
    check(0x8058c4,'add x22, x19, #0x88')
    check(0x8058d4,'strb w0, [x19, #0x88]')
    check(0x8035a4,'add x3, x3, #6, lsl #12','ldrb w3, [x3, #0x4c0]','cbnz w3, #0x8035c4')
    check(0x8053d8,'add x1, x19, #0xaa','mov w0, w22','bl #0x107a2d0',
          'add x19, x19, #0x136','cbnz w0, #0x805500','mov x1, x19','mov w0, w22','bl #0x107a8d0')
    start = imm(0x803a80)
    apply = start + imm(0x8058c4)
    assert apply == imm(0x8035c4) == 0x64c0
    cg = apply + imm(0x8053e4)
    for i,p in enumerate([0x805b00,0x805b28,0x805aec]):
        n = imm(p)
        src = q(0x806000+imm(p+8))-base
        dst = start+imm(p+12)
        check(p+4,'adrp x0, #0x806000',f'ldr x1, [x0, #{imm(p+8):#x}]',
              f'add x0, x19, #{imm(p+12):#x}', 'bl #0x10a4')
        vals = unpack(src, f'{n//2}H')
        assert dst == cg+16*i and n == (16,16,14)[i]
        assert vals == ((0,)*7+(4096,) if i==0 else (0,)*(n//2))
        print('CG',hex(src),hex(dst),vals)
    check(0x805b18,'ldr x23, [x0, #0x78]','add x0, x23, #0x16, lsl #12',
          'ldrh w0, [x0, #0x1d7a]', 'strh w0, [x22, #0x144]')
    assert q(0x806078) == 0x10f870000 and apply+imm(0x805b24)==cg+14
    check(0x805fb4,'mov x6, #0x7d22','movk x6, #1, lsl #16')
    check(0x805fe8,'strh w0, [x25, x1]','ldrh w0, [x2, x4]','strh w0, [x26, x1]',
          'add x1, x1, #2','cmp x1, #0xe','b.ne #0x805fd0','b #0x805bc4')
    check(0x805bc4, 'movi v0.2s, #0','strh wzr, [sp, #0xa6]','strh wzr, [sp, #0xa8]',
          'mov w0, #0x400','strh w0, [sp, #0xc6]','strh w0, [sp, #0xc8]',
          'add x19, x19, #0x134','mov x23, #0','adrp x27, #0x806000','stur d0, [sp, #0x9e]',
          'movi v0.4h, #4, lsl #8','stur d0, [sp, #0xbe]','b #0x805cb4')
    check(0x805cb4,'ldrh w2, [x25, x23]','strh w2, [x19]','ldrh w3, [x26, x23]','strh w3, [x19, #0x30]')
    check(0x805d18,'strh w0, [x19, #0x18]')
    check(0x805d2c,'cmp x23, #0x18','b.ne #0x805cb4')
    assert start+imm(0x805bdc) == apply+imm(0x8053d8)+imm(0x107a304) == 0x656c
    for p, count in [(0x107a2d0,36),(0x107a8d0,23)]:
        reads = [imm(a) if '#' in s else 0 for a,_,m,s in cs.disasm_lite(b[p:p+0x300],p)
                 if m=='ldrh' and '[x1' in s][:count]
        assert reads == list(range(2,74,2) if count==36 else range(0,46,2))
    emit('NC2-0047','LTM bit19 路径的 BLD 与 CG 实际写者',
         '0x805650 在 ctx+0xAB4 的 bit19 路径再加 0x88，确实覆盖 apply 块。slot+0x65F6 的 CG 用三个常量块 16/16/14 B，并以 eep+0x17D7A 覆盖 OF[7]。0x17D22 这支落到 BLD OF 起点 +0x656C。未证 4→7/8 转换或不同写者的帧内先后。',
         '0x8058C4/0x805AEC/0x805B24/0x805BDC/0x805CB4/0x107A304/0x107A8EC')


def prefab():
    check(0xbff810, 'mov x19, x0')
    check(0xbff82c, 'ldr x23, [x20, #0xc30]')
    check(0xbff848, 'add x1, x19, #0x30')
    check(0xbff85c, 'str x1, [x23, #0x420]')
    check(0xbffb04, 'ldr x0, [x23, #0x420]', 'cbz x0, #0xc004a0', 'add x1, x23, #8', 'bl #0xbfead0')
    check(0xbfead4, 'add x3, x0, #0x1b8', 'add x5, x0, #0x398', 'mov w19, #0')
    check(0xbfeae4, 'ldrb w4, [x3], #0x78','add w2, w19, #1','and w2, w2, #0xff',
          'cmp w4, #0','csel w19, w2, w19, ne','cmp x3, x5','b.ne #0xbfeae4')
    check(0xbfeb04, 'ldr w5, [x0, #8]', 'cmp w5, #3', 'b.ne #0xbfeb3c', 'mov x20, x0',
          'ldr w6, [x0, #0xc]', 'cmp w6, #3', 'b.ne #0xbfeb4c', 'cmp w19, #2',
          'b.eq #0xbfebd0','cmp w19, #1','b.ne #0xbfebe0','mov w0, #0x48','mov w2, #0','str w0, [x1]')
    check(0xbfebd0,'mov w0, #0x49','mov w2, #0','str w0, [x1]','b #0xbfeb3c')
    assert 'outputYcNum' in name(0xbfed28) and 'read_data_path = %d, write_data_path = %d' in name(0xbfed48)
    check(0xc01c1c,'add x2, x23, #0xc','ldr x0, [x23, #0x420]')
    check(0xc01c48,'ldr w1, [x23, #8]','bl #0xe0e300')
    check(0xbfbf64,'ldr w0, [x19, #8]')
    slots = []
    for k in range(73):
        p = 0xbfbf6c+8*k
        if k:
            assert ins(p-4).startswith('cmp w0, #') and imm(p-4)==k
        assert ins(p).startswith('b.eq #' if k else 'cbz w0, #')
        stub = imm(p)
        check(stub,'adrp x0, #0xbfd000', f'ldr x2, [x0, #{imm(stub+4):#x}]','b #0xbfc1c8')
        slots.append(0xbfd000+imm(stub+4))
    check(0xbfc1b8,'cmp w0, #0x49','ldr x2, [x2, #0x5e8]','ldr x0, [x3, #0x5e0]',
          'csel x2, x2, x0, eq','ldrh w3, [x19, #0xc]','adrp x0, #0xbfd000',
          'ldr x0, [x0, #0x7c0]', 'blr x4')
    slots.append(0xbfd000+imm(0xbfc1bc))
    assert [(s-0xbfd398)//8 for s in slots]==[1,0,*range(2,73),74]
    assert [name(s) for s in (slots[0],slots[1],slots[73],0xbfd5e0)]==['NON','STL_SEN','CMN_RSZ_2CORE','UNKNOWN']
    assert 'setContainer: prefab_id = %s, usecase_num = %d' in name(0xbfd7c0)
    check(0xc0268c,'ldrh w0, [x21, #0xc]','bl #0xab6770','strh w0, [x21, #0x1a]')
    check(0xab5f24,'adrp x0, #0xab6000','ldr x1, [x0, #0x270]')
    check(0xab5f2c,'mov w0, #0','strh w0, [x1], #2','add w0, w0, #0x14',
          'and w0, w0, #0xffff','cmp w0, #0x140','b.ne #0xab5f30')
    assert q(0xab6270)==q(0xab6798)==0x1178ae008
    check(0xab6774,'cmp w0, #0xf','b.hi #0xab678c','adrp x1, #0xab6000',
          'ldr x1, [x1, #0x798]','ldrh w0, [x1, x0, lsl #1]')
    check(0xc02888,'mov x0, x27','bl #0xbfaf50')
    check(0xbfaf5c, 'mov x19, x0')
    check(0xbfaff0,'ldrh w0, [x19, #0x1a]','bl #0xab67a0','mov x20, x0','str x0, [x19, #0x20]')
    check(0xab67ac,'mov w2, #0x2d0','adrp x1, #0xab6000','ldr x1, [x1, #0x7c8]','umaddl x0, w0, w2, x1')
    print('prefab',len(slots), [(i,name(slots[i])) for i in (0,1,27,28,72,73)])
    emit('PIPE-0029','CMN_RSZ 两条选择条件及 setContainer 命名分支',
         '0xBFEAD0 对 read/write_data_path 均为3的配置统计四个 outputYc 标志，非零数 1/2 写对象+8 为 72/73（CMN_RSZ_1CORE/2CORE）。日志 ID0=NON、1=STL_SEN、73 在 UNKNOWN 后。+C 另经 16 项表译为容器号。此局部选择未连到拍摄模式或其余 prefab。',
         '0xBFFB10/0xBFEAE4/0xBFEB30/0xBFEBD0/0xBFED48/0xBFC1B8/0xC01C48/0xAB6784')


display()
nodes()
prefab()
buf = io.StringIO()
csv.writer(buf, lineterminator='\n').writerows([['rid','test','result','detail','source'],*rows])
target = out / 'rid.csv'
if sys.argv[1:] == ['--write']:
    target.write_bytes(buf.getvalue().encode())
assert target.read_bytes() == buf.getvalue().encode()
assert len(rows)==3 and all(len(r)==5 and r[2]=='未决' for r in rows)
print('PASS 3/3')
