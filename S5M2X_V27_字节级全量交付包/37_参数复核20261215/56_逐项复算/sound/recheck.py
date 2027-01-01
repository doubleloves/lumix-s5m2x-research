"""Offline V27 audio verification. No extracted media is saved."""
import csv, io, re, struct, sys
from pathlib import Path
import capstone as cs

HERE = Path(__file__).resolve().parent
ROOT = next(d for d in HERE.parents if (d/'work/compress_pr_app.bin').is_file())
V = ROOT/'work/upd_tools/out/v27_plain'
M = ROOT/'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/05_媒体/复算明细'
L = ROOT/'work/oss/panasonic/linux-4.19.124'
A = (ROOT/'work/compress_pr_app.bin').read_bytes()
P = (V/'09_postboot3_r.bin').read_bytes()
Q = lambda b,i: struct.unpack_from('<Q',b,i)[0]
AB,PB = 0x11ca36000,Q(P,40)
assert PB == 0x11f416000
md = cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM)
def ins(b,i):
    _,_,m,o = next(md.disasm_lite(b[i:i+4],i+(AB if b is A else PB)))
    return m+' '+o
def call(b,i,dest,target):
    assert ins(b,i)==f'bl #{(AB if dest is A else PB)+target:#x}',(hex(i),ins(b,i))
def rows(p):
    with p.open(encoding='utf-8-sig') as f: return list(csv.DictReader(f))
out=[]
def add(r,t,s,d,src): out.append((r,t,s,d,src))

# Resolve both directions with the load base of each component.
for b,i,d,t in [(A,0x423220,P,0x44d3b0),(P,0x44d43c,P,0x3eccb0),
                (P,0x3ecd14,A,0x3d2150),(A,0x423260,A,0x3d1370),
                (A,0x3d1478,A,0x3eab40),(A,0x3d1484,A,0x3eace0),
                (A,0x3eabe4,A,0x3d2090),(A,0x3ea834,A,0x3d2090),
                (A,0x7e533c,A,0x1003030),(A,0x7e5370,A,0x1003030)]: call(b,i,d,t)
for i,name in [(0x7e53a0,b'nandFlashUtil.c'),(0x3eaf08,b'audio_slideshow.c'),(0x3d14e8,b'AUD_MusicControl')]:
    assert A.startswith(name,Q(A,i)-AB)
assert ins(P,0x3eccd0)=='ldrb w1, [x1, #8]'
assert ins(P,0x3eccdc)==f'b.eq #{PB+0x3ecd80:#x}'
assert ins(P,0x3ecce0)==f'cbz w1, #{PB+0x3ecd5c:#x}'
assert ins(P,0x3ecce8)==f'b.eq #{PB+0x3ecd38:#x}'
assert ins(A,0x3d13a0)==f'cbz w19, #{AB+0x3d143c:#x}'
for site, text in [(0x423234,'ldr w1, [sp, #0x38]'),(0x423238,'str w1, [sp, #0x50]'),
                   (0x42323c,'ldr x1, [sp, #0x40]'),(0x423240,'str x1, [sp, #0x48]'),
                   (0x42325c,'add x1, sp, #0x48'),(0x3d20f8,'sub w2, w2, w3'),
                   (0x3d20e4,'mov w8, #0x5556'),(0x3d20e8,'movk w8, #0x5555, lsl #16')]:
    assert ins(A,site)==text
assert ins(A,0x7e51e0)=='lsr x24, x19, #9'
assert ins(A,0x7e5204)=='ands w20, w20, #0x1ff'
music=(V/'25_music.bin').read_bytes()
parts=[(m.start(),len(m[0])) for m in re.finditer(rb'[^\x00]+',music)]
def val(i): return int(ins(P,i).split('#')[1].split(',')[0],0)
requests=[]
for i in (0x3ecd70,0x3ecd94,0x3ecd4c,0x3ecd00):
    call(P,i,A,0x7e5170)
    assert ins(P,i-4).startswith('mov x0, #')
    assert ins(P,i-16).startswith('mov w2, #') and ins(P,i-12).endswith('lsl #16')
    n=val(i-16)+(val(i-12)<<16)
    assert n==val(i+4)+(val(i+8)<<16)
    requests.append((val(i-4),n))
assert len(parts)==4 and [(x-0x6340000,n) for x,n in requests]==parts
assert sum(n for x,n in parts)==3296000
assert [ins(A,i).split()[0] for i in range(0x3d2170,0x3d2180,4)]==['ldrb','sub','lsl','strh']
assert ins(A,0x3d2174)=='sub w2, w2, #0x80' and ins(A,0x3d2178)=='lsl w2, w2, #8'
assert ins(P,0x3ecd18)=='str w21, [x20]' and ins(P,0x3ecd20)=='str x0, [x20, #8]'
assert ins(A,0x3eab68)=='add w0, w0, w0' and ins(A,0x3eabf0)=='add w0, w0, w0, lsl #1'
assert [ins(A,i).split()[0] for i in [0x3d20f0,0x3d20f4,0x3d2108,0x3d2118,0x3d2120]]==['ldursh','ldrsh','strh','strh','strh']
src='work/upd_tools/out/v27_plain/09_postboot3_r.bin 0x44D3B0/3ECCB0 + work/compress_pr_app.bin '
add('MISC-0103','四曲逻辑资源读取者','吻合','PB3 0x3ECD70/94/4C/00 对应 0x6340000/6440000/6500000/65C0000，读取长度依次为 960000/768000/672000/896000 B。相对首段的四个偏移及长度与 music 全部非零段逐项相等。共同调用 nandFlashUtil.c 的 512 B 分块读取。仅定位逻辑偏移。',src+'0x7E5170/7E533C/7E5370 + v27_plain/25_music.bin')
add('AUDMAP-0072','幻灯片音乐消费与样点展开','吻合','app 0x423220→PB3 四曲读取→PB3 0x3ECD14 调 app 0x3D2150 倒序按 (u8−128)×256 展开为 s16。返回地址和原长，经 0x423260→AUD_MusicControl 事件0→幻灯片整段或分块三倍插值。与 sound.raw 不同路径，原始采样率未定。',src+'0x423220/423260/3D1370/3D2150/3EAB40/3D2090/3EAF08')

# Verify mask producers independently against the callback table.
seen=set()
for loc,slot,first in [(0x9aba6c,0x9abaf0,9),(0x9abc0c,0x9abc90,9),(0x9ac45c,0x9ac4f8,3),(0x9ac584,0x9ac610,6)]:
    call(A,loc,A,0x6bc)
    assert ins(A,loc-20)==f'ldr x0, [x0, #{slot&4095:#x}]'
    assert ins(A,loc-16).startswith('ldr w1, [x0, x') and Q(A,slot+8)==0x1178b1040
    for j,mask in enumerate(struct.unpack_from('<3I',A,Q(A,slot)-AB)):
        assert mask==1<<(first+j)==Q(A,0x20cfb58+16*(first+j))
        seen.add(mask)
assert sum(seen)==0xff8
add('AAC-0056','四处置位覆盖率','限定','0x9ABA6C 与 0x9ABC0C 均取 0x20CFB48 的 bits9..11。0x9AC45C/584 分别取 bits3..5、6..8。并集 0xFF8 只覆盖等待表 9/12，bits0..2 未由这四处覆盖。DMA 触发关系仍缺。','work/compress_pr_app.bin 0x9ABAF0/9ABC90/9AC4F8/9AC610→0x20CFB58')

# V2.7 QuickTime tracks, fixed stsc/stsz and co64. Validate offsets from track manifest.
manifest=rows(M/'样片逐轨.csv')
zeros=[]
for name in ['P1061690.MOV','P1061691.MOV']:
    b=(ROOT/'work/videos'/name).read_bytes()
    assert b'DC-S5M2X' in b and b'Ver.2.7' in b
    tracks=[r for r in manifest if r['file']==name and r['entry']=='lpcm']
    assert len(tracks)==4
    i=0
    for j,r in enumerate(tracks):
        i=b.index(b'lpcm',i+1)
        assert struct.unpack_from('>d6I',b,i+36)==(48000,1,0x7f000000,24,14,3,1)
        k=b.index(b'stsc',i,i+180)
        assert struct.unpack_from('>4I',b,k+8)==(1,1,24024,1)
        assert b[k+28:k+32]==b'stsz' and b[k+48:k+52]==b'co64'
        width,n=struct.unpack_from('>II',b,k+36)
        count=struct.unpack_from('>I',b,k+56)[0]
        offsets=struct.unpack_from(f'>{count}Q',b,k+60)
        assert width==3 and n==count*24024==int(r['sample_count'])
        assert offsets[0]==int(r['first_offset']) and offsets[-1]==int(r['last_offset'])
        track=b''.join(b[x:x+72072] for x in offsets)
        assert len(track)==n*3
        if j<2:
            assert len(set(track[2::3]))==256
            zeros.append(track[2::3].count(0))
        else: assert not any(track)
assert zeros==[1634,1655,1773,1682]
add('MED4-0002','八条 LPCM 轨的实际低字节','限定','DC-S5M2X Ver.2.7 两片各四轨 48 kHz 大端 24 bit。轨2/3 最低字节均覆盖全部256值，零数分别 1634/1655（每轨408408样本）、1773/1682（每轨432432样本）。轨4/5 全零。排除活动轨直接16位补零，不能反推 ADC 位深及采样率。','work/videos/P1061690.MOV + P1061691.MOV stsc/stsz/co64 + 37/05_媒体/复算明细/样片逐轨.csv')

# Read DT property names as well as their values. No access to live nodes.
dt=(ROOT/'work/unpacked/dtb/devicetree.dtb').read_bytes()
magic,size,pos,strings=struct.unpack_from('>4I',dt)
assert magic==0xd00dfeed and size==26392
tree={}; stack=[]
while pos<size:
    t=struct.unpack_from('>I',dt,pos)[0]; pos+=4
    if t==1:
        j=dt.index(0,pos); stack.append(dt[pos:j].decode()); pos=(j+4)&~3
    elif t==2: stack.pop()
    elif t==3:
        n,s=struct.unpack_from('>II',dt,pos); pos+=8; s+=strings
        name=dt[s:dt.index(0,s)].decode()
        tree.setdefault('/'.join(stack),{})[name]=dt[pos:pos+n]
        pos=(pos+n+3)&~3
    elif t==9: break
    else: assert t==4
clk=tree['/soc/clk@d152000']; au=tree['/clocks/aumclk']
assert clk['compatible']==b'socionext,milbeaut-m20v-2-ccu\0'
assert clk['clock-names'].split(b'\0')[1]==b'AUMCLKI'
assert clk['clocks'][4:8]==au['phandle']==struct.pack('>I',3)
assert au['compatible']==b'fixed-clock\0' and int.from_bytes(au['clock-frequency'],'big')==196000000
c=' '.join((L/'drivers/clk/clk-milbeaut.c').read_text().split())
assert 'M20V_PLL07DIV4, M20V_AUMCLKI, M20V_AUMCLKIDIV4' in c
assert 'M20V_AUMCLKIDIV4, M20V_AUMCLKI, -1, 4, 1' in c
assert 'M20V_MUX_NETAUCLK, m20v_netau_mux_names, m20v_netau_mux_table' in c
assert 'pll7sel = (readl(base + M20V_PLLCNT(3)) >> 16) & 7' in c
rates=list(map(int,re.findall(r'\d+',c.split('m20v_pll7rate[] = {')[1].split('}')[0])))
assert rates==[196608000,147456000,180633600,135475200]*2
div={x*y for x in [1,*range(2,33,2)] for y in [1,2]}
assert {(f,d) for f in rates+[196000000] for d in div if f==9216000*d}=={(147456000,16)}
dtref='work/unpacked/dtb/devicetree.dtb 0xB54/BAC/BC4/5F0C/5F1C + work/oss/panasonic/linux-4.19.124/drivers/clk/clk-milbeaut.c'
add('CPLL-0025','AUMCLKI 引用方向','限定','DTB 的 /clocks/aumclk 为 196000000 Hz fixed-clock，phandle 3 对应 M20V-2 CCU 的第二输入 AUMCLKI。驱动 netauclk 的三路父源为 PLL7/4、AUMCLKI、AUMCLKI/4。未见此节点直接绑定 Codec MCLK1，不能据此确定板级来源。',dtref+' 544–546/578/703/745')
add('CPLL-0027','PLL7 与外部输入候选筛选','限定','PLL7 选择表为 196.608/147.456/180.6336/135.4752 MHz 两轮，独立于 DTB 196 MHz。仅假设其中一路直接供 AVIO 且目标 9.216 MHz 时，五个频率只有 147.456 MHz 经总除数16精确匹配。PLL7 与 PLL_AUDIO 的连接及活动档未证。',dtref+' 777–778/1425–1427 + work/close443_1216/audio/README.md')

tables=(L/'drivers/mfd/cs47l90-tables.c').read_text()
defs={int(i,16):int(v,16) for i,v in re.findall(r'\{\s*(0x[\da-fA-F]{8}),\s*(0x[\da-fA-F]+)\s*\}',tables)}
header=(L/'include/linux/mfd/madera/registers.h').read_text()
def mask(name): return int(re.search(r'#define\s+MADERA_'+name+r'_MASK\s+(0x\w+)',header)[1],16)
wr={int(r['reg'],16):[int(r[k],16) for k in ['arg_ne_3','arg_eq_3']] for r in rows(M/'AIF双分支.csv')}
calls=rows(M/'音频写调用.csv')
assert len(calls)==220 and sum(r['reg']=='?' for r in calls)==4
assert not {'0x501','0x506','0x541','0x546'} & {r['reg'] for r in calls}
assert defs[0x100]==2 and all(v^defs[0x100]==mask('CLK_32K_ENA') for v in wr[0x100])
assert all(v&mask('CLK_32K_SRC')==2 for v in wr[0x100])
assert defs[0x17a]==defs[0x19a]==0x2906 and wr[0x17a]==[0x2906]*2
assert all(re.search(rf'0x{a},\s+0x2906',tables) for a in ('17A','19A'))
assert all(defs[i]==0 and defs[i+5]==64 for i in (0x501,0x541))
assert defs[0x506]&mask('AIF1RX_BCPF')==64
assert all(v&mask('AIF1RX_LRCLK_MSTR')==0 for v in wr[0x502])
assert defs[0x501]&mask('AIF1TX_LRCLK_MSTR')==0
ref='work/oss/panasonic/linux-4.19.124/drivers/mfd/cs47l90-tables.c'
add('CODEC-0216','32k 源相对同型号默认值的差分','限定','CS47L90 驱动 0x100 默认 0x0002。相对默认值，两个应用分支写值均只改变 ENA 位，SRC 两位等于默认码2。未找到码2物理源名称，不能按 Arizona 解释。',ref+' 99 + include/linux/mfd/madera/registers.h 1339–1345 + 37/05_媒体/复算明细/AIF双分支.csv')
add('CPLL-0030','同型号双 FLL 的 EFS 共性','限定','0x17A、0x19A 分别属于 FLL1 和 FLL2，两者在 CS47L90 的 rev-A 补丁和默认表四处全为 0x2906。低11位 0x106 同时出现于两路，不足以辨识具体频率、分频、料号或该字段用途。',ref+' 35–36/124/142')
add('AAC-0048','LRCLK 方向与每帧位数条件','限定','AIF1 0x502 两分支 RX_LRCLK_MSTR 均0。0x501 缺省 TX_LRCLK_MSTR=0，0x506 缺省 RX_BCPF=64。220 写点中无这两个静态地址，4处地址未定。若保持缺省并用48 kHz，64×48000=3.072 MHz，实际时钟未证。',ref+' 272–279 + include/linux/mfd/madera/registers.h 2627–2672 + 37/05_媒体/复算明细/音频写调用.csv')
expected={r['rid'] for r in rows(HERE.parent/'audio/rid.csv') if r['result']=='未决'}
assert len(out)==len(expected)==9 and {r[0] for r in out}==expected
assert all(len(r)==5 and all(r) and r[2] in {'吻合','差异','限定','未决'} for r in out)
f=io.StringIO(); w=csv.writer(f,lineterminator='\n'); w.writerow('rid test result detail source'.split()); w.writerows(sorted(out))
target=HERE/'rid.csv'; data=f.getvalue().encode()
if sys.argv[1:]==['--write']: target.write_bytes(data)
assert target.read_bytes()==data
print('PASS 9 RID, 4 music segments, 8 LPCM tracks, 9 event bits')
