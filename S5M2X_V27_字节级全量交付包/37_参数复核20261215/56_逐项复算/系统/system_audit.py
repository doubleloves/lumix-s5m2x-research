"""从 V27 资源表、历史 TCB、现有点读和七版 Image 重算。只读工作区，在仓库根运行。"""
from pathlib import Path
import csv,struct,re,hashlib,zlib,collections,sys
import numpy as np

root=Path.cwd()
P=root/'analysis/443-S5M2X_V27_交付包'
O=P/'37_参数复核20261215'
out=Path(__file__).resolve().parent
def rows(f):
    with f.open(encoding='utf-8-sig',newline='') as h:return list(csv.DictReader(h))
def save(n,head,body):
    if '--check' in sys.argv:
        with (out/n).open(encoding='utf-8-sig',newline='') as h:
            assert list(csv.reader(h))==[head]+[list(map(str,row)) for row in body],n
    else:
        with (out/n).open('w',encoding='utf-8-sig',newline='') as h:
            w=csv.writer(h);w.writerow(head);w.writerows(body)
def raw(f,s):
    b=(root/f).read_bytes(); assert hashlib.sha256(b).hexdigest().startswith(s),f
    return b
def u(b,f):return struct.unpack_from('<I',b,f)[0]
def q(b,f):return struct.unpack_from('<Q',b,f)[0]
def s(b,f):return struct.unpack_from('<i',b,f)[0]
def name(b,f):return b[f:f+8].split(b'\0')[0].decode('ascii')
M={r['rid']:r for r in rows(P/'05_数据/master_rows.csv')};V={r['rid']:r for r in rows(P/'07_版本差分/versiondiff_rows.csv')}
rt='work/unpacked/rtos/rtos.bin'; tpath='work/rtosdump/tcb_pool.bin'; apppath='work/compress_pr_app.bin'
r=raw(rt,'d5560d157761dd32');t=raw(tpath,'85a31f16d209');a=raw(apppath,'75a4946f2b762f0b')
records=[]; versions=[]; audit=[]; sampling=[]
H=['rid','test','result','detail','source']
tables={'A1':(0xA4360,106,28,0x123B8,8),'A2':(0xA5418,53,32,0x123D8,0),'A3':(0xA5C88,67,28,0x123C8,0),'A4':(0xA6728,330,32,0x123A8,8)}
obj=rows(O/'06_系统/objects.csv');assert len(obj)==556
for typ,(base,n,k,ptr,disp) in tables.items():
    assert q(r,ptr)-0x10F926000==base+disp and s(r,base+n*40)==-1
    RR=[v for v in obj if v['table']==typ];assert len(RR)==n
    for j,v in enumerate(RR):
        f=base+40*j
        assert (int(v['record_file'],0),int(v['index']),int(v['next_index']),v['name'],int(v['class'],0))==(f,u(r,f),s(r,f+40),name(r,f+k),u(r,f+16))
assert q(r,0x12410)==0x10F926000+0xA9AF0 and q(r,0x12418)==0x10F926000+0x12E148
assert s(r,0xA9AE0+127*104)==-1 and len(t)==508*336
ts=rows(O/'06_系统/tasks.csv');assert len(ts)==127
for i,b in enumerate(ts):
    f=0xA9AE0+104*i; p=336*i; o=0x12E148+16*i
    assert name(r,f+96)==name(t,p+320)==b['name'] and q(r,f+32)==q(t,p+40)==int(b['entry_va'],0)
    assert u(t,p+56)==u(r,f+48)+8192 and t[p+64]+1==q(r,o) and q(r,o+8)==u(t,p+328)
    assert (u(t,p+16)&0xffffff)==i+3 and 0xACEF8<=q(r,f+8)-0x10F926000<=0xAD2E8
    assert u(r,f)==int(b['object_index']) and u(r,f+24)==int(b['attr'],0)
assert len(set(q(r,0xA9B00+i*104) for i in range(127)))==78
for i in range(1,210):
    rid=f'IPCU-{i:04}';row=M[rid];typ,oldn=re.search(r'\[(\w+)#(\d+)\]',row['meaning']).groups()
    filed=int(row['register'],0);old=int(re.search(r'(?:seq|unit(?:@\+0x18)?|TID@\+0x48)=(-?\d+)',row['evidence'])[1]); src=rt
    if typ=='B':
        start=filed-32;j=(start-0xA9AE0)//104;assert start==0xA9AE0+104*j and 0<=j<127
        nm=name(r,start+96); nxt=s(r,start+104);p=336*j;assert old==nxt
        msg=f'模板入口字段 {filed:#x}，记录起点 {start:#x}。{nm} 当前索引 {u(r,start)}。旧 TID 来源 +0x48 为下一项索引 {nxt}，旧属性 +0x60 也落入下一条。实测 TID={u(t,p+16)&0xffffff}，须以 TCB 为证，即使数值巧合也不能据旧偏移认定。模板优先级 {u(r,start+40)}，实测低字节 {t[p+64]}。'
        src+=f' @0x{start:X} | {tpath} @0x{p:X}'
    else:
        base,n,k,ptr,disp=tables[typ];start=filed-16;j=(start-base)//40;assert start==base+j*40 and j in range(n)
        nm=name(r,start+k);nxt=s(r,start+40);assert old==nxt
        msg=f'{typ}[{j}] {nm} 的记录始于 {start:#x}，类字段 {filed:#x} 值 {u(r,filed):#x}。当前索引 {u(r,start)}。旧证据的 {old} 来自类字段 +0x18，已是下一项索引。该项不能用来认定物理通道或中断号。'
        if int(oldn)!=j:msg+=f'原行号 {oldn} 也不符。'
        src+=f' @0x{start:X} | 06_系统/objects.csv'
    assert u(r,start)!=old and row['meaning'].startswith(nm+' '),(rid,nm)
    audit.append([rid,typ,j,nm,hex(start),hex(filed),u(r,start),nxt,old]);records.append([rid,'IPCU 记录和跨行字段归属','差异',msg,src])
for i in range(891,999):
    rid=f'SW2-{i:04}';v=M[rid];off=int(v['file_offset'],0); assert off==0xA436C+40*(i-1) and off>=0xACE78
    vv=struct.unpack_from('<10I',r,off);pairs=re.findall(r'f(\d+)=(\d+)',v['meaning']);assert len(pairs)==8 and all(vv[int(k)]==int(val) for k,val in pairs) and v['value']==f'class={vv[1]}'
    assert int(v['va'],0)==0x10F926000+off and int(v['pa'],0)==0x40F926000+off
    kind='任务表终止记录及填充区' if off+40<=0xACEE0 else '名称池附近' if off<0xAD2F0 else '后续文本或数据区'
    msg=f'旧窗 [{off:#x},{off+40:#x}) 在{kind}，九个数字可按原字节重读。四张资源表各有独立计数和结束标记，末表止于 0xA9AB8。127 条任务模板止于 0xACE78。此窗不属于这五张表，原 class={vv[1]} 不能解释为对象类别。'
    records.append([rid,'SW2 旧窗口越过枚举表终点','差异',msg,f'{rt} @{off:#x} | 06_系统/objects.csv + tasks.csv | 33_未决系统/rid.csv'])
assert q(a,0x38B730)==0x115C899D0 and a.count(struct.pack('<Q',0x115C899D0))==1
assert u(a,0x38B2B4)==u(a,0x38B5D8)==0xF94398E0
records.append(['HW-0783','事件对象字面量与取址指令分列','限定','app 只有一枚完整的 64 位基址常量，位于 file 0x38B730。0x38B2B4 和 0x38B5D8 均是 ldr x0,[x7,#0x730] 取址指令。两次引用不能计为两处字面量。另见四个字段子址，完整对象长度未证。',apppath+' @0x38B730,0x38B2B4,0x38B5D8 | 33_未决系统'])
expected=[(0x0dff0000,0),(0x0dfff000,128),(0x0dff4000,10)]
for addr,n in expected:
    b=(root/f'work/realread/20261207/page_{addr:08X}.bin').read_bytes();assert len(b)==1024
    assert sum(v[0]!=0 for v in struct.iter_unpack('<I',b))==n
    sampling.append([f'{addr:#010x}',len(b),n,hashlib.sha256(b).hexdigest()[:16]])
records.append(['BOOT-0009','板级供电时序与静态快照','未决','三段留档各 1024 B。按小端 u32 计，非零字分别为 0、128、10。三段都缺少启动前后时间标记和板级信号对应关系，无法据此区分供电及复位责任。','work/realread/20261207/ 三份 PMU 快照 | 56_逐项复算/系统/供电快照.csv'])
records.append(['BOOT-0010','启动责任归属的证据范围','未决','交付镜像没有芯片内部 ROM 实现。现有资料不能确认启动验证职责归属。判断需要厂商对该机型的启动阶段说明，不能从缺少字符串推演。','44_媒体前端未决/rid.csv | 05_数据/master_rows.csv'])
imgs={};gz={};members={};changes=[];words=[]
for v in range(21,28):
    b=(root/f'work/upd_tools/out/v{v}_plain/05_program.bin').read_bytes();first,num=struct.unpack_from('<II',b,112);data=b[first*512:(first+num)*512];assert len(data)==5625856
    z=zlib.decompressobj(31);im=z.decompress(data)+z.flush();assert z.eof and len(im)==13834248 and not any(z.unused_data)
    lens=len(data)-len(z.unused_data);assert struct.unpack_from('<II',data,lens-8)==(zlib.crc32(im),len(im))
    members[v]=lens;imgs[v]=np.frombuffer(im,dtype='<u4');gz[v]=np.frombuffer(data,dtype='u1')
for ix,(a0,b0) in enumerate(list(zip(range(21,27),range(22,28)))+[(21,27)]):
    rid=f'VDC-{107+5*ix:04}';gzid=f'VDC-{108+5*ix:04}';pair=f'V{a0}→V{b0}'
    x,y=imgs[a0],imgs[b0];d=np.flatnonzero(x!=y);off=d[(d<0x6F0000//4)|((d>=0xA40000//4)&(d<0xAD2000//4))];freq=collections.Counter()
    for w in off:
        l,h=int(x[w]),int(y[w]);assert (l&0x7FC00000)==0x11000000 and not ((l^h)&~(0xfff<<10))
        delta=((h>>10)&4095)-((l>>10)&4095);freq[delta]+=1;words.append([rid,pair,hex(int(w)*4),delta])
    assert len(off)==int(re.search(r'=(\d+)',V[rid]['value'])[1]);assert freq=={int(x):int(y) for x,y in re.findall(r'delta([+-]\d+)×(\d+)',V[rid]['value'])}
    if a0 in (24,25):assert not len(d)
    src=f'work/upd_tools/out/v{a0}_plain + v{b0}_plain / 05_program.bin 子镜像 3 | 56_逐项复算/系统/版本复算.csv'
    label='，'.join(f'{k:+d} × {v}' for k,v in sorted(freq.items())) or '无变字'
    versions.append([rid,'七对镜像代码区逐字与立即数复核','吻合',f'{pair} 两段 {len(off)} 个对齐字改变（{label}）。'+('均为 ADD 的 12 位立即数变化，其他位逐字不变。' if freq else '所核两段逐字节相同。')+'此判定只覆盖静态指令字段。',src])
    m=gz[a0]!=gz[b0];n=int(m.sum());runs=int(np.sum(m&~np.r_[False,m[:-1]]));short=min(members[a0],members[b0]);extra=int(m[short:].sum());span=max(members[a0],members[b0])-short
    assert int(V[gzid]['length'])==len(m);assert int(re.search(r'=([\d,]+)',V[gzid]['value'])[1].replace(',',''))==n
    assert int(re.search(r'区段=(\d+)',V[gzid]['value'])[1])==runs
    changes.append([rid,gzid,pair,len(off),label,members[a0],members[b0],short,n-extra,span,extra,n,runs])
    versions.append([gzid,'压缩成员与扇区补齐分别复核','差异' if members[a0]!=members[b0] else '吻合',f'{pair} 成员长 {members[a0]}/{members[b0]} B，共同前缀按位置比较差 {n-extra} B。长度差 {span} B，较短一端补零后其中 {extra} B 存在数值差异。旧长度 5,625,856 B 指整个存储区，含填充，共 {n} B 不同，{runs} 段。',src])
save('系统逐项.csv',H,records);save('版本逐项.csv',H,versions)
save('IPCU字段.csv',['RID','表','行序','名称','行首','原登记位置','当前索引','下条索引','旧证据数字'],audit)
save('供电快照.csv',['页首','字节数','非零32位字数','摘要前16位'],sampling)
save('版本复算.csv',['对齐字RID','压缩区RID','版本对','变字','ADD立即数差','旧成员长度','新成员长度','共同长度','共同段差异','长度差','补零比较增加差异','存储区差异','差异段'],changes)
save('版本变字.csv',['RID','版本对','文件偏移','立即数差'],words)
print('PASS',len(records),'主表',len(versions),'版本',len(words),'变字',len(ts),'任务',len(obj),'资源')
