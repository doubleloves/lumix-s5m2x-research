"""Recalculate WF01 font records using offline files only. Python 3.10+, Capstone 5."""
from pathlib import Path
import csv, io, sys, struct, re
from collections import Counter
import capstone as cs
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
BIN='work/sdlogic/upd_v27_plain/'
PB=BIN+'07_postboot1_r.bin'; OS=BIN+'26_osdover.bin'
SCALE='work/realread/20261208/fdl_scale.bin'
NATIVE='work/check443_1215/native/pb1/'
def readcsv(path):
    with path.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
if not __debug__: raise ValueError('enable checks')
M={i['rid']:i for i in readcsv(ROOT/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv') if i['workflow']=='WF01'}
lost=readcsv(HERE.parent/'00_证据/同号遗漏.csv')
old=readcsv(ROOT/'analysis/443-data/60-fdl-glyph/rows.csv')
early=readcsv(ROOT/'analysis/443-data/60-fdl-glyph/glyph.csv')
late=readcsv(ROOT/'analysis/443-data/123-fdl-scale/rows.csv')
assert len(M)==628 and len(lost)==len(late)==9 and len(early)==len(old)==57
for i,(l,x,y) in enumerate(zip(lost,old,late),1):
    k=f'FDLG-{i:04}'
    assert l['补充编号']==f'GLYPH60-{i:04}' and l['旧RID']==x['rid']==y['rid']==k
    assert l['被省去的事实']==x['meaning'] and l['同号保留的事实']==M[k]['meaning']==y['meaning']
    assert M[k]['meaning']!=x['meaning']
for z in old[9:]:assert M[z['rid']]['meaning']==z['meaning']
P,O,L=[(ROOT/file).read_bytes() for file in (PB,OS,SCALE)]
base=0x11edb6000
def hx(x):return f'0x{x:X}'
def u(b,p,n=2,order='little'):return int.from_bytes(b[p:p+n],order)
def seq(b,start,n,size,order='little'):return [u(b,start+i*size,size,order) for i in range(n)]
def diff(t):return [b-a for a,b in zip(t,t[1:])]
def lines(off,start,end,*needles):
    file=NATIVE+hx(off)+'.c'
    text='\n'.join((ROOT/file).read_text().splitlines()[start-1:end])
    for x in needles:assert x in text,(file,x)
    return f'{file} L{start}–{end}'
header=lines(0x288a70,16,70,'param_2 + 0x1c','param_2 + 0x1e','uVar6 == 0x101')
fetch=lines(0x287cb0,23,214,'uVar14 & 1','uVar14 != 0','iVar11 = iVar11 * 3','CONCAT21','uVar14 & 4')
reader=lines(0x2881a0,10,29,'CONCAT11(uVar2','0x68','0x80')
interp=lines(0x288230,63,433,'0xfa','0xfc','0x102','0xfd','0xff','iVar19 = 3','CONCAT21','0x878')
load=lines(0x288d80,20,91,'11f03ea70','11f03dcb0','11f03e230')
vm=lines(0x28bcc0,23,134,'11f041f88','0x78c','11f041f90')
dis=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM)
def ins(at):
    x=next(dis.disasm(P[at:at+4],at));return (x.mnemonic+' '+x.op_str).strip()
def check(at,op):assert ins(at)==op,(hx(at),ins(at),op)
for at,op in {0x288208:'orr w2, w3, w2, lsl #8',0x288018:'orr w0, w4, w0, lsl #8',0x288020:'orr w0, w2, w0, lsl #8',
              0x28870c:'orr w2, w5, w2, lsl #8',0x288714:'orr w2, w3, w2, lsl #8',0x2882ec:'orr w3, w3, w9, lsl #8',
              0x287ea0:'orr w2, w6, w2, lsl #8',0x28bce4:'ldr x0, [x0, #0xf88]',0x28bcec:'ldr w2, [x0]',
              0x28adc4:'bl #0x28a9f0',0x28adc8:'mov w0, #0x8003',0x28ade4:'bl #0x28a9f0',0x28ade8:'mov w0, #0x8004'}.items():check(at,op)
assert P[:4]==b'LOAD' and u(P,0x28,8)==base
assert u(P,0x28bf88,8)==0x121176888 and base+0x28bf88==0x11f041f88
assert len(L)==64 and struct.unpack('<16I',L)==(1000,393216,1,3000,400,1,1,147456,256,0,10,10,10,10,10,10)
assert u(P,0x28bf90,8)==base+0x5555d0
dispatch=[x-base for x in seq(P,0x5555d0,256,8)]
assert len(set(dispatch))==55 and dispatch[112:114]==[0x28ade0,0x28adc0]
assert dispatch.count(-base)==65 and all(x==-base or 0<=x<len(P) for x in dispatch)
starts=[x.start() for x in re.finditer(b'FDL Font',O)]
assert starts==[0,0x19ac0,0xdce10,0x123b80,0x12b500,0x228ff0,0x2a6130,0x2df360]
assert [x.start() for x in re.finditer(b'FDL Font',P)]==[0x2ac560,0x2b85d0]
assert all(O[s:s+24]==b'FDL Font'+bytes(16) for s in starts)
containers=[];ascii_rows=[];cases={};stats=Counter();shape=Counter()
for label,b,q in [(f'c{i}',O,s) for i,s in enumerate(starts,1)]+[('tpl',P,0x2b85d0)]:
    nt,nf,lim,tab,body,ft,fb,d,gb,subfmt,fmt=struct.unpack_from('<3H6I2H',b,q+24)
    limit,rel,version,nplanes,cmrel,base2=struct.unpack_from('<IIHHII',b,q+d)
    assert (subfmt,fmt,limit,version,nplanes,cmrel,base2)==(4,257,lim,0,1,20,0)
    info=b[q+64:q+68]==b'info'
    assert tab==(76 if info else 64)
    assert ft==tab+2*(nt+1) and d==ft+3*(nf+1)
    stroke=seq(b,q+tab,nt+1,2);fc=seq(b,q+ft,nf+1,3)
    assert stroke[0]==fc[0]==0 and stroke[-1]+body==fb and fc[-1]+fb==gb
    assert all(n>=0 for n in diff(stroke)+diff(fc))
    nc=u(b,q+d+cmrel);mapping=d+cmrel+2;g=d+rel
    assert g==mapping+nc*6
    cm=list(struct.iter_unpack('<HHH',b[q+mapping:q+g]));total=0;prev=-1
    for lo,hi,idx in cm:
        assert prev<lo<=hi and idx==total
        total+=hi-lo+1;prev=hi
    assert prev+1==lim and g+3*(total+1)==body
    offsets=seq(b,q+g,total+1,3);big=seq(b,q+g,total+1,3,'big')
    assert offsets[0]==0 and all(l>0 for l in diff(offsets)) and min(diff(big))<0
    end=gb+offsets[-1]; assert q+end<=len(b)
    if info:assert end==u(b,q+68,4)
    flags=Counter();empty=0
    for idx,(a,z) in enumerate(zip(offsets,offsets[1:])):
        beg=q+gb+a;rec=b[beg:q+gb+z];f=rec[0];flags[f]+=1
        pos=1+4*(f&3).bit_count(); n=len(rec)-1
        if f: n=u(rec,pos);pos+=2
        assert f in (0,1,3) and pos+n==len(rec)
        if n==0:empty+=1
        if label=='tpl' and idx<95:
            assert cm[0]==(32,126,0) and f==1 and pos==7
            r=rec[pos:];length=0
            if n:
                assert r[:2]==b'\xfa\0' and len(r)==u(r,2)+4
                length=u(r,2);shape['templates_VM']+=1
            else:assert idx==0
            ascii_rows.append([f'U+{idx+32:04X}',idx,hx(beg),len(rec),f,u(rec,1),u(rec,3),n,length,0])
    assert sum(flags.values())==total
    stats.update(flags); shape.update({'strokes':nt,'macros':nf,'cmap':nc,'records':total,'empty':empty})
    cases[label]=(q,stroke,fc,cm,offsets,body,fb,gb)
    containers.append([label,hx(q),nt,nf,hx(lim),hx(u(b,q+28,4)),f'{u(b,q+28,4)/65536:.9f}',hx(tab),hx(ft),hx(d),nc,hx(g),total,hx(body),hx(fb),hx(gb),offsets[-1],hx(end),hx(q+end),sum(x<0 for x in diff(big)),flags[0],flags[1],flags[3],empty])
assert len(ascii_rows)==95 and shape['templates_VM']==94
assert [ascii_rows[ord(c)-32][-2] for c in '.!01Aa~']==[36,74,86,52,70,212,102]
assert u(O,0x19adc,4)==0x40fa0e and f'{0x40fa0e/65536:.6f}'=='64.976776'
assert u(O,0x2df3a4,4)==0x8fffb and u(O,0x2df3a8,4)==0x58
assert u(P,0x2b85d0+68,4)==0x57293 and u(P,0x2b85d0+72,4)==0x5a
assert u(O,0xdce10+68,4)==0x2915c and u(O,0xdce10+72,4)==0x6e
assert cases['c2'][5:]==(0x13e34,0x1ba07,0x600f1) and cases['tpl'][5:]==(0x234f,0x3bb0,0x466e)
assert cases['c2'][4][-1]==406110 and cases['tpl'][4][-1]==338981
assert cases['c2'][1][:11]==[0,28,56,160,200,296,336,374,412,442,500]
print('by type',stats,'totals',shape)
print('limits',[(k,hx(v[0]+v[5]),hx(v[0]+v[6]),len(v[4])-1) for k,v in cases.items()])
print('legacy Q',0x40fc67/65536,'observed',0x40fa0e/65536)
print('vm',[(hex(n),hx(dispatch[n])) for n in [0x20,0x28,0x30,0x31,0x32,0x33,0x58,0x68,0x70,0x71,0x80]])

result={};supp={}
def put(keys,verdict,msg,source=OS,method='按头偏移核对实际表界'):
    for key in keys.split():
        isextra=key.startswith('GLYPH60-')
        target=supp if isextra else result
        assert (key in {v['补充编号'] for v in lost} if isextra else key in M) and key not in target
        assert verdict in ('差异','吻合','限定','未决')
        target[key]=[key,method,verdict,msg,source]
def mark(key,status,msg,src=PB,method='按反编译逻辑复核字段'):
    put(key,status,msg,src,method)
gp=OS+' + '+header
both=PB+' + '+OS
put('GLYPH60-0001 OSD-0001 OSD-0002 FDLR-0053','吻合','全文 8 个 FDL Font 标记，偏移 '+', '.join(map(hx,starts))+'，均 16 B 对齐。',OS,'逐字节搜索并检验前缀')
put('GLYPH60-0002','限定','c2 起点 0x19AC0，表偏移 0x40。原证据将 +0x1C 拼作字号，须拆字段。',gp)
put('GLYPH60-0003 FDLR-0054','差异','0x19AD8 的 LE16=432 是笔画模板数。cmap 实际 3711 段覆盖 13170 个字形索引。',OS+' + '+interp)
put('GLYPH60-0004 OSD-0007 FDLR-0056','差异','0x19ADC 跨字段 LE32=0x0040FA0E，机械除 65536 得 64.976776。旧补项证据 0x0040FC67 则得 64.985947。实际 +0x1C 为 u16 码位上界 0xFA0E，+0x1E 为 u32 表偏移 0x40，无字号依据。',gp,'对照相邻指令和所有目录上限')
put('GLYPH60-0005 OSD-0013','限定','0x19B00 起 433 项 LE16，首项 0、末项 0x7BD3。索引 432 个模板，字形偏移另在相对 0xA3DB。',gp)
put('GLYPH60-0006 FDLR-0057','差异','0x19B00+433×2=0x19E62 对应 FC 宏块偏移表起点。模板正文位于 0x2D8F4。',gp)
put('GLYPH60-0007','差异','0x7BD3 为模板数据总长 31699 B。终点应为 0x2D8F4+0x7BD3=0x354C7。0x21A35 落在 cmap 内。',gp)
put('GLYPH60-0008','差异','0x21A35 在 cmap [0x1E7A1,0x23E9B) 内。距下一容器 766939 B 是算术差，不能解释为尾区大小。字形区止于 0xDCE0F。',gp)
put('GLYPH60-0009','吻合','c8 头在 0x2DF360，+0x40 读到 info，接两项 LE32 为 0x8FFFB 与 0x58。')
put('OSD-0003','吻合','8+1 个容器中，带 info 的 c3、c8 和 tpl 表偏移 0x4C，其余 0x40。',both)
put('OSD-0004','差异','+0x10..+0x17 共 8 B 全零。+0x18 起是模板和宏块数量，c2 实测 432、6242。',both)
put('OSD-0005','差异','+0x18 的八个值为 0/432/0/0/444/416/25/454。它们计笔画模板。c1 模板数为零但有 699 个字形。',gp)
put('OSD-0006 FDLR-0055','限定','+0x1A 是 FC 宏块数。c2/c5/c6/c7 为 6242/9184/3672/1795，tpl 106，均满足表跨度=3×(计数+1)。',both+' + '+interp)
put('OSD-0008','限定','+0x20 位于 +0x1E 的四字节字段内部。按 +0x1E 起连续 6 个 LE32 解出模板表、模板体、宏块表、宏块体、目录及字形体。',gp)
put('OSD-0009','吻合','9 个容器 +0x38 均为 0x101，子格式 +0x36 均为 4。',both)
assert all(u(O,k+62)==0 for k in starts)
put('OSD-0011','吻合','8 个容器的 +0x3E 均为 u16 零。')
put('OSD-0012 FDLR-0058','限定','c3 和 c8 的 info A 为 0x2915C 和 0x8FFFB，分别等于以容器头为基址的字形流末偏移。未核实 B 的物理含义。')
for i,n in enumerate((5,6,7,8),14):
    q,t,f,cm,g,body,fb,gb=cases[f'c{n}'];at=q+u(O,q+30,4)
    put(f'OSD-{i:04}','限定',f'c{n} 模板偏移表在 {hx(at)}，{len(t)} 项，尾后地址 {hx(at+len(t)*2)}。字形数 {len(g)-1}。')
put('FDLG-0010','差异','c8 的 +0x18=454 是模板数，实际 6957 个字形索引。',gp)
put('FDLG-0011','限定','A=0x8FFFB，0x2DF360+A=0x36F35B 是字形体末端。到 0x36F3C0 的差为 101 B，不能由 0x4C 进一步确认载荷长度。')
put('FDLG-0012','限定','0x2DF3AC 的 455 项是模板偏移，末值 0x82D5。c8 字形表有 6958 项。')
put('FDLG-0013','差异','0x2DF73A 为宏块偏移表，c8 的宏块数为 0。模板正文由头 +0x22 指向 0x2EA9C7。')
put('FDLG-0014 FDLR-0064','差异','旧尾址 0x2E7A0F 落在 6958 项 LE24 字形表 [0x2E583D,0x2EA9C7) 内，表中保存相对字形体的字节偏移。')
mark('FDLG-0015','限定','第二个标记 0x2B85D0 是可解析模板。+0x1C 为 0xFFE7 上界，+0x1E 为 0x4C 偏移，旧字号说法不成立。')
mark('FDLG-0016 FDLF-0050','差异','pb1 模板笔画模板有 103 个，字符映射覆盖 2411 个字形索引。')
mark('FDLG-0017','限定','模板偏移表在 0x2B861C，104 项，末值 0x1861。info A/B 分别 0x57293 和 0x5A。')
mark('FDLG-0018','差异','0x2B86EC 是 FC 宏块偏移表。模板体实际 0x2BA91F。')
mark('FDLG-0019 FDLR-0062 FDLR-0063','差异','旧 0x2B9E7D 及 0x2B9F4D 均在字形偏移表 [0x2B8CDB,0x2BA91F) 内。模板体末端在 0x2BC180。')
lengths=diff(cases['c2'][1]);assert (min(lengths),max(lengths),sum(x%2==0 for x in lengths))==(28,220,419)
put('FDLG-0027 FDLR-0059','限定','432 个模板长度为 28..220 B，419 个偶长。旧说 148 B 上限不符。不能用 FC 表中的抽样判定字形编码。')
put('FDLR-0060 FDLD-0029','差异','把连续 LE24 宏块偏移表按 LE16 模板长度切片，自然产生 0/1/2 字节相位差。该现象无法证明字形位打包。')
put('FDLD-0028','差异','0x19E62 是宏块表起点，432 个模板的偏移并非全偶，末项 0x7BD3 即为奇数。')
for i in range(10):
    nt=28+i*3;q,t,f,cm,g,body,fb,gb=cases['c2'];l,r=t[i:i+2]
    xx=O[0x19e62+l:0x19e62+r];real=O[q+body+l:q+body+r]
    assert bytes.fromhex(early[nt-1]['address_or_value'])==xx and len(real)==len(xx)==int(early[nt+1]['address_or_value']) and xx!=real
    phase=int(re.search('phase (\\d+)',early[nt]['evidence'])[1]);before=[int(z,0) for z in early[nt]['address_or_value'].split(',')]
    assert seq(xx,phase,len(before),3)==before
    s=f'模板 {i} 正确位置 {hx(q+body+l)}，长 {r-l} B。旧取数位置 {hx(0x19e62+l)} 落在 FC 表，原前缀可复现但归属错误。'
    keys=f'FDLG-{nt:04} FDLG-{nt+1:04}'+(f' OSD-{18+i:04}' if i<4 else '')
    put(keys,'差异',s,OS+' + '+interp,'重算基址并逐字节比对历史切片')
    put(f'FDLG-{nt+2:04}','限定',f'模板 {i} 的 LE16 相邻差 {r}−{l}={r-l} B。不能作为码位 {i} 的字形长度。')
mark('FDLG-0001','差异','pb1 file 0x28BF88 已存 qword 0x121176888，槽 VA 0x11F041F88。旧文目标多一位。镜像已有指针，未证明由运行期另填。',PB+' + '+vm)
mark('FDLG-0002','吻合','既有 64 B 快照按 LE32 读得 1000/393216/1/3000/400/1/1/147456/256/0 及连续六个 10。仅核快照内容。',SCALE)
for n,msg in enumerate(['+4=393216=768×512。乘积无法证明属于 IPU。','+0x1C=147456，满足 384²、768×192、512×288。尺寸解释不唯一。','+0/+0xC/+0x10 是 1000/3000/400。VM 取首字段，零点路径初始跨度为 999。','+8/+0x14/+0x18 各 1，语义待证。','+0x20 为 256。仅凭值不能指定 Q8 分母。','+0x28 起 6 个 LE32 均为 10，未定每档意义。'],3):mark(f'FDLG-{n:04}','限定',msg,SCALE+' + '+vm)
mark('FDLG-0009','限定','静态指针值与 64 B 快照分别核对。按旧映射换算目标 0x421176888。快照自身无法确定采集场景。',PB+' + '+SCALE)
mark('FDLL-0021','限定','0x28BF88 确有目标地址 0x121176888。目标结构本体超出 pb1 文件，现有独立快照首值为 1000。',PB+' + '+SCALE)

mark('FDLL-0001','限定','当前载入路径在 blob 改变时重读头，取字与解释器直接使用原字节。未见该路径原地重排。',load)
mark('FDLL-0003 FDLF-0020','吻合','头 +0x18/1A/1C 各 LE16，+0x1E..32 每 4 B 取 6 个 LE32，+0x36/38 为 4/0x101。',header)
mark('FDLL-0004 FDLF-0022','吻合','pb1 0x2B85D0 模板数 103、宏块数 106，上界 0xFFE7。6 个相对偏移 0x4C/234F/11C/3BB0/25D/466E。',PB+' + '+header)
mark('FDLL-0005 FDLF-0023','吻合','fmt 0x101 的目录首 u32 回填码位上界，下一 u32 加目录偏移为字形索引。tpl 为 0x25D+0x4AE=0x70B。',header)
mark('FDLL-0006','吻合','两个游标模式均为 LE16。0x288208 的第二字节左移 8 位并入首字节。',reader)
mark('FDLL-0007','吻合','0x288018/20 两次左移得到 b0+(b1<<8)+(b2<<16)。九套 LE24 均严格递增，BE24 全部出现下降。',PB+' + '+fetch)
mark('FDLL-0008','吻合','0x28870C/714 同样拼为 LE24。c2 宏块表 6243 项，最后一项 280298 恰为宏块体长度。',OS+' + '+interp)
mark('FDLL-0009 FDLF-0008','吻合','0x101 使用 2 B 小端模板索引，0x102 使用 3 B。c2 和 tpl 末项为 31699 和 6241。',both+' + '+interp)
mark('FDLL-0010','限定','记录头规则与 63233 项相符。旧证据的 0x288E90 应为 0x287E90，0x287EA0 拼装 LE16。',PB+' + '+fetch)
mark('FDLL-0011','限定','tpl 非空 ASCII 94 项均为 FA、v=0、LE16 长度 r，4+r 等于载荷字节数。0x288828..830 对正奇数 v 也加 1。',PB+' + '+interp)
mark('FDLL-0012','吻合','7 个样例 VM 长度 36/74/86/52/70/212/102。FA 前的 00 属于上一 LE16 长度高字节。',PB+' + '+fetch)
mark('FDLL-0013','限定','漏读 2 B 长度可触发错位。94 个非空 ASCII 均使用 FA，无法用这组样本检验 FC 分支。',PB+' + '+interp)
mark('FDLL-0014','吻合','码位 0x20..0x7E 含空格 1、非空 94，全部按记录及 FA 子长度精确消费，95/95。未执行 VM。',PB,'逐项重算码位、记录区间和内外长度')
mark('FDLL-0015 FDLL-0016','吻合','复核原 5 套并扩到 9 套。tpl 末项 338981，c2 末项 406110。LE24 全部满足连续表界约束。',both)
mark('FDLL-0018','限定','0x70 调用 0x28A9F0 后返回 0x8004，0x71 则返回 0x8003。仅核调度和终止条件。',PB+' + '+vm)
mark('FDLD-0018 FDLF-0026 FDLF-0045','差异','LE24 实物与指令拼装顺序一致。c2 13171 项，tpl 2412 项，分别含 1 项哨兵。无需假设运行期字节反转。',both+' + '+fetch)
mark('FDLD-0019','限定','0x101 的 flags 从记录首字节取，bit0/1 各占 4 B 度量。高字节 flags 属于另一种索引格式。',fetch)
mark('FDLD-0020','差异','+0x1C 为 u16 上界，+0x1E 起 6 个 LE32 可直接用于磁盘容器，九套全部成立。',gp)
mark('FDLD-0021 FDLF-0002','吻合','0x288230 根据模式选游标，按 FA/FC/FD/FF 分支和普通模板分派。',interp)
mark('FDLD-0022','差异','0x2882C0..D4 及反编译均显示 0x102 时步长 3，否则 2。旧表条件颠倒，字节序应为 LE。',PB+' + '+interp)
mark('FDLD-0026 FDLD-0027 FDLR-0061','限定','旧负测试所用 0x19E62 起是 FC 表而非模板体，不能由其直读结果判断编码。真实模板体从 0x2D8F4 起。',gp)
mark('FDLF-0001','差异','顶层 0x64/68、嵌套 0x7C/80，两者读取双字节都采用 LE16。',reader)
mark('FDLF-0003','吻合','FA 读取 v、可选数据与 LE16 程序长度。顶层游标推进该长度，实际首个非空样例 r=74。',interp+' + '+PB)
mark('FDLF-0004','差异','FC 索引之后的偏移表采用 LE24。减去 4 字节子块头才得到嵌套可用长度。',interp)
mark('FDLF-0005','吻合','子块首 4 字节扩展为两组边界，系数默认 0x80，位 0/1/2 分别覆盖对应字段。',interp)
mark('FDLF-0006','吻合','FD 后读取 LE16 n，顶层剩余量减 n，位置加 n。',interp)
mark('FDLF-0007','吻合','FF 后再次调用双字节读取器，取得扩展令牌。',interp)
mark('FDLF-0009','限定','令牌超出模板数量时转入共享路径。可见沿用点数，具体重复笔画用途留待验证。',interp)
mark('FDLF-0010','吻合','模板首字节高低半字节给出点数和附加长度，第 2 字节为掩码，VM 长度为相邻差减 2。',interp)
mark('FDLF-0011 FDLF-0012','吻合','第 0 点及第 5 点以后读完整坐标。第 1..4 点每点以 2 位分别控制两个坐标是否复制。',interp)
mark('FDLF-0017','差异','0x288D80 以每条 4 B 的 code/start 对遍历，下一项的 start 当本项 end。原表把 4 个 u16 都写进同一条 4 B 记录。',load)
mark('FDLF-0019','吻合','绘图调用以 face+0x88 传参，返回非零时提前退出，逐笔画累计 +0x878。',interp)
mark('FDLF-0021','吻合','c2 模板数 432、宏块数 6242，六个相对偏移 0x40/13E34/3A2/1BA07/4CCB/600F1。',OS)
mark('FDLF-0024 FDLF-0025','吻合','版本 0 每段 6 B，三个 LE16 分别为首码、尾码、索引基值。c2 3711 段，tpl 196 段，均逐项连续编索引。',both+' + '+fetch)
mark('FDLF-0027 FDLF-0051 FDLF-0052','差异','flags 非零时度量之后还要读 2 B 长度。tpl ASCII 的非空记录均从 +7 开始 FA，起点前的 00 为长度高字节。',PB+' + '+fetch)
mark('FDLF-0028','限定','本批目录版本均为 0。另一分支以版本 1 初始化 shift 和 mask。+0x36 的 4 是另一头字段。',fetch)
mark('FDLF-0029','差异','0x100/102 索引步长 4，低 3 字节是 LE24，相邻高字节为 flags。原行还混入独立 decoder_A 文本。',fetch)
mark('FDLF-0032','限定','blob 变化重读头。desc 索引 1 的非零值会进入检查分支，之后仍可到达 fetch。',load)
mark('FDLF-0034','差异','分派表 256 项，65 个空槽，191 个有效槽，54 个唯一非空入口。旧 55 计入了空指针。',PB+'@0x5555D0 + '+vm)
for k,ops in enumerate([(0x20,),(0x28,),(0x32,),(0x33,),(0x30,0x31),(0x58,),(0x68,),(0x70,0x71),(0x80,)],36):
    text='，'.join(f'{hx(op)}→file {hx(dispatch[op])}' for op in ops)
    if k==43:text+='。分别返回 0x8004、0x8003，入口不同。'
    else:text+='。仅核表项地址，不扩展至绘制语义。'
    mark(f'FDLF-{k:04}','差异' if k==43 else '限定',text,PB+'@0x5555D0','逐项解引用 VM 函数表')
mark('FDLF-0046','差异','c2 实测终点 +0xC334F，距下一标记 1 B。宏块表为 LE24，原 BE24 错。实际占比 100×0xC334F/0xC3350=99.999875%。',OS)
mark('FDLF-0047','差异','tpl 末偏移 0x466E+338981=0x57293，已等于 info A。按原文再加 0x40 会重复计头。',PB)
mark('FDLF-0048 FDLF-0049','差异','按 LE24 和实际前导重新定位，95/95 ASCII 记录长度自洽，未发现须载入转换的依据。未验证最终像素。',PB+' + '+fetch)
for pc,op in {0x4974c:'cbnz w1, #0x49934',0x4994c:'cset w0, eq',0x49950:'add w0, w0, #3',0x49958:'ldr w1, [x21, #0x5c]',
              0x49964:'str x0, [x4, #0x10]',0x49994:'sub w0, w0, w1',0x4999c:'str w0, [x4, #0x40]',0x49adc:'msub w23, w23, w1, w0',
              0x49afc:'bl #0x68160',0x49b04:'str x0, [x19, #0x240]',0x726d8:'strh w0, [x19, #0x24a]',0x4b624:'strh w0, [sp, #0x156]'}.items():check(pc,op)
assert all(x-360*(((x>>3)*0x16c16c17)>>34)==x%360 for x in range(65536))
mark('FDLG-0021 FDLD-0032 FDLR-0029','限定','0x49714 在 +0 首字非零时跳 0x49934，随后传递数据指针。该判断不能识别 FDL 魔数。')
mark('FDLG-0022 FDLR-0038','差异','令 S 为两个字之和，0x49ADC 用原 S 减 360×商。结果为 S%360，非 (S>>3)%360。0..65535 全验。')
mark('FDLG-0023 FDLR-0032 FDLR-0033','吻合','0x49958 起取 +0x5C 的偏移加基址，目的 +0x10。+0x34 减该偏移后填 +0x40。')
mark('FDLG-0024','限定','0x726CC 读取两个半字，目标 +0x248/24A，未证明是字库原头。')
mark('FDLG-0025','限定','0x4B618 读取两个半字，目标栈 +0x154/156，未证明来源语义。')
mark('FDLG-0026 FDLR-0040','限定','0x49AFC 调 0x68160，0x49B04 存返回值至 +0x240。未证明是字形索引数组。')
mark('FDLR-0031','差异','0x49948 比 2，CSET EQ 后加 3。所以相等取 4，否则 3，原表写反。')
assert u(P,0x1c638,8)==base+0x2ac560 and P[0x2ac590:0x2ac598]==b'DCW_FDLA'
mark('FDLG-0020 FDLR-0003','吻合','0x2AC560 为 FDL Font 字符串，0x1C638 存其指针。0x2AC590 为 DCW_FDLA。')
def write(name,cols,records):
    s=io.StringIO(newline='');w=csv.writer(s,lineterminator='\n');w.writerow(cols.split())
    for row in records:
        assert len(row)==len(cols.split());w.writerow(row)
    path=HERE/name;data=s.getvalue().encode()
    if '--check' in sys.argv: assert path.read_bytes()==data
    elif not path.exists() or path.read_bytes()!=data:path.write_bytes(data)
assert len(supp)==9 and not set(result)&set(supp) and sum(x.startswith('FDLG-') for x in result)==57
for name,obj in [('glyph.csv',supp),('rid.csv',result)]:
    write(name,'rid test result detail source',[obj[k] for k in sorted(obj)])
    print(name,len(obj),Counter(row[2] for row in obj.values()))
write('containers.csv','label base templates macros code_limit cross_u32 cross_div65536 template_table macro_table directory cmap_ranges glyph_table glyph_count template_data macro_data glyph_data glyph_bytes end_rel end_abs be24_descents flags0 flags1 flags3 empty_payload',containers)
write('ascii.csv','codepoint index file bytes flags metric0 metric1 payload_bytes vm_bytes remaining',ascii_rows)
