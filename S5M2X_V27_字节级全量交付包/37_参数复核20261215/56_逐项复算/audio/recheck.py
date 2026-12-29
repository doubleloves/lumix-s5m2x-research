"""从项目根 source work/mac/env.sh && python -B work/close443_1216/audio/recheck.py。只读指定音频资料。"""
from pathlib import Path
import csv, struct, re, hashlib, io, sys
import capstone as cs

assert __debug__, '需要启用断言'
out = Path(__file__).resolve().parent
base = Path('analysis/443-S5M2X_V27_交付包/37_参数复核20261215')
data = Path('analysis/443-data/08c-audio/evidence')
linux = Path('work/oss/panasonic/linux-4.19.124')
def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))
master = {r['RID']: r for r in rows(base/'全量逐项复核.csv') if r['工作流']=='WF11'}
assert len(master)==864
expected = set('AAC-0048 AAC-0056 AUDMAP-0070 AUDMAP-0072 CODEC-0216 CPLL-0025 CPLL-0027 CPLL-0030 MED4-0002 MISC-0103'.split())
assert expected <= master.keys()
app=Path('work/compress_pr_app.bin').read_bytes()
AV=0x11ca36000
RV=0x10f926000
mm=0xe200000
md=cs.Cs(cs.CS_ARCH_ARM64,0)
md.detail=True
def dis(a,b,blob=app):return list(md.disasm(blob[a:b],a))
def at(a,blob=app):return dis(a,a+4,blob)[0]
def chk(a,s,blob=app):
    i=at(a,blob); assert i.mnemonic+' '+i.op_str==s,(hex(a),i.mnemonic,i.op_str,s)
def q(a,blob=app):return struct.unpack_from('<Q',blob,a)[0]
def w(a,blob):return struct.unpack_from('<I',blob,a)[0]
def text(a,blob=app):return blob[a:a+96].split(b'\0')[0].decode('ascii')
def label(a):return text(q(a)-AV)
def jump(table,anchor,n):return anchor+4*struct.unpack_from('<h',app,table+2*n)[0]
def imm(i):return i.operands[-1].imm
def reg(i,n=0):return i.reg_name(i.operands[n].reg)[1:]

# 静态跟踪 0x3DBE20 常量与 ldr→str 配对。只处理这段内出现的寻址形式。
shadow=q(0x3dc718)
assert shadow==q(0x3dabc8)==q(0x3dbd78)==q(0x3dada0)==0x115cb7aa8
chk(0x3dbe44,'ldr x10, [x0, #0x718]');chk(0x3dbe48,'mov x2, #0x3c0')
chk(0x3dbedc,'mov w1, #0x1000');chk(0x3dc148,'add w1, w1, #1, lsl #12')
chk(0x3dc14c,'cmp w1, #8, lsl #12');chk(0x3dc158,'add x0, x0, #0x84');chk(0x3dc15c,'b.ne #0x3dbf88')
registers={}; reads={}
def block(a,b):
    for i in dis(a,b):
        if i.mnemonic=='nop':continue
        op=i.mnemonic; args=i.operands; d=reg(i)
        if op=='mov':registers[d]=imm(i)
        elif op=='movk':registers[d]|=imm(i)<<args[1].shift.value
        elif op in ('orr','add'):
            x=registers[reg(i,1)]
            registers[d]=x|registers[reg(i,2)] if op=='orr' else x+(imm(i)<<args[2].shift.value)
        elif op in ('ldr','str'):
            m=args[1].mem; p=registers[i.reg_name(m.base)[1:]]+m.disp
            if op=='ldr':registers[d]=p-mm
            else:
                assert p not in reads and 0<=registers[d]<0x8000
                reads[p]=registers[d]
        else:assert op in ('cmp','nop')
block(0x3dbe54,0x3dbe94);registers['10']=0
block(0x3dbea0,0x3dbf88)
for n in range(1,8):
    assert registers['1']==n*4096
    block(0x3dbf88,0x3dc15c)
assert registers['1']==0x8000 and registers['0']==0x3c0 and sorted(reads)==list(range(0,0x3c0,4))
assert [reads[k*4] for k in range(9)]==[0,12,20,24,28,32,36,40,52]
assert [label(p) for p in (0x3dbde8,0x3dbde0,0x3dbdd8,0x3dbdd0,0x3dbdc8,0x3dbe00,0x3dbdf8)]==['ch'+str(i) for i in range(7)]
names=rows(data/'avio_audio_regnames.csv')[:47]
mapping={}
def record(slot,r,kind,short=None):
    long=label(slot);code=label(short if short else slot+8)
    if long.startswith('DMATrans'):return
    assert long not in mapping
    mapping[long]=(code,r,kind,slot)
for j,p in enumerate([0x3dbd70,0x3dbd90,0x3dbda0,0x3dbdb0]):
    a=[0x3dae5c,0x3dae80,0x3daea0,0x3daec0][j]
    assert imm(at(a))==reads[j*4] and at([0x3dae64,0x3dae88,0x3daea8,0x3daec8][j]).operands[1].mem.disp==4*j
    record(p,reads[j*4],'公共',p+(8 if j else 16))
for j in range(5):
    a=0x3db658+12*j; off=imm(at(a)); assert off==16+4*j
    target=imm(at(a+4)); seq=dis(target,target+0x48)
    assert next(imm(i) for i in seq if i.mnemonic=='mov' and i.op_str.startswith('x1, #'))==reads[off]
    slot=next((i.address&~4095)+i.operands[1].mem.disp for i in seq if i.mnemonic=='ldr' and i.op_str.startswith('x4, ['))
    record(slot,reads[off],'公共')
assert q(0x3dabc0)-AV==0x153740c
cases={};partial=[]
for r in range(145):
    t=jump(0x153740c,0x3da07c,r)
    if t==0x3da048:continue
    offsets=[]
    for i in dis(t,t+0x70):
        if i.mnemonic=='add' and ', x0, #' in i.op_str:offsets.append(imm(i))
        if i.mnemonic=='bl':fn=imm(i);break
    else:raise ValueError(hex(t))
    assert [reads[p] for p in offsets]==[n*4096+r for n in range(1,8)],(r,offsets)
    loads=0;slots={};page={}
    for i in dis(fn,fn+0xa0):
        if i.mnemonic=='mov' and i.op_str.startswith('x1, #'):assert imm(i)==r
        if i.mnemonic in ('adrp','adr'):page[reg(i)]=imm(i)
        if i.mnemonic=='ldr':
            if i.op_str.startswith('w'):loads+=1
            m=i.operands[1].mem; k=i.reg_name(m.base)[1:]
            if k in page:slots[reg(i)]=page[k]+m.disp
        if i.mnemonic=='bl':assert imm(i)==0x3d4480;break
    else:raise ValueError(hex(fn))
    assert slots['3']+8==slots['0'] and loads in (3,7)
    if loads==3:partial.append(r)
    cases[r]=fn;record(slots['3'],r,'通道')
assert len(cases)==32 and partial==[0x6c,0x74,0x78,0x84]
assert [reads[i.operands[1].mem.disp] for i in dis(0x3dbc40,0x3dbc78) if i.mnemonic=='ldr']==[n*4096+0x94 for n in range(1,8)]
chk(0x3dbc3c,'mov x1, #0x94');chk(0x3dbc7c,'ldr x3, [x0, #0xe08]');record(0x3dbe08,0x94,'通道')
for r,slots in [(8,[0x3d4de0,0x3d4e00,0x3d4e30,0x3d4e40]),(20,[0x3d5b98]),(24,[0x3d6018,0x3d6028])]:
    for p in slots:
        assert any(i.mnemonic=='ldr' and i.op_str.startswith('x3, [') and at(i.address-4).mnemonic=='adrp' and imm(at(i.address-4))+i.operands[1].mem.disp==p for i in dis(cases[r],p))
        record(p,r,'通道')
assert len(mapping)==47 and {r['name'] for r in names}==mapping.keys()
assert all(q(int(r['ptr_slot_off'],16))-AV==int(r['name_off'],16) for r in names)

# AUCC 的四种分频，DIVMCK 用符号跳表，DIVCK、DIVLR 用分支树。
for p,byte,op,slot,name in [(0x3d5774,3,'ubfx x1, x1, #7, #1',0xba0,'AUCKOE'),(0x3d57b4,3,'ubfx x1, x1, #6, #1',0xbb0,'DIVE'),(0x3d5844,3,'and w1, w1, #0x1f',0xc58,'DIVMCK'),(0x3d58dc,2,'ubfx x1, x1, #7, #1',0xc70,'DIVMCKO'),(0x3d5978,2,'ubfx x0, x0, #2, #3',0xc80,'DIVCK'),(0x3d5a18,2,'and w0, w0, #3',0xca0,'DIVLR')]:
    assert at(p).mnemonic=='ldrb' and at(p).operands[1].mem.disp==byte
    chk(p+4,op); assert label(0x3d5000+slot)==name
def divlabel(pc):
    i=at(pc);assert i.mnemonic=='ldr';return label(0x3d5000+i.operands[1].mem.disp)
def branch(pc,x):
    for _ in range(18):
        i=at(pc);op=i.mnemonic
        if op=='ldr':return divlabel(pc)
        if op=='cmp':diff=x-imm(i)
        elif op=='cbz' and x==0:pc=imm(i);continue
        elif op.startswith('b.') and {'b.ne':diff!=0,'b.eq':diff==0,'b.hi':diff>0,'b.lo':diff<0}[op]:pc=imm(i);continue
        pc+=4
    raise ValueError(hex(pc))
mdiv=[divlabel(jump(q(0x3d5bb8)-AV,0x3d5864,k)) for k in range(32)]
assert mdiv==[f'{k+1}-div' if k==0 or k%2 else 'INVALID' for k in range(32)]
assert [branch(0x3d5984,k) for k in range(8)]==[f'{(k+1)*4}-div' for k in range(8)]
assert [branch(0x3d5a24,k) for k in range(4)]==[f'{(k+1)*16}-div' for k in range(4)]
page=Path('work/realread/20261207/page_0E200000.bin').read_bytes()
assert len(page)==1024 and w(20,page)==0 and sum(bool(x) for x in struct.unpack('<256I',page))==40
assert bytes.fromhex(Path('work/realread/20261207/avio.txt').read_text(encoding='utf-16'))==bytes(16)
print('AVIO PASS',len(reads),'words',len(mapping),'names',len(cases),'cases +0x94')

rt=Path('work/unpacked/rtos/rtos.bin').read_bytes()
plain=Path('work/upd_tools/out/v27_plain')
tcb=Path('work/rtosdump/tcb_pool.bin').read_bytes()
with (plain/'05_program.bin').open('rb') as f:
    f.seek(512);assert f.read(len(rt))==rt
assert q(0x12410,rt)-RV==0xa9af0 and q(0x12418,rt)-RV==0x12e148
for a,s in [(0x12320,'ldr w21, [x22, #0x58]'),(0x12328,'ldur x0, [x22, #-8]'),(0x12330,'add x22, x22, #0x68'),(0x12344,'mov x2, #0x58'),(0x12360,'ldr w0, [x24]')]:chk(a,s,rt)
assert len(tcb)==508*336
for j,(name,pc,pri,size) in enumerate([('AUD_IN',0x9abdd0,27,0x3000),('AUD_OUT',0x9af8a0,27,0x3000),('UART_RX',0xabd0e0,46,0x8000)]):
    a=0xa9ae0+j*104; t=336*j
    assert w(a,rt)==2+j and w(a+104,rt)==3+j
    assert text(a+96,rt)==text(q(a+8,rt)-RV,rt)==text(t+320,tcb)==name
    assert q(a+32,rt)==q(t+40,tcb)==AV+pc
    assert w(a+40,rt)==[27,27,56][j] and w(0x12e148+j*16,rt)==pri+1
    assert w(a+48,rt)==size and w(t+56,tcb)==size+8192 and tcb[t+64]==pri
    assert w(t+16,tcb)&0xffffff==3+j
for stub,off in [(0xf14,0x16fa0),(0x15a4,0x16f80),(0x6bc,0x16f60)]:
    assert (AV+imm(at(stub))+imm(at(stub+4)))%(1<<64)==RV+off
chk(0x16fa4,'mov w4, #-1',rt)
for a,s in [(0x9abe18,'mov w1, #0xfff'),(0x9abe20,'bl #0xf14'),(0x9abe84,'bl #0x15a4'),(0x9abea8,'blr x0')]:chk(a,s)
assert q(0x9abf08)==0x1178b1040 and q(0x9abf28)-AV==0x20cfb58
for i in range(12):
    p=0x20cfb58+16*i; fn=q(p+8)-AV
    assert q(p)==1<<i;chk(fn,'mov w0, #'+str(i%3)); assert imm(at(fn+4))==[0x9ac700,0x9ac7d0,0x9ad570,0x9ad990][i//3]
for p,call,k in [(0x9abaf8,0x9aba6c,9),(0x9abc98,0x9abc0c,9),(0x9ac500,0x9ac45c,3),(0x9ac618,0x9ac584,6)]:
    chk(call,'bl #0x6bc');assert q(p)==q(0x9abf08) and [w(q(p-8)-AV+4*i,app) for i in range(3)]==[1<<(k+i) for i in range(3)]
print('RTOS PASS 3 records, 12 callbacks, 4 setters')

music=(plain/'25_music.bin').read_bytes()
assert len(music)==3538944 and hashlib.sha256(music).hexdigest().startswith('5dcc34ae10f9d7be')
assert label(0x3ec028)=='\\sound.raw' and 'DefaultData' in label(0x3ec018)
for a,s in [(0x3ebe48,'cbnz w0, #0x3ebe60'),(0x3ebe60,'adrp x0, #0x3ec000'),(0x3ebe64,'ldr x1, [x0, #0x28]'),(0x3ebe80,'bl #0x502c70'),(0x3ebea4,'bl #0x4fff90'),(0x3ebf00,'mov w2, #0x40'),(0x3ebf0c,'bl #0x500240'),(0x3ebf30,'bl #0x500110'),(0x3ebd40,'cbnz w0, #0x3ebda0'),(0x3ebd48,'ldr x1, [x0, #0xdf0]'),(0x3ebd60,'ldr x2, [x21, #8]'),(0x3ebd68,'ldr w5, [x0, #0x28]')]:chk(a,s)
assert [q(p) for p in (0x3ec020,0x3ec048,0x3ec060)]==[q(p) for p in (0x3ebdd8,0x3ebde0,0x3ebde8)]
assert q(0x3ebdf0)-RV==0x1185d0
count=0
for j in range(28):
    r=struct.unpack_from('<8Q',rt,0x1185d0+64*j);assert r[0]==j
    for k,v in enumerate(r[1:5]):
        if not v:continue
        p=v-AV; n=r[5]*(1+k//2)
        assert 0<=p<p+n<=len(app) and app[p:p+n] not in music
        count+=1
assert count==88
print('SOUND PASS 28 descriptors, 88 populated slots, 0 exact inclusions')

def writes(a,b):
    result={}
    for i in dis(a,b):
        if i.mnemonic=='bl' and imm(i)==0x3dfe80:
            v=at(i.address-8); regno=at(i.address-4)
            if v.op_str.startswith('w1, #') and regno.op_str.startswith('w0, #'):result[imm(regno)]=imm(v)
    return result
cr=writes(0x3dff00,0x3dff8c)
assert [cr[x] for x in [0x100,0x101,0x172,0x173,0x174,0x175,0x176,0x17a]]==[66,0x444,8,0,1,0,0,0x2906]
assert cr[0x17a]&2047==0x106 and 73728000//cr[0x172]==9216000
chk(0x3dff90,'b.eq #0x3e00c4')
for start,end,rate,clk in [(0x3dff94,0x3e00c4,3,13),(0x3e00c4,0x3e016c,4,15)]:
    cr=writes(start,end);assert cr[0x102]==rate and cr[0x500]==cr[0x540]==clk and not clk&32
    assert cr[0x507]==cr[0x508]==0x1820
hdr=(linux/'include/linux/mfd/madera/registers.h').read_text()
core=(linux/'drivers/mfd/madera-core.c').read_text()
for name,val in [('CLK_32K_SRC_MASK',3),('CLK_32K_ENA_MASK',64),('AIF1_BCLK_MSTR_MASK',32),('IN1L_RATE_CONTROL',0x313),('IN1R_RATE_CONTROL',0x317),('IN1L_RATE_MASK',0xf800),('AIF1TX_WL_MASK',0x3f00)]:
    assert int(re.search(r'#define MADERA_'+name+r'\s+(0x\w+)',hdr)[1],16)==val
assert re.search(r'MADERA_32KZ_MCLK2\s+1',core) and 'CS47L91' in core and '0x6364' in core
wr=rows(data/'crus_write_calls.csv');assert len(wr)==220
assert not {int(r['reg']) for r in wr if r['reg'].isdigit()}&set(range(0x313,0x320,4))
print('CODEC PASS 2 branches, masks, 220 prior call records')

src='work/compress_pr_app.bin '
mapsrc=src+'0x3DBE20..3DC15C → 0x3DADF0/3DA030/3DBC38 + 08c-audio/evidence/avio_audio_regnames.csv'
clksrc=src+'0x3D56C0..3D5CA0,0x15372B4,0x3DFF00 + work/realread/20261207/page_0E200000.bin'
tsrc='rtos.bin 0x122F4..12418,0xA9AE0,0x12E148 + 05_program.bin(+0x200) + work/rtosdump/tcb_pool.bin @0/150/2A0'
msrc=src+'0x3EBCA0..3EC068 + rtos.bin 0x1185D0 + v27_plain/25_music.bin'
ksrc=src+'0x3DFF00..3E016C + linux-4.19.124/include/linux/mfd/madera/registers.h,drivers/mfd/madera-core.c'
layout='公共基址0x0E200000，共9字。逻辑ch0..6基址0x0E201000+c×0x1000，7×33字，输出步长0x84，合计0x3C0字节。'
clk='AUCC=0x0E201014+c×0x1000，c=0..6。公共+0x14=AULBE。AUCKOE[31]、DIVE[30]、DIVMCK[28:24]、DIVMCKO[23]、DIVCK[20:18]、DIVLR[17:16]。'
div='DIVMCK码0为÷1，奇码为码+1，其余INVALID。DIVCK码0..7为÷4/8/12/16/20/24/28/32，DIVLR码0..3为÷16/32/48/64。'
task='rtos记录首0xA9AE0/0xA9B48，模板+0x10，入口字段+0x20，内联名+0x60。索引2/3，模板优先级27、创建覆盖28、TCB低字节27，TID3/4，栈0x3000→0x5000。56/0x8000是UART_RX模板。05_program偏移另加0x200。'
main=[]; extra=[]
def put(r,test,result,detail,source):
    assert master[r]['原含义'] and result in ('吻合','限定','差异','未决')
    (main if r in expected else extra).append([r,test,result,detail,source])
put('AUDMAP-0070','47名与MMIO偏移逐项绑定','差异',layout+'47/47已静态对应，见corrections.csv。9公共名均在+0..34，38通道名含7字段和R94 AUVDSYCCTL。50误把公共块当ch0，0x0E200014=AULBE，首个AUCC=0x0E201014。未作运行态断言。',mapsrc)
put('AAC-0048','BCLK主从与分频判据','未决',clk+div+'原判据DIVCK=64不可能。Codec 0x500=0xD/F的MSTR位均0。旧1024B页仅覆盖公共块，未取得同步活动态读数，实际主从和频率未定。',clksrc)
put('AAC-0056','AUD_IN等待与DMA握手','未决',task+'app 0x9ABDD0等待0xFFF事件标志，按位清除并查12项回调。4处置位和等待均取对象槽0x1178B1040。DMA生产者、INTID及触发门限仍未绑定。',tsrc+' + app 0x9ABE20/84/A8,0x20CFB58,0x9ABA6C/9ABC0C/9AC45C/9AC584 + 47_任务通知边')
put('AUDMAP-0072','music资源与音效数据来源','未决','默认音效取RTOS 0x1185D0的28×64 B表，88个非空槽指向app。按表长及双倍档比较，完整片段在25_music.bin中0命中。可选sound.raw另读。未证music组件读取者、编码或解码器。',msrc)
put('MISC-0103','music组件读取定位','未决',r'50漏检了0x3EBE60/64直接取0x3EC028→\sound.raw。LoadData路径经502C70/4FFF90/500240/500110按64 B读，0x3EBCA0依据共享标志选用。无证据等同25_music或其NAND页读取者。',msrc)
put('CODEC-0216','CLK_32K_SRC=2的来源','未决','0x3DFF70写0x100=0x42，ENA=1、SRC=2。Madera头给掩码3，驱动明确MCLK2编码1。未找到编码2的本型号定义，不能借用Arizona枚举。',ksrc)
put('CPLL-0025','MCLK1板级来源','未决',clk+'N=8、θ=0、λ=1，若选MCLK1、倍率与参考分频均1且系统频率73.728 MHz，则推得9.216 MHz。不能据此判定板级XO或AVIO供钟。',clksrc)
put('CPLL-0027','PLL_AUDIO频率','未决','分频表容许18.432/2、36.864/4、73.728/8 MHz均得9.216 MHz。现有页不覆盖通道分频，未证PLL独立频率。',clksrc)
put('CPLL-0030','分频、PLL、EFS与料号','未决',clk+div+'分频实值和PLL频率缺失。0x17A=0x2906低11位0x106语义未证，驱动共享0x6364不能区分L90/L91。',clksrc+' + madera-core.c')
put('MED4-0002','ADC采样率与位深','未决','两路静态分支0x102=3/4，AIF1 0x507/508=0x1820即24位字、32位槽。Madera存在IN1/2 L/R Rate Control 0x313/317/31B/31F，08c的220条写记录无对应静态地址。接口位宽不能确定ADC量化位深及实际采样率。',ksrc+' + 08c-audio/evidence/crus_write_calls.csv')
for j,row in enumerate(names,73):
    long=row['name']; code,r,kind,slot=mapping[long];rid=f'AUDMAP-{j:04}'
    assert long in master[rid]['原含义']
    addr=hex(mm+r) if kind=='公共' else f'0x{mm+4096+r:08X}+c×0x1000（逻辑c=0..6）'
    desc=f'{long} / {code} 对应{kind}偏移0x{r:02X}，地址{addr}。'
    if r in partial and kind=='通道':desc+='采集7路，格式化仅取ch0..2，余位补零。'
    if code=='AURES':desc+='短码槽0x3DADA8，长名槽后隔一个影子指针。'
    if code=='AUCKOE':desc+='取bit31，0从1主。'
    mismatch=('主控' in master[rid]['原含义'] or (kind=='公共' and '通道子块' in master[rid]['原含义']) or code=='AURES')
    put(rid,'AVIO名称与静态偏移','差异' if mismatch else '吻合',desc,mapsrc+f' + slot 0x{slot:X}')
for j in (27,28):put(f'AUDMAP-{j:04}','批量读取与输出布局','差异',layout+'0x3DBC38取R94的7个值，打印AUVDSYCCTL。',mapsrc)
assert label(0x3dad98)=='AudioResetControl' and label(0x3dada8)=='AURES' and q(0x3dada0)==shadow
put('AUDMAP-0030','长短码槽间距','差异','47名中46组可按长名槽+8取短码。AudioResetControl在0x3DAD98，+8为影子指针，+16才是AURES。全表格式化另有同型三槽0x3DBD70/78/80。',mapsrc)
for rid in ['AUDMAP-0032','AUDMAP-0051','AUDMAP-0130','AUDMAP-0131','AAC-0040','AAC-0045','AAC-0046','CODEC-0219']:
    put(rid,'48/64分频归属','差异',div+'64fs只能作为帧结构候选，DIVCK=64无此码。未确定物理BCLK、PLL或板级走线。',clksrc)
for j in [31,52,53,120,121,122,123,124,125,126,127,128,129,132]:
    put(f'AUDMAP-{j:04}','AUCC字段与静态枚举','限定' if j in (52,53,120,129) else '吻合',clk+div+'仅证字段解码。',clksrc)
for rid in ['AUDMAP-0065','AUD2-0014','AUD2-0015','MED-0119']:
    put(rid,'任务模板、索引和TCB','差异',task+'名字后8字节是下条索引。入口VA为0x11D3E1DD0/0x11D3E58A0。',tsrc)
put('AAC-0032','VDSync短码及归属','差异','短码为AUVDSYCCTL，通道R=0x94，0x3DBC38按7个影子槽构造读值，未证同步时序。',mapsrc)
assert set(r[0] for r in main)==expected and len(main)==10
for name,rr in [('rid.csv',main),('corrections.csv',extra)]:
    assert len({r[0] for r in rr})==len(rr)
    s=io.StringIO(newline=''); writer=csv.writer(s,lineterminator='\n')
    writer.writerow(['rid','test','result','detail','source']);writer.writerows(sorted(rr))
    p=out/name
    if '--write' in sys.argv:p.write_bytes(s.getvalue().encode())
    assert p.read_bytes()==s.getvalue().encode() and all(len(r)==5 and all(r.values()) for r in rows(p))
    print(name,'PASS',len(rr))
