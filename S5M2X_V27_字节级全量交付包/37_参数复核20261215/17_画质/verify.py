"""V27 image quality, read-only source review, Capstone 5."""
from pathlib import Path
from collections import Counter,defaultdict
from capstone import Cs,CS_ARCH_ARM64,CS_MODE_ARM
import struct,csv,hashlib,re
out=Path(__file__).resolve().parent
root=out.parents[3];data=root/'analysis/443-data'
def load(p):
    with p.open(encoding='utf-8-sig',newline='')as f:return list(csv.DictReader(f))
def save(n,cols,rows):
    p=out/(n+'.csv');cols=cols.split()
    with p.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(cols);w.writerows(rows)
    assert all(len(r)==len(cols) and None not in r and None not in r.values()for r in load(p))
app='work/compress_pr_app.bin';eep='work/upd_tools/out/v27_plain/18_eep_fix.bin';rt='work/unpacked/rtos/rtos.bin'
D,E,R=[(root/p).read_bytes()for p in (app,eep,rt)];B=0x11ca36000;ep=0x10f870000
def U(o,fmt='H',d=D):return struct.unpack_from('<'+fmt,d,o)
def Q(o):return U(o,'Q')[0]
def H(o):return U(o,'H',E)[0]
def sha(v):return hashlib.sha256(v).hexdigest()[:16]
def seq(v):return ','.join(map(str,v))
def hx(v):return '0x%X'%v
def src(*v):return app+'@'+seq(map(hx,v))
def ee(o):return eep+'@'+hx(o)
def asc(o):return D[o:o+180].split(b'\0')[0].decode('ascii',errors='replace')
assert len(D)==36160000 and sha(D)=='75a4946f2b762f0b'
master={r['rid']:r for r in load(root/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')}
X={'S':'SHARP','L':'LTC','V':'VLOG','C':'CNRS','I':'R2YIQ'}
def rid(k):return '%s-%04d'%(X[k[0]],int(k[1:]))
skip={rid(k)for k in ['V1','I25','L94']}
checks=[];targets=[];ok='吻合';lim='限定';dif='差异';unk='未决'
def note(keys,test,msg,source,res=ok):
    for k in keys.split():
        rk=rid(k);assert rk in master and rk not in skip
        checks.append((rk,test,res,msg,source))
dis=Cs(CS_ARCH_ARM64,CS_MODE_ARM);dis.skipdata=True
def code(a,b):return list(dis.disasm_lite(D[a:b],a))
def ins(o):return ' '.join(code(o,o+4)[0][2:])
def add(key,o,topic):
    assert rid(key) in master and o%4==0 and not ins(o).startswith('udf');targets.append([rid(key),'app',hx(o),topic])
lt=load(data/'86-ltm-curve/lc.csv');cn=load(data/'71-cnr-setter/cnrs.csv');iq=load(data/'50-r2y-iq/iq.csv')
for i,r in enumerate(lt,1):
    if r['item'].startswith('W.fn_'):add('L'+str(i),int(r['item'][5:],16),'LTM '+r['notes'].split('offsets: ')[-1][:40])
bl=[(o,int(r[1:],16))for o,n,m,r in code(0x81cf10,0x81d174)if m=='bl' and r!='#0x98b440'];assert len(bl)==14
for i,(o,t)in enumerate(bl,8):add('I'+str(i),t,iq[i-1]['item'])
for k,o,topic in [('I7',0x81cf10,'IQ下发'),('I23',0x820930,'IQ构建'),('I6',0xa69790,'IQ名称分发'),('I28',0x81ea20,'增益键'),('I29',0x82c9b0,'插值'),('S183',0x10a8020,'DRC字段'),('S193',0x49a2e0,'帧参数写点'),('C11',0x801c10,'CNR字段生成'),('C107',0x1072ef0,'序列化候选'),('L75',0xa3d3f0,'LTM表来源'),('L80',0x8052dc,'BLD与CG参数'),('L83',0x805b14,'EEP字段代码点'),('L92',0x1078090,'KNE与使能位'),('V93',0x7f76a0,'3DNR主构建'),('V93',0x7faba0,'3DNR次构建VA回算'),('V37',0x81d6f0,'gamma写者'),('V38',0x991790,'gamma选择器'),('V33',0x9911d0,'TC构建'),('V26',0x992888,'VLOG判别代码点'),('V102',0x812624,'WNR判断代码点')]:add(k,o,topic)
save('targets','rid module offset topic',targets)
# 打印索引只供定位。逐笔重读镜像里的名称指针和物理地址槽。
names=defaultdict(list);rows=[]
for z in load(out.parent/'03_ISP/calls.csv'):
    a=int(z['pa'],16)
    if not(0x16400000<=a<0x1640a000 or 0x16300000<=a<0x16400000):continue
    o=int(z['name_slot'],16);p=int(z['pa_slot'],16);name=asc(Q(o)-B)
    assert name==z['name'] and Q(p)==a
    names[a].append(name);rows.append([hx(a),name,hx(o),hx(p),z['print_file']])
save('reg','pa name name_slot addr_slot site',rows)
def fields(a):return [n.split('.')[-1] for n in names.get(a,[])]
for i in range(1,180):
    k='S'+str(i);r=master[rid(k)];a=int(r['register'],16);n=r['meaning'].split('：')[0]
    vals=[fields(a),fields(a+0x80000)];good=all(n in v for v in vals)
    note(k,'原始地址槽、名称指针及双管线',f'{n} 对照 {hx(a)}={seq(vals[0])}、{hx(a+0x80000)}={seq(vals[1])}',app+'，见 reg.csv 的 name_slot / addr_slot',ok if good else dif)
print('窗口',[(hex(x),fields(x))for x in range(0x16302ec0,0x16303458,4)if fields(x)and x not in {int(master[rid('S'+str(i))]['register'],16)for i in range(1,180)}]);print('sharp差异',sum(r[2]==dif for r in checks))
bits=[];writes=[]
for o,_,m,r in code(0x10a8000,0x10b2800):
    if m in ['bfxil','bfi','ubfx','ubfiz']:bits.append((hx(o),m,r))
    if m.startswith('str') and '#' in r:
        z=re.search('#(0x[0-9a-f]+)',r)
        if z and 0x2ec0<=int(z[1],16)<=0x3454:writes.append([hx(o),m,r,seq(fields(0x16300000+int(z[1],16)))])
save('fields','file op operands',bits);save('stores','file op operands matched_if_r2y',writes)
def points(keys,sites,msg,res=lim):
    note(keys,'A64 定点反汇编',msg+'。'+seq(hx(o)+' '+ins(o)for o in sites),src(*sites),res)
points('S180',[0x10a8ea4],f'基址槽 {hx(Q(0x10a8fb0))}，管线差0x80000',ok)
points('S181 S193 I36 I43',[0x49a31c,0x49a324,0x49a328,0x49a394,0x49a3a4],'配置+248 写+2EBC，+24A 写+2EC0。x21+648 的实际基址需运行证据')
points('S182 S186 I7 I22',[0x81cf2c,0x81d154],'81CF10 内扣除错误日志有14条直接BL，非13条。未见DRC入口。不能由错误日志blr认定全部setter间接调用',dif)
points('S183 I47',[0x10a8038,0x10a8048,0x10a8050,0x10a8060,0x10a8068],'DRC bit0、10+9、10+10',ok)
points('S184 I44',[0x10a8a68,0x10a8a78,0x10a8a80],'EGSM 使能、12位和7位字段')
points('S185 S187',[0x10a8eb4,0x10a8f2c],f'0x10A8FB8 字面量 {hx(Q(0x10a8fb8))}，EGHWCTL 为逐管线数据，非固定增益')
points('S188',[0x10aa3bc,0x10aa3cc,0x10aa3ec],'EGDT 身份及字段位置')
points('S189 S203',[0x10aa8f8,0x10aa8fc,0x10aa908,0x10aa910,0x10aa914],'3218 实为10位。321C 才是两组13位',dif)
points('S190',[0x10af928,0x10af950,0x10af964],'控制字为5个1位加1个2位，末字段落28..29',dif)
points('S191 I46',[0x81cf2c,0x10aabf4],'CLPF 的直接调用与寄存器写点')
points('S192 S194 S195',[0x811b6c,0x49b80c,0x49b810,0x49a3ac],'同立即偏移存在，不能单凭位移认定每处基址都是 R2Y')
for i,patterns in [(196,['HighEdge','MediumEdge','LowEdge']),(197,['r2y_ctrl_clpf','IM_R2Y_Ctrl_Color_NR']),(198,['SkinGet','SkinLpf']),(199,['IO_IPU','IM_IPU','dump_IPU_']),(202,['ce_imgpipe_r2y_prepare_iq_default','ce_imgpipe_r2y_set_iq'])]:
    note('S'+str(i),'原始名称串计数',seq(s+'='+str(D.count(s.encode()))for s in patterns)+'。名称不能代替数值来源',app,lim)
note('S200 S204','核对控制区及输入','R2Y +2EC0 与 LTM 独立。仅验打包指令，未证明风格至锐度静态表一一对应',src(0x10a8020,0x10a8fd0),unk)
chain=[]
for i,(o,t) in enumerate(bl,8):
    r=iq[i-1];block=int(r['item'].split('_')[2],16);assert hx(t)in r['address_or_value']
    chain.append([i,hx(block),hx(o),hx(t),hx(t+B)])
    note('I'+str(i),'解 BL 有符号位移与相邻实参',f'IQ+{hx(block)}，{hx(o)}→{hx(t)}，VA {hx(t+B)}。核调用与子块，位域另见 fields.csv',src(o,t))
save('iq_calls','index block bl_file target_file target_va',chain)
note('I1 I2 I4 I5','文字与引用槽',f'{asc(0x20f15b0)}、{asc(0x20f15d8)}，两指针 {hx(Q(0xa71870))}、{hx(Q(0xa717c0))}，扣0x11CA36000回到字符串',src(0xa71870,0xa717c0))
points('I6 I23',[0xa69790,0x820930],'核前导及栈帧，名字不能直接赋给函数')
points('I24',[0x8284c4,0x828598],'两个 BL 都指向 81CF10',ok)
points('I26 I37 I42 V45',[0x823f6c,0x824210,0x824278,0x824740,0x825bb0,0x8267f4],'六个风格读点，单凭读点不能排除全局其它风格依赖')
points('I28',[0x81ea28],'增益输入为带符号半字，ISO换算独立判断')
points('I41',[0x8246b0,0x8246c4,0x8246c8],'0x800 B 复制参数及调用者')
points('I45',[0x10a8908,0x10a8910],'NRCTL 字段和相邻写点')
note('I40','全局配置槽',hx(Q(0x8208b0))+'，不能由基址断言所有偏移为同一字段',src(0x8208b0),lim)
g=[]
for i,(p,n)in enumerate([(0x1e90c88,5),(0x1e90d48,7),(0x1e90cd8,7)]):
    seg=[]
    for j in range(n):
        ko,vo=[x-ep for x in U(p+16*j,'QQ')];v=U(vo,'11H',E);seg.append((ko,vo,H(ko),v));g.append(['ABC'[i],j,hx(ko),H(ko),hx(vo),seq(v)])
    note('I'+str(29+i),'逐个解增益与值双指针',f'{n} 对，键 '+seq(s[2]for s in seg)+f'，值从 {hx(seg[0][1])} 至 {hx(seg[-1][1])}',src(p)+' + '+eep)
save('gain','group idx key_off key value_off values',g)
note('I27 I35 V43 V44','描述符到增益表','核到三表19对指针。标志与 ctx[9] 的等价性及49表映射未证',src(0x1e90c88,0x1e90cd8,0x1e90d48),lim)
note('I33 I34','EEP 的 11 半字值块',f'A有{len(set(r[-1]for r in g[:5]))}组不同值，B/C有{len(set(r[-1]for r in g[5:]))}组。A首 {g[0][-1]}，B首 {g[5][-1]}',ee(0x13820)+' + '+ee(0x149c0))
gain41=[U(0x12f40+34*j,'17H',E) for j in range(41)];save('gain41','idx file values',[[j,hx(0x12f40+34*j),seq(v)]for j,v in enumerate(gain41)])
note('I32','以34B步长读41项','前两项 '+seq(gain41[:2])+'。步长可复算，未证全部逻辑边界',ee(0x12f40),lim)
note('I39','6个指针槽',seq(hx(Q(0x827a48+i*8)-B)for i in range(6))+'，模式归属未证',src(0x827a48),lim)

note('C1 L1','组件长度和指纹',str(len(D))+' B sha16='+sha(D),app)
# LTM 各项从历史所列代码点取实际 STR 操作数，保留未确定的基址。
ltops=[]
for i in range(8,70):
    r=lt[i-1];o=int(r['item'][5:],16);sites=[int(x,16) for x in re.findall('0x[0-9A-F]+',r['evidence'])]
    assert o+B==int(r['address_or_value'].split()[-1],16)
    words=[ins(p)for p in sites];assert all(x.startswith('st')for x in words),(i,words)
    offs=[int(x,16)for x in re.findall('@0x([0-9A-Fa-f]+)',r['notes'])]
    obs=[int(m[1],0) for x in words if (m:=re.search('#(0x[0-9a-f]+|[0-9]+)',x))]
    for j,v in zip(sites,words):ltops.append([rid('L'+str(i)),hx(o),hx(j),v])
    note('L'+str(i),'VA 重算并逐条解原列写点',f'{hx(o)} 对应 {hx(B+o)}，{len(words)}处 store，立即位移 '+seq(hx(k)for k in obs)+'。只核所列写点',src(*sites),lim if '?' in r['notes'] or set(offs)!=set(obs) else ok)
save('ltm_ops','rid fn site instruction',ltops)
note('L2 L3 V12','取两个字面量及管线步长',f'{hx(Q(0x10786a8))} 与 {hx(Q(0x107aef0))}，步长分别0x2000/0x10000。不能单凭地址差证明硬件别名',src(0x10786a8,0x107aef0),lim)
note('L4','RTOS 地址换算',f'{len(R)} B，0x135860→0x10FA5B860，0x135230→0x10FA5B230',rt)
note('L5','A64 窗口宽度',f'0x1078000..0x107F000 共 {len(code(0x1078000,0x107f000))} 个4B位置，含数据，不将全区称为有效指令',src(0x1078000),lim)
points('L6',[0x1078588,0x1078594,0x107859c],'以 pipe<<13 加基址')
points('L7 L91',[0x107af30,0x107af34,0x107af3c],'存在分支，bank 对应物理管线归属未证',unk)
points('L70 L73 L76 L92',[0x107af68,0x107af6c,0x107b1d8,0x107b1dc],'LSRAMEN 位12和13，不能单推最终使能时机')
points('L71 L74',[0x107af94,0x107b0b8,0x107b108,0x107b120,0x107b378,0x107b390,0x107b324,0x107b200],'两组四槽，相邻0x400')
points('L72 L77 L88',[0x107afb8,0x107afbc,0x107afc4,0x107b0e4],'257×2=514 B，存在半字复制分支，不外推其它曲线')
points('L75',[0xa3e394,0xa3e648,0xa3e740,0xa3e434,0xa3e5f0,0xa3e714],'三个 de-knee 及三个 knee 调用点')
points('L78 L79 L80 L89 L90 L93',[0x8053e0,0x8053f4,0x107a3c8,0x107a93c],'BLD、CG 分别有6与4个双半字段寄存器。7/4 节点如何转换仍未明')
curves=[]
for j,(o,n,w)in enumerate([(0x135230,257,'H'),(0x135860,257,'H'),(0x135440,257,'H'),(0x135650,257,'H'),(0x135a90,512,'I'),(0x136ab0,512,'H'),(0x136ec0,512,'H')]):
    vals=U(o,f'{n}{w}',R);curves.append([hx(o),n,w,seq(vals)]);note('V'+str(min(j+14,19)),'逐节点解曲线',f'{n}×{w}，首末 {vals[0]}/{vals[-1]}，单调非降={tuple(sorted(vals))==vals}',rt+'@'+hx(o))
assert R[0x135a90:0x135a90+0x804]==R[0x1362a0:0x1362a0+0x804]
note('V18','核对相同区间','0x804 B 实际容纳513个u32，第512个68112，后接68160，512和513的口径须区分',rt+'@0x135A90',lim)
save('curves','file count fmt nodes',curves)
for k,o,n in [('L81 V21',0x17d30,7),('L82 V22',0x17d22,4)]:
    v=U(o,f'{n}H',E);note(k,'节点逐值和完整序列计数',seq(v)+'，EEP 出现'+str(E.count(E[o:o+2*n]))+'份',ee(o))
note('L84 L85','原始序列和 u32 偏移搜索',seq(f'{hx(o)} app/rtos序列={D.count(E[o:o+n])}/{R.count(E[o:o+n])}，app偏移字面量={D.count(struct.pack("<I",o))}'for o,n in [(0x17d22,8),(0x17d30,14)])+'。未覆盖间接索引',app+' + '+rt,lim)
points('L83',[0x805b1c,0x805b20,0x805b24],f'0x17D7A 静态 {H(0x17d7a)}')
points('L86 V13',[0x1078978,0x1078980],'KNE 32位装不下7个半字，名称需另核')
note('V20','RCG 32 项','节点 '+seq(U(0x1e8f8a0,'32H')),src(0x1e8f8a0))

# CNR 各组按打印名称与原始地址槽分开统计。
cg=defaultdict(list)
for a,vs in names.items():
    for n in vs:
        if n.startswith('IO_CNR.'):cg[n.split('.')[1]].append((a,n.split('.')[-1]))
for j,groups in enumerate([['OTF_REG'],[f'OFL_REG[{x}]'for x in range(4)],['OTF_CSPR']]+[[f'OFL_CSPR[{i}]']for i in range(4)],41):
    note('C'+str(j),'逐条回读名称及地址槽',seq(f'{k} {len(cg[k])}笔，最小地址{hx(min(cg[k])[0])}'for k in groups),app+'，reg.csv',dif if j in [42,43,44]else ok)
note('C40 C48 C111 V74','按名称划组重计','CNR 共2199笔，CSPR共2100，OTF及OFL0..3均420。REG共有99笔。OFL步长0x1000',app+'，reg.csv',dif)
for j in list(range(49,79))+[82,83]:
    a,n=cn[j-1]['address_or_value'].split()[:2];actual=names[int(a,16)]
    note('C'+str(j),'指定物理地址回溯名称槽',a+'→'+seq(actual),app+'，reg.csv',ok if n in actual else dif)
for keys,a in [('C79',0x16406028),('C80',0x16405028),('C81',0x16405108),('V107',0x16405d00),('V75',0x16407028),('V76',0x16407108)]:
    note(keys,'原始地址槽回溯',seq(hx(x)+'='+seq(fields(x))for x in range(a,a+32,4))+'。OTF 与 OFL 各有实例',app+'，reg.csv',dif if keys in ['C79','V107']else lim)
note('C110','YSPREN','0x16405D00 确实存在 OTF_CSPR.YSPREN',app+'，reg.csv')
points('C11 V69',[0x801c10,0x801c30,0x801d08],'复核函数入口、模式、标志偏移')
points('C12',[0x803c24],'尾跳到0x801C10')
rr=code(0x801c10,0x802af8);ss=[(hx(o),m,r)for o,n,m,r in rr if m.startswith('st')and ('[x19' in r or '[x21' in r)]
save('cnr_stores','site op operands',ss)
note('C14','按目标基寄存器统计',f'0x801C10..0x802AF8 目标为x19/x21的存储共{len(ss)}条，单独核算不含sp',src(0x801c10),lim)
for j in range(15,40):
    sites=[int(o,16) for o in re.findall('0x80[0-9A-Fa-f]{4}',cn[j-1]['evidence'])];assert sites
    if 19<=j<=28:
        o=sites[0];s=ins(o);disp=int(re.search('#(0x[0-9a-f]+)',s)[1],16);v=0x16000+disp
        points('C'+str(j),[o,o+4],f'基址在0x801CCC另加0x16000。实际静态偏移 {hx(v)} 值{H(v)}，旧行只列指令内位移',dif)
    else:points('C'+str(j),sites,'核实指令及输入输出，未把结构偏移解释成寄存器')
points('C107',[0x1072ef0,0x107379c],'只能定位参数块候选，尚无 CNR 对应证明',unk)
points('C108',[0x10a88f8,0x10a8908],'字面量='+hx(Q(0x10a89f0)))
note('C106','RTOS 名称串',seq(n+'='+str(R.count(n.encode()))for n in ['CNROFL0','CNROFL1','CNROFL2','CNROFL3','CNROTF','CNRFC0P']),rt,lim)
note('L87','交叉核对两组载入循环','两处均有逐半字访问分支，0x804 为控制偏移，未由此否定其它写入方式',src(0x107af00,0x107b170),lim)
vlog=[];main=[];modes=[];switch=[]
for base in [0xc800,0xd800]:
    a=[U(base+142*i,'71H',E)for i in range(7)];main.append(a)
    b=[[U(base+994+(7*j+i)*44,'22H',E) for i in range(7)]for j in range(9)];modes.append(b)
    sw=[U(base+0xf20+i*22,'11H',E) for i in range(9)];switch.append(sw)
    for typ,block in [('main',a),('mode',sum(b,[])),('switch',sw),('fixed',[U(base+0xeb6,'52H',E)])]:
        for i,v in enumerate(block):vlog.append([hx(base),typ,i,seq(v)])
    note('C84 V48' if base==0xd800 else'C85','EEP 窗口哈希','4096 B sha16='+sha(E[base:base+4096]),ee(base))
save('cnr','window kind index words',vlog)
note('C86 C87 C88 V49','分段逐字节核算','7×142+63×44+104+2+9×22+26=4096，首模式DBE2，固定段E6B6，k在E71E',ee(0xd800))
note('V50','七主键',seq(x[0]for x in main[1]),ee(0xd800))
for j,(a,b) in enumerate([(1,5),(5,9),(9,11),(11,18),(18,25),(25,32),(32,36),(36,40),(40,42),(42,63),(63,71)],51):
    v={r[a:b]for r in main[1]};note('V'+str(j),'七个节点逐列读取',f'半字[{a}..{b-1}] 共{len(v)}种 '+seq(v),ee(0xd800+2*a))
note('C89 C90 V62 V63','全部63行按模式归类','t3/t5 两组色度列'+seq(modes[1][3][0][5:9])+' 与 '+seq(modes[1][5][0][15:19])+'。t8 键 '+seq(r[0]for r in modes[1][8]),ee(0xdbe2))
fix=U(0xe6b6,'52H',E)
note('C91 V64 V65','完整52个固定半字',seq(fix),ee(0xe6b6))
note('V149 C100','第24..43项',seq(fix[24:44])+'。用途未定',ee(0xe6e6),unk)
note('C92 C97 V66 V67 V120','读 k 并做定点取整','普通/V-Log='+seq([H(0xd71e),H(0xe71e)])+'。V-Log H='+seq(min(1023,(x*H(0xe71e)+512)//1024)for x in main[1][0][1:5]+main[1][0][32:36])+'，无现场寄存器证据',ee(0xe71e),lim)
note('C93 V68','九个控制序列比较','不同序列 '+seq(set(switch[1])),ee(0xe720))
note('C98 V121','比对九组控制值','普通与V-Log变化的序号和列 '+seq((j,i) for j in range(9)for i in range(11) if switch[0][j][i]!=switch[1][j][i])+'，LCEN字段名需另证',ee(0xd720),lim)
note('C94','填充检查',f'26B中非零字节{sum(map(bool,E[0xe7e6:0xe800]))}',ee(0xe7e6))
note('C95 C96 C99 C101 C102 V78 V137 V138','参数和名称关联','固定段、模式段可解，末项集合 '+seq(sorted({r[-1]for m in modes[1]for r in m}))+'。五个CSPR均有阈值名称，不能据此分配风格通道',ee(0xd800)+' + '+app,unk)
note('V71','舍去键逐行比较','主表不同载荷数='+str(len({r[1:]for r in main[1]}))+'，各模式表='+seq(len({r[1:]for r in m})for m in modes[1]),ee(0xd800))
for k,a,b in [('V72 V117',1,5),('V118',32,36),('V119',9,11)]:
    note(k,'普通与 V-Log 原始阈值','普通按键 '+seq((r[0],r[a:b])for r in main[0])+'，V-Log首组'+seq(main[1][0][a:b])+'，未插值推断实际 ISO',ee(0xc800)+' + '+ee(0xd800),lim)
note('V122','取固定段[44:49]','普通'+seq(U(0xd70e,'5H',E))+'，V-Log'+seq(fix[44:49]),ee(0xe70e))
note('V70','增益描述符查表',seq((hx(o),hx(Q(o)-ep),hx(Q(o+8)-ep))for o in [0x1e8f368,0x1e8f3d8,0x1e8f448,0x1e8f758]),src(0x1e8f368))
note('V77','CSPR 通道号核对','0x16406C00 与 0x16406C80 为通道0，另列+0x70xx属于通道1，原行混列',app+'，reg.csv',dif)
note('C109','检查调用参数','OFL_CSPR[0] 420条名称由打印参数定位。不能据此证明寄存器写入',app+'，reg.csv',lim)
note('C103 C104 C112','判断基址证据范围','0x801C10 的结构写入无由外推至实际 MMIO，若调用者传入基址，立即数检索无法排除',src(0x801c10),unk)
note('C105','扫描RTOS对齐32位值',seq(hx(v)for v, in struct.iter_unpack('<I',R)if 0x16400000<=v<0x16410000),rt,lim)
style=[]
for j in range(20):
    o=0x1d13800+j*0x424;style.append([j,hx(o),*map(seq,[U(o+2,'9h'),U(o+20,'9h'),U(o+38,'3h'),U(o+44,'3h'),U(o+1024,'9h'),U(o+1042,'9h')]),U(o)[0],U(o+1022)[0]])
save('styles','idx file A B offA offB cc2A cc2B dp dp2',style)
note('S201 V25 V144','20×0x424 记录比对','记录7、15的已列静态字段相同='+str(style[7][2:]==style[15][2:])+'，枚举到记录的运行映射未证',src(0x1d13800),lim)
for k,i in [('V27',2),('V28 V127',3),('V29',4),('V30',5),('V31 V128',6),('V32',8)]:
    note(k,'20个风格逐项复读',f'记录7={style[7][i]}，15={style[15][i]}，不同取值数={len(set(r[i]for r in style))}，同7的序号='+seq(r[0]for r in style if r[i]==style[7][i]),src(0x1d13800),dif if i in [3,5]else ok)
note('I48','风格字符串','所列位置首串='+asc(0x2268f68)+'，不能据此直接采用 STD 开头的枚举顺序',src(0x2268f68),lim)
note('V35 V130','逐一查36指针','id7 三平面偏移 '+seq(hx(Q(0x827bd0+8*j)-B)for j in (21,22,23)),src(0x827bd0))
note('V36 V129','125条gamma最大值分组','rec109 sha16='+sha(D[0x1d12a30:0x1d12b00])+'，Ymax '+str(Counter(max(U(0x1d0d1a0+208*i+110,'49H'))for i in range(125))),src(0x1d12a30))
note('V38','18个u32',seq(U(0x1d0b5d0,'18I')),src(0x1d0b5d0))
for k,a,b in [('V24 V39',0x2ec0,0x2ecc),('V40',0x2f00,0x2f20),('V41',0x2f40,0x32b0),('V42',0x3300,0x3458),('V33',0x2100,0x2104),('V37',0x2220,0x2224)]:
    note(k,'原始打印名称核实',f'R2Y +{hx(a)} 至 +{hx(b)} 前有 {sum(bool(fields(0x16300000+x))for x in range(a,b,4))} 个命名位置，不复核动态值',app+'，reg.csv',lim)
note('V46','EEP u16',f'0x144AC={H(0x144ac)}，未复核实时混合值',ee(0x144ac),lim)
points('V26',[0x992888,0x992894,0x9928a0],'风格标志比较点')
points('V47',[0x801c30],'核 CNR 模式读取，未映射菜单')
dn=[U(0xfd60+j*50,'25H',E) for j in range(70)];normal=[U(0xeb40+j*58,'29H',E)for j in range(70)]
wn=[U(0x11ce2+j*32,'16H',E)for j in range(70)]
save('noise','kind index key data',[[k,i,r[0],seq(r[1:])]for k,w in [('vlog',dn),('normal',normal),('wnr',wn)]for i,r in enumerate(w)])
note('V79 V82 V94','逐表起始地址',seq(hx(0xfd60+j*350) for j in range(10))+'，每记录50 B，普通58 B。未证菜单名称',ee(0xfd60),lim)
note('V80','FMDEN','u16='+str(H(0x10b0c)),ee(0x10b0c))
note('V81','10组键序列',str(Counter(tuple(r[0] for r in dn[j:j+7])for j in range(0,70,7))),ee(0xfd60))
for k,a,b in [('V83',0,1),('V84',1,4),('V85',6,7),('V86 V123',7,8),('V87 V124',8,12),('V88',12,16),('V89 V125',16,20),('V90 V126',20,24)]:
    note(k,'70个节点去键分列',f'hw[{a}:{b}] 取值 '+str(Counter(r[a+1:b+1]for r in dn))+'，普通首组次项 '+seq(normal[1][a+5:b+5]),ee(0xfd60),lim)
note('V95','对照普通前七节点',seq((r[0],r[12],r[21:25],r[25:])for r in normal[:7]),ee(0xeb40),lim)
note('V93','文件和VA互算','VA 0x11D230BA0 对应 file 0x7FABA0，非所列0x7F7BA0',src(0x7faba0),dif)
note('V98 V102','70条 WNR 数据复核','hw12/13='+str(Counter(r[13:15]for r in wn))+'，每组首行前十二项和 '+seq(sum(r[1:13])for r in wn[::7]),ee(0x11ce2),lim)
note('V99','十组键序列',str(Counter(U(0x127a0+i*14,'7H',E)for i in range(10))),ee(0x127a0))
note('V100 V103','每隔46 B读 +42',seq(hx(H(0x12856+j*46))for j in range(10)),ee(0x1282c),lim)
note('V101','全局半字',seq(hx(H(o))for o in [0x13e68,0x13e92]),ee(0x13e68))
note('V105 V106 V133','YSPR 表与两个使能字','键 '+seq(H(0x12ba0+14*j)for j in range(7))+'，非零载荷数 '+str(sum(bool(v)for j in range(7)for v in U(0x12ba2+14*j,'6H',E)))+'，使能 '+seq(H(o)for o in (0x12c02,0x12c1e)),ee(0x12ba0),lim)
def finish():
    assert all(all(r)for r in checks)
    save('rid','rid test result detail source',sorted(checks));print(len(checks),Counter(x[2]for x in checks))
    for k in X.values():
        left=sorted(x for x in master if x.startswith(k+'-') and x not in skip and x not in {z[0]for z in checks});print(k,len(left),seq(int(x.split('-')[1]) for x in left)[:140])
finish()
