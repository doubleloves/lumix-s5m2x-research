"""Offline, read-only inputs. Run with .venv-mac/bin/python -B review.py."""
import csv, json, struct, re, hashlib
from collections import Counter, defaultdict
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[3]
M='analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
R='work/unpacked/rtos/rtos.bin'
A='work/compress_pr_app.bin'
T='work/rtosdump/tcb_pool.bin'
D='work/unpacked/dtb/devicetree.dtb'
L='work/sdlogic/upd_v27_plain/01_loader1.bin'
P='work/sdlogic/upd_v27_plain/05_program.bin'
S='work/smuparse/smu_state.json'
G='research/oss/S5M2X/linux/linux-4.19.124/'
C=G+'drivers/clk/clk-milbeaut.c'
J='work/realread/20261208/'
V=0x10f926000
U=0x11ca36000
Y=0x81ff800
O=0x300000000
md=Cs(CS_ARCH_ARM64,CS_MODE_ARM)
inputs={}
def rd(p):
    b=(ROOT/p).read_bytes()
    inputs[p]=(len(b),hashlib.sha256(b).hexdigest()[:12])
    return b
def rows(p):
    rd(p)
    with (ROOT/p).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(file,header,data):
    with (OUT/file).open('w',encoding='utf-8',newline='') as f:
        wr=csv.writer(f,lineterminator='\n');wr.writerow(header.split(','));wr.writerows(data)
def unpack(b,f,fmt):return struct.unpack_from('<'+fmt,b,f)
def q(b,f):return unpack(b,f,'Q')[0]
def w(b,f):return unpack(b,f,'I')[0]
def i32(b,f):return unpack(b,f,'i')[0]
def txt(b,f,n=8):return b[f:f+n].split(b'\0',1)[0].decode('ascii',errors='replace')
def num(s):return int(s,0) if s else None
def he(x):return f'0x{x:X}'
def dis(b,f,n,base=0):return {v.address-base:(v.mnemonic+' '+v.op_str).strip() for v in md.disasm(b[f:f+n],base+f)}
def k(p,i):return f'{p}-{i:04}'
def hw(i):return k('HW',i)
def sw(i):return k('SW',i)
def clk(i):return k('CLK',i)
def h2(i):return k('HW2',i)
master={x['rid']:x for x in rows(M) if x['workflow'] in ['WF03','WF04','WF14']}
assert len(master)==3897
out={}
def add(rid,test,res,detail,src):
    assert rid in master and rid not in out and res in ('吻合','限定','差异','未决'),rid
    out[rid]=[rid,test,res,detail,src]
def check(rid,test,ok,detail,src,bound=False):add(rid,test,'差异' if not ok else '限定' if bound else '吻合',detail,src)
r,a,t,d,l,p=map(rd,[R,A,T,D,L,P])
assert len(t)==508*336 and p[512:512+len(r)]==r
# The create loop uses X22 (template), X24 (override), not the old entry-PC origin.
assert q(r,0x12410)==V+0xa9af0 and q(r,0x12418)==V+0x12e148
code=dis(r,0x122f4,0x90)
for f,key in [(0x1231c,'x24, x24, #0x10'),(0x12320,'[x22, #0x58]'),(0x12328,'[x22, #-8]'),(0x12330,'x22, x22, #0x68'),(0x12344,'#0x58'),(0x12360,'w0, [x24]'),(0x12364,'[sp, #0x70]'),(0x12368,'[x24, #8]'),(0x1236c,'[sp, #0xa0]')]:assert key in code[f]
tcbs={}
for j in range(508):
    f=j*336;tid=w(t,f+16)&0xffffff
    assert tid==3+j
    tcbs[tid]=(txt(t,f+320),q(t,f+40),t[f+64],w(t,f+56),w(t,f+328))
assert Counter(v[4] for v in tcbs.values())=={1:242,2:141,4:120,7:5}
assert sum(bool(re.fullmatch('TSK[0-9]{4}',v[0])) for v in tcbs.values())==310
tr=[]; names=[];bad=[]
for j in range(127):
    f=0xa9ae0+104*j;g=0x12e148+j*16
    idx=w(r,f);nameptr=q(r,f+8)-V;attr=w(r,f+24);pc=q(r,f+32);pri=w(r,f+40);stack=w(r,f+48);name=txt(r,f+96)
    ovr,aff=unpack(r,g,'QQ');old=i32(r,f+104);oldptr=q(r,f+112)-V
    tid=j+3;tn,tp,pr,sz,mask=tcbs[tid]
    assert (tn,tp,pr,sz,mask)==(name,pc,ovr-1,stack+8192,aff) and U<=pc<U+len(a)
    assert txt(r,oldptr)!=name
    if txt(r,nameptr)!=name:bad.append(j)
    names.append(name)
    tr.append((j,he(f),he(f+32),name,txt(r,nameptr),he(nameptr),idx,old,he(attr),he(pc),he(pc-U),pri,ovr,aff,stack,tid,pr,sz,mask))
    rid=k('TASKMAP',j+1);m=master[rid]['meaning']
    assert name in m and he(pc).lower() in m.lower() and f'pri(创建)={pri}' in m and he(stack).lower() in m.lower()
    detail=f'{name} 索引={idx}，原TID列={old}取了下一项。模板pri={pri}，覆盖={ovr}，实采TID={tid} pri低字节={pr} mask={aff}，栈{stack}→{sz} B。入口={he(pc)}'
    add(rid,'模板/覆盖表/TCB', '差异',detail, f'{R} {he(f)}+{he(g)} | {T} {he(j*336)}')
    rid=k('ROSTER',557+j);m=master[rid]['meaning'];assert name in m and he(oldptr+V).lower() in m.lower()
    add(rid,'名字指针与索引归属','差异',f'{name} 旧指针落在下一项，实际指针→file {he(nameptr)} ({txt(r,nameptr)})。本项索引={idx}，下项={old}，TCB TID={tid}',f'{R} {he(f)} / 0x12320..0x12334 | {T}')
assert bad==[29,30] and sum(x[14] for x in tr)==1047552
save('tasks.csv','index,record_file,entry_field_file,name,pool_name,pool_file,object_index,next_index_old_tid,attr,entry_va,app_file,template_pri,create_pri,create_affinity,template_bytes,tcb_tid,tcb_pri_low,tcb_bytes,tcb_affinity',tr)
for j in range(1,354):
    rid=sw(j);row=master[rid];tid,pri=map(int,re.fullmatch(r'TID=(\d+) pri=(\d+)',row['value']).groups());name,pc,pr,sz,aff=tcbs[tid]
    assert row['meaning'].startswith('任务 '+name+'：') and pc==num(row['va']) and pr==pri
    anon=j>=199
    if anon:assert int(row['meaning'].split('子系统 ')[1])==tid+155 and tcbs[tid+155][0].startswith('TSK')
    check(rid,'实采任务名/入口/优先级',not anon,f'{name} TID={tid} PC={he(pc)} pri低字节={pr} mask={aff} 栈={sz} B'+(f'。子系统列实为另一任务TID={tid+155} {tcbs[tid+155][0]}，主表缺其独立行' if anon else ''),f'{T} {he((tid-3)*336)}')
for rid,res,detail in [(sw(354),'差异','508×336 B 文件覆盖 TID3..510。此基址不含 TID1/2'),(sw(359),'吻合','IPCUS、IPCUR 各24个，模板60、覆盖48、实采低字节47，各组同入口'),(sw(9001),'差异','127条含 KEY，首索引 file 0xA9AE0，首模板 0xA9AF0，首入口字段 0xA9B00。−1 位于 KEY 之后的 0xACE78'),(sw(9002),'限定','127/127 入口在 app 范围，KEY 也有入口。其余381个应用 TCB 不由此表覆盖'),(sw(9005),'差异','全127项模板栈合计1,047,552 B。KEY 有实采 TID129，栈1024→9216 B。前126项合计1,046,528 B'),(sw(9006),'差异',f'模板+8 attr 分布 {dict(Counter(he(x[8] if isinstance(x[8],int) else num(x[8])) for x in tr))}。0x21041 属IDLE0/1，末尾0落在终止记录'),(sw(9009),'差异','索引2..125、133..135，TCB TID3..129。−1为下条终止索引'),(sw(9010),'差异',f'BSS止于 {he(q(r,0x1e8))}，应用TCB起点0x117D7D2B0在其后 {0x117d7d2b0-q(r,0x1e8)} B'),(sw(9045),'限定','实采508槽。TSK#### 310，命名198。此快照不含TID1/2')]:add(rid,'任务边界与TCB',res,detail,R+' 0x122F4..0x12418 | '+T)
for n,j in [(9003,0),(9004,1),(9007,76),(9008,100)]:
    v=tr[j]; add(sw(n),'任务字段与入口','限定',f'{v[3]} 入口{v[9]} 模板pri={v[11]}，创建={v[12]}，TCB TID={v[15]} pri低字节={v[16]}，栈{v[14]}→{v[17]} B。原偏移是入口字段',R+' '+v[1]+' | '+T)
# Four 40-byte arrays. Each has a header index and a terminator at the next header.
ars={};arrows=[]
for typ,f,n,start,nameoff,ptr,delta in [('A1',0xa4360,106,0,28,0x123b8,8),('A2',0xa5418,53,107,32,0x123d8,0),('A3',0xa5c88,67,161,28,0x123c8,0),('A4',0xa6728,330,229,32,0x123a8,8)]:
    assert q(r,ptr)==V+f+delta and i32(r,f+n*40)==-1
    for j in range(n):
        g=f+j*40;idx=w(r,g);nxt=i32(r,g+40);cls=w(r,g+16);name=txt(r,g+nameoff);pos=start+j
        ars[pos]=(typ,j,g,idx,nxt,cls,name);arrows.append((typ,j,pos,he(g),name,he(cls),idx,nxt))
        rid=k('ROSTER',len(arrows));m=master[rid];assert f'[{typ}#{pos}]' in m['meaning'] and num(m['register'])==g+16
        s=re.search(r'(?:unit|seq)=(-?\d+)',m['meaning']);assert s and int(s[1])==nxt
        check(rid,'索引+类+名称归属',idx==nxt and m['meaning'].startswith(name+' '),f'{typ}[{j}] {name} class={he(cls)}。原列 {nxt} 是下一项索引，本项={idx}。register为类字段文件偏移 {he(g+16)}',f'{R} {he(g)} / 0x121A8..0x12298')
save('objects.csv','table,local_index,legacy_index,record_file,name,class,index,next_index',arrows)
for j in range(1,999):
    rid=k('SW2',j);x=master[rid];f=num(x['file_offset']);idx=j-1;assert f==0xa436c+idx*40
    vals=unpack(r,f,'10I');pairs=re.findall(r'f(\d+)=(\d+)',x['meaning']);assert len(pairs)==8 and all(vals[int(a1)]==int(b1) for a1,b1 in pairs) and x['value']==f'class={vals[1]}'
    assert num(x['va'])==V+f and num(x['pa'])==V+f+O
    if idx in ars:
        typ,j2,g,id2,nxt,cls,name=ars[idx];assert cls==vals[1]
        msg=f'原九整数及VA/PA可复读。{typ}[{j2}] 从{he(g)}起，名称={name}。旧窗起点晚12 B，f7={nxt}取自下一项，当前索引={id2}'
    elif idx in [106,160,228,559]:msg='数值可复读。此窗跨表尾和下表，前12 B处为终止索引−1，不计对象'
    elif f<0xace78:msg=f'按40 B读出的class={vals[1]}来自104 B任务区，不能作独立对象。相交位置B[{(f-0xa9ae0)//104}]'
    else:msg=f'原九整数可复读，class={vals[1]}。已越过A表和B表结束位置，没有同类对象证据'
    add(rid,'40 B旧窗与真实表界','差异' if f<0xace78 else '未决',msg,f'{R} {he(f)} / 0x121A8..0x12388')
for j in range(684,734):
    rid=k('ROSTER',j);row=master[rid];f=num(row['register']);name=txt(r,f+16);u0,u1=unpack(r,f,'II');m=row['meaning'];assert f'u0={hex(u0)} u1={hex(u1)}'.upper() in m.upper()
    before=txt(r,f+12,12);extended=(len(before)>len(name) and before.endswith(name) and before.isprintable())
    check(rid,'ISP 名册字段',not extended and m.startswith(name+' '),f'u0={he(u0)} u1={he(u1)} +16名={name}'+(f'，+12可读完整串 {before}' if extended else '')+'。register为文件偏移',f'{R} {he(f)}',True)
for j in range(1,210):
    rid=k('IPCU',j);x=master[rid];m=x['meaning'];typ,n=re.search(r'\[(\w+)#(\d+)\]',m).groups();n=int(n);f=num(x['register'])
    if typ=='B':
        v=tr[n];name=v[3];assert f==num(v[2]);msg=f'{name} 入口={v[9]}，模板/创建/快照={v[11]}/{v[12]}/{v[16]}，TID={v[15]}'
    else:
        g=f-16;name=txt(r,g+(28 if typ=='A1' else 32));actual=(g-(0xa4360 if typ=='A1' else 0xa6728))//40
        msg=f'{typ}[{actual}] {name} class={he(w(r,f))}，实际索引={w(r,g)}，+0x18值={i32(r,f+24)}属下一项。未据此推断IRQ或运行状态'
    check(rid,'设备名/实际记录起点',m.startswith(name+' ') and (typ=='B' or actual==n),msg+'。register为文件偏移',f'{R} {he(f)}'+(' | '+T if typ=='B' else ''),True)
# Code anchors for the separate local decompilation pass, never data addresses.
targets=[]
def target(rid,mod,f,title):
    assert rid in master and f%4==0 and 0<=f<len(r if mod=='rtos' else a)
    targets.append((rid,mod,he(f),title))
for rid,f,title in [(sw(9001),0x121a0,'任务和资源逐表创建'),(sw(9003),0x16d60,'任务创建及优先级'),(sw(9006),0x12354,'任务属性合并'),(sw(9009),0x12320,'下一任务索引'),(hw(9036),0x121a0,'A4 枚举边界'),(hw(9210),0x12260,'A2 事件名索引')]:target(rid,'rtos',f,title)
clock_entries={139:0x31d60,140:0x31e30,141:0x30ef0,142:0x30f50,143:0x2e710,144:0x1c280,145:0x16870}
for i,f in clock_entries.items():target(clk(i),'rtos',f,'时钟与邮箱 '+master[clk(i)]['register'])
for rid,offset,topic in [(k('PMU2',19),0x1d3d0,'等待换算'),(hw(2023),0x26a0c,'递减循环')]:target(rid,'rtos',offset,topic)
for rid in [hw(i) for i in range(9183,9187)]+[hw(i) for i in [9115,9116,9117,9202,9203,9206]]+[sw(i) for i in (9021,9037,9038)]:
    row=master[rid];target(rid,'rtos' if row['component']=='rtos.bin' else 'app',num(row['file_offset']),row['stage']+' '+row['value'][:30])
for j,v in enumerate(tr):target(k('TASKMAP',j+1),'app',num(v[10]),'任务职责 '+v[3])
for rid,offset,topic in [(sw(9029),0xaf2e40,'邮箱窗口'),(sw(9035),0xaf3240,'收发确认状态'),(k('PMU2',19),0x17ec,'轮询等待单位')]:target(rid,'app',offset,topic)
save('targets.csv','rid,module,offset,topic',targets)
# SVC metadata. Validate immediates and PC-relative references without executing code.
svc={};codes={}
for f in range(0,len(r),4):
    word=w(r,f)
    if word & 0xffe0001f!=0xd4000001:continue
    imm=(word>>5)&65535;svc[f]=imm
    if imm in (6,9):
        for h in range(f-4,f-24,-4):
            ins=w(r,h)
            if ins & 0xff00001f == 0x58000010:
                disp=(ins>>5)&0x7ffff
                lit=h+((disp^0x40000)-0x40000)*4
                codes[f]=w(r,lit);break
assert Counter(svc.values())=={6:86,8:52,4:4,7:3,9:1}
valid={v:f for f,v in codes.items() if v>>24==128 and (v>>16)&255<=126 and not v&255}
assert len(valid)==84 and len(codes)==87
table=unpack(r,0x342f0,'127Q')
for j in range(18,164):
    rid=k('SW4',j);x=master[rid];f=num(x['file_offset']);imm=svc[f];c=codes.get(f)
    ok=num(x['va'])==V+f and num(x['pa'])==V+f+O and (x['value']==f'#{imm}' if c is None else num(x['value'])==c)
    det=f'SVC #{imm}，VA={he(V+f)}'
    if c is not None:
        det+=f'，字面量低32位 {he(c)}'
        if c in valid:
            idx=c>>16&255;dest=table[idx];det+=f'，索引={idx} 参数字段={c>>8&255} 表值={he(dest)}'
            m=re.search('handler (0x[0-9a-fA-F_]+)',x['meaning']);ok=ok and (not m or num(m[1])==dest)
        else:det+='，不据此断言运行可达性'
    check(rid,'SVC编码/字面量',ok,det,f'{R} {he(f)} / 0x342F0',c not in valid and c is not None)
for j in range(29,112):
    rid=k('SVCNOC',j);m=master[rid]['meaning'];c=num(re.search('svc_code_(0x[0-9a-fA-F]+)',m)[1]);idx=c>>16&255
    dest=table[idx];shown=num(re.search('handler (0x[0-9a-fA-F_]+)',m)[1])
    check(rid,'服务索引与参数字段',shown==dest,f'{he(c)} 索引={he(idx)} 参数字段={c>>8&255}，表值 {he(dest)}，原列 {he(shown)}。低字节组含义按派发层区分',f'{R} {he(valid[c])} / {he(0x342f0+8*idx)}',True)
for rid in [sw(358),k('SW4',1),sw(9011),sw(9012),sw(9013),sw(9017),k('SVCNOC',1),k('SVCNOC',2)]:
    badspan=rid in [sw(9011),sw(9012),sw(9013),k('SVCNOC',1)]
    check(rid,'全镜像对齐编码统计',not badspan,f'146处 #{dict(Counter(svc.values()))}，首末{he(min(svc))}..{he(max(svc))}。87携码，84符合格式，参数字段分布 {dict(sorted(Counter((x>>8)&255 for x in valid).items()))}。命中编码不保证均已执行',R,True)
for rid in [sw(9016),sw(9044),k('SVCNOC',3)]:add(rid,'功能表几何','限定',f'间距8 B，0x342F0..0x346E8 共127个值，非零{sum(bool(x) for x in table)}。未据此确认每个API名称',R+' 0x342F0')
check(sw(9015),'边界常量',w(r,0x34cb0)==0xffff807e,he(w(r,0x34cb0)),R+' 0x34CB0')
# IRQ table and historic service sample
irq=[unpack(r,0x1866f0+j*56,'7Q') for j in range(448)]
assert q(a,0xbd03d0)==V+0x1866f0 and all((x[0]&0xffffffff)==j and x[1]==0x20001 and x[2]==U+0xbb5fb0+240*j for j,x in enumerate(irq))
assert all((w(a,0xbb5f80+i*240+8)>>5)&0xffff==i for i in range(448))
assert sum(x[0]>>32 for x in irq)==118 and sum(bool(x[6]) for x in irq)==313
save('irq.csv','index,rtos_file,skip,flags,handler_app_file,cpu_index,extra,callback_nonzero',[(j,he(0x1866f0+j*56),x[0]>>32,he(x[1]),he(x[2]-U),x[3],x[5],int(bool(x[6]))) for j,x in enumerate(irq)])
for i,msg in [(9195,'0..447连续，步长56 B，合计25,088 B'),(9196,'448/448 flags=0x20001，处理入口均位于app，位义需另核'),(9197,'高32位为1的118项，余330项，静态安装候选'),(9198,f'CPU字段分布 {dict(Counter(x[3] for x in irq))}，为索引'),(9199,f'额外字段分布 {dict(Counter(x[5] for x in irq))}，用途未定'),(9200,'313个非零回调字段，包含未安装项'),(9201,f'151号记录 file {he(0x1866f0+151*56)}，handler={he(irq[151][2])}，cpu={irq[151][3]}，callback={he(irq[151][6])}'),(9202,'448个连续索引，118个跳过标志，330个候选，运行态另核'),(9203,f'app字面量指向 {he(q(a,0xbd03d0))}，相应RTOS文件偏移0x1866F0，正文前半地址少高位'),(9204,'448/448 入口=app file 0xBB5FB0+240×i'),(9205,'file 0xBB7BA8 读出索引30。全448个立即数等于i，旧列i+1有误'),(9208,'默认表起点0x1866F0，旧偏移0x166F0漏高位。0–15 为 SGI，16–31 为 PPI'),(9215,'448×0x38 B，每项56 B')]:
    check(hw(i),'IRQ描述符及索引',i not in [9203,9205,9208],msg,R+' 0x1866F0 | '+A+' 0xBB5F80 / 0xBD03D0',i in [9196,9197,9198,9199,9202])
isr=unpack(rd(J+'mce_isr_30_53.bin'),0,'24Q');dispatch=unpack(rd(J+'irq_a98_30_53.bin'),0,'24Q')
assert tuple(x[2] for x in irq[3:16])==isr[3:16] and not any(x[6] for x in irq[3:16])
assert sum(map(bool,isr))==15 and sum(map(bool,dispatch))==16
for i,msg in [(34,'采样30..53非零15，33..45对应静态索引3..15，无法据此定名为MCE'),(35,'分发表30..53非零16，31处与ISR表零值不同，不能称一一对应'),(36,'历史单点值为0，不能单凭0排除其他时相'),(37,'完整表448条，末项索引447，旧漏末项'),(38,'高位为1有118条，旧117漏末项。余330条，回调非零313条'),(39,'索引3..15的回调均为0，槽33..45与这些入口吻合。无设备归属证明')]:
    if i==36:assert w(rd(J+'intid_max.bin'),0)==0
    check(k('RR',i),'历史IRQ/静态表交叉',i not in [35,37,38],msg,J+('intid_max.bin' if i==36 else 'mce_isr_30_53.bin / irq_a98_30_53.bin')+' | '+R+' 0x1866F0',True)
for j in range(24):assert ars[136+j][6]=='MCEIS'+str(j) and ars[136+j][3]==29+j
for i in [9209,9210,9211]:
    check(hw(i),'MCEIS名称与记录索引',i!=9210,'24条。MCEIS0..23 当前索引29..52，原+0x18读到下条30..52和终止−1。实采槽33..45仅能对应静态3..15，设备归属未决',R+' 0xA5418 / 0x12260 | '+J+'mce_isr_30_53.bin',True)
# Channels and mixed addresses
cfg=q(a,0xab69f8)-U
assert cfg==0x2169438 and all(list(a[cfg+i*4:cfg+i*4+4])==[i//8,i%8,i%8,8+i%8] for i in range(24))
add(sw(9039),'24×4 B通道表','差异',f'原偏移超出 {len(a)} B app。实际file {he(cfg)}，VA {he(U+cfg)}，24/24满足[n//8,n%8,n%8,8+n%8]',A+' 0xAB69F8 / '+he(cfg))
for rid,x in master.items():
    if rid.startswith(('IPCUC-','IPCUP-')) and '0x1_11' in x['meaning']:
        j=int(rid[-4:]);off=num(x['register']) if x['register'] else 0
        if j in (5,6):
            off-=U;vals=unpack(a,off,'4Q' if j==5 else '6Q');msg='字面量 '+','.join(map(he,vals))
        else:msg=f'基址{he(U)} + file {he(off)} = VA {he(U+off)}'
        add(rid,'VA位数与app原址','差异',msg+'。原0x1_11…多一位',A+' '+he(off)+' | '+R+' 0xAB9E0')
# Parse the raw FDT, preserving full paths, all cells and absent properties.
def fdt(buf):
    magic,total,pos,sbase,_,_,_,_,slen,plen=struct.unpack_from('>10I',buf)
    assert magic==0xd00dfeed and total<=len(buf)
    paths={};stack=[];end=pos+plen
    while pos<end:
        tag=int.from_bytes(buf[pos:pos+4],'big');pos+=4
        if tag==1:
            name=txt(buf,pos,256);pos=(pos+len(name)+4)&~3;stack.append(name)
            path='/'.join(stack) or '/';paths[path]={}
        elif tag==2:stack.pop()
        elif tag==3:
            n,off=struct.unpack_from('>II',buf,pos);pos+=8;prop=txt(buf,sbase+off,256)
            paths['/'.join(stack) or '/'][prop]=buf[pos:pos+n];pos=(pos+n+3)&~3
        elif tag==9:break
        else:assert tag==4
    return paths
dt=fdt(d);assert len(dt)==131
def cells(node,pr='reg'):
    data=dt[node].get(pr,b'');return struct.unpack('>'+str(len(data)//4)+'I',data)
def status(node):return dt[node].get('status',b'(absent)').strip(b'\0').decode()
def regtext(node):return ' '.join(map(he,cells(node)))
def only(name):
    candidates=[n for n in dt if n.split('/')[-1]==name];assert len(candidates)==1,(name,candidates);return candidates[0]
gic=G+'drivers/irqchip/irq-gic-v3.c';driver=rd(gic).decode()
assert 'fwspec->param[1] + 32' in driver and 'fwspec->param[1] + 16' in driver
def ints(node):
    ip=node
    while ip not in ('','/') and 'interrupt-parent' not in dt[ip]:ip=ip.rpartition('/')[0] or '/'
    values=cells(node,'interrupts');pairs=[]
    if len(values)%3==0 and cells(ip,'interrupt-parent')==(1,):
        for ix in range(0,len(values),3):
            t0,id0,flag=values[ix:ix+3]
            if t0<=1:pairs.append((t0,id0,id0+(16 if t0 else 32),flag))
    return pairs
def irqt(n):return ','.join(f'{"SPI" if t0==0 else "PPI"}{num0}→{hwirq}' for t0,num0,hwirq,flag in ints(n)) or '无直接三元组'
dtrows=[]
for j in range(931,1034):
    rid=hw(j);x=master[rid];m=x['meaning'];leaf=x['component'];cand=[n for n in dt if n.split('/')[-1]==leaf]
    if len(cand)!=1:
        cand=[n for n in cand if (dt[n].get('compatible',b'').split(b'\0')[0].decode() or '—') in m]
    if len(cand)==3 and 951<=j<=962:cand=[cand[(j-951)//4]]
    assert len(cand)==1
    node=cand[0];st=status(node);compat=dt[node].get('compatible',b'').rstrip(b'\0').decode().replace('\0','|');regs=cells(node);intr=cells(node,'interrupts')
    expected=re.findall(r'(?:reg|interrupts)=<([^>]*)>',m)
    if len(expected)!=2:print('DTB parse',j);continue
    vals=[tuple(int(v,0) for v in re.findall(r'0x[\dA-Fa-f]+',z)) for z in expected]
    issues=[]
    if 951<=j<=962:issues.append('三个父节点重名，按FDT遍历顺序配对，原记录未给出父路径')
    if vals[0]!=regs:issues.append('reg列与原始cells有差异')
    if vals[1]!=intr:issues.append('interrupts列有差异')
    if st!='(absent)' and f'status={st}' not in m:issues.append('状态列有差异')
    if compat and compat.split('|')[0] not in m:issues.append('compatible有差异')
    if node=='/snipcufs_rtos@0' and num(x['register'])==4:issues.append('register仅取了高32位，合并=0x4AC000008')
    note=f'{node} status={st} reg=<{regtext(node)}> {irqt(node)}'
    if st=='(absent)':note+='。okay为默认解释'
    if status(node.rpartition('/')[0] or '/')=='disabled':note+='。父节点disabled'
    check(rid,'FDT全路径/状态/reg/interrupts',not issues,note+'。'+'，'.join(issues),D+' | '+gic+' L1056/1060',node.count('/')>1 or st=='(absent)')
    dtrows.append((rid,node,compat,st,regtext(node),' '.join(map(he,intr)),irqt(node),'，'.join(issues)))
save('dtb.csv','rid,path,compatible,status,reg_cells,interrupt_cells,spi_or_ppi_to_hwirq,issues',dtrows)
# Memory geometry and historic SMU sample, using PA/size high words only if present.
mem='work/rtos/MEM_MAP.csv';maps=rows(mem);smu=json.loads(rd(S));words=smu['words'];attrs={}
for j in range(42):
    val,s=unpack(a,0x20b6558+16*j,'QQ');attrs[val]=txt(a,s-U,80).replace('eSMU_ATR_','')
active={int(idx) for idx,v in smu['flags'].items() if v};assert len(active)==119
memout=[];smusum=0
for j,v in enumerate(maps,742):
    rid=hw(j);x=master[rid];nm=v['segment'];assert nm==x['component']
    pa,va,size=map(num,[v['pa_start'],v['va_start'],v['size_bytes']]);pr,vr=map(num,[v['pa_end'],v['va_end']]);src=mem+' '+nm
    if size is None:
        add(rid,'映射表缺长度','未决',f'{nm} 仅有起点 PA={v["pa_start"]}，无长度，不能复算终点',src);continue
    issues=[]
    for key,n0 in [('length',size),('pa',pa),('va',va)]:
        if num(x[key])!=n0:issues.append(f'{key}原列={x[key]}')
    for lo,hi,label in [(pa,pr,'PA'),(va,vr,'VA')]:
        if lo is not None and hi is not None and hi-lo!=size:issues.append(f'{label}跨度={hi-lo}')
    if v['va_space']=='dram' and va+O!=pa:issues.append('地址差')
    m=re.match(r'([\d.]+) (GiB|MiB|KiB|B)',x['value'])
    if m:
        k0={'GiB':30,'MiB':20,'KiB':10,'B':0}[m[2]];digits=len(m[1].partition('.')[2]);
        if abs(float(m[1])-size/(1<<k0))>0.500001*10**-digits:issues.append(f'单位重算 {size/(1<<k0):.7f} {m[2]}')
    desc=f'{nm} PA={v["pa_start"] or "无载入地址"}，{size} B（{size/1048576:.6f} MiB）';bound=True
    if nm.startswith('smu_slot_'):
        idx=int(nm[-4:]);base=0x411e4c020+idx*648;active.remove(idx)
        raw=[words[str(base+di)] for di in (8,12,16,20,32)];assert None not in raw
        pa0=raw[0]+(raw[1]<<32);sz0=raw[2]+(raw[3]<<32);attr=attrs[raw[4]];smusum+=sz0
        if pa0!=pa or sz0!=size or attr not in x['meaning']:issues.append('快照或属性不符')
        desc+=f'，历史活动标记1，attr={he(raw[4])} {attr}';src=S+f' flags/words[{idx}] | '+A+' 0x20B6558';bound=False
    elif re.match('p[0-7]_',nm) and not nm.endswith('_win'):
        idx=int(nm[1]);load,_,start,count=unpack(p,idx*32,'QQII');src=P+f' record {idx}';bound=False
        if (pa or 0)!=load or size!=count*512:issues.append(f'T1 load={he(load)} count={count}')
        desc+=f'，T1扇区起点={start} 数量={count}'
    elif nm=='rtos_bss':
        assert va==q(r,480) and size==q(r,488)-va;src=R+' 0x1E0/0x1E8';bound=False
    elif nm=='linux_ram':
        assert pa==0x403700000 and size==0xa000000 and cells('/memory@4,03700000')==(4,0x3700000,0,size);src=D+' /memory@4,03700000';bound=False
    check(rid,'SMU原始槽与属性' if nm.startswith('smu_slot_') else '区间/映射/单位',not issues,desc+'。'+'，'.join(issues),src,bound)
    memout.append((rid,nm,v['va_start'],v['pa_start'],size,v['pa_end'],out[rid][2],'，'.join(issues)))
assert not active
save('memory.csv','rid,name,va,pa,bytes,pa_end_exclusive,result,issues',memout)
for j,idx in enumerate([2,3,4,5,6,0,7],9015):
    x=master[hw(j)];pa,_,start,count=unpack(p,idx*32,'QQII');off=start*512;length=count*512
    ok=(num(x['pa']) or 0)==pa and num(x['length'])==length and num(x['file_offset'])==off
    check(hw(j),'program扇区/地址',ok,f'#{idx} 载入={he(pa)}，file={he(off)}，长度={he(length)}={length} B，皆为512 B扇区换算。仅表项，未证搬运',P+' '+he(idx*32))
    if idx==4:assert p[off:off+length]==d
for j,f in [(9025,0x1e0),(9026,0x1e8),(9027,0x1f0)]:check(hw(j),'RTOS头指针',num(master[hw(j)]['value'])==q(r,f),f'file {he(f)}→{he(q(r,f))}，BSS相减 {q(r,488)-q(r,480)} B',R)
for i,msg in [(1034,'app基址由任务PC和app偏移交叉，loader1 file 0x800→0x08200000，RTOS头 file 0x200 与program重合'),(1035,'账本跨度8 GiB，SMU活动槽119个，未证上半区有独立物理介质'),(1036,'DTB声明0x403700000起160 MiB，不能用此举证内核_text VA'),(1037,f'BSS长{q(r,488)-q(r,480)} B，508槽快照位于其后'),(9022,'DTB memory 声明0x403700000..0x40D700000半开区间160 MiB'),(9024,f'RTOS程序区长{len(r)} B，末端{he(V+len(r))}与BSS起点不相邻'),(9028,f'program首条PA={he(q(p,0))}，与VA差{he(q(p,0)-V)}，不外推页表上限'),(9029,f'app长度{len(a)} B，127个入口皆在{he(U)}..{he(U+len(a))}内'),(9030,'VA跨度0x40000000为1 GiB，按固定平移PA终点为0x440000000。未证明全窗口')]:add(hw(i),'窗口与实际镜像','限定',msg,P+' | '+R+' | '+D+' | '+mem)
assert master[hw(9023)]['value'].lower().encode() in dt['/chosen']['bootargs'].lower()
add(hw(9023),'DTB bootargs','吻合','两段slram分别4、32.375 MiB，容量与程序镜像长度分列',D+' /chosen')
# Rebuild nine IPC fields from the limited constant-producing sequence in loader1.
ipc=[];reg={}
for f,ins in dis(l,0xc94,0x64).items():
    m=re.fullmatch(r'mov(k?) x(\d), #(\w+)(?:, lsl #(\d+))?',ins)
    if m:
        mk,n,v,shift=m.groups();shift=int(shift or 0);reg[n]=(reg[n]&~(65535<<shift) if mk else 0)|(num(v)<<shift)
    elif ins.startswith('str x1, [x0'):
        assert (w(l,f)>>10&4095)==len(ipc);ipc.append((reg['0']+8*len(ipc),reg['1'],f))
assert len(ipc)==9 and ipc[0][0]==0x4ac000000
props=['','buf-addr','buf-size','sync-addr','sync-size','video-addr','video-size','audio-addr','audio-size']
for i,(field,val,f) in enumerate(ipc):
    if i:assert int.from_bytes(dt['/shared_commem'][props[i]],'big')==field
    rid=hw(9002+i);x=master[rid]
    check(rid,'IPC字段与DTB间接地址',val==num(x['value']) and f==num(x['file_offset'].split('-')[-1]),f'{props[i] or "头字段"} 字段地址={he(field)} 值={he(val)}。8 B为字段长度，操作指令4 B',L+' '+he(f)+' | '+D+' /shared_commem',True)
for rid,msg in [(hw(1038),'9×8=72 B，缓冲786432 B，同步96 B，视频180 MiB，音频1.5 MiB'),(hw(9001),'9×8=72 B 描述块。该长度不等于函数体长度，首末字段操作在0xCA0..0xCF4'),(hw(9013),'8个属性为字段地址，原status=disable'),(hw(9014),'reg原始4 cells=<4 0xAC000008 0 0x1000>，起点偏8 B，非对齐页，旧摘要漏一cell'),(hw(9032),'program T1、loader T1/T2、IPC 9字段位于不同对象')]:check(rid,'IPC窗口',rid!=hw(9014),msg,L+' 0xC94..0xCF4 | '+D+' /shared_commem',True)
assert dis(l,0xcf8,4)[0xcf8]=='dsb sy'
add(hw(9011),'屏障定位','吻合','第9项后 file 0xCF8 为 dsb sy',L+' 0xCF8')
bulk=dis(l,0xcfc,28,Y)
for j in (9012,9035):add(hw(j),'SRAM声明','限定','镜像头file 0x1F0 指向0x0840FFF0，loader1 file 0xCFC 传长度16 B。仅核尾部区间',R+' 0x1F0 | '+L+' 0xCFC')
add(hw(9031),'页表位置与镜像范围','未决',f'声明的0x40FBD0000高于RTOS镜像终点{he(V+O+len(r))}，镜像不能证明在用页表',R+' | '+P)
for j in (2201,2202,2203,2204,2205):
    x=master[hw(j)];node=only(x['register']);freq=(cells(node,'clock-frequency') or cells(node,'i2c-scl-hz'))[0]
    assert freq==100000 and int(re.search('IRQ (\\d+)',x['value'])[1])==ints(node)[0][1]
    check(hw(j),'总线声明和IRQ换算',num(x['pa'])==cells(node)[1],f'{node} {status(node)}，SCL声明{freq} Hz，{irqt(node)}。Linux虚拟IRQ未定',D+' | '+gic,True)
for j in [*range(145,149),*range(156,169)]:
    x=master[h2(j)];pa=num(x['pa']);nodes=[n for n,d1 in dt.items() if 'reg' in d1 and pa in cells(n)]
    if not nodes:print('missing DTB',j);continue
    n=nodes[0];m=re.search(r'IRQ (\d+)',x['meaning']);ok=not m or int(m[1]) in [t[1] for t in ints(n)]
    check(h2(j),'外设窗口与IRQ换算',ok,f'{n} {status(n)}，PA={he(pa)}，{irqt(n)}。仅核主窗口与首个IRQ，未确认当前使用',D+' | '+gic,True)
for j in (2206,2207,2208):
    x=master[hw(j)];f=num(x['file_offset']);vals=unpack(a,f,str(int(x['length'])//8)+'Q')
    check(hw(j),'app总线地址',vals==tuple(map(num,x['value'].split(','))),','.join(map(he,vals))+'。第四个I2C控制器无对应DTB节点',A+' '+he(f),j!=2207)
for j in (9170,9173,9174,9192,2212,2220):
    assert not [n for n in dt if re.search('pmic|regulator',n,re.I)] and cells(only('usbcclogic@1d'))==(29,0,0)
    add(hw(j),'DTB负结果与从地址','未决' if j in (9173,9174) else '限定','131节点名无pmic/regulator。usbcclogic@1d reg=<29 0 0>，上级I3C disabled。不能排除独立器件或推导PMIC型号',D+' /soc/i3c-master@dff7400')
for j,n in [(9175,'clk@d152000'),(9188,'reset'),(9190,'pinctrl@d151000'),(9191,'pinctrl@dffb000'),(9193,'interrupt-controller@d000000'),(9194,'interrupt-controller@d000000'),(1039,'interrupt-controller@d000000')]:
    node=only(n);x=master[hw(j)];vals=cells(node)
    check(hw(j),'DTB寄存器窗口',not x['pa'] or num(x['pa']) in vals,f'{node} reg=<{regtext(node)}> status={status(node)}',D+' '+node,True)
add(hw(9214),'中断三元组','限定','DTB表中236/237/238与240/241均为SPI相对号，硬件编号268/269/270与272/273。Linux虚拟号另计',D+' | '+gic+' L1056')
# Loader1 tables: addresses and payloads are adjacent, not interchangeable.
def pairs(f0):
    pairs=[]
    while w(l,f0):pairs.append((f0,*unpack(l,f0,'II')));f0+=8
    return pairs
t1=pairs(0xd7f0);t2=pairs(0xdc10);assert len(t1)==122 and len(t2)==207
byaddr=defaultdict(list)
for f,addr,v in t1:byaddr[addr].append((f,v))
for j,ptr,arr in [(9033,0xd7e8,t1),(9034,0xdc08,t2)]:
    check(hw(j),'loader表指针',q(l,ptr)==Y+arr[0][0]==num(master[hw(j)]['value']),f'{he(q(l,ptr))}，{len(arr)}×8 B',L+' '+he(ptr))
for j,arr in [(9102,t1),(9103,t2),(9177,t1)]:
    cnt=Counter(he(addr>>12) for f,addr,v in arr)
    add(hw(j),'按页计数','限定',f'{len(arr)}项，页号分布 {dict(cnt)}。仅静态数对计数，未证所有生效',L+' '+he(arr[0][0]))
assert [v for v in dis(l,0x28a8,0x34,Y).values() if v.startswith('bl ')][-2:]==['bl #0x82016a8','bl #0x8201604']
add(hw(9101),'主函数调用区间','差异','两调用位于file 0x28C0和0x28D4。原0x28A8+0x18半开区间未含两调用',L+' 0x28A8..0x28D8')
for j in range(9104,9115):
    x=master[hw(j)];orig=num(x['file_offset'].split('-')[0]);pos=num(x['va'])-Y
    op=dis(l,pos,4,Y)[pos].split()[0];detail=f'按声称VA反算file {he(pos)}，原起点{he(orig)}，首指令类别 {op}'
    if j==9113:detail+='。0x2084/0x2088给影子基址0x08400238，0x20E8首槽偏移4 B'
    if j==9114:detail+='。按原file 0xC70 反算地址应为0x08200470，操作序列支持原file'
    add(hw(j),'loader1文件坐标与指令','差异',detail,L+' file 0x800→0x08200000')
add(clk(129),'T2边界','差异',f'207×8 B，结束排他{he(t2[-1][0]+8)}，原证据0xE2E0超界。101/82/24项按页归属',L+' 0xDC10')
for j in range(13,129):
    rid=clk(j);x=master[rid];off=num(x['file_offset']);addr,val=unpack(l,off,'II');reg=num(re.findall(r'\((0x[0-9A-Fa-f]+)\)',x['register'])[-1]);ok=addr==reg
    detail=f'{he(addr)} 位于{he(off)}，值{he(val)}位于{he(off+4)}。原4 B范围只覆盖地址，整项8 B'
    if j<69:
        bit=int(re.search(r'\d+',x['bits'])[0]);claims=re.findall(r'T1#(\d)=(0x\w+) bit(\d+)=(\d)',x['value']);assert claims
        for idx,word,shift,v in claims:
            raw=byaddr[addr][int(idx)-1][1];ok=ok and raw==num(word) and (raw>>bit)&1==int(v) and bit==int(shift)
        detail+=f'。bit{bit} 各次原始位/相邻提交位 '+','.join(f'{(v>>bit)&1}/{(v>>(bit+1))&1}' for f,v in byaddr[addr])
    else:ok=ok and num(x['value'])==val
    if not ok:detail+='。数值或地址另有冲突'
    add(rid,'loader1地址和值分列','差异',detail,L+' '+he(off))
for i in (9178,9179):
    x=master[hw(i)];f=num(x['file_offset']);addr,val=unpack(l,f,'II');assert val==num(x['value'])
    check(hw(i),'PLL数对与地址',num(x['va'])==Y+f,f'数对={he(addr)}、{he(val)}，file {he(f)}对应{he(Y+f)}，旧VA={x["va"]}',L+' '+he(f))
def defs(c):return {n:num(v) for n,v in re.findall(r'^#define\s+(\w+)\s+(0x[\da-fA-F]+|\d+)\s*$',c,re.M)}
c=rd(C).decode();macros=defs(c);base=cells(only('clk@d152000'))[1];assert base==0xd152000
def array(name):
    z=c.split('m20v_'+name+'_factor_data[] = {',1)[1].split('};',1)[0]
    return [[q.strip(' \t\r\n"') for q in line.split(',')] for line in re.findall(r'\{([^{}]+)\}',re.sub(r'//[^\n]*','',z))]
gates={x[0]:x for x in array('gate')};divs={x[0]:x for x in array('div')};mux={x[0]:x for x in array('mux')}
assert (len(gates),len(divs),len(mux))==(56,14,9)
for j in range(1,82):
    rid=h2(j);x=master[rid];name=x['tags'].split(';')[-1];group=gates if j<58 else divs if j<73 else mux
    if name not in group:
        assert j in (22,68);add(rid,'GPL去注释后登记项','差异',f'{name} 仅出现在注释行。有效登记56个gate、14个公共divider、9个mux',C+' L659/L733');continue
    record=group[name];reg=next(v for v in record if re.fullmatch(r'M20V_CLK\w+\(\d+\)',v));idx=int(re.search(r'\d+\)',reg)[0][:-1]);pa=base+(160 if j<58 else 0)+(idx-1)*4
    shift=int(record[-1] if j<58 else record[-2]);width=1 if j<58 else int(record[-1]) if j<73 else int(record[-1]).bit_length()
    bits=f'bit{shift}' if j<58 else f'[{shift+width-1}:{shift}]';ok=(pa==num(x['pa'])==num(x['va']) and bits==x['bits'])
    detail=f'{name} PA={he(pa)} {bits}，parent={record[1]}'
    if j>=73:detail+=f'。原{x["bits"]}，mask={he(int(record[-1]))}，宽{width}位，含最高写使能位'
    elif j>=58:detail+=f'。末列为width={width}，主表误标mask';ok=False
    check(rid,'GPL门控/分频/选择器',ok,detail,C+' L646..775/932..956')
for j,reg in enumerate(['CLKSEL','PLLCNT','CLKSTOP','CRDMN']):
    pa=base+macros['M20V_'+reg+'1'];stride=16 if j==3 else 4
    for rid in [h2(84+j),clk(4+j)]:
        check(rid,'GPL寄存器步长',not master[rid]['pa'] or num(master[rid]['pa'])==pa,f'{reg}1={he(pa)}，步长{stride} B',C+' L25..32 | '+D)
assert 'CLK_GATE_SET_TO_DISABLE' in c and 'mux->mask << mux->shift' in c
for j,detail in [(1,'CCU base=0xD152000，长度0x3000'),(3,f'file 0x16908 字面量={he(q(r,0x16908))}'),(8,'驱动CLK_GATE_SET_TO_DISABLE，原始门控位与相邻提交位分列'),(9,'misc_top和CCU分窗，CCU=0xD152000，pinctrl=0xD151000'),(12,'CCU+0xA0=0xD1520A0'),(155,'去除注释后56个gate，计数正确')]:add(clk(j),'GPL/DTB/RTOS交叉','限定',detail,C+' | '+D+' | '+R)
def freq(name):return cells(only(name),'clock-frequency')[0]
u=freq('uclk48xi');pll3=byaddr[base+72][-1][1];assert u==48000000 and pll3==0
pll7=int(re.search(r'm20v_pll7rate\[\] = \{\s*(\d+)',c)[1]);assert pll7==196608000
for rid,desc in [(hw(9176),f'uclk={u}，aumclk={freq("aumclk")}，genclk={freq("genclk")} Hz'),(hw(9187),f'PLLCNT3=0时 PLL7={pll7} Hz，CPU与门控现态缺观测'),(hw(9180),f'48 MHz/2×200/2={u*50} Hz'),(hw(9181),f'48 MHz/2×200/3={u*100//3} Hz'),(hw(9182),f'PLLCNT3.bit5=0时48 MHz/2×180/2={u*45} Hz'),(h2(82),'PLL1-3 div3 mult200'),(h2(83),'PLL1-2 div2 mult200')]:add(rid,'PLL条件换算','限定',desc,D+' /clocks | '+C+' L570..574/1390..1427 | '+L+' 0xD990')
for j in range(4):
    f=0x1d100+j*48;ops=dis(r,f,40);addr=q(r,f+40)+0x3fc000+int(re.search('#(0x[0-9a-f]+)',ops[f+20])[1],0)
    assert ops[f+32]=='udiv w0, w1, w0' and ops[f+24].endswith('#0xff') and ops[f+28].endswith('#1')
    check(hw(9183+j),'时钟函数整数除法',addr==[0xdffe100,0xdffe110,0xdffe140,0xdffe150][j],f'{he(addr)} 取低8位v，floor(100000000/(v+1)) Hz，390625..100000000 Hz，活值未知',R+' '+he(f))
# Resource arrays, PMU names and invocation-time arguments.
pm=lambda j:k('PMU2',j)
assert all(ars[229+j][3]==j for j in range(330))
for rid in [hw(2003),hw(2004),hw(9036),hw(9118),sw(9042),pm(5),pm(6)]:
    detail='A4 file 0xA6728，330×40=13200 B，末项索引329，0xA9AB8终止。0x123A8字面量指向首记录+8'
    if rid==hw(2003):detail+='。原length 13128，少72 B'
    check(rid,'A4枚举/引用',rid!=hw(2003),detail,R+' 0x121A8 / 0x123A8 / 0xA6728',rid in (pm(6),hw(2004),hw(9118)))
for rid in [hw(2001),hw(2002),hw(9037),h2(169),pm(1),pm(2),sw(9043)]:
    assert unpack(r,0xa83e8,'4Q8s')==(184,0,0x100000041,1,b'PMUCRSC\0')
    check(rid,'资源记录和名字',rid!=h2(169),'ID184，记录0xA83E8长40 B，名字PMUCRSC在0xA8408长8 B，flags=0x100000041，cnt=1。名字起点后40 B会跨行',R+' 0xA83E8')
for j in (3,4):
    lo,hi=[(183,185),(188,191)][j-3];f=ars[229+lo][2];end=ars[229+hi][2]+40
    add(pm(j),'相邻资源跨度','差异',f'{ars[lo+229][6]}到{ars[hi+229][6]}含两端跨度={end-f} B，原length={master[pm(j)]["length"]}',R+' '+he(f))
for j in range(6):
    typ,no,g,idx,nxt,cls,name=ars[229+47+j];x=master[hw(2005+j)]
    check(hw(2005+j),'总线资源',num(x['file_offset'])==g and name in x['value'],f'{name} file={he(g)} ID={idx} class={he(cls)}',R+' '+he(g))
pdnames=[]
for j in range(32):
    f=q(a,0x114a8a0+8*j)-U;name=txt(a,f,64);pdnames.append(name)
    for rid in [hw(2101+j),pm(30+j)]:
        x=master[rid];assert f==num(x['file_offset']) and name.startswith('PD'+str(j)+' ')
        check(rid,'PD指针回溯',name in x['value'] and len(name)+1==num(x['length']),f'{he(f)} {name}，含5 B编号前缀和末NUL共{len(name)+1} B，原长度{x["length"]} B。若只计净名需从{he(f+5)}起算',A+' '+he(0x114a8a0+8*j))
assert q(a,0x4fdcb0)==U+0x114a8a0
for rid in [pm(70),pm(71),pm(72),pm(73),pm(74),pm(75),pm(76),hw(9119)]:
    op=dis(a,0x4fdabc,0x94);assert '0xcb0' in op[0x4fdac4] and 'bl #0xaf3510' in op.values()
    desc=f'指针表32×8 B，字面量0x4FDCB0→0x114A8A0，名称实际覆盖{he(f+len(name)+1-0x1d2d258)} B，Reserved类{sum("reserved" in s.lower() for s in pdnames)}。仅诊断名'
    if rid==pm(74):desc=f'两条状态串 {txt(a,0x1d2c9a0,16).strip()} / {txt(a,0x1d2c9b0,16).strip()}'
    add(rid,'PD表与诊断引用','限定',desc,A+' 0x114A8A0 / 0x4FDABC')
calls=[]
for j in [*range(9120,9132),*range(9140,9153)]:
    x=master[hw(j)];f=num(x['file_offset']);ops=dis(a,f-16,20);arg=num([op.split('#')[1] for op in ops.values() if op.startswith('mov w0, #')][-1]);dest=num(ops[f].partition('#')[2]);calls.append(arg)
    check(hw(j),'PD调用点与立即数',arg==int(re.search(r'\((\d+)\)',x['value'])[1]) and dest==(0xaf38b0 if j<9140 else 0xaf3610) and num(x['va'])==U+f,f'静态实参PD{arg} {pdnames[arg]}，目标app file={he(dest)}。不等于实际发生',A+' '+he(f))
assert q(a,0xaf3608)==q(a,0xaf3880)==q(a,0xaf3d00)==0xdc00000
pmu_ops={}
for st,end in [(0xaf3510,0xaf35dc),(0xaf3610,0xaf385c),(0xaf38b0,0xaf3cd8)]:pmu_ops.update(dis(a,st,end-st))
for rid in [hw(2011),hw(2012),pm(7)]:
    add(rid,'基页计算','限定','三处基值0xDC00000，加0x3FC<<12 得0xDFFC000，再加0x3000到PMU窗口',A+' 0xAF3608/0xAF3880/0xAF3D00')
for rid in [hw(i) for i in range(2013,2019)]+[pm(i) for i in range(10,16)]:
    x=master[rid];pa=num(x['pa']);offs=pa-0xdffc000
    hits=[f for f,op in pmu_ops.items() if op.startswith(('ldr','str')) and f'#{hex(offs)}]' in op]
    if hits:add(rid,'PMU寄存器地址','限定',f'基页0xDFFC000+{he(offs)}={he(pa)}。DD_PMU中有{len(hits)}处对应偏移的访存，硬件状态另核',A+' '+','.join(map(he,hits[:3])))
for j,off in enumerate((0xaf3510,0xaf3610,0xaf38b0)):
    assert pmu_ops[off].split()[0] in ('stp','str','cmp')
    for rid in [hw(2019+j),hw(9115+j)]:
        x=master[rid];check(rid,'PMU入口与边界',num(x['va'])==U+off and num(x['file_offset'])==off,f'入口{he(U+off)}，首指令类别{pmu_ops[off].split()[0]}。上/下电请求按状态条件处理',A+' '+he(off),True)
for rid,f,err in [(hw(2022),0xaf355c,0x20001),(pm(20),0xaf355c,0x20001),(pm(21),0xaf3798,0x20013),(pm(22),0xaf3720,0x20002),(hw(2024),0xaf3720,0x20002)]:
    val=num(pmu_ops[f].split('#')[1]);val|=(2<<16) if val<0x20000 else 0;assert val==err
    check(rid,'错误码字段归属',num(master[rid]['file_offset'])==f,f'原始返回常量{he(val)}位于file {he(f)}，对应VA={he(U+f)}。错误码应列value',A+' '+he(f))
timing=dis(r,0x1d3d0,60);assert dis(a,0x17ec,12,U)[0x17ec]=='adrp x16, #0x10f943000' and timing[0x1d408]=='b #0x26a0c'
hz=w(r,q(r,0x1d410)-V);factor=(((hz>>5)*0xa7c5ac5)>>39);loops=((factor*10000*0xd1b71759)>>46)+1
assert hz==800000000 and loops==4001 and all('#0x64' in pmu_ops[f] for f in (0xaf3734,0xaf39b8))
for rid in (hw(2023),pm(19)):
    add(rid,'延时量纲与循环','差异',f'0x64=100，0x2710=10000。镜像参数{hz}代入，单次等待{loops}次递减，最多{loops*100}次。不能据此确定1 s。0x20013由两条指令构造',A+' 0xAF3734/0xAF39B8/0x17EC | '+R+' 0x1D3D0/0x26A0C')
for rid in (pm(23),pm(24),hw(2031)):
    assert '#0x1f4' in pmu_ops[0xaf3958] and '#0x1f4' in pmu_ops[0xaf3978]
    check(rid,'PD25/26与等待条件',rid!=hw(2031),'状态判断先行，特殊分支两个0x1F4参数位于0xAF3958/0xAF3978。0xAF39C8已处于后续公共处理',A+' 0xAF393C..0xAF39C8',True)
for j,offsets in [(2025,[0x217a470]),(2026,[0x217a6d0,0x217a6e8,0x217a6f8]),(2027,[0x217a540,0x217a5e0]),(2028,[0x217a4e8,0x217a580,0x217a620,0x217a680]),(2029,[0x224b9b0,0x224b9e8])]:
    span=max(a.index(0,f)+1 for f in offsets)-offsets[0];sz=num(master[hw(j)]['length'])
    check(hw(j),'诊断串起点和长度',sz>=span,f'{len(offsets)}个指定串，含末NUL最短跨度{span} B，原length={sz}',A+' '+','.join(map(he,offsets)),True)
add(hw(2030),'日志与静态调用','限定',f'已复读25个调用点，覆盖{len(set(calls))}个域 {sorted(set(calls))}，日志8项只代表子集',A+' HW-9120..9152调用点')
add(hw(2032),'分频函数','吻合','四个函数均低8位加1后作除数，分子100000000 Hz。采用整数截断',R+' 0x1D100/130/160/190')
# GPL driver definitions, independent of runtime presence.
reset=G+'drivers/reset/reset-milbeaut.c';rst=defs(rd(reset).decode());rstids=G+'include/dt-bindings/reset/milbeaut,m20v-reset.h';riddefs=defs(rd(rstids).decode())
gpio=G+'drivers/pinctrl/pinctrl-milbeaut.c';gdef=defs(rd(gpio).decode());i2c=G+'drivers/i2c/busses/i2c-milbeaut.c';idef=defs(rd(i2c).decode());wd=G+'drivers/watchdog/sp805_wdt.c';wdef=defs(rd(wd).decode())
for j in [*range(88,145),*range(149,156)]:
    rid=h2(j);x=master[rid];field=x['register'].split('+')[0];sem='';
    if j<104:
        origin=(cells('/soc/reset')[5] if j==102 else 0 if j==103 else cells('/soc/reset')[1]);src=reset
        field=field.removeprefix('RESET_')+('_BASE' if j==103 else '');dx=rst[field]
        if j==89:sem='0xFFFFFF为掩码，PV_DTIMEC_V=0'
    elif j<116:
        key='M20V_'+x['value'];check(rid,'GPL复位编号',riddefs[key]==j-104,f'{key} ID={riddefs[key]}',rstids);continue
    elif j<132:
        origin=cells(only('pinctrl@dffb000' if j==131 else 'pinctrl@d151000'))[5 if 123<=j<=130 else 1];src=gpio
        field=field.removeprefix('GPIO_').removeprefix('EXIU_');dx=gdef[field] if j!=131 else 0
        sem={120:'EPCR用于GPIO/外设功能选择',121:'PUDER同时使能上拉或下拉电阻',122:'PUDCR选择方向，1上拉、0下拉，需PUDER使能'}.get(j,'')
    elif j<145:origin=cells(only('i2c@e005000'))[1];src=i2c;field='M20V_'+field;dx=idef[field]
    else:origin=cells(only('watchdog@c86c000'))[1];src=wd;field=field.replace('_','').upper();dx=wdef[field]
    check(rid,'GPL宏与DTB基址',not sem and num(x['pa'])==num(x['va'])==origin+dx,f'{field}={he(origin)}+{he(dx)}={he(origin+dx)}，原列{he(num(x["pa"]))}。{sem or "只核窗口与偏移"}',src+' | '+D,True)
add(hw(9189),'复位寄存器定义','吻合',f'RESSIGT0={he(rst["RESSIGT0_BASE"])}，EMMEINTS=bit15',reset+' L22..24')

# Clock functions and independent archived register pages.
for i,f in clock_entries.items():
    source=R+' '+he(f);old=num(master[clk(i)]['file_offset']);ops=dis(r,f,{139:144,140:36,141:84,142:156,143:600,144:40,145:140}[i]);ins=' '.join(ops.values())
    if i==141:assert all(kd in ins for kd in ('#0xc000','#0x3000','#0x20ac','#0x3000000'))
    if i==142:assert '#0xc000000' in ins and '#0x20ac' in ins
    if i==145:assert q(r,old)==0xd152200 and q(r,0x16908)==0xd150000 and '#0x220c' in ins
    msg={139:'等待参数5000，后续对CLKSTOP2两个位对分别操作。实时时长未知',140:'CLKSTOP2的bit24/26各与相邻位共同编码',141:'原址是复制片段，正确入口早0x1000。CLKSTOP2/4共六组，含0xC000、0x3000等',142:'原址是复制片段。0x30FE0..0x30FE8对应CLKSTOP4的0x0C000000',143:'原位置为函数内位段操作，调用入口按前导0x2E710回溯',144:'原址在函数内部，只核CLKSEL2的0x2004读取，其他寄存器需分函数',145:'原位置为0xD152200字面量。0x16870检查指针，0x168D4分支连续处理四字，0x168B8块涉及0xD154024'}[i]
    check(clk(i),'时钟函数定位',i not in (141,142,145),f'原file={he(old)}，代码锚点={he(f)}。'+msg,source,True)
H='work/realread/20261207/'
page={name:rd(H+'page_'+name+'.bin') for name in ('0D150000','0D151000','0D152000','0D000000','0D080000','0DFFF000','0DFF4000')}
def nz(b):return sum(bool(x[0]) for x in struct.iter_unpack('<I',b))
for j,blocks in [(16,[('0D152000',50,[0,8,24])]),(20,[('0DFFF000',128,[4,24,32,40,64,80,84])]),(21,[('0DFF4000',10,[0,4,8])]),(22,[('0D150000',25,[0x124]),('0D151000',47,[16])]),(29,[('0D000000',37,[0,0x84,0x88]),('0D080000',1,[4])])]:
    src=[];details=[]
    for name,n,offsets in blocks:
        snap=page[name];assert len(snap)==1024 and nz(snap)==n;src.append(H+'page_'+name+'.bin');details.append(name+f' 非零{n}/256 '+','.join(f'+{he(z)}={he(w(snap,z))}' for z in offsets))
    if j==22:details.append('前两页为misc_top和pinctrl，CCU实际基址0xD152000')
    check(k('RR',j),'历史1 KiB页逐字',j!=22,'。'.join(details),' | '.join(src),True)
assert unpack(bytes.fromhex(rd(H+'pmu.txt').decode('utf-16').strip()),0,'II')==(0,1)
add(k('RR',12),'历史双字','限定','历史命令/状态快照读数0、1，不能据一次读数判断切换全过程',H+'pmu.txt')
gg=[]
for name,rec in gates.items():
    bit=int(rec[-1]);stop=int(re.search(r'\((\d+)\)',rec[3])[1]);off=160+4*(stop-1);v=byaddr[base+off][-1][1];s=w(page['0D152000'],off)
    gg.append([name,stop,bit,(v>>bit)&1,(v>>(bit+1))&1,(s>>bit)&1,int((v^s)>>bit&1)])
save('gates.csv','name,clkstop,bit,t1_last_bit,t1_commit_bit,snapshot_bit,different',gg)
assert len(gg)==56
print('Gate counts',Counter((x[3],x[4],x[5]) for x in gg),'differ',sum(x[6] for x in gg))
def report():
    save('rid.csv','rid,test,result,detail,source',[out[k0] for k0 in sorted(out)])
    save('inputs.csv','source,bytes,sha256_prefix',[(key,*value) for key,value in inputs.items()])
    save('gaps.csv','rid,workflow,stage',[(rid,x['workflow'],x['stage']) for rid,x in master.items() if rid not in out])
    print('RID',len(out),'gaps',len(master)-len(out))
    for wf in ['WF03','WF04','WF14']:
        print(wf,Counter(v[2] for rid,v in out.items() if master[rid]['workflow']==wf))
report()
