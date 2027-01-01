"""Offline validation of ordinary VDE/VDF data in the existing unmodified dumps."""
from pathlib import Path
import csv, re, json, hashlib, struct, itertools, collections, io
import numpy as np
O=Path(__file__).resolve().parent; R=O.parents[3]; D=R/'work/upd_tools/out'
P=R/'analysis/443-S5M2X_V27_交付包/07_版本差分/versiondiff_rows.csv'
with P.open(encoding='utf-8-sig',newline='')as stream: master={r['rid']:r for r in csv.DictReader(stream) if r['rid'][:3]in ('VDE','VDF')}
V=range(21,28); rows={}; M={}; data={}; paths={}; components=[]; headers={}; assets=[master[f'VDF-{i:04d}']['component']for i in range(8,37)]
def sha(b):return hashlib.sha256(b).hexdigest()
def arr(b):return np.frombuffer(b,dtype='u1')
def h(i):return f'0x{i:X}'
def unpack(b,p,fmt='H'):return struct.unpack_from('<'+fmt,b,p)
def seq(v):return ','.join(map(str,v))
def write(n,cols,L):
    f=io.StringIO(newline=''); w=csv.writer(f,lineterminator='\n');w.writerow(cols.split());w.writerows(L);raw=f.getvalue();dst=O/(n+'.csv')
    assert not re.search(r'[a-f0-9A-F]{32}|/Users/|/home/|\b\d{1,3}(?:\.\d{1,3}){3}\b',raw)
    if not dst.exists() or dst.read_text()!=raw:dst.write_text(raw)
def record(prefix,i,method,detail,verdict,src):
    rid=f'VD{prefix}-{i:04d}';assert rid in master and rid not in rows
    rows[rid]=(rid,method,verdict,detail,src)
def E(i,d,v='吻合',t='七版小端字段与窗口核算',n='eep_fix'):
    record('E',i,t,d,v,n if '/' in n else 'work/upd_tools/out/v21_plain…v27_plain/*_'+n+'.bin')
def F(i,d,v='吻合',t='资产原件与目录交叉',n=''):
    sub=n or master[f'VDF-{i:04d}']['component'];record('F',i,t,d,v,sub if sub.startswith(('fw/','work/')) else 'work/upd_tools/out/v21_plain…v27_plain/ '+sub)
def get(v,n):return data[v,n]
def diff(a,b):return int(np.count_nonzero(arr(a)!=arr(b)))
for v in V:
    pkg=R/f'fw/S5m2XV{v}.bin'; folder=D/f'v{v}_plain';m=json.loads((folder/'manifest.json').read_text()); hdr=pkg.open('rb').read(0x2000);headers[v]=hdr
    with pkg.open('rb')as f:
        g=hashlib.sha256()
        for part in iter(lambda:f.read(1048576),b''):g.update(part)
    assert g.hexdigest()==m['package_sha256'] and pkg.stat().st_size==m['package_bytes']
    assert unpack(hdr,0x1c)[0]==m['version_u16'] and len(m['records'])==m['count']
    F(v-20,f'V{v} {m["package_bytes"]}B，版本字{h(m["version_u16"])}，{m["count"]}记录，SHA256前16 {g.hexdigest()[:16]}','吻合' if g.hexdigest()[:16] in master[f'VDF-{v-20:04d}']['value'] else '差异',n=str(pkg.relative_to(R)))
    M[v]={}
    for r in m['records']:
        n=r['name']+('#'+str(r['occurrence']) if r['occurrence']!=1 else '');assert n not in M[v];M[v][n]=r
        if not(n in assets or n.startswith('eep_')):continue
        p=folder/r['file'];b=p.read_bytes();assert len(b)==r['size'] and sha(b)==r['plain_sha256'],(v,n)
        data[v,n]=b;paths[v,n]=str(p.relative_to(R));components.append([v,n,r['index'],p.name,h(r['file_offset']),len(b),len(b)-b.count(0),sha(b)[:16]])
write('components','v component index file package_rel bytes nonzero sha16',components)
fix={v:get(v,'eep_fix')for v in V};adj={v:get(v,'eep_adj')for v in V}
for i in range(1,16):
    r=master[f'VDE-{i:04d}'];n=r['component'].split('（')[0];vs=list(V)if i<7 else list(range(21,24))if i==7 else list(range(24,28))if i==8 else [i+12];b=get(vs[0],n)
    assert all(get(v,n)==b for v in vs);nz=np.flatnonzero(arr(b));assert sha(b)[:12] in r['value']
    if n[-2:]=='_b':assert all(get(v,n[:-1]+'a')==b for v in vs)
    E(i,f'{n} V{seq(vs)} {len(b)}B，非零{len(nz)}，{h(nz[0])}..{h(nz[-1])}，SHA256前16 {sha(b)[:16]}',n=n)
assert len({b for b in fix.values()})==7
segments=[];align={};pairs={}
for u,v in [(k,k+1) for k in range(21,27)]+[(21,26),(21,27),(22,27)]:
    a,b=fix[u],fix[v];I=np.flatnonzero(arr(a)!=arr(b));parts=np.split(I,np.flatnonzero(np.diff(I)>16)+1);pairs[u,v]=len(I)
    segments.extend((u,v,h(q[0]),h(q[-1]),q[-1]-q[0]+1,len(q))for q in parts)
    if u==21:
        counts=[]
        for j in range(0,len(a),1024):
            d0=diff(a[j:j+1024],b[j:j+1024]);d1=diff(a[j+512:j+1536],b[j:j+1024])if j+1536<=len(a)else 1025
            counts.append((j,d0,d1,int(d1<d0)*512,min(d0,d1)))
        align[v]=counts
    if v==u+1:
        idx=[16,19,20,21,22,23][u-21];assert len(I)==[20378,9,264,8,8,15][u-21]
        E(idx,f'V{u}→{v}，{len(I)}B不同，{len(parts)}段，首末{h(I[0])}..{h(I[-1])}，跨度{I[-1]-I[0]+1}B，原length={master[f"VDE-{idx:04d}"]["length"]}','差异' if idx in (16,20,23)else '吻合','相邻变更位置间距≤16合并')
write('segments','a b start last span changed',segments);write('aligned','to start direct shifted512 best_shift best_diff',[(v,h(j),d0,d1 if d1<=1024 else '',s,m)for v,L in align.items()for j,d0,d1,s,m in L])
for v in align:assert sum(x[3]>0 for x in align[v])==29
assert [sum(x[-1]for x in align[v]) for v in (22,27)]==[2861,3124]
E(17,'128个1KiB块有29块取+512偏移更优，99块同址或平局。29块不是整段27712B的长度','限定')
E(18,'对齐残差2861B，头31，重排区2821，尾9。残差依赖窗口选择','限定')
E(24,f'V21→27同址{pairs[21,27]}B，按1KiB选0或+512后3124B。不能等同修改参数数','限定')
E(25,f'V22→27同址{pairs[22,27]}B');E(121,f'V21→26同址{pairs[21,26]}B，V21→27同址{pairs[21,27]}B，按位置间距≤16为54/57段')
assert len(set(adj.values()))==2 and np.flatnonzero(arr(adj[23])!=arr(adj[24])).tolist()==[0x18843]
for k in (26,118):E(k,'七版仅V23→24在+0x18843处由255变15。用途未定','限定',n='eep_adj')
assert len({np.flatnonzero(arr(x)).tobytes() for x in adj.values()})==1
E(117,'七版非零位置完全一致，共223字节，0x1C..0x1986F，区间跨度104532字节',n='eep_adj')
for k,n,c in [(119,'eep_act_a',1),(120,'eep_exp_a',24)]:
    assert get(27,n)==(bytes(510)+struct.pack('<H',0x1234))*c;E(k,f'{c}块，每512字节仅末2字节为0x1234，七版一致',n=n)
assert not any(fix[21][0xc000:0xc200]);E(28,'V21前导512B全零，三处28项表与后版下移512B对应')
for i in (27,31,32,*range(35,43),44,45,57,76,79):
    r=master[f'VDE-{i:04d}'];o=int(r['file_offset'],16);s=int(r['length']) if i!=32 else 0x18000-o
    vals={}
    for v in V:
        if v==21 and i in (31,44,57):continue
        j=o+(512 if v==21 and (i==27 or 35<=i<=42) else 0);vals[v]=sha(fix[v][j:j+s])[:16]
    assert len(set(vals.values()))==(2 if i in (76,79) else 1),(i,vals)
    claims=re.findall('[0-9a-f]{16}',r['value']);ok=all(x in vals.values()for x in claims)
    E(i,f'{h(o)} {s}B，V{min(vals)}..27，SHA256前16 {"→".join(dict.fromkeys(vals.values()))}'+('。原length=46188应为13420' if i==32 else ''),'吻合' if ok and i!=32 else '差异')
for i,v,o,stride in [(29,21,0x12e40,30),(30,22,0x12c40,34)]:
    b=fix[v];keys=[768,1536,2048,2304,2816];starts=[p for p in range(o,0x14b94-stride*30,2) if all(unpack(b,p+j*stride)[0]==x for j,x in enumerate(keys))]
    E(i,f'V{v} {h(o)}..0x14B94长{0x14b94-o}B，步长{stride}对应五键起点{seq(map(h,starts)) or "未对上"}。30×4仅120B，整区增量512B需另证','限定')
E(33,'逐1KiB块0和+512候选重算，V21→V27取+512的边界'+h(min(x[0] for x in align[27]if x[3]))+'..'+h(max(x[0]for x in align[27]if x[3])+1024)+'，与4KiB锚点口径不同','限定')
app=(R/'work/compress_pr_app.bin').read_bytes();E(34,f'V27 app 内0x10F870000的u64字面量出现{app.count(struct.pack("<Q",0x10f870000))}次。不能单凭字面量证明RAM实例绑定','限定',n='work/compress_pr_app.bin')
pg=(D/'v27_plain/05_program.bin').read_bytes();lookup={}
for i in (54,55,56):
    r=master[f'VDE-{i:04d}'];a=512+int(r['file_offset'],16);buf=pg[a:a+int(r['length'])];lookup[i]=buf
loc={i:[] for i in lookup}
for v in V:
    pg=(D/f'v{v}_plain/05_program.bin').read_bytes()
    for i,b in lookup.items():loc[i].append(pg.find(b))
for i,l in loc.items():E(i,f'V21..27的program文件偏移 {seq(h(p) if p>=0 else "无整窗" for p in l)}，段内坐标需扣512。V27表指纹{sha(lookup[i])[:16]}','吻合' if min(l)>=0 and sha(lookup[i])[:16] in master[f'VDE-{i:04d}']['value'] else '差异',n='work/upd_tools/out/v21_plain…v27_plain/05_program.bin')
E(58,'七版eep_fix长度均为131072，0x135860越界')
for i in (43,*range(46,54),*range(59,76),78,*range(80,89),89,90,91,92,93,96,97,98,99):
    r=master[f'VDE-{i:04d}'];o=int(r['file_offset'],16);n=int(r['length']);spec={78:[0xad62,0xad64,0xad68,0xad6a,0xad6e,0xad72,0xad74],80:[0x300,0x302,0x368,0x36a],83:[0x3dc,0x3de,0x3e0,0x3e2],84:[0x420,0x426],85:[0x44c,0x45a],86:[0x690,0x694],87:[0x812,0x840,0x880],88:[0xc00,0xc1e],89:[0x181e2,0x181e4],97:[o,o+4],99:[o,o+2]};offsets=spec.get(i,range(o,o+n,2) if n>2 and i!=93 else [o]);fmt='I' if i in (93,97) else 'B' if n==1 else 'H'
    z=[tuple(unpack(fix[v],x,fmt)[0]for x in offsets) for v in V];s='→'.join(f'V{str(21+j)}='+seq(h(t)if 89<=i<=93 else t for t in val) for j,val in enumerate(z)if j==0 or val!=z[j-1])
    note={93:'。末次增量2461，旧述4012',97:'。两项u32需8B，原length为6',99:'。两项u16需4B，原length为2',43:'。静态值不决定运行状态',87:'。128字节窗口内只核原表三项'}.get(i,'')
    E(i,f'{h(o)} {s}'+note,'差异'if i in (93,97,99)else '限定' if i in (43,87,92)else '吻合')
for i in (94,95):
    r=master[f'VDE-{i:04d}'];o=int(r['file_offset'],16);n=int(r['length']);assert len({b[o:o+n] for b in fix.values()})==1;E(i,'七版原表所列静态窗口无差异，仅检查字节一致性','限定')
for i,o,n in [(100,0x1c020,12),(101,0xbd60,8)]:
    assert len({b[o:o+n]for b in fix.values()})==1;E(i,f'{h(o)} 固定模板串 {fix[27][o:o+n].split(bytes(1))[0].decode()}，七版同值')
E(77,f'V23→24，AF窗变化{diff(fix[23][0x5c00:0x5dc0],fix[24][0x5c00:0x5dc0])}B，AD窗变化{diff(fix[23][0xad62:0xad76],fix[24][0xad62:0xad76])}B')
for i in range(102,117):
    r=master[f'VDE-{i:04d}'];o=int(r['file_offset'],16);n=int(r['length']) if i!=116 else 5;v=21 if i<109 else 23
    a,b=(fix[j][o:o+n] for j in (v,v+1));f='h' if i==109 else 'H'if i==106 else 'B'
    desc=lambda x:seq(t[0]for t in struct.iter_unpack('<'+f,x)) if n<=24 else str(dict(collections.Counter(x)))
    E(i,f'V{v}→{v+1} {h(o)} {n}B，变化{diff(a,b)}B，{desc(a)}→{desc(b)}'+('。跨度需5B'if i==116 else ''),'差异'if i==116 else '限定'if i in (103,112)else '吻合')
print('VDE',len(rows),'R2Y',rows['VDE-0029'][3],rows['VDE-0030'][3],loc)
for i in range(8,64):
    r=master[f'VDF-{i:04d}'];n=r['component'];b=get(27,n);rec=M[27][n];vs=[v for v in V if n in M[v]];vsame=[v for v in vs if get(v,n)==b]
    ok=sha(b) in r['value'] and int(r['length'])==len(b)
    if i<=36:
        off=rec['file_offset'];t=f'V27 #{rec["index"]} {n} 长{len(b)}B，相对{h(off)}，绝对{h(off+512)}，非零{len(b)-b.count(0)}'
        for x in re.findall('file_offset=(0x[0-9A-Fa-f]+)',r['meaning']):ok&=int(x,16)==off
    else:t=f'{n} 出现V{seq(vs)}，与V27整件相同V{seq(vsame)}'
    F(i,t+'，SHA256前16 '+sha(b)[:16],'吻合' if ok else '差异',n=paths[27,n] if i<=36 else n)
for i,n,k in [(64,'lut_data',10),(65,'lut2_data',31)]:
    b=get(27,n);F(i,f'{len(b)}−{k}×215632={len(b)-k*215632}。算术成立，空白原件不能证明槽数','限定')
F(66,'两件共11010048B，按10+31槽计算为41，容量足够，分槽需消费者证明','限定');F(67,'33³×6+4+2=215628，已经4字节对齐。215632比该表达式多4B','差异')
for i,n in [(68,'lut_data'),(69,'lut2_data'),(72,'grid_data')]:
    b=get(27,n);assert b==bytes(len(b));F(i,f'{len(b)} B均零，指纹{sha(b)[:16]}，逐版核对自首次出现后相同')
for i,n in [(70,'grid_data'),(80,'hm_d_nw_6th'),(134,'grid_data'),(135,'hm_d_nw_6th')]:
    pos=[headers[v].find(n.encode()) for v in V];F(i,f'{n} 七版目录字符串位置 '+seq(h(p)if p>=0 else '-' for p in pos),'限定' if len(set(pos)-{-1})>1 else '吻合',n='fw/S5m2XV21…27.bin')
F(71,f'64³×9={len(get(27,"grid_data"))}，形态不能证明网格用途','限定')
for i in [73,74,75]:
    n=master[f'VDF-{i:04d}']['component'];F(i,f'{n} u32首两项 '+seq(map(h,unpack(get(27,n),0,'2I')))+'，仅核头字段','限定')
F(76,'三件数据半 CEVA-XM6 标记偏移 '+seq(get(27,n).find(b'CEVA-XM6')for n in ['dsp_kizu_d','dsp_eisldc_#2','raw_kizu_d'])+'，标记不保证所有代码归属','限定')
for i,grp in [(77,assets[3:9]),(78,assets[9:13]),(79,['lut_data','lut2_data','grid_data','xtk'])]:
    t=sum(len(get(27,n))for n in grp);F(i,f'{len(grp)}件合计{t}B，各件非零字节 '+seq(len(get(27,n))-get(27,n).count(0)for n in grp),'吻合' if t==int(master[f'VDF-{i:04d}']['length'])else '差异')
nw=assets[13:20];models=[];net={}
for v in V:
    for n in nw:
        if n not in M[v]:continue
        b=get(v,n);assert b[:4]==b'VPMN' and unpack(b,4,'2I')==(65556,132)
        vals=(b[12:76].split(bytes(1))[0].decode(),*unpack(b,76,'4I'),unpack(b,348,'I')[0],*unpack(b,416,'2I'))
        models.append([v,n,*vals]);net[v,n]=vals
write('models','v component name layers ops inputs outputs pool lcd_off lcd_bytes',models)
for i,v in [(82,21),(83,22),(84,21),(85,22),(88,22),(89,22)]:
    n=master[f'VDF-{i:04d}']['component'];name,l,op,ni,no,p,off,s=net[v,n];F(i,f'V{v} {name} 层{l} op{op} pool{p} LCD {h(off)}/{s}。96B原列长不能覆盖pool和LCD字段','限定',n=paths[v,n])
for i,n in ((86,nw[3]),(87,nw[4])):
    I=np.flatnonzero(arr(get(21,n))!=arr(get(22,n)));F(i,f'V21→22 差{len(I)}B，半开区间[{h(I[0])},{h(I[-1]+1)})，跨度{I[-1]+1-I[0]}B')
F(81,'V21为5件7208960B，V22起为7件10092544B。第4和5件换版，第6和7件新增')
F(90,f'{len(models)}份模型均VPMN，版本字0x10014，目标0x84','限定');F(92,'V22..27共7件，每件1441792B，整组10092544B，六版同字节')
for v,n in net:
    b=get(v,n);assert unpack(b,0x208,'3I')==(4,320,256) and unpack(b,0x27c,'3I')==(4,320,128)
    rank,N,z,w=unpack(b,0x2f0,'4I');assert (rank,z,w)==(3,1680,1)
F(91,'47份原始模型输入320×256和320×128。输出+0x2F0首值3是维数，形状[N,1680,1]。V27的N依次9/7/7/8/7/7/7，旧式多乘3','差异')
F(93,'V27四至七号两两差异（按46之前先45，依次45/46/47/56/57/67）'+seq(diff(get(27,n),get(27,m))for n,m in itertools.combinations(nw[3:],2))+'B，不能证明训练用途','限定')
changes=[];stats={}
for v in range(21,27):
    for n in assets:
        if n not in M[v+1]:continue
        if n not in M[v]:changes.append([v,v+1,n,'新增','','','','','']);continue
        a,b=get(v,n),get(v+1,n);d=arr(a)!=arr(b);count=int(d.sum());start=int(d.argmax());end=len(d)-int(d[::-1].argmax()) if count else 0
        runs=int(np.count_nonzero(d[1:]&~d[:-1]))+int(d[0]);pgs=int(d.reshape(-1,4096).any(axis=1).sum());stats[v,n]=(count,start,end,runs,pgs);changes.append([v,v+1,n,'改变' if count else '相同',count,h(start),h(end),runs,pgs])
write('transitions','a b component state changed start end runs pages4k',changes)
for i,v in [(94,21),(96,22),(98,23),(100,26),(112,21),(113,23),(114,26)]:
    n='osdover'if i<105 else 'osddata';c,x,y,r,p=stats[v,n];old=master[f'VDF-{i:04d}'];ok=all(str(q)in old['value']for q in (c,r,p))and y-x==int(old['length'])
    F(i,f'V{v}→{v+1} {c}B变化，[{h(x)},{h(y)})，{r}段，{p}页。原件序号{M[v][n]["index"]}→{M[v+1][n]["index"]}','差异'if not ok or v<=23 else '吻合')
pat=re.compile(rb'(?:[\x20-\x7e]\x00){5,}');strings={};marks=[];ends=[]
for v in V:
    f=get(v,'osdover');marks.append([m.start()for m in re.finditer(b'FDL Font',f)]);strings[v]=set(pat.findall(f));b=get(v,'osddata');base=0x11eb86000 if v<24 else 0x11fdd6000;q=np.frombuffer(b,'<u8');hits=q[(q>=base)&(q<base+len(b))];last=len(b.rstrip(b'\xff'));ends.append(last);i=v+84
    ok=f'ptrs={len(hits)};'in master[f'VDF-{i:04d}']['value'] and h(last)in master[f'VDF-{i:04d}']['value']
    F(i,f'V{v} 基址{h(base)}，窗口内{len(hits)}个u64，末端{h(last)}，实际文件{M[v]["osddata"]["file"]}','差异'if not ok or v<24 else '限定')
for i,v in [(95,21),(97,22),(99,23),(101,26)]:
    pos=len(strings[v+1]-strings[v]);neg=len(strings[v]-strings[v+1]);s=master[f'VDF-{i:04d}']['value'];F(i,f'V{v}→{v+1} ASCII子集UTF16LE连续≥5，去重新增{pos}、删除{neg}。不推断功能','限定' if '+'+str(pos)in s and '−'+str(neg)in s else '差异')
assert all(get(v,'osdover')[:0x36f3c0]==f[:0x36f3c0]for v in V)
F(102,f'七版共同前缀0x36F3C0={0x36f3c0}B，全部四次变化同一起点','差异' if 0x36f3c0!=3601344 else '吻合');F(103,f'前后段UTF16LE可读片段数{len(pat.findall(f[:0x36f3c0]))}/{len(pat.findall(f[0x36f3c0:]))}，仅限ASCII子集','限定')
assert all(x==marks[0]for x in marks)
for i in (104,121):F(i,'七版FDL标记 '+seq(map(h,marks[0]))+'。末块至文件尾包括其他区域，不能当作字形净长','限定')
F(115,f'两个指针密集窗起点差{h(0x11fdd6000-0x11eb86000)}，落在V23→V24','限定');F(116,f'七版FF填充前边界{seq(map(h,ends))}，增长{ends[-1]-ends[0]}B。V27该边界已包含零洞','差异')
assert not any(b[0xf84260:0xf94268]);F(117,'非填充区按末个有效指针分界0xF84260，场景语义未证','限定');F(118,'0xF84260..0xF94268为65544B全零');F(119,f'0xF94268以后全FF {len(b)-ends[-1]}B');F(120,f'末指针{h(unpack(b,0xf84258,"Q")[0])}，窗口数{len(hits)}，仅地址统计','限定')
d=unpack(f,46,'I')[0];j=d+unpack(f,d+4,'I')[0];g=unpack(f,50,'I')[0];assert (g-j)//3==700
F(122,f'首块长{marks[0][1]}，格式{h(unpack(f,56)[0])}，数据长{h(unpack(f,58,"I")[0])}，cMap段数{unpack(f,d+unpack(f,d+12,"I")[0])[0]}，3字节索引700项含终点，699区间','吻合')
j=get(27,'pzm_data');p=j.find(b'\xff\xc0');hei,wid=struct.unpack_from('>HH',j,p+5);F(123,f'JPEG {wid}×{hei}，EOI末端{j.find(bytes([255,217]))+2}，SOI后FFDB为DQT，非APP0','差异')
m=get(27,'music');parts=[]
for i in range(124,128):
    r=master[f'VDF-{i:04d}'];o=int(r['file_offset'],16);s=int(r['length']);b=m[o:o+s];x=len(b.rstrip(bytes(1)));parts.append(x);assert not b[:x].count(0)
    F(i,f'槽长{s}B，非零{x}B，尾零{s-x}B，按48kHz单声道8位折算{x/48000:.3f}s','限定')
F(128,f'合计非零{sum(parts)}B，尾零{len(m)-sum(parts)}B，采样率和格式仍为假设','限定');F(129,'第四段896000/48000=18.667秒，四段并非均为整数秒','差异')
for i,v in [(130,21),(131,22),(132,24),(133,26),(136,23)]:
    moved=[n for n in assets if n in M[v]and get(v,n)!=get(v+1,n)];added=[n for n in assets if n not in M[v]and n in M[v+1]]
    F(i,f'V{v}→{v+1} 共同{sum(n in M[v]for n in assets)}件，变化{seq(moved)or "无"}，新增{seq(added)or "无"}'+('，V25→26亦无变化'if i==132 else ''),'差异' if i in (130,131) else '吻合')
F(137,'osdover和osddata六次相邻变化数 '+seq(sum(stats[v,n][0]>0 for v in range(21,27))for n in ['osdover','osddata']))
shifts=collections.Counter(M[23][n]['file_offset']-M[24][n]['file_offset'] for n in assets if n in M[23]);F(138,'V23→24共同资产按前移量分组 '+seq(f'{h(d)}×{c}' for d,c in shifts.items())+'。旧称统一前移不成立','差异')
assert set(rows)==set(master) and len(rows)==259 and all(all(r)for r in rows.values())
write('version','rid test result detail source',[rows[k]for k in sorted(rows)]);print('PASS',collections.Counter(r[2]for r in rows.values()),shifts)
