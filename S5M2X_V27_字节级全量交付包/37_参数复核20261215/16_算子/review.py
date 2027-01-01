"""Offline recheck of image operators. Only derived CSVs in the script directory."""
from pathlib import Path
from collections import Counter,defaultdict
import csv,struct,re,hashlib,capstone as cs
OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[3]
MASTER='analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
A='work/compress_pr_app.bin';R='work/unpacked/rtos/rtos.bin';T='work/rtosdump/tcb_pool.bin'
GPL='research/oss/S5M2X/linux/linux-4.19.124/drivers/gpu/drm/etnaviv/'
GH='work/check443_1215/native/app/'
U=0x11ca36000;V=0x10f926000
md=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM);md.skipdata=True
def unpack(b,f,fmt):return struct.unpack_from('<'+fmt,b,f)
def q(b,f):return unpack(b,f,'Q')[0]
def w(b,f):return unpack(b,f,'I')[0]
def text(b,f,n=128):return b[f:f+n].split(b'\0')[0].decode('ascii','replace')
def h(x):return f'0x{x:X}'
def key(p,j):return f'{p}-{j:04}'
def ins(b,f,n):return {v.address:(v.mnemonic+' '+v.op_str).strip() for v in md.disasm(b[f:f+n],f)}
def csvout(n,head,rows):
    with (OUT/n).open('w',encoding='utf-8',newline='') as stream:
        wr=csv.writer(stream,lineterminator='\n');wr.writerow(head.split(','));wr.writerows(rows)
def read(p):return (ROOT/p).read_bytes()
a,r,t=map(read,[A,R,T]);assert len(a)==36160000 and len(r)==1726976 and len(t)==508*336
with (ROOT/MASTER).open(encoding='utf-8-sig',newline='') as f:
    master={x['rid']:x for x in csv.DictReader(f) if x['rid'].split('-')[0] in {'GPUDE','GPU','GPUI','IPU','IPUO','IPUF','IPUW'}}
assert len(master)==345
out={};anchors=[]
def put(p,ids,test,res,det,src):
    for j in ([ids] if isinstance(ids,int) else ids):
        k=key(p,j);assert k in master and k not in out and res in ['吻合','差异','限定','未决'],k
        out[k]=(k,test,res,det,src)
def target(p,ids,f,topic):
    assert 0<f<len(a) and f%4==0
    for j in ([ids] if isinstance(ids,int) else ids):
        k=key(p,j);assert k in master;anchors.append((k,'app',h(f),topic))
F='IPUF';I='IPU';O='IPUO';W='IPUW';G='GPU';E='GPUDE';B='GPUI'
for j in range(2,39):
    f=int(master[key(F,j)]['register'],0);target(F,j,0xa32720 if j==22 else f,'IPU函数边界')
for j,f,name in [(39,0x10cdbb0,'wrapper初始化'),(40,0xa358c0,'消息分支'),(42,0x10cdbf0,'wrapper配置'),(46,0x10cdcd0,'输出时序'),(47,0x4170,'版本字段'),(49,0x10cdb90,'对齐计算')]:target(F,j,f,name)
for ids,f,name in [([7,8,9,11],0xa32720,'IPU主处理'),([12,13,15,16,17,19,73],0xa2f2a0,'描述符和格式'),(14,0xa2ca00,'格式编码'),(18,0x3c10,'几何校验'),(range(20,30),0xa2e7e0,'配置位域'),(range(32,60),0xa358c0,'通知分派')]:target(O,ids,f,name)
for j in range(65,70):target(E,j,int(master[key(E,j)]['register'],0),'GPU任务')
for ids,f,name in [([5],0xb32540,'GPU读'),([6],0xb32600,'GPU写'),([28,29,35,63,70],0xb23d30,'提交长度'),(71,0xb32d00,'提交记账'),([75,77],0xb246f0,'另一路通知')]:target(E,ids,f,name)
for ids,f in [(1,0xbb5d80),(21,0xbbed40),(22,0xbbed10),(23,0x10cce90),(24,0xb1bab0),([25,28],0xb2e820),(26,0xb2df40),(27,0xb325c0),(39,0xb21550),(40,0xb32ae0),(range(41,47),0xb21570)]:target(B,ids,f,'GPU事件与回调')
csvout('targets.csv','rid,module,offset,topic',anchors)
M='吻合';D='差异';L='限定';Q='未决'
def batch(p,items,method,source):
    for ids,res,det in items:put(p,ids,method,res,det,source)
# Recreate the dispatcher. Check the table for all 37 commands including the omitted ID 8.
tab=q(a,0xa386a0)-U;assert tab==0x20e969c
ds=ins(a,0xa358c0,0x2db0);assert 'sxth #2' in ds[0xa359c4]
slots=unpack(a,tab,'37h');dst=[0xa359cc+4*i for i in slots]
assert [i for i,j in enumerate(dst) if j==0xa35984]==list(range(29,35))
assert [i for i,j in enumerate(dst) if j==0xa359d8]==[2,4,9,10]
ids={j:[c] for j,c in enumerate([0,1,3,5,6,7,11,12,13,14,15,16,18,19,20,21,22,23,26,28,35,36],38)}
ids.update({49:[16,17],55:[23,24,25],56:[26,27]})
cases=[]
for n,entry in enumerate(dst):
    calls=[]
    for f in range(entry,entry+160,4):
        if f!=entry and f in dst:break
        op=ds.get(f,'');
        if op.startswith('bl '):calls.append(op[4:])
        if op.startswith(('b ','ret','br ')):break
    cases.append((n,h(tab+n*2),slots[n],h(entry),' '.join(calls),next((key(O,j) for j,v in ids.items() if n in v),'')))
csvout('cases.csv','id,table_file,signed_units,entry_file,first_block_calls,case_rid',cases)
for j,nums in ids.items():
    msg='，'.join(f'{n}→{h(dst[n])} 近端调用={cases[n][4] or "未见"}' for n in nums);s=master[key(O,j)]['meaning'].lower();ok=all(h(dst[i]).lower() in s for i in nums)
    put(O,j,'s16分派槽',L if ok else D,msg+'。用途仍需完整路径支持',A+' '+h(tab+nums[0]*2))
batch(O,[(32,L,'0xA358C0 起，分派基点0xA359CC，直到0xA3866F为候选代码区'),(33,M,'槽0xA386A0存VA 0x11EB1F69C，表体file 0x20E969C'),(34,M,'表体37×2=74 B，最后一项file 0x20E96E4'),(35,M,'0..36含上界，ID 8 对应0xA35AE4，原无独立case行'),(36,M,'29..34的s16均为−18，指向0xA35984'),(37,L,'2/4/9/10的s16均为3，指向0xA359D8，未据此推定系统无副作用')],'跳表与指针',A+' 0xA359B4 / 0xA386A0')
# Entry checks include direct branch encodings in the claimed IPU area and native pseudocode if present.
func=[];op=ins(a,0xa2c000,65536);calls=defaultdict(list)
for f,v in op.items():
    if v.startswith('bl #'):calls[int(v[4:],0)].append(f)
for j in range(2,39):
    x=master[key(F,j)];f=int(x['register'],0);e=int(re.search(r'-0x([a-fA-F0-9]+)',x['meaning'])[1],16)+1
    ret=sum(op[z]=='ret' for z in range(f,e,4));gh=GH+h(f)+'.c';ghlines=len(read(gh).splitlines()) if (ROOT/gh).exists() else 0
    text0=f'file {h(f)}，首指令类别 {op[f].split()[0]}，原区间{e-f} B，区内直调候选{len(calls[f])}，区间ret={ret}'
    if j in (21,22):text0+='。0xA33058是日志参数准备，属于0xA32720主循环内部'
    if j==25:text0+='。实际37槽，0xA386A0为指针'
    if 26<=j<=33:
        assert q(t,(46+j-26-3)*336+40)==U+f;text0+='。实采TCB TID='+str(j+20)+'入口匹配'
    put(F,j,'入口与区间复读',D if j in (21,22) else L,text0,A+' '+h(f)+(' | '+gh if ghlines else ''))
    func.append((key(F,j),h(f),h(e),op[f].split()[0],ret,len(calls[f]),ghlines))
csvout('functions.csv','rid,start,end_exclusive,first_mnemonic,ret_count,local_incoming_bl,native_lines',func)
assert op[0xa37e88]=='bl #0x10cdbb0' and op[0xa2edc4]=='bl #0x10cdbf0' and op[0xa32e30]=='bl #0xa2f2a0'
assert not any(a[0xa2c000:0xa2c350]) and not any(a[0xa3343c:0xa34430])
assert q(a,0xa35888)==q(a,0xa38790)==U+0xa2e630
assert q(a,0x10cdcc0)==q(a,0x10cdd50)==0x1ec00000
wr=ins(a,0x10cdbb0,0x198);assert sum(v.startswith('str w') and '[x1' in v for f,v in wr.items() if 0x10cdbf0<=f<0x10cdcd0)==18
assert '0x310' in ins(a,0x4170,16)[0x4178]
start='app 0xA37E88直调0x10CDBB0，初始访问覆盖x0，返回0x1000000或0x1000001。两处返回均计入，代码长44 B'
wrapper='两处字面量0x10CDCC0/0x10CDD50均为0x1EC00000。Open标志为1时配置函数连续18个u32，首两字清bit0，共72 B'
unit='0x10CDCD0先取低8位，标志为1时单元0选择+0，1/2选择+4，大于2走错误返回。只触及bit0'
ver='0x4170所见0x1E80000C比较0x310，独立于wrapper地址。版本含义仍为候选'
main='0xA32720起到0xA33364日志与循环相连，0xA33058首指令为页寻址，非独立入口。若含末条共3144 B'
assert text(a,q(a,0xa33388)-U).endswith('ipu_main_process')
batch(F,[(1,D,'原37区间中第20/21项需合并，按这一修正剩36候选。未证明恰有36个函数'),(39,D,start),(40,M,start),(41,L,start),([42,44,45,48],L,wrapper),(43,M,f'0xA2EDC4调用SetWrapper，指针0xA2F278→{h(q(a,0xa2f278))}'),(46,L,unit),(47,L,ver),(49,L,'Sys_Addr_IPU_SetNocDdr 字符串出现'+str(a.count(b'Sys_Addr_IPU_SetNocDdr'))+'次，日志不足以锁定实现'),(50,L,'0x9C5BD4和0x9C6080调用目标 '+','.join(ins(a,z,4)[z].split()[-1] for z in [0x9c5bd4,0x9c6080])+'。0x204BDA8编码落到中段，不能作直接调用凭证'),(51,M,'0xA35888和0xA38790均指向file 0xA2E630'),(52,M,'0xA2C000后0x350 B均为零，另0xA3343C后0xFF4 B均为零'),(53,L,'只在0x10CDCC0和0x10CDD50见wrapper 64位常量，IPU上层64 KiB未含该常量'),(54,M,f'64 KiB 范围VA={h(U+0xa2c000)}..{h(U+0xa3c000)}半开')],'函数调用与常量',A+' 0xA2C000..0xA3C000 / 0x10CDBB0..0x10CDD50')
assert a.count(struct.pack('<I',0x1668c000))==0 and a.count(struct.pack('<Q',0x1ec00000))==2
cats=[(j,text(r,q(r,0xaf208+j*8)-V),h(q(r,0xaf2a0+j*8))) for j in range(16)]
assert cats[11][1].endswith('DECOMP_YUV_IPU') and cats[11][2]=='0x1668C000'
csvout('categories.csv','index,category,base',cats)
dce='RTOS类别11指向0x1668C000。app全镜像该u32字面量0处，不能排除地址运算。iefw_isp_common_ipu.c在app/RTOS分别1/0处'
assert a.count(b'iefw_isp_common_ipu.c')==1 and r.count(b'iefw_isp_common_ipu.c')==0
batch(O,[(1,M,wrapper),(2,L,start),(3,L,ver),([4,5,60],L,dce),(6,D,dce),(7,M,main),(8,D,main),(9,M,main),(10,Q,'0x204BDA8的指令解码为'+ins(a,0x204bda8,4)[0x204bda8]+'，目标在主循环内部，可达性未证'),(11,M,'0xA32E30直调0xA2F2A0'),(12,L,'0xA2F2A0为直调目标，区间末点按原区间保留'),(30,M,wrapper),(31,L,unit)],'IPU层次及窗口',A+' 0x10CDBB0 / 0xA32720 | '+R+' 0xAF2F8')
assert b'0x2d0' in read(GH+'0xA2F2A0.c') and b'0x3ff0' in read(GH+'0xA2E7E0.c')
batch(O,[(13,M,'每单元720 B，描述符24 B，包括4×u32和1×u64'),(14,L,'+0由0xA2CA00返回值构成，参数为格式字和分量号'),(15,L,'+4/+8/+12源为3个u16，目标槽各为u32。+8存在右移分支'),([16,73],L,f'0xA2FBD0/8指向{h(q(a,0xa2fbd0))}/{h(q(a,0xa2fbd8))}，按8 B索引，地址内容未取证'),(17,D,'掩码0xF0后比较0x10/0x30，提取后等于1/3。分量1且0x10时第二几何值减半。0x12000分支另需低5位12或22才加2'),(18,L,'0x3C10含32位count的1..65535检查，x4非零且16 B对齐'),(19,L,'+0x90原始字段传count，不能仅据此判定条带数')],'DCE描述符/格式',A+' 0x3C10 / 0xA2F2A0 | '+GH+'0xA2F2A0.c L88–130/192')
batch(O,[(20,M,'指针0xA2F278→0x11736C178，18字×4 B'),(21,D,'另一分支明确赋值+0和+8。SetWrapper只清前两字最低位，不保证整字为零'),(22,L,'+4保留bit0，更新bit1。+5更新低2位。另一分支为+0/+1'),(23,L,'+12更新0–2和4–5位。另一分支为+8'),(24,L,'+20低7位，+21清bit1，+22低4位为1。另一分支为+16..18'),(25,L,'+28低14位，保留高2位。源含+0x90的低14位。另一分支为+24'),(26,L,'+36更新0/4/5位，+37清低2位。另一分支为+32/+33'),(27,L,'+48低14位=(v+15)&0x3FF0，含截位，不是任意范围无损对齐。另一分支为+40'),(28,L,'+50/52/54低14位为1，高2位保留。另一分支为+42/44/46'),(29,D,'+64固定0x0FE00000，+68另一路也可能为0x0FE00000，0x0FEF0000非恒定。另一组位于+56/60')],'双路配置与掩码',A+' 0xA2EC40..0xA2EDC4 | '+GH+'0xA2E7E0.c L222–279')
# Compare decoded print argument slots with each register anchor and pointer name.
source='analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/calls.csv'
regs=defaultdict(set)
with (ROOT/source).open() as stream:
    for x in csv.DictReader(stream):
        if x['name'].startswith(('IO_R2Y','IO_CNR','IO_RSZ','IO_DISP')):
            pa=int(x['pa'],0);slot=int(x['name_slot'],0);s=q(a,slot)-U
            if 0<s<len(a) and x['name'] in text(a,s,256):regs[pa].add(x['name'])
for j in range(8,22):
    x=master[key(I,j)];nums=list(dict.fromkeys(int(v,16) for v in re.findall(r'0x163[0-9a-fA-F]{5}',x['meaning'])))
    matches=[h(v)+' '+','.join(sorted(regs[v])) for v in nums if regs[v]]
    put(I,j,'R2Y打印槽/字符串',L if matches else Q,f'正文完整地址{len(nums)}个，核到{len(matches)}处。'+'，'.join(matches[:8])+'。不据寄存器名判定运算顺序',source+' | '+A)
def terms(p,ids,terms,res=L,b=a,path=A):
    found=[s+'='+str(b.count(s.encode())) for s in terms]
    put(p,ids,'原始ASCII全镜像计数',res,'，'.join(found)+'。字段名仅支持存在性或范围，不能判定运行使能',path)
terms(I,1,['IPU_DCE','R2Y1']);terms(I,2,['GMCTL','TCCTL']);terms(I,3,['TDLCNTL0','TDLGAIN']);terms(I,4,['CC0CTL','CC1CTL','CC2CTL','YBLEND']);terms(I,5,['EGSMCTL','EGHWCTL','SLPFCTL','CLPFCTL']);terms(I,6,['DRCCTL','LTM1']);terms(I,7,['IO_IPU','IM_IPU','IPU0','IPU1']);terms(I,26,['IO_CNR','OTF_CSPR','OFL_CSPR']);terms(I,27,['IO_RSZ']);terms(I,28,['IO_IPU','IM_IPU','dump_IPU']);terms(I,29,['ce_imgpipe_ipu_']);terms(I,30,['[IPU (Input)]','ipu_in']);terms(I,31,['[IPU (Result)]','ipu_res']);terms(I,33,['IPU Blend','YDecomp IPU']);terms(I,34,['IPU 3.1 [ES2] driver','IPUWRAP_Open']);terms(I,36,['D_IM_NOC_BRIDGE_ID_ISP_IPU'],L,r,R);terms(I,44,['IO_CNR','IO_RSZ','IO_IPU']);terms(I,46,['GMCTL','TCCTL','WGTCTL','CC2CTL'],Q)
route=['STL_R2Y_TO_IPU1_Y','STL_CNROFL_TO_IPU1_C'];drop=[f'STL_R2Y1_TO_RSZ_{n}CORE_DROP_IPU' for n in [1,2]]
terms(I,[32,47],route+drop);terms(O,61,['IPU Blend','ucCompositeFrame']);terms(O,62,['Bm_','MvDet','ucMoveCorrectionSW','ucHandHeldModeSW']);terms(O,63,['nDistG0','unDistDCpix','unDistCenterX']);terms(O,[64,67],route);terms(O,65,['IO_R2Y','IO_IPU','IM_IPU','GMCTL']);terms(O,66,[f'ulInputRawAdr{j}' for j in [0,5,10,15]]);terms(O,68,[f'MOV_IPU{n}_TO_RSZ_{m}CORE' for n in [0,1] for m in range(1,5)]);terms(O,69,drop);terms(O,70,[f'MOV_R2Y{n}_TO_RSZ_{m}CORE' for n in [0,1] for m in range(1,5)])
pair=struct.pack('<QQ',U+0x21879d8,U+0x21879f8);ncopies=a.count(pair)
put(O,[71,72],'路由表与运行选择',Q,f'DROP相邻名字指针对{ncopies}组，JudgeIpuSkipConfig串{a.count(b"JudgeIpuSkipConfig")}处。名字表无法证明实际模式及默认路线',A+' 0x21879D8 | analysis/443-data/87-drop-ipu/section.md')
for j,z in [(22,0x16300000),(23,0x16b00000),(45,0x16c80000)]:put(I,j,'地址字面量',L,f'{h(z)} u64出现{a.count(struct.pack("<Q",z))}处，首处file {h(a.find(struct.pack("<Q",z)))}。不由常量存在推定算法归属',A)
ptrs=unpack(a,0x827bd0,'36Q');put(I,24,'36个表指针',L,f'36槽中{sum(U<=p<U+len(a) for p in ptrs)}个在app映射内，去重{len(set(ptrs))}个，维度不由指针数决定',A+' 0x827BD0')
put(I,25,'setter锚点',L,f'0x10A0680首指令类别{ins(a,0x10a0680,4)[0x10a0680].split()[0]}，VA={h(U+0x10a0680)}，功能未以符号确证',A+' 0x10A0680')
pd=text(a,0x1d2d318);assert 'IPU' in pd
put(I,35,'PD名称',M,pd+'，0x1D2D338为'+text(a,0x1d2d338),A+' 0x1D2D318')
put(I,37,'wrapper地址',D,wrapper,A+' 0x10CDCC0/0x10CDD50')
for j,f,n,delta in [(38,0xa5658,4,16),(39,0xa8948,12,16),(40,0xa4ff0,4,12),(41,0xa5f18,4,12)]:
    labels=[text(r,f+i*40+delta,8) for i in range(n)];index=[w(r,f+i*40-16) for i in range(n)];assert all(s.startswith('IPU') for s in labels)
    put(I,j,'RTOS枚举索引',D,f'{labels[0]}..{labels[-1]}在RTOS，当前索引为{index[0]}..{index[-1]}，类字段后24 B读到下项。索引不能充当INTID',R+' '+h(f)+' / 0x121A0')
assert w(r,0xa5668)==0x30555049
put(I,42,'小端名字',M,'0xA5668四字节解释为IPU0，小端整数0x30555049',R+' 0xA5668')
tc={text(t,j*336+320,8):(j+3,t[j*336+64],q(t,j*336+40)-U) for j in range(508)}
put(I,43,'历史任务快照',M,'，'.join(f'{nm} TID={v[0]} pri={v[1]}' for nm,v in tc.items() if nm.startswith('IPU')),T)
batch(W,[(1,D,wrapper),(2,L,dce),(3,L,'类别名指针基址为0x10F926000，载入PA与其差0x300000000'),(4,D,'16×8 B，0xAF208..0xAF288半开，VA=0x10F9D5208，原VA列采用PA'),(5,D,'16×8 B，0xAF2A0..0xAF320半开，末槽0xAF318。原VA取了PA'),(6,M,'类别5..8为DISP，地址'+','.join(v[2] for v in cats[5:9])),(7,M,'类别14/15为CENTRAL2/3，地址'+','.join(v[2] for v in cats[14:])),(8,M,cats[11][1]+'='+cats[11][2]),(9,D,'0xAF528的VA为0x10F9D5528，旧VA填成PA'),(10,L,'上层64 KiB内第一个非零位置0xA2C350，wrapper函数实际位于0x10CDBxx'),(12,L,start),(18,Q,f'版本串绝对VA指针出现{a.count(struct.pack("<Q",U+0x114ca70))}处，间接引用未决'),(19,L,'该64 KiB中0x1EC00000的u64为0处，全app有2处'),(21,L,f'RTOS中0x16640000的u32精确出现{r.count(struct.pack("<I",0x16640000))}次，含类别表'),(24,M,f'0xADE28起5个u32={unpack(r,0xade28,"5I")}，物理单位未决'),(25,D,'按0x1149A40+24读出0x16480000，非合法app名字指针，连续99项等步长口径不成立'),(26,M,'类别5为'+cats[5][1]+', '+cats[5][2]),(27,L,pd+'。电源命名不等于实时门控'),(28,D,'A2索引14..17，A4索引218..229，旧读数取到了下项，缺INTID配对证据'),(29,L,start),(30,Q,'0xADE40名称前五字含5000/5625/6250/10000/7500，字面值无单位，不得指定NoC端口ID')],'地址层次与类别核对',R+' 0xAF208 / 0xAF2A0 | '+A+' 0x10CDCC0 / 0x1149A40')
for j in [11,13,14,15,16,17]:
    f=int(master[key(W,j)]['register'],0);s=text(a,f,160);put(W,j,'字符串组件归属',D,f'原component填rtos.bin，file {h(f)}超其长度，app该处字符串有效，NUL前{len(s)} B',A+' '+h(f))
terms(W,22,['addrconv','%09lx'],L,r,R);terms(W,23,['D_IM_NOC_BRIDGE_ID_ISP_IPU'],L,r,R)
pages=Counter(z for z, in struct.iter_unpack('<Q',a) if 0x16000000<=z<0x17000000 and z%4096==0)
put(W,20,'对齐常量去重',L,f'8 B对齐、4 KiB页首0x16xx区间共{len(pages)}个地址，0x16000000计{pages[0x16000000]}次',A)
# Retrieve only file metadata and instructions. Never execute image data.
gpu=ins(a,0xb1b000,0x1a000);byoff=defaultdict(list)
for f,v in gpu.items():
    if not re.fullmatch(r'(bl|b) #0xb32(540|600|5c0)',v):continue
    for g in range(f-4,f-44,-4):
        st=gpu.get(g,'');m=re.fullmatch(r'mov w2, #(0x\w+|\d+)',st)
        if m:
            byoff[int(m[1],0)].append(('W' if v.endswith('600') else 'R',h(f)));break
        if st.startswith(('bl ','b ','blr ','ret')) or re.match(r'\w+ [wx]2,',st):break
csvout('gpu_calls.csv','offset,direction,call_file',[(h(z),d1,f1)for z in sorted(byoff) for d1,f1 in byoff[z]])
assert w(a,0xb1ebd8)==0x16e00000 and gpu[0xb1e93c]=='mov w2, #0x97'
submit='提交长度=((size+7)>>3)&0xffff，单位8 B。+0x98决定高位标记，+0x8C为0/1时控制偏移分别0x658/0x3A4'
assert b'0xffff' in read(GH+'0xB23D30.c') and 'ubfx' in gpu[0xb23d78]
src=A+' 0xB23D30 | '+GH+'0xB23D30.c L10–42'
batch(E,[(1,M,'默认配置起点0xB1EBD0，第三字0x16E00000'),(2,L,'0xB1E974有0x1000，默认向量第四字0x800，不能由最大读偏移证明窗口长度'),(3,L,'默认配置0xB1E93C含151，静态描述符同号。未证为Linux SPI相对号'),(4,L,'0xB1EBD0四字含0与0x16E00000，单独基址是否使用仍要运行证据'),([5,6],L,'0xB32540/0xB32600是两套辅助访问入口之一。另有0xB325C0读入口')],'GPU配置与读路径',A+' 0xB1E930 / 0xB32540')
for j in range(7,33):
    x=master[key(E,j)];m=re.match(r'REG_([0-9A-F]+)(?:_([0-9A-F]{3})(?:_|：))?',x['meaning']);lo=int(m[1],16);hi=int(m[2],16) if m[2] else lo
    hits=[(v,hits)for v,hits in byoff.items() if lo<=v<=hi];nm='，'.join(f'{h(v)} {len(refs)}处，例{refs[0][0]} {refs[0][1]}' for v,refs in hits[:4]);status=L if hits else Q
    msg=f'{h(lo)}..{h(hi)} 直接参数命中{sum(len(y)for _,y in hits)}处。'+nm+'。仅核静态参数，位义与运行值另证'
    if j==26:status=L;msg='0xB23D30使用0x654与0x658/0x3A4。0x500/0x504缺该路径支持'
    if j==29:status=D;msg=submit
    if j==7:status=D;msg+='。register填的是CCU门控，GPU相对偏移0的地址为0x16E00000'
    put(E,j,'GPU读写辅助函数参数',status,msg,A+' 0xB1B000..0xB35000')
terms(E,33,['6.2.4.','galcore'],Q);terms(E,34,['vgCreateImage','vgDrawPath','OpenVG']);terms(G,5,['OpenVG','EGL','vgDrawPath']);terms(G,6,['npu','neural','tensor'],Q)
base=GPL+'cmdstream.xml.h';codes=read(base).decode()
for j in range(47,60):
    x=master[key(E,j)];label=x['meaning'].split('：')[0][6:];val=int(re.search(r'HEADER_OP_'+label+r'\s+(0x\w+)',codes)[1],0)>>27
    put(E,j,'GPL 5位字段',L if val==j-46 else D,f'{label} 右移27位得{val}。公开FE格式，不能外推为本机VG实现',base)
for j in range(36,47):
    name=master[key(E,j)]['meaning'].split('：')[0];n=codes.count(name)
    put(E,j,'公共FE与VG范围',Q,f'GPL中{name}同名出现{n}次。仅能复核5位FE定义，缺此4位VG编码的独立固件样本',base)
batch(E,[(35,L,submit),(60,Q,'提交函数可见0x654/0x658，未能确认命令载荷内0x2800..0x3804的含义'),([61,62],Q,'0xB23D30接收运行期地址，示例不能替代帧样本'),(63,D,submit),(64,L,'备用路径0xB248DC后有控制分支，普通路径长度换算不能套用固定值'),(70,L,submit),(71,L,'0xB23D9C附近直调0xB32D00，未证事件含义'),(72,D,'+0x228加一，+0x22C保存第二参数，后者没有作计数递增'),(73,Q,'可观察的0xB23D30走直接辅助函数，vtable身份不足'),(74,Q,'五个任务入口均有TCB证据，缺完整间接调用集合，不能用无名称证明无绘制'),(81,L,'仅核固件提交路径用0x654和0x658/0x3A4。未使用模拟数据')],'提交参数与条件',src)
for j in range(65,70):
    row=master[key(E,j)];name=row['meaning'].split('：')[0][5:];tid,pri,f=tc[name]
    put(E,j,'实采TCB',M if int(row['register'],0)==f and f'TID{tid}' in row['meaning'] else D,f'{name} TID{tid} pri={pri} app file {h(f)}，仅核入口和数值',T+' '+h((tid-3)*336))
assert q(a,0xbd03d0)==V+0x1866f0 and q(r,0x34d88)==V+0x342f0 and q(r,0x34508)==V+0x59fd0
assert w(r,0x335d8)==0x80430200 and ins(a,0xbb5e04,4)[0xbb5e04]=='bl #0x8fc'
desc=unpack(r,0x1866f0+151*56,'7Q');assert desc==(151,0x20001,U+0xbbed40,0,0,3,U+0x10cce90)
assert ins(a,0x10cce94,4)[0x10cce94]=='b #0xb1bab0' and gpu[0xb1bac8]=='b #0xb2e820' and gpu[0xb2e83c]=='bl #0xb2df40'
assert gpu[0xb2df48]=='mov w2, #0x10' and gpu[0xb2df54]=='b #0xb325c0'
for j,col in [(12,0),(13,1),(14,2),(15,3),(18,4),(19,5),(20,6)]:
    put(B,j,'第151项原始字段',L if j in (13,15,18,19) else M,f'+{h(col*8)}原值{h(desc[col])}，宽8 B。用途按字段单独裁定',R+' '+h(0x1887f8+8*col))
batch(B,[(1,L,'0xBB5D80为静态安装循环入口，是否执行未证'),(2,M,'0xBB5E04直调0x8FC，第二点'+ins(a,0xbb5f54,4)[0xbb5f54]),([3,4],M,'桥接到RTOS 0x335C0，0x335D8服务码0x80430200'),([5,6],L,'0x34D88→0x10F95A2F0，分派表起点file 0x342F0'),([7,8],M,'索引0x43，槽0x34508，目标VA 0x10F97FFD0'),([9,10,11],M,'448×56 B，0x1866F0+151×56=0x1887F8，首字151'),(16,L,'+4为0，属于静态安装候选'),(17,Q,'静态表内第151项非零，缺启动时序观测'),([21,22,23],M,'外层file 0xBBED40，内层0xBBED10，回调0x10CCE90直达0xB1BAB0'),(24,L,f'0xB1BAD0字面量={h(q(a,0xb1bad0))}，分支到0xB2E820'),([25,26,27,28],L,'0xB2E820调用0xB2DF40，以索引9与偏移0x10进入0xB325C0。掩去bit0后按8位环索引入队，未证bit0物理事件')],'GPU描述符与调用链',R+' 0x1887F8 / 0x34508 | '+A+' 0xBB5D80 / 0xB2E820')
hi=GPL+'state_hi.xml.h';hdr=read(hi).decode();pub=GPL+'etnaviv_gpu.c';assert 'INTR_ACKNOWLEDGE' in read(pub).decode()
for j,z in enumerate([16,0x3fffffff,0x40000000,0x80000000],47):
    assert f'0x{z:08x}' in hdr.lower();put(B,j,'GPL中断字段',L,f'公共驱动定义{h(z)}，位宽{z.bit_count()}。不据此判定本机事件语义',hi+' L110–120')
for j in range(29,47):
    row=master[key(B,j)];f=int(row['register'],0);f=0xb248dc if j==35 else f;ops=ins(a,f,72)
    msg=f'file {h(f)}前18条，首条{ops[f].split()[0]}，调用{sum(i.startswith("bl ")for i in ops.values())}处。'
    if j==30:msg+=f'注册回调为0x10CCE90，0xB246F0的VA指针出现{a.count(struct.pack("<Q",U+f))}次，不能排除间接引用'
    elif j<39:msg+='0xB246F0分支可见+0x10读取及bit29判断，未见本路径绑定到151'
    elif j==39:msg+='0xB21550经0xB32AE0转发，含ret共6条'
    else:msg+='0xB21570中0xB215E0判断bit30，公共寄存器位宽不等于已启用队列数'
    put(B,j,'通知代码点与调用条件',Q if j in [30,33,35,37,40,43,45,46] else L,msg,A+' '+h(f))
batch(B,[(51,L,'GPL读取ACK，不能确认与本机同一处理顺序'),(52,L,'公共向量30位，备用通知路径独判bit29。绑定到151的入口先掩去bit0'),(53,Q,'本机环形队列使用8位索引，不能外推为VG事件号低5位'),(54,M,'+0x20为CHIP_MODEL，ACK读取使用+0x10')],'GPU位名和条件',hi+' | '+pub+' | '+A+' 0xB2DF40')
batch(E,[(75,D,'描述符151回调链落在0xB2E820。0xB246F0只证实另一条通知逻辑'),(76,L,'两个路径都读偏移0x10。读后清除未由静态证据确认'),(77,L,'0xB24738判断bit29，限备用通知路径'),(78,L,'bit30和31按公开定义分列，未证实际触发'),(79,Q,'公共向量低30位，bit29另行处理。实际事件号映射未决'),(80,M,'偏移0x20为CHIP_MODEL，ACK路径为0x10')],'GPU事件归属',A+' 0xB2E820 / 0xB246F0 | '+hi)
put(G,1,'基址与IRQ',L,'0xB1EBD8基址0x16E00000，默认IRQ 151，窗口字面量0x1000，版本未确证',A+' 0xB1E930')
put(G,2,'长度换算',D,submit,src)
put(G,3,'TCB快照',M,'，'.join(f'{nm} {v[0]} {h(v[2])}'for nm,v in tc.items() if nm.startswith('GPU')),T)
gate='analysis/443-S5M2X_V27_交付包/37_参数复核20261215/06_系统/gates.csv';gl=[x for x in csv.DictReader((ROOT/gate).open())if 'gpu' in x['name']]
put(G,4,'时钟登记',L,'门控 '+','.join(x['name']+' STOP'+x['clkstop']+' bit'+x['bit'] for x in gl)+'。历史快照不等于当前频率',gate)
assert set(out)==set(master),set(master)-set(out)
csvout('rid.csv','rid,test,result,detail,source',[out[k] for k in sorted(out)])
print(len(out),Counter(x[2]for x in out.values()),len(anchors),len(set(x[2]for x in anchors)))
