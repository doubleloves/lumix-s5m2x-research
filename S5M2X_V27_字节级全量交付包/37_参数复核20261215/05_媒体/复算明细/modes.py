from core import *
src=APP+' @0x209ebb8 18×16 B'
cross=PACK/'36_全面深挖20261213/05_视频显示音频/evidence/rows_516.csv'
supp={(int(x['container']),int(x['idx'])):x for x in rows(cross)}
assert len(supp)==516
tab=[unpack(A,p,f'96{typ}') for p,typ in zip((0x209e810,0x209e990,0x20a1db0,0x20a2050,0x20a2130),'IIIHH')]
save('行表关联.csv','esm t0 t1 t2 t3 t4',[(i,*vals) for i,vals in enumerate(zip(*tab))])
orig={}
for rid,d in master.items():
    if d['stage']=='RecMode 60p 行':
        ct,j,*z=map(int,re.fullmatch(r'列表 #(\d+) 行 (\d+)：key=(\d+) f4=(\d+) eSM=(\d+) fps=(\d+) param_file=(\d+) cnt=(\d+)',d['meaning']).groups())
        orig[ct,j]=(rid,*z)
assert len(orig)==355
out=[];incs=[];rec=[];stats=Counter();numbers=Counter();addr=set();fp=Counter();ptr=Counter()
for ct in range(18):
    va,n,pad=unpack(A,0x209ebb8+ct*16,'QII');start=va-BASE
    rid=name('MED2',ct+1);d=master[rid]
    assert pad==0 and int(d['file_offset'],0)==start and int(d['length'])==n and d['value']==f'list={ct} count={n}'
    add(rid,'容器指针减基址、计数与步长','限定',f'CT{ct} @{start:#x}，length={n} 是条数，字节数={n*24}',src+f' +{16*ct:#x}')
    for j in range(n):
        pos=start+24*j;addr.add(pos);k,f,e,fps,p=unpack(A,pos,'4IQ');o=p-BASE;cnt=u(A,pos+24)
        flags=A[o:o+40];assert not set(flags)-{0,1}
        flags_txt='/'.join(str(a) for a,z in enumerate(flags) if z)
        idx,mod=divmod(o-0x209d718,40);assert not mod and 0<=idx<70
        vals=[x[e] for x in tab];ptr[idx]+=1;stats[f]+=1
        new=supp[ct,j];assert all(int(new[x],0)==v for x,v in zip('file_off key f4 esm fps param_ptr'.split(),(pos,k,f,e,fps,p)))
        if new['t0_sdm']:assert int(new['t0_sdm'],0)==vals[0]
        detail=f'CT{ct}[{j}] 行@{pos:#x} key={k} f4={f} eSM={e} fps={fps} param@{o:#x} 以上全同。'
        rid=''
        if (ct,j) in orig:
            rid,*old=orig[ct,j];d=master[rid];assert old==[k,f,e,fps,o,cnt] and int(d['file_offset'],0)==o and d['value']==f'esm={e} fps={fps}'
            assert int(d['va'],0)==p and int(d['pa'],0)==p+0x300000000
            numbers[fps]+=1
            detail+=f'cnt={cnt} 取行外+24。file_offset指参数块。'+('' if fps==60 else '60p分组名不适用于该行。')
            add(rid,'24 B 行、参数指针、增补逐列及边界','限定',detail,APP+f' @{pos:#x} + '+rel(cross)+f' CT{ct}[{j}]')
        fp[fps]+=1;rec.append((ct,j,k,f,e,fps,flags))
        out.append([rid,ct,j,hex(pos),hex(k),f,e,fps,hex(p),hex(o),idx,flags_txt,*vals,cnt,'下一行key' if j<n-1 else '本容器外','一致','空' if not new['t0_sdm'] else '一致'])
        incs.append((ct,j,detail+f'T0={vals[0]} T4={vals[-1]} 非零字节={flags_txt}'))
assert sorted(addr)==list(range(0x209ecd8,0x20a1d38,24)) and len(ptr)==70
save('模式516.csv','rid ct row file key f4 esm fps param_va param_file block nonzero_byte_offsets t0 t1 t2 t3 t4 word_after_row after_row_origin supplement_match supplement_t0',out)
print('模式',stats,numbers,fp-numbers,ptr.most_common(4))
def report(id,detail,state='吻合',method='18容器逐行统计',source=src):add(id,method,state,detail,source)
def mf(i,detail,state='吻合'):report(name('MF4',i),detail,state)
def deep(i,detail,state='吻合'):report(name('DEEP-05',i),detail,state)
for rid in ['MF4-0001','DEEP-05-0001','DEEP-05-0005']:
    report(rid,'18头→516个独立行址，物理排序连续，0x209ecd8起24字节/条。增补516行逐键逐列同，t0_sdm列为空。')
mf(2,'f4=12/13/14/15 合计422，其他94，旧436/80多分了14行。','差异')
deep(2,'CT1=113，f4数15/28/50/20，fps为24/30/48/60/120')
deep(3,'CT2/3=70/51，CT4..7各36行')
deep(4,'CT8/9各22行且仅f4=13。CT0为14行，CT10..17各10行，共94，非10×9。','差异')
for i,f in enumerate((12,13,14,15),3):
    mf(i,f'f4={f} n={stats[f]} fps={sorted({x[5] for x in rec if x[3]==f})}。域内统计不证明容器品牌。','限定')
mf(7,'CT0/10..17中 f4=0/1/2/4/7/8 依次56/1/1/9/18/9行')
normal=[x for x in rec if 1<=x[0]<=3];vfr=[x for x in rec if 4<=x[0]<=9]
assert all(k>>8==flags[7]+flags[8]*2 for c,j,k,f,e,r,flags in normal)
assert all(k&65535==r for c,j,k,f,e,r,flags in vfr)
assert all(flags[0]==(4<=c<=9) and not flags[7]*flags[8] for c,j,k,f,e,r,flags in rec)
mf(11,'CT1..3 的234行高字节0/1/2与标志全符。但低字节实有 f4=12 的0x42、14的0x0d、15的0x1a，超出旧范围。','差异')
mf(12,'188行低16位=fps。高16位=0/16/17/18 各66/66/28/28行。0和16都属f4=13，16对应byte7=1，不能统一写0x10+area。','差异')
bad=[(c,j,k,z[19]) for c,j,k,f,e,r,z in normal if k%2!=z[19]]; assert len(bad)==90
for i in [13,16]:mf(i,f'CT1..3 有90/234行奇偶≠byte19（奇且0有48，偶且1有42）。首例 CT{bad[0][0]}[{bad[0][1]}] key={bad[0][2]} byte19={bad[0][3]}。','差异')
mf(14,'70个40B块，块首0x209d718..0x209e1e0，全部对齐，所有字节仅0/1。')
mf(15,'byte7/8互斥，分别202/76行。CT1..3 的234行可与key高字节互证，其余不同编码域不据此独立确认画幅。','限定')
mf(17,'188/188条 CT4..9 的byte0=1，其余328条为0。')
mf(18,'byte17共43行，除了48/50/100/120还含24和25各4行，不能当高帧率标志。','限定')
for i,idx in [(19,9),(20,11)]:
    hit=[(f,e) for c,j,k,f,e,r,fl in rec if fl[idx]];mf(i,f'byte{idx}置位{len(hit)}行，f4,eSM={sorted(set(hit))}，语义未定。','限定')
mf(21,'参数块67/68各被66行共享，66/69各28行。不能仅凭参数地址定档。','限定')
lookup={(c,j):x for c,j,x in incs}
for rid,c,js in [('DEEP-05-0006',1,[66]),('DEEP-05-0007',1,[67]),('DEEP-05-0008',1,[109]),('DEEP-05-0009',1,[110]),('DEEP-05-0010',1,[94,95]),('MF4-0037',1,[109]),('MF4-0038',1,[66,67]),('MF4-0039',1,[68,69]),('MF4-0040',1,[76,77]),('MF4-0041',1,[84,85]),('MF4-0042',2,[40])]:
    report(rid,' '.join(lookup[c,j].replace('以上全同。','') for j in js)+'仅证表内关系。','限定','行→参数块→T0/T4')
for i,v in enumerate(tab[:2],11):deep(i,f'T{i-11}[42..49]={list(map(hex,v[42:50]))}','限定' if i==12 else '吻合')
deep(13,'T2为u32，T3/T4为u16。42..45分别'+str(tab[2][42:46])+str(tab[3][42:46])+str(tab[4][42:46]))
assert set(unpack(A,0x209eb10,'42I'))=={3,9} and u(A,0x83d358,8)-BASE==0x209eb10
deep(14,'0x209eb10的42项u32只有3/9，0x83d358指向该表，仅证字面量。','限定')
slots=[0x83bd20,0x83cd10,0x83cd40,0x83d350,0x83cce0,0x83cdd0,0x83cc90,0x83ccb8];dst=[u(A,s,8)-BASE for s in slots]
deep(16,'指针槽依次指向 '+','.join(map(hex,dst)))
assert '#0x18' in code(A,0x83bcc0,0x60) and 'cmp w0, w3' in code(A,0x83bcc0,0x60)
deep(17,'0x83bcc0 比较key，容器索引左移4位，行步0x18，两个返回分支分别0/1。')
assert '#0x1c' in code(A,0x83ccf0,24)
deep(18,'0x83ccf0入口对空指针默认索引0，否则取+0x1c的eSM，0x83ccfc已是共用查表段。','限定')
report('MED-0035','CT1的66/67/109都是60，110仅30。109与110共用参数块，仍缺与样片同步的运行行号。','限定')
report('MED-0036','f4=13/14/15都有48，120仅见13。不能从48p直接判容器。','差异')
report('MF4-0036','行的5个字段没有唯一RCP ID，查行和名称、参数分派是不同函数。','限定')
report('MF4-0043','109/110共享参数且缺运行时绑定，格式枚举到文件的唯一映射未决。','未决')
report('MF4-0027',f'低15位小于506才查表。半字分支表@{u(A,0x5508b8,8)-BASE:#x}，0x54f998加有符号半字×4。','限定','质量开关边界',APP+' @0x54f950')
deep(15,'3个辅助表槽指向 '+','.join(hex(u(A,x,8)-BASE) for x in (0x83c5d0,0x83cc10,0x83cc18))+'。表边界及语义待定。','限定')
report('MED-0009','T0 96个u32，实际516个行索引均可读。','吻合','eSM索引回代',APP+' @0x209e810')
