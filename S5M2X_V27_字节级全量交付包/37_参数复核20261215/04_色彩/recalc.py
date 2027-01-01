"""Offline only, run with .venv-mac/bin/python3 -B from project root. No original file is written."""
import csv, hashlib, struct, re, ast, collections, math
from pathlib import Path as P
import capstone as cs
import lz4.block
import numpy as np
out=P(__file__).resolve().parent
A='work/compress_pr_app.bin'; E='analysis/comps/18_eep_fix.bin'; R='work/unpacked/rtos/rtos.bin'; B='analysis/comps/07_postboot1_r.bin'; S='work/s1m2e_base/decrypted/S1M2/_views/app.bin'
F='analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'; D=P('work/emufirst/arri_logc3_data'); C='work/deep443/arri_merge_20261215.py'
files={}
def h(b):return hashlib.sha256(b).hexdigest()[:16]
def read(p):
 b=P(p).read_bytes();files[str(p)]=(len(b),h(b));return b
def write(fn,columns,rows):
 with (out/(fn+'.csv')).open('w',encoding='utf-8',newline='') as f:
  w=csv.writer(f,lineterminator='\n');w.writerow(columns.split());w.writerows(rows)
def seq(v):return ' '.join(map(str,v))
def u(b,o,n=1,fmt='H'):return struct.unpack_from('<'+str(n)+fmt,b,o)
def q(o):return u(a,o,1,'Q')[0]
def ep(o,n=1):return u(e,o,n)
def hx(x):return f'0x{x:X}'
def app_blob(p):
 b=read(p);size,z=u(b,0,2,'I');return lz4.block.decompress(b[2048:2048+z],uncompressed_size=size)
a,e,r,post,s=map(read,[A,E,R,B,S]);av=0x11ca36000;ev=0x10f870000;rv=0x10f926000
assert app_blob('analysis/comps/06_compress_pr.bin')==a and read('analysis/comps/05_program.bin').find(r)==512
assert read(F)==read('work/deep443/backup_20261215_arri/05_数据/master_rows.csv')
master={x['rid']:x for x in csv.DictReader(open(F,encoding='utf-8-sig')) if x['workflow']=='WF06'}
resp=[];ok='吻合';err='差异';lim='限定';op='未决';EA=E+' + '+A

def add(ids,detail,result=ok,source=A,test='小端解表与字段逐值核对'):
 for rid in ids.split():
  if ':' in rid:
   kind,nums=rid.split(':'); add(' '.join(f'{kind}-{int(n):04}' for n in nums.split(',')),detail,result,source,test);continue
  assert rid in master,rid
  resp.append([rid,test,result,detail,source])
md=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM)
def dis(o,n):return {i.address:i.mnemonic+' '+i.op_str for i in md.disasm(a[o:o+n],o)}
def ins(o,pat):assert pat in dis(o,4)[o],(hex(o),pat,dis(o,4))
# Curves, all pointers, zero slots and layout.
g=0x1d0d1a0;db=0x1d13800;d=0x1d0b618
rec=[a[o:o+208] for o in range(g,db,208)]; X=[u(t,12,49) for t in rec]; Y=[u(t,110,49) for t in rec]
assert len(rec)==126 and len(set(Y))==57 and all(sorted(x)==list(x) for x in X+Y)
assert collections.Counter(map(max,Y))=={1023:114,771:9,1302:2,57787:1}
refs=collections.defaultdict(list);dd=[]
for j in range(95):
 o=d+72*j;assert q(o)==j; ix=[]
 for k,p in enumerate(u(a,o+8,8,'Q')):
  if p==0:ix.append('');continue
  i,rest=divmod(p-av-g,208);assert not rest and 0<=i<len(rec);ix.append(i);refs[i].append(f'{j}.{k}')
 dd.append([j,hx(o),hx(o+av),*ix])
write('gamma_sets','set file va p0 p1 p2 p3 p4 p5 p6 p7',dd)
write('gamma','record file va end_X end_Y sha16 set_slot X49 Y49',([i,hx(g+i*208),hx(av+g+i*208),x[-1],y[-1],h(rec[i]),seq(refs[i]),seq(x),seq(y)] for i,(x,y) in enumerate(zip(X,Y))))
print('sets',sum(map(len,refs.values())),len(refs),len(set(X)),len(set(zip(X,Y))),dd[45],dd[90]);assert q(0x8146b8)==av+d
add('CCT:1 GM:41 ISP:8046','(0x1D13800−0x1D0D1A0)/208=126。每条 X/Y 各49个u16，偏移12/110，Y非降且57种。')
add('SEN:32','125/56 少计，0x6660 B 容纳126条，Y去重57，rec125也有49点。',err)
add('CCT:2 GM:42',f'0x1D0B618=VA 0x11E741618，95×72 B，760槽中的{sum(map(len,refs.values()))}个非零指针均落在记录首，覆盖{len(refs)}条。主表称237，少4。',err)
add('SEN:29 CCT:3 ISP:8047',f'rec109 @0x1D12A30，sha16 {h(rec[109])}。X 前6={seq(X[109][:6])} 至16383，Y 前6={seq(Y[109][:6])} 至771。')
add('SG:35 GM:44','set26.p0→109，set65.p0→117，两条XY一致。不可把某个描述符外推为整个V-Log模式唯一入口。',lim)
add('SG:36 GM:45','set45.p0/p1→1/0，二者原厂208 B相等，Y末1302。限10位的Yb支路与原始Y须分开。',lim)
add('GM:46 CSEM:6','set26→109，45→1/0，90.p0和p4同指rec26，0x1D0E6C0，端点65535/57787。')
add('SG:37','set0.p0→88，静态数值不足以唯一确定 Standard 的实际选取。',lim)
add('CSEM:5','逐条取Y最大值，1023×114、771×9、1302×2、57787×1。')
assert u(a,d-72,18,'I')==(9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18)
add('CCT:7 CSEM:7 GM:43','0x1D0B5D0 连续18个u32，值 '+seq(u(a,d-72,18,'I'))+'。18的用途需结合选择器。')
for addr,pat in [(0x81d708,'#0x10a'),(0x81d70c,'#0x16c'),(0x81d710,'#0x12a'),(0x81d714,'#0x18c'),(0x81d764,'#0x4ac'),(0x81d768,'#0x20'),(0x81d820,'strb wzr'),(0x824734,'#0x81d6f0')]:ins(addr,pat)
add('GM:16,48','eep+0x144AC u16=32。app 0x81D764比较32，相等到0x81D820清参数字节2。静态默认条件，不能断言所有场景读回。',lim,EA)
add('GM:39,40,47,54','0x824734 调 0x81D6F0。X/Y 源 +0x10A/+0x16C，副本 +0x12A/+0x18C，各98 B。存储u16不等于硬件精度。',lim)
# Factory literal pairs, two pipes and both full 49-point arrays. No assumptions about a live state.
rx=rb'IO_R2Y\[([01])\]\.F_R2Y/.GM(AL|R|G|B|YB)([XYR])\[(\d+)\]';labels={m.start():m for m in re.finditer(rx,a)}
reg=[]
for o in range(0xe70000,0xf00000,8):
 m=labels.get(q(o)-av)
 if not m:continue
 pipe=int(m[1]);fam=[b'AL',b'R',b'G',b'B',b'YB'].index(m[2]);arr=b'XYR'.index(m[3]);j=int(m[4]);pos=fam*75+arr*25+j;addr=0x16302400+pipe*0x80000+512*fam+arr*128+4*j
 assert q(o-8)==addr
 reg.append([m[0].decode(),hx(o-8),hx(addr),2*j,2*j+1 if j<24 else ''])
 if pipe==0:
  rid=f'GM-{pos+60:04}'; x=master[rid];valid=int(x['register'],0)==addr and m[0].decode() in x['meaning']; half=f'低/高半字节点{2*j}/{2*j+1}' if j<24 else '低半字节点48，高半字无新节点'
  add(rid,f'app+{hx(o-8)} 配对 {m[0].decode()}={hx(addr)}，{half}。',ok if valid else err,A,'厂内地址-名称对与节点序号交叉')
assert len(reg)==750;write('GM','label literal_file address node_lo node_hi',reg)
add('GM:17,18,19,20,21,22,23,24,25,26,29 ISP:8049','2 pipe各375曲线寄存器，5族×3数组×25 word，族步长512 B、数组128 B、word 4 B。49点末字仅低半字有效。',lim)
# DB records and normalized matrix blocks
p=np.frombuffer(a,'<i2',20*530,db).reshape(20,530);bb=p.view('u1');vary=np.where(np.ptp(bb,axis=0))[0]
assert q(0x827af8)==av+db and len(vary)==49 and np.array_equal(p[:,512:521],p[:,521:530])
assert (p[:,512:521].reshape(-1,3).sum(axis=1)==512).all() and (p[:,70:502].reshape(-1,9)==[1024,0,0,0,1024,0,0,0,1024]).all()
assert np.all(p[:,25:34]==[77,150,29,-43,-85,128,128,-107,-21])
write('styles','compact file va DP A9 B9 offA offB CC2A CC2B byte_diff_vs0 sha16',([i,hx(db+i*1060),hx(av+db+i*1060),int(x[0]),seq(x[1:10]),seq(x[10:19]),seq(x[19:22]),seq(x[22:25]),seq(x[512:521]),seq(x[521:530]),np.count_nonzero(bb[i]!=bb[0]),h(bb[i])] for i,x in enumerate(p)))
add('PS:1,2,3,5 CCT:4 R2YIQ:25','0x827AF8 的u64指向0x11E749800，file 0x1D13800，20×1060 B 到0x1D18AD0。')
add('PS:6,7,22','20行 DP/pad/DP2 分别为 '+seq(set(bb[:,0]))+'/'+seq(set(bb[:,1]))+'/'+seq(set(bb[:,0x3fe]))+'。')
add('PS:8,10','CC0 A范围−60..56，行和−82..46。offA各轴−16..16、−12..10、−8..40。A和offA各14种，非20种。',lim)
add('PS:9','B全零18行，7和15的末项均−8。原19行计数不成立。',err)
add('PS:11','offB末项7/15为−16，8为−14，其余为0，前两项全零。')
for i,lo,hi in [(12,25,34),(13,34,50),(14,50,60),(15,60,70),(20,502,511),(21,507,510)]:
 assert (p[:,lo:hi]==p[0,lo:hi]).all(); add('PS:'+str(i),f'20/20 +{hx(lo*2)} = {seq(p[0,lo:hi])}。'+('索引5..7，后面仍有第8号元素23170。' if i==21 else ''),lim if i==21 else ok)
add('PS:16,17,18,19','0x8C/164/23C/314 四块各20×12个矩阵，全部对角1024、非对角0。')
add('ISP:8042','20行×4块=80块，960个3×3矩阵全为Q10单位阵。68/68仅能指子样本。',lim)
add('PS:23,24,31','20行CC2 A=B，60行行和均512，去重9种。',lim)
add('PS:25,26,28 ISP:8083','20行逐字节并集49/1060可变，1011恒定，整条去重14种。')
add('PS:27','+0x30/+0x31 可变，连续974 B恒定区是 +0x32..+0x3FF，不能从+0x2C起算。',err)
add('CSEM:1 PS:29 CSEM:4 ISP:8078','CC0 输入9+9+3+3个s16。compact 7和15整条相同，B尾−8、offB尾−16。')
add('CCT:6','+2起24个s16共48 B，+0x32起进入BT.601常量，0x40 B不等于24系数净长。',lim)
add('ISP:8084','+2/+0x14各9个，+0x26/+0x2C各3个，合计24输入。style0 A='+seq(p[0,1:10])+'。12个指混合后。',err)
add('ISP:8085','CC2每行+0x400/+0x412各18 B，两块共36 B。原file从行首取292 B未覆盖任一CC2。',err)
add('CCT:5 ISP:8048','style7 CC2A @0x1D158FC，B同值，Q9 '+seq(p[7,512:521])+'。')
add('CSEM:3','20行+0x32均有9×s16 BT.601，独立的3字节权重77/150/29与其首行数值相同，不能将全部9数归为3字节。',lim)
add('SEN:30','0x2268F68 为 V-Log/V-LogL 字串。枚举指针表在0x1D33760，矩阵库另在0x1D13800。',lim)
names={q(o):a[q(o+8)-av:q(o+8)-av+24].split(b'\0')[0].decode() for o in range(0x1d33760,0x1d338a0,16)}
add('CSEM:8','20项×16 B，10/11=VLOG/VLOGL，48/34=2100HLG/2100HLGF，46为空，12不在这20项内。HLG短串另在0x1D33938。',lim)
# TDL literal tables, independent static address comparison
lut=[];offsets=[];lutsha=[]
for i in range(12):
 ls=[q(0x827bd0+24*i+8*j)-av for j in range(3)]; assert ls==[ls[0]+j*0x4cc4 for j in range(3)];offsets+=ls;lutsha.append(h(a[ls[0]:ls[0]+0xe64c]))
 for j,o in enumerate(ls):
  values=u(a,o,4913,'I');assert max(values)<2**21
  lut.append([i,j,hx(o),hx(o+av),min(values),max(values),values[2456],h(a[o:o+0x4cc4])])
write('lut','id plane file va min max center sha16',lut);span=max(offsets)-min(offsets)+0x4cc4
print('lut',hex(span),len(set(lutsha)),max(x[5] for x in lut));assert len(set(offsets))==36
add('CCT:8 SEN:31 SG:39','file 0x827BD0 的36个u64按12组三平面解析，各组内间距0x4CC4。')
add('CCT:9',f'36×4913×4净长0xACB90，连续跨度{hx(span)}，组间11处各4 B间隙。若按净长连续切会丢末44 B。',lim)
add('CCT:10 SG:46','id7平面偏移 '+seq(map(hx,offsets[21:24]))+'，三平面共58956 B。')
second=[offsets[::3].index(q(0x82a9d8+8*j)-av) for j in range(12)]
add('SG:41','0x82A9D8 的12个首平面槽按出现顺序对应 id '+seq(second)+'，不能以槽号替代id。',lim)
add('SG:43','0x1E8C5918 是低32位VA，file=0x1E8F918，实际VA=0x11E8C5918。这里有L.CLASN至2100共11个名称。',err)
add('CSEM:10','0x1E8F918见11个名称，VLOG另在0x1D33940。命名顺序没有证明LUT顺序。',lim)
for n,j in enumerate([16,17,7,9,10,12,19]):
 add('SG:'+str(44+n),f'第一分发表 compact {j} 对应id{n+5}，首平面 {hx(offsets[3*(n+5)])}。仅核映射，名称另证。',lim)
add('SG:40 CSEM:9','第一分发0x8267F4读取compact，7/15→7，9→8，10→9，12→10，16/17→5/6，19→11。',ok)
# More tables
for idx,off in [(11,0x1e8f8a0),(12,0x1e2f8a0)]:
 vals=u(a,off,32 if idx==11 else 16,'H' if idx==11 else 'I');add('CCT:'+str(idx)+' ISP:'+str(8080 if idx==11 else 8082),f'{hx(off)} {len(vals)}项，{min(vals)}..{max(vals)}，sha16={h(a[off:off+64])}。'+('32个u16打包为16个word。' if idx==11 else '旧处为16个小整数。'),lim if idx==11 else ok)
assert q(0x806088)==av+0x1e8f8a0
add('ISP:8081','file 0x806088 的64位槽确指向0x11E8C58A0。0x805B3C起16 B未含0x805B4C调用本身。',lim)
for i,o in [(13,0x135230),(14,0x135860)]:
 vals=u(r,o,257);add('CCT:'+str(i),f'RTOS +{hx(o)} 257个u16，{min(vals)}..{max(vals)}，514 B。只复核静态。',lim,R)
assert r[0x135a90:0x135a90+2052]==r[0x1362a0:0x1362a0+2052]
add('CCT:17','0x135A90/1362A0各513个u32含末点68160，2052 B同哈希52d542935d2c6e31。',ok,R)
awb=[]
for i in range(27):
 o=0x1cb8398+i*24;assert q(o+8)==ev+768+i*4 and q(o+16)==ev+770+i*4;awb.append([i,hx(o),u(a,o)[0],hx(768+i*4),*ep(768+i*4,2)])
write('awb','i desc_file kelvin eep A B',awb)
add('CCT:15,16',f'27对指针逐个落至eep+0x300+i×4及+2。温度 {awb[0][2]}..{awb[-1][2]} K，A 1158..2602，B 799..2294。',ok,EA)
# Colour mixing knots (different address spaces). Pairs use a single app constant amid B references.
mix=[];assert q(0x4436d0)==ev
for i in range(6):
 o=q(0x4436d8)-av+16*i;k=q(o);v=u(a,o+8)[0]
 if ev<=k<ev+len(e):
  t=ep(k-ev)[0]; ii=(k-ev-770)//4; assert awb[ii][-1]==t
  mix.append([i,hx(o),'eep',hx(k-ev),ii,awb[ii][2],t,v])
 else:mix.append([i,hx(o),'app',hx(k-av),'','',u(a,k-av)[0],v])
write('cc0_weights','i pair_file source source_file awb_index reference_K input output',mix)
for pos,pattern in [(0x440070,'#0x4435c0'),(0x443620,'#0x4ce910'),(0x823e14,'#0x200'),(0x823e18,'#0x100'),(0x823e24,'#0x224'),(0x823e28,'#0x82ce50'),(0x82ceac,'udiv')]:ins(pos,pattern)
add('CSEM:2','0x823E14..28 取ctx+0x224，阈256和512，0x82CE50有符号端点夹紧，区间内wB=(v−256)×2^23，wA=2^31−wB。')
add('CSEM:11 CBIND:19,23','0x440070→0x4435C0 分段表 file 0x1CFFF10。输入987/1712/2054/2149/2183/2294对应107/256/512/714/848/1387。5个输入来自AWB B，1712为app常量。不能直接标成K。',lim,EA,'追踪上游返回值、混合函数和跨组件指针')
add('CBIND:22','B全零18行，7/15非零。输入5个锚点来自AWB B列，原文仅凭B稀疏排斥WB关联缺依据。',err,EA)
add('CBIND:24','20条名称表含VLOG=10、VLOGL=11、2100HLG=48、2100HLGF=34，末项46。',ok)
for o,pat in [(0x9929b0,'#0xae8'),(0x9929b4,'#0x1ce'),(0x8277e4,'#0xa'),(0x8277e8,'#0x8279ac'),(0x8279b0,'#0xca8'),(0x8279b4,'#9'),(0x8279c4,'#0xcb0'),(0x8279d0,'#0xcb8')]:ins(o,pat)
add('SG:19,20 CBIND:21,25','0x9929B0 读源+0xAE8的32位值，下一条只取低字节给R2Y+0x1CE。同偏移的另一个全局副本不能混为来源。',lim)
add('SG:14','0x1D192E0 19个u32 = '+seq(u(a,0x1d192e0,19,'I')))
add('SG:16','0x1D19330 34个u8 = '+seq(u(a,0x1d19330,34,'B')))
add('CBIND:34','逐条1060 B比较，重复簇 '+str([[j for j in range(20) if np.array_equal(p[j],p[i])] for i in [10,5,6,7]]))
assert q(0x81da90)==ev and ep(0x144ac)==(32,)
for o,pat in [(0x81c714,'#2'),(0x81c718,'#1'),(0x81c71c,'#0x81c7d0'),(0x81c7d8,'#0x10a7500'),(0x81c7ec,'#0x10a7920'),(0x81c800,'#0x10a7d40'),(0x81d770,'#2'),(0x81d7bc,'#0x3ff'),(0x81d7ec,'#1'),(0x81d7f8,'#0x126'),(0x81d7fc,'#2')]:ins(o,pat)
add('GMYB:32,35,36,37,38,39,41 GM:38','0x81DA90 指向eep，+0x144AC=32命中清字节2分支。仅非32时有独立Yb的Y夹至1023，0x81C714..71C以参数字节2==1分支。',ok,EA)
add('GMYB:40','0x81D7F0..804 同步清零相对 +0xC8 和 +0x1EE 两个49×s16 区，对当前构造器成立。',lim)
add('GMYB:45,46,47,48','set45→1/0，头一致，X末16383，Y超10位节点 '+seq(i for i,y in enumerate(Y[0]) if y>1023)+'，数值 '+seq(y for y in Y[0] if y>1023))
add('GMYB:44,49 GM:53','raw12 与 compact10 须分层。eep=32时独立Yb分支未选，GMAL保留1302是参数路径，不能直接等同记录码值。',lim,EA)
add('GM:34','原证据 pipe<<17 属word索引，换字节须再乘4，pipe1增加0x80000，GMYBX[0]=0x16382C00。',err)
for i,(root,desc) in enumerate([(0x20c7b10,0x20c9668),(0x20c9678,0x20cb1f8)]):
 assert q(desc)==av+root and a[desc+8]==10
 add(f'NC2:{i+7} NCONV:{i+26}',f'{hx(desc)}→{hx(root)}，10×700 B，各首s16轴 '+seq(u(a,root+k*700,1,'h')[0] for k in range(10)))
assert ep(0xc580)==(0,) and q(0x999510)==ev
add('NC2:2,5 NCONV:23,24','V27 eep+0xC580=0，0x999510→eep，0x9955A0固定表门不成立，转0x996150。仅核本型号。',lim,EA)
add('ISP:8092','eep+0x17D22 两组7半字='+seq(ep(0x17d22,14))+'，共28 B，原14 B长度仅涵盖前组。',lim,E)
add('ISP:8093 LTC:94','eep+0x17D76 三个u16为162、102、4096。4096=2^12为尺度，12bit无符号最大码4095。实际量纲未定。',lim,E)
# Noise parameters. K is a gain key, approximate ISO is derived, not sensor measurement.
def nr(ids,detail,result=ok,source=E):add(ids,detail,result,source,'增益键、记录边界与字段复算')
def iso(k):return round(100*2**(k/256),3)
versions={};vers=[];seed='work/upd_tools/out/v*_plain/*_eep_fix.bin'
for path in sorted(P('work/upd_tools/out').glob('v*_plain/*_eep_fix.bin')):
 v=int(path.parent.name[1:3]); raw=read(path);dz=512 if v<=21 else 0;versions[v]=raw[dz:];vers.append([v,path.name,hx(dz),u(raw,0x144ac)[0]])
assert len(versions)==13 and versions[27]==e
blocks=[(74,0xc800,0xd800),(75,0xd800,0xe800),(76,0xc200,0xc800),(77,0xe800,0xfd60),(78,0xfd60,0x10d20),(79,0x10d20,0x11ce2),(80,0x11ce2,0x12ba0),(81,0x12ba0,0x12c40),(82,0xc200,0x12c40),(83,0x12c40,0x14b94),(0,0x11ce0,0x125a0)]
for idx,lo,hi in blocks:
 parts={v:z[lo:hi] for v,z in versions.items()};n=len(set(parts.values()));assert n==(4 if idx==83 else 1)
 for line in vers:line.append(h(parts[line[0]]))
 if idx:nr(f'NREEP:{idx}',f'13版 [{hx(lo)},{hx(hi)}) 共{hi-lo} B，逐字节分{n}组，V27 sha16={h(parts[27])}。'+('区间按旧口径复核，WNR起点另见0x11CE0。' if idx in (79,80) else ''),lim if idx in (79,80) else ok,seed)
write('versions','version component shift raw_144ac '+' '.join(f'{l:x}_{z:x}' for _,l,z in blocks),vers)
nr('GMYB:42','固定偏移0x144AC不平移，依次 '+seq(x[3] for x in vers)+'，不证明旧版同一消费者。',lim,seed)
nr('NREEP:1 CNRM:1','V27 eep 131072 B sha16='+h(e))
nr('NREEP:2,84 ISP:8074','V11..21对齐+0x200，V22起0，0xC200..12C40不含末位，13版27200 B逐字节相等。V22/23仍为17_eep_fix。',ok,seed)
nr('ISP:8075','R2Y对齐后4组，11、12、13至21、22至27。仅核此区间。',lim,seed)
liv=read('work/eeprom/eep_fix.bin');nr('NREEP:85 DNRT:52',f'本地另一份eep指纹{h(liv)}，与原厂等长差{sum(x!=y for x,y in zip(e,liv))} B，0xC200..0x14B94一致={e[0xc200:0x14b94]==liv[0xc200:0x14b94]}。不同留档不能沿用固定差字节数。',lim,E+' + work/eeprom/eep_fix.bin')
for pos,pat in [(0x801c2c,'#0x1fa'),(0x801c30,'#0xa74'),(0x801c34,'#0xfffffff7'),(0x802094,'#0xfffffff7'),(0x80209c,'#9'),(0x8020a0,'cbz'),(0x8020ac,'#0x71e'),(0x8020b0,'#6'),(0x8020cc,'#0x10'),(0x802454,'#9'),(0x802500,'#6'),(0x802508,'#0'),(0x802280,'#0x28')]:ins(pos,pat)
nr('CNRM:4,119,120,121,122,158','0x801C10入口，0x801C2C读取s16增益+0x1FA，u32模式+0xA74以掩码排出0/8，+9是另一标记。未把模式编号映射为产品规格。',lim,A)
nr('CNRM:157','仅三个输入的断言不完整。另有0x802280 读ctx+0x28，非零时走3点辅助插值。NR滑杆是否间接参与未决。',err,A)
cn=[];sw=[];mats={};fixed=[]
def hcoef(t):return tuple(min(1023,(k*128+512)//1024) for k in t)
for name,base,ptr,fix in [('normal',0xc800,0x1e8ef78,0xd6b8),('VLog',0xd800,0x1e8f3d8,0xe6b6)]:
 vl=name=='VLog';delta=0 if vl else 8;assert q(0x802af8+delta)==ev+fix
 fixed.append([name,hx(fix),seq(ep(fix,52)),seq(ep(fix+88,5))]);assert q(0x802bd0+delta)==av+ptr
 for k in range(-1,9):
  stride=142 if k<0 else 44; start=base if k<0 else base+994+k*308;ds=ptr+(k+1 if k!=8 else -1)*112;table=[]
  if k>=0:
   sidx=[7,0,1,2,3,4,5,6,8][k];slot=0x802b08+16*sidx+delta;so=q(slot)-ev;vv=ep(so,11);sw.append([name,k,hx(slot),hx(so),seq(vv)])
   assert q(0x802be0+16*sidx+delta)==av+ds
   if vl:
    assert vv==(1,1,1,1,1,1,0,0,0,10,2);nr(f'CNRM:{107+k}',f't{k} app+{hx(slot)}→eep+{hx(so)}，11u16={seq(vv)}。',ok,EA)
    nr(f'CNRM:{128+k if k<8 else 137},{145+k if k<8 else 153}',f'内部模式{hx(10+k) if k<8 else "default"}，指针表 {hx(ds)}→eep {hx(start)}，开关 {hx(so)}。不推用户档名。',lim,EA)
  for j in range(7):
   o=start+j*stride; ps=ds+16*j;assert (q(ps),q(ps+8))==(ev+o,ev+o+2)
   v=ep(o,stride//2);table.append(v);lc=32 if k<0 else 11;mcC=v[5:9];lcC=v[lc+4:lc+8]
   cn.append([name,k,j,hx(ps),hx(o),v[0],iso(v[0]),seq(v[1:5]),seq(mcC),seq(v[lc:lc+4]),seq(lcC),seq(hcoef(mcC)) if vl else '',seq(hcoef(lcC)) if vl else '',seq(v)])
   if vl:
    rid=f'CNRM-{12+j if k<0 else 20+k*8+j:04}';x=master[rid];ref=tuple(ast.literal_eval(x['evidence'].split('=',1)[1].strip()))
    good=int(x['register'],0)==o and v==ref and f'key={v[0]}' in x['meaning'] and f'ISO {round(iso(v[0]))}' in x['meaning']
    nr(rid,f'{hx(o)} {len(v)}个u16与证据数组逐值比较，key={v[0]}，约ISO{iso(v[0])}，MC色{seq(mcC)}，LC色{seq(lcC)}，sha16={h(e[o:o+stride])}。',ok if good else err,EA)
  mats[name,k]=table
  if k>=0 and vl:
   assert len(set(x[1:] for x in table))==1
   nr(f'CNRM:{19+8*k}',f't{k} [{hx(start)},{hx(start+308)}) 7×44 B，键 '+seq(x[0] for x in table)+'。')
write('cnr','style table record pointer_file eep key approx_ISO MCYTH MCCTH LCYTH LCCTH Hmc_if_branch Hlc_if_branch raw_u16',cn)
write('cnr_switch','style table slot_file eep u16',sw);write('cnr_fixed','style eep u16 edge44_48',fixed)
nr('CNRM:2,5,6,7,8,9,10,138 NREEP:4,6,19,21,23,28,29 ISP:8060 SEN:33','VLog 0xD800..0xE800，994+2772+104+2+198+26=4096 B，70对描述符，小端非键字段分别70/21个，末26 B全零。sha16='+h(e[0xd800:0xe800]),ok,EA)
assert not any(e[0xe7e6:0xe800]);assert len(set(x[1:] for x in mats['VLog',-1]))==1
nr('CNRM:3,116,117 NREEP:5,33,34 ISP:8061','普通0xC800窗，sha16='+h(e[0xc800:0xd800])+'。7条主记录MC首阈='+seq(x[1] for x in mats['normal',-1])+'。固定记录偏移与VLog不对称。',lim)
nr('CNRM:11,92,162,166 NREEP:3,7,20','key为增益键，ISO估计=100×2^(key/256)。VLog主表与t0..7共键，683/1365/1366约635.53/4028.11/4039.03。t8从341起。',lim)
fields=[(2,4),(10,4),(18,2),(22,7),(36,7),(50,7),(64,4),(72,4),(80,2),(84,21),(126,8)]
for i,(off,count) in enumerate(fields,8):nr(f'NREEP:{i}',f'7/7条VLog主表+{hx(off)}，{count}×u16='+seq(ep(0xd800+off,count)))
nr('NREEP:24','0xE6B6[21]按u16为1，地址0xE6E0。使能名沿用文献，未实测。',lim)
nr('NREEP:25 CNRM:105','固定记录实读边缘463/575/687/799/911在[44..48]即0xE70E..0xE716。旧[42..46]实际0/0/463/575/687，尾0/10/2在[49..51]。',err)
nr('ISP:8065','VLog固定块0xE6B6，普通块指针为0xD6B8。按同一索引44..48，普通值为'+seq(ep(0xd6b8+88,5))+'。332/412/496/588在两套较早字段。',err,EA)
nr('ISP:8062','应读eep+0xE71E=128，对应VA 0x10F87E71E。file_offset误录为0xD800，那里是首键683。',err)
nr('ISP:8063','file 0xD71E=2属普通固定块末项[51]。VA应为0x10F87D71E，原0x10F87C71E值0。0x8020A0在普通套跳过乘k，不支持强64倍。',err,EA)
nr('CNRM:124,125,118,169 NREEP:35','0x802AF8/B00 槽分别指0xE6B6/D6B8，普通默认指0xD7D2，非0xD7D0。普通[51]值2未进VLog缩放。',lim,EA)
nr('CNRM:91,93,94,95,96,97,98,99,100,101,102,103,104,163 NREEP:22 ISP:8066','63条模式记录按非键字段分两组，t3/t5的MC、LC色阈为102/76/51/25与102/48/12/6，其余1023/768/512/256与1023/480/120/60。每组内7节点等值。',ok)
nr('CNRM:106,139,159 NREEP:26,27','仅flag非零且mode不为0/8，k=128，H=min(1023,(V×128+512)>>10)。普通VLog组MC/LC为128/96/64/32和128/60/15/8，t3/t5为13/10/6/3和13/6/2/1。',lim,EA)
nr('CNRM:127,136,141,142,143,144,154,155,156,161,165 NREEP:30 ISP:8077','内部mode 6/9于0x802508令模式表指针为零，使用主表。A..11用t0..7，其他非0/8用t8。风格标志选普通或VLog。',lim,EA)
nr('ISP:8064 NREEP:32','7主记录仅增益键变化。MCYTH=1023/768/512/256，仅首项到10位上限。无法按首项判断实际像素退化。',lim)
v=ep(0xd800,2048);nr('NREEP:31',f'2048个u16，非零{sum(bool(x) for x in v)}，范围{min(v)}..{max(v)}，{len(set(v))}种。')
mode=[]
for base,ds,stride in [(0x16e20,0x1e8ede8,132),(0x17360,0x1e8ee78,14)]:
 for j in range(9):
  o=base+j*stride;assert q(ds+16*j)==ev+o and q(ds+16*j+8)==ev+o+2
  mode.append([hx(ds+16*j),hx(o),stride,ep(o)[0],seq(ep(o,stride//2))])
write('mode08','ptr_file eep stride key raw_u16',mode)
nr('CNRM:123,140,170','两组9节点指针对按132/14 B步进，起点0x16E20和0x17360，非4 KiB窗。mode0/8进入首组，不能单凭起点判档名。',lim,EA)
nr('NREEP:87','两组9节点净长9×(132+14)=1314 B，含间隔跨度0x173DE−0x16E20=1470 B。2528 B需另列附属范围。',lim,EA)
# 3DNR three banks and their default records
for pc,pat in [(0x803ca4,'#0x7faba0'),(0x7fabcc,'#0x7f76a0'),(0x7f76c0,'#0x1fa'),(0x7f76c8,'#0xf'),(0x7f76d0,'#0x100'),(0x7f76d8,'#2'),(0x7f76e0,'#9'),(0x7f76e4,'#0xa74'),(0x992890,'#0xa'),(0x992898,'#1'),(0x9928a8,'#0x4b8f20'),(0x4b8f24,'#0x1000'),(0x4b8f28,'#0x208'),(0x4b8f2c,'#4'),(0x4b8f38,'#0x23')]:ins(pc,pat)
nr('DNRT:3','由0x803CA4的BL定位0x7FABA0，VA 0x11D230BA0。原file 0x7F7BA0少0x3000。',err,A)
nr('DNRT:2,4,10,11 WNRC:11','0x803CA4→0x7FABA0→0x7F76A0。两段均对枚举15/16的s16增益键减256，模式字段在+0xA74。',ok,A)
nr('DNRT:7,8 VLOG:1','app+0x992888取风格原枚举，减10截8位后无符号≤1，10和11令ctx[9]为1。',ok,A)
nr('ISP:8076','0x1D3C8888属于VA低32位，应为file 0x992888，VA 0x11D3C8888，PA 0x41D3C8888。原file超出app长度。',err,A)
nr('DNRT:9,25,26','app+0x4B8F20的0x402081000位图与<35保护仅接收12/19/25/34。枚举48不在集合。',lim,A)
draw=[];const=[]
for i,(style,lo,step,end,cbase) in enumerate([('normal',0xeb40,58,0xfb1c,0xfb5a),('VLog',0xfd60,50,0x10b0c,0x10b0e),('third',0x10d20,50,0x11acc,0x11ace)]):
 assert lo+70*step==end and ep(end)==(1,)
 for k in range(10):
  co=cbase+(0 if k==0 else 64+(k-1)*50);const.append([style,k,hx(co),ep(co+10)[0],ep(co+20)[0],seq(ep(co,32 if k==0 else 25))])
  for j in range(7):
   o=lo+step*(k*7+j);v=ep(o,step//2);of=5 if i==0 else 1
   draw.append([style,k,j,hx(o),v[0],iso(v[0]),v[of],v[of+6],v[of+7],seq(v[of+8:of+12]),seq(v[of+12:of+16]),seq(v[of+16:of+20]),seq(v)])
 nr(f'DNRT:{17+i} NREEP:{[43,54,58][i]} ISP:{8067+i}',f'{style} {hx(end)} u16=1，恰接70条记录末。仅证静态参数。',lim)
 nr(f'DNRT:{20+i},{[29,27,28][i]} NREEP:{[41,45,56][i]}',f'{style} {hx(lo)} 起10×7×{step} B。首组键 '+seq(x[4] for x in draw[-70:-63])+'，默认组 '+seq(x[4] for x in draw[-7:])+'。')
write('dnr','bank table index eep key approx_ISO fd bldof bldbd wghtgof norm spe raw_u16',draw)
write('dnr_const','bank table eep plus0A plus14 raw_u16_candidate',const)
nr('DNRT:23,24','key512→ISO400，1194/1195按对数公式约'+seq(iso(x) for x in [1194,1195])+'。第二原生档未决。',lim)
nr('NREEP:42,47','普通键后28个半字，VLog键后24个。普通多4个前置半字。0x32记录分段0x02/1A/22。',lim)
nr('NREEP:46','前9张VLog首键683，默认表首键597。默认键序列另见dnr.csv。',lim)
nr('NREEP:48 DNRT:31','0..8组63条FD候选值10，第9组7条均0，三套均有例外。',err)
nr('NREEP:49 DNRT:32','VLog hw6和普通hw10前9组255，默认组为0。',err)
nr('NREEP:50 DNRT:33','VLog组0 hw7各节点0/3/2/3/4/6/8，默认组全16。不可推广单调或由此推断画面混帧。',lim)
nr('NREEP:51,52,53 DNRT:34,35','第0组首行WGHTGOF=1024/320/256/1280，NORM=32/0/255/255，SPE=2/8/16/6。第9组分别256×4、0×4、255×4。',lim)
nr('NREEP:57','第三套首行键512，其后24个半字为 '+seq(ep(0x10d22,24))+'。')
nr('NREEP:59 ISP:8070','第三套FMDEN后常量按[0x11ACE,0x11CE0)为530 B，0x11CE0已是WNR首键。普通/另两套整窗4640/4032/4032 B。',err)
nr('WNR:60,61,62','0xFB1E至0xFB5A共60 B，前置段末0xFB4E起9 B全0，首6个u16 '+seq(ep(0xfb1e,6))+'。')
nr('WNR:64,66,68,69','按0x40首条、后续0x32步进，+0x14各10条普通/第三为1，VLog为0。普通第0行B段 '+seq(ep(0xfb64,5))+'。映射名沿用文献。',lim)
nr('WNR:67','前9组+0xA普通/第三为48，VLog为24。沿表列步长，第9组此项三套都为0。',lim)
nr('NREEP:38,39','0xE800 7×88 B，首记录键后 '+seq(ep(0xe802,43))+'。')
nr('NREEP:40,92','0xEA68至0xEB40为216 B，首8个u16 '+seq(ep(0xea68,8))+'。读者未定。',op)
nr('NREEP:36,37','0xC200..0xC800非零字节数 '+str(sum(bool(z) for z in e[0xc200:0xc800]))+'。0xC02C起28个u16从64至16383。')
# WNR three sets of key pointers, common data pointer and per-mode auxiliary factor blocks.
wn=[];wf=[]
for k in range(10):
 vfac=0x1282c+k*46;hfac=0x12a8c+k*26;aux=0x125a0 if k==0 else 0x125e2+48*(k-1)
 for off in (vfac,hfac,aux):assert struct.pack('<Q',ev+off) in a[0x814460:0x814650]
 wf.append([k,hx(aux),hx(vfac),hx(ep(vfac+42)[0]),hx(hfac),seq(ep(vfac,23)),seq(ep(hfac,13))])
 for j in range(7):
  o=0x11ce0+224*k+32*j;v=ep(o,16);keys=[o,0x127a0+14*k+2*j,0x12a00+14*k+2*j];desc=[0x1e8fea8,0x1e90298,0x1e8fab8] if k<9 else [0x1e90688,0x1e90768,0x1e906f8]
  for start,ko in zip(desc,keys):
   ptr=start+(k*112 if k<9 else 0)+16*j;assert q(ptr)==ev+ko and q(ptr+8)==ev+o+2
  wn.append([k,j,hx(o),hx(o+2),*(ep(z)[0] for z in keys),seq(v[1:])])
write('wnr','table node key_eep data_eep normal_key VLog_key third_key hw0_14',wn)
write('wnr_factors','table aux_ref VLog_ref VLog_hw21 third_ref VLog_u16 third_u16',wf)
nr('WNR:1,2,3,4,5,6,7,9,10,12,28,29,30','210对u64指针验证。10×7共享15个半字，键从0x11CE0，数据+2。普通第0表键0/682/683/1536/1792/2304/2816，第9组数据全零。',ok,EA)
nr('ISP:8071 NREEP:61','10×7×32 B完整记录起于0x11CE0，VA 0x10F881CE0。0x11CE2是首个数据域，按该地址取2240 B会含下块2 B。',err,EA)
nr('WNR:8 NREEP:62,63','第0表hw0=0/20/12/32/56/124/320，key682→683下降。前9表均有回落，不能称随增益单调。',err)
nr('WNR:11','hw12/13在前9表均为16383，默认表全零。',lim)
nr('WNR:13 ISP:8072 NREEP:64','VLog独立键0x127A0起10×14 B，首9组683/1365/1366/2219/2475/2731/2987，与3DNR后三档不同。默认组597/1109/1621/2133/2389/2645/2901。',lim,EA)
nr('WNR:14,15,16 NREEP:65','10个VLog因子指针0x1282C起步46 B，hw21='+seq(x[3] for x in wf)+'。第三套键0x12A00，因子0x12A8C，步26 B。',ok,EA)
nr('WNR:17 NREEP:67','辅助区[0x125A0,0x127A0)共512 B。指针首两项0x125A0/125E2差66 B，此后8次差48 B。11×46=506，不等于510。',err,EA)
nr('WNR:18','0x125D0距首指针48 B，处于首两引用之间，第二实际指针0x125E2。单凭+0x2E不能判第2记录。',lim,EA)
nr('NREEP:68,90','0x129F8至0x12A00间隔8 B。后续140 B键与260 B因子，至0x12B90。',lim,EA)
nr('WNR:19,20 NREEP:66','0x13E68=0x5080，高字节80，若以128归一得到0.625。实际选择需结合输入。',lim)
nr('WNR:21,23','0x13E52=0x9980。0x0080..0xA080共21项应取0x13E54..0x13E7C含末点，0x5080为零基10。',err)
nr('NREEP:70,71,73 ISP:8073','0x12BA0起7个指针对，键256/768/1024/1280/1536/1792/2048。每行6个半字均0，0x12C02..0x12C40为零。只证静态默认。',lim,EA)
for k in range(7):assert q(0x1e8f7c8+16*k)==ev+0x12ba0+14*k
# R2Y gain records, verify 42 distinct signature rows and 49 independent ordinal claims.
sig=[o for o in range(0x12c40,0x14b94,2) if ep(o+2,2)==(20,64)];assert len(sig)==42
rr=[]
for j,k in enumerate(sig[:5]+sig[35:]+sig[35:]+sig[5:35],1):
 name='A' if j<=5 else 'B' if j<=12 else 'C' if j<=19 else 'G'+str(2+(j-20)//5)
 key=ep(k)[0];sv='';values='';flag=ok
 if j<=19:
  ptr=0x1e90c88+(j-1)*16 if j<=5 else 0x1e90d48+(j-6)*16 if j<=12 else 0x1e90cd8+(j-13)*16
  assert q(ptr)==ev+k;vo=q(ptr+8)-ev;sv=hx(vo);values=seq(ep(vo,11));detail=f'{name} 键{hx(k)}={key}，app {hx(ptr)}指向{sv}的22 B值块 '+values
 else:
  pairs=[(p,q(p+8)-ev-k) for p in range(0x1e90db8,0x1e91fb0,16) if q(p)==ev+k];sv=seq(sorted(set(x[1] for x in pairs)));detail=f'{name} 键{hx(k)}={key}，+6起五点及V1/V2 '+seq(ep(k+6,7))+'，描述符数据偏移 '+sv
 rr.append([j,name,hx(k),key,seq(ep(k,39 if name in ('B','C') else 17)),sv,values])
 for prefix,idx in [('R2YTAB',j+8),('LAND',j)]:
  rid=f'{prefix}-{idx:04}';x=master[rid];valid=int(x['register'],0)==k
  if j<=19:valid &= sv.lower() in x['meaning'].lower()
  add(rid,detail+'。仅核原始项，最终子块需另证。',err if not valid else lim if prefix=='LAND' else ok,EA,'EEP记录签名与应用双指针逐项')
write('r2y','index name key_eep key key_record_u16 value_eep_or_deltas value_u16',rr)
nr('R2YTAB:1,2,3,4,5 NREEP:86','0x12C40..0x14B94跨度8020 B，20/64标记42次。B、C共用7个键，5+7+7+30=49个逻辑条目。',lim,EA)
nr('R2YTAB:6,7,8','A/B/C的描述符分别在app+0x1E90C88/D48/CD8，元素16 B。A值步22 B，B/C步44 B，相差22 B。',ok,EA)
nr('R2YTAB:81,82,83,84,85,86','A0='+rr[0][-1]+'。A2='+rr[2][-1]+'，B0=C0。G2-0与G7-0末两项6/32、0/32。',ok,EA)
nr('R2YTAB:58','0x1E91148/15C8/1978首项数据各指键+6/+20/+2。+0x14不等于+0x10的V1。',lim,A)
# Candidate definitions as inert text. No imports from the candidate file.
tree=ast.parse(read(C));decl={t.targets[0].id:t.value for t in tree.body if isinstance(t,ast.Assign) and isinstance(t.targets[0],ast.Name)}
rows=[tuple(ast.literal_eval(y) for y in z.args) for z in decl['ROWS'].elts];cand={row[0]:row for row in rows};assert len(cand)==24 and not cand.keys()&master.keys() and len(decl['RELS'].elts)==14
assert set(cand)=={f'PS-{j:04}' for j in range(40,64)}
assert not any('PS-0040' in x for x in master)
def sref(i):return s[0x1ea9cc0+i*208:0x1ea9cc0+(i+1)*208]
sp=[u(s,0x1ea7dd8+72*i+8,8,'Q') for i in range(107)];r0=min(k for row in sp for k in row if k)
assert r0==0x11f11fcc0 and all((k-r0)%208==0 for row in sp for k in row if k)
assert not any(sref(i)[12:] in a for i in [88,89]);assert [u(sref(i),206)[0] for i in [88,89]]==[833,782]
write('s1m2_sets','set file records_nonzero Ymax sha16',([i,hx(0x1ea7dd8+i*72),seq((k-r0)//208 for k in sp[i] if k),seq(max(u(sref((k-r0)//208),110,49)) for k in sp[i] if k),seq(h(sref((k-r0)//208)) for k in sp[i] if k)] for i in [11,101,102]))
trialfile=next(D.glob('06*'));testapp=app_blob(trialfile);assert len(testapp)==len(a)
changed=np.flatnonzero(np.frombuffer(testapp,'u1')!=np.frombuffer(a,'u1'));changes=[]
for i in (0,1,103,104):
 o=g+i*208;orig=rec[i];new=testapp[o:o+208];assert orig[:12]==new[:12] and new[12:]==sref(89)[12:]
 changes.append(['gamma',i,hx(o),h(orig),h(new),sum(x!=y for x,y in zip(orig,new)),seq(u(orig,110,4)),u(orig,206)[0],seq(u(new,110,4)),u(new,206)[0]])
for j in range(3):
 o=offsets[27+j];orig=a[o:o+0x4cc4];new=testapp[o:o+0x4cc4];assert orig==read(D/f'tdl_id9_plane{j}_orig.bin')
 changes.append(['id9',j,hx(o),h(orig),h(new),sum(x!=y for x,y in zip(orig,new)),'','','',''])
assert sum(x[5] for x in changes)==len(changed)==35820
assert testapp[0x1ecb8f0:0x1ecb8f0+0xe64c]==read(D/'tdl_id9_awg3.bin')==read('work/arrigap/fw_native/tdl_vlog_slot7_replaced_awg3.bin')
write('trial_diff','class index file stock_sha16 experiment_sha16 changed_bytes stock_headY stock_Yend experiment_headY experiment_Yend',changes)
trace=[]
for n in [122,127]:
 body=read(next(D.glob(f't{n}*'))); vals=re.findall(rb'V (\d+) cpu=\d+ x1=(\w+) x6=(\w+) x12=(\w+)',body);assert len(vals)=={122:98,127:147}[n]
 for j in range(0,len(vals),49):
  chunk=vals[j:j+49];y=tuple(int(item[1],0) for item in chunk);base=int(chunk[0][3],0)
  assert all(int(item[2],0)-base==112+i*2 and int(item[3],0)==base for i,item in enumerate(chunk))
  match=[i for i,v in enumerate(Y) if v==y];trace.append([n,j//49+1,hx(base),chunk[0][0].decode(),chunk[-1][0].decode(),max(y),int(y==u(sref(89),110,49)),seq(match),seq(y)])
assert [x[6] for x in trace]==[0,1,0,1,0] and trace[-1][7]=='27 28 29 30 31'
write('trace','experiment pass x12 first last maxY S1M2_89 stock_matching_Y Y49',trace)
log134=read(next(D.glob('t134*')));ctx=sorted({int(x,0) for x in re.findall(rb'GET21 [^\r\n]*?x20=(0x[0-9a-fA-F]+)',log134)});assert len(ctx)==4
assert all(format(q(0x827ca8+i*8),'x').encode() not in log134.lower() for i in range(3))
log132=read(next(D.glob('t132*')));assert b'4172be6d8' not in log132.lower()
assert q(0x10f3f0)==rv+0xc5c80 and q(0x10f3f8)==rv+0xc5e60 and q(0x10f400)==0x11cfa8d10 and q(0x10f408)==0x11cfa8ae0
ui=[]
for i,base in enumerate((0xc5c80,0xc5e60,0xc60e0)):
 for j in range(32):
  off=base+16*j;code,flag,one=struct.unpack_from('<HBB',r,off)
  if code==65535:break
  assert flag==4 and one==1
  ui.append([i+1,j,hx(off),hx(off+512),code,flag])
 assert j==[29,18,29][i]
write('ui_factory','table entry rtos_file program_file code initial_flag',ui)
assert u(post,0x268f68,1,'Q')[0]==0x11f306e48 and u(post,0x550e48+22*4,2)==(12,3221) and u(post,0x550e48+38*4)[0]==65535
assert u(post,0x268098,1,'Q')[0]==0x39787000f947b681
shots=P('work/emus5m2x/shots');assert read(shots/'s5m2x_t127-arr_20261215.png')==read(shots/'s5m2x_icon_abbrev_baked_t129_20261215.png')
read(shots/'s5m2x_t127-after-set_20261215.png')
history={i:str(next(P('arrilogc3').glob(str(i)+'-*.md'))) for i in (661,663,664)}
cw=[]
def c(i,level,status,fact,src):
 rr=cand[f'PS-{i:04}'];base=rr[6];expected='';coord=''
 if base:
  o=int(base,0);mv=(rv if i in [40,41,42,45,46] else 0x11edb6000 if i in [47,48,49] else av)+o
  expected=hx(mv);coord='一致' if int(rr[8],0)==mv and int(rr[9],0)==mv+0x300000000 else '偏差'
 cw.append([rr[0],level,status,base,expected,coord,fact,src])
c(40,'原厂模板',err,'初值29条全部flag4，附终止项。偏移0xC5C80相对rtos.bin，完整program须加512 B。原厂可见数量须区分运行时刷新。',R)
c(41,'原厂模板',err,'初值18条全部flag4，0x130含终止项。entry16 code12。完整program中为0xC6060。',R)
c(42,'原厂模板',err,'29/29条初值4，完整program中为0xC62E0。静态未核所有刷新分支。',R)
c(43,'原厂字面量',lim,'两枚原始谓词指针相符。与菜单刷新策略及试验替代值分离。',A)
c(44,'刷新与轮播',lim,'0x10F3F0/3F8分别指表1/2。16是演示索引，不能把初始flag计数当成运行时顺序。',A+' + '+history[661]+' §14–16')
c(45,'原厂模板',err,'entry19..22确为36..39，0xC5DB0是RTOS偏移，完整program为0xC5FB0。',R)
c(46,'试验布局',err,'0xC5DF0指向entry23，非17。entry17在RTOS 0xC5D90，另15、16、18、23..28初值也为4。20项为演示排序。',R+' + '+history[661]+' §21–22')
c(47,'原厂标题表',ok,'38项×4 B并附终止项共156 B。零基22对应12→3221，标题指针槽0x268F68。',B)
c(48,'原厂标题读取',lim,'8 B原值相符。首4 B加载表指针，+4才取标题索引。演示状态另列。',B)
c(49,'语言查询',lim,'0x179760/768/770均为64位指针槽。语言编号6是会话值，不能当静态索引字节。',B+' + '+history[661]+' §36')
c(50,'历史相机会话',lim,'历史西语标题读回曾成立。664记录已恢复Like2100(HLG)，不外推其他语言或当前状态。',history[664]+' §0')
c(51,'历史试验高亮',lim,'按归一化、raw、轮播顺序为0/12/16。661记录0/16/12采用不同顺序。高亮与提交区分。',history[661]+' §32 + '+history[664]+' §1')
c(52,'历史选择试验',lim,'t127按SET后截图仍为STD。t139报告为实验下HLG图标，未推出机身提交。664记录辅助已停止。',history[664]+' §0–1 + '+str(shots/'s5m2x_t127-after-set_20261215.png'))
c(53,'历史试验输入',lim,'0x9929B0→0x9929B4为32位来源与8位目标。t132日志未直接打印源地址，三个上下文值按661转述。',A+' + '+history[661]+' §32')
c(54,'历史缓存',lim,'记录净长208 B，四对源地址相邻差交替为0xF0与0x1C8，非连续8×208 B。另有独立工作上下文。',history[661]+' §25 + '+str(D))
c(55,'原厂gamma',err,'声明VA/PA均高0x5000。表VA 0x11E741618，set45在0x1D0C2C0，p0/p1=1/0，原厂Y末1302。782是试验。',A)
c(56,'原厂LUT选择',ok,'compact10命中0x8279AC，取三指针。id9偏移0x1ECB8F0/0x1ED05B4/0x1ED5278，原厂内容独立于试验。',A)
c(57,'历史试验指针',lim,'t134日志6行GET21共4个上下文，未直接打印三平面地址。+0x68/70/78内容来自661转述。',history[661]+' §34 + '+str(next(D.glob('t134*'))))
c(58,'试验镜像',lim,'存量镜像解压比对仅4个记录XY共624个差异字节、id9共35196个差异字节。XY=跨机rec89。名称slot7的文件实际用于本试验id9。',str(trialfile)+' + '+S)
c(59,'历史试验日志',err,'t122和t127目标上下文各有1轮Y等于rec89。t127同一上下文第2轮与原厂rec27..31的Y相同。32/64/96是原厂X前段，不能作为Y判据。',str(D)+'/t122* + t127*')
c(60,'图标负对照',err,'file 0x1D33938在app，非osdover。t127与t129截图逐字节相同，右上仍HLG 2100，仅排除该次改名有效，未证明sprite来源。',A+' + '+str(shots))
c(61,'矩阵与黑位边界',op,'20×0x424矩阵库跨试验完全未变。无成品基线支持将推测加性黑位95/128写成硬件实参。',A+' + '+str(trialfile)+' + arrilogc3/591、597')
c(62,'历史相机会话',lim,'前期仅UI读回。664记录已回滚，未写成像数据层，未验证成品。',history[664]+' §0')
c(63,'界面截图',lim,'t127标题成立，图标仍HLG，SET后菜单为STD。单张截图不能证20项完整覆盖。',str(shots)+' + '+history[661]+' §22、30')
write('candidates','candidate layer result offset_in_candidate recomputed_va coordinate detail source',cw)
assert len(cw)==24 and len(set(x[0] for x in cw))==24
write('sources','path bytes sha256_prefix',([k,*v] for k,v in sorted(files.items())))
assert all(r[0] in master and r[0] not in cand and r[2] in {err,ok,lim,op} and all(r) for r in resp)
write('rid','rid test result detail source',sorted(resp))
print('rid',len(resp),len(set(x[0] for x in resp)),collections.Counter(x[2] for x in resp))
