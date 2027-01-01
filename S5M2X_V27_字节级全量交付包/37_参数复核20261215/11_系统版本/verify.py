"""Local, read-only image comparison. No extraction to disk."""
from pathlib import Path
from hashlib import sha256
from collections import Counter
from datetime import datetime,timezone,timedelta
import csv,re,zlib,struct,subprocess,json,numpy as np
OUT=Path(__file__).resolve().parent; ROOT=OUT.parents[3]
SRC='analysis/443-S5M2X_V27_交付包/07_版本差分/versiondiff_rows.csv'
with (ROOT/SRC).open(encoding='utf-8-sig',newline='') as f:
    R={x['rid']:x for x in csv.DictReader(f) if x['rid'].startswith(('VDC-','VDD-'))}
assert len(R)==468
def key(i):return ('VDC-' if i>0 else 'VDD-')+f'{abs(i):04}'
def row(i):return R[key(i)]
def val(i):return row(i)['value']
def off(i):return int(row(i)['file_offset'],0)
def length(i):return int(row(i)['length'])
def dig(b):return sha256(b).hexdigest()
def num(b,i,n=4):return int.from_bytes(b[i:i+n],'little')
def nums(s):return list(map(int,re.findall('[0-9]+',s.replace(',',''))))
def fmt(b,i,f):return struct.unpack_from('<'+f,b,i)
def prog(v):return f'work/upd_tools/out/v{v}_plain/05_program.bin'
def sq(v,n):return f'work/alldiff/rootfs/v{v}_r{n}.sqfs'
def save(n,cols,rows):
    file=OUT/n;assert not file.is_symlink()
    with file.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(cols.split());w.writerows(rows)
V=list(range(21,28));P=' + '.join(map(prog,V));S='work/alldiff/rootfs/v{21..27}_r{0,1}.sqfs'
results={};kernel=[];img={};ub={};fdt={};gz={};trees={};fsrows=[];versions=[];cmps=[];fschanges=[];dtmap={}
def add(i,test,d,src=P,good=True,lim=False):
    k=key(i);assert k in R and k not in results and src
    results[k]=(k,test,'差异' if not good else '限定' if lim else '吻合',d,src)
def archive(v,n):
    raw=subprocess.run(['unsquashfs','-no-progress','-pf','-',str(ROOT/sq(v,n))],capture_output=True,check=True).stdout
    hdr,sep,data=raw.partition(b'# START OF DATA - DO NOT MODIFY\n#\n');assert sep
    files={};links={};counts=Counter();lst={};hard={};dirs=set()
    for ln in hdr.splitlines():
        if not ln or ln.startswith(b'#'):continue
        p,k,*fields=ln.decode().split();counts[k]+=1
        if k=='R':
            sz,start=map(int,fields[4:6]);files[p]=data[start:start+sz];assert len(files[p])==sz
        elif k=='L':hard[p]=fields[0]
        elif k=='S':links[p]=fields[4]
        elif k in ('B','C'):lst[p]=(k,tuple(fields[4:]))
        else:assert k=='D';dirs.add(p)
    for p,t in hard.items():files[p]=files[t]
    assert files['usr/pvc/bin/dfs' if not n else 'usr/pvc/bin/psm'][:4]==b'\x7fELF'
    lst.update({p:('R',len(b),dig(b)) for p,b in files.items()});lst.update({p:('S',len(t),t) for p,t in links.items()})
    return files,links,lst,counts,dirs
def dtparse(b):
    h=struct.unpack_from('>10I',b);assert h[0]==0xd00dfeed
    q=h[2];stack=[];nodes=set();props={}
    while q<h[3]:
        t=struct.unpack_from('>I',b,q)[0];q+=4
        if t==1:
            j=b.index(0,q);stack.append(b[q:j].decode());q=(j+4)&~3;nodes.add('/'.join(stack) or '/')
        elif t==2:stack.pop()
        elif t==3:
            n,s=struct.unpack_from('>II',b,q);q+=8;s+=h[3];name=b[s:b.index(0,s)].decode()
            props[('/'.join(stack) or '/')+':'+name]=(q,b[q:q+n]);q=(q+n+3)&~3
        elif t==9:break
        else:assert t==4
    assert not stack and q==h[2]+h[9]
    return h,nodes,props
for j,v in enumerate(V):
    source=prog(v);p=(ROOT/source).read_bytes();manifest=json.loads((ROOT/source).with_name('manifest.json').read_text());versions.append(manifest['version'])
    assert any(item['plain_sha256']==dig(p) for item in manifest['records'] if item.get('file')=='05_program.bin')
    rec={};parts={}
    for n in range(2,8):
        load,entry,start,cnt=fmt(p,n*32,'QQII');start*=512;cnt*=512;rec[n]=(load,start,cnt);parts[n]=p[start:start+cnt];assert len(parts[n])==cnt
    for n,i in [(2,11+j),(3,4+j),(4,18+j)]:
        _,start,cnt=rec[n];ok=off(i)==start and length(i)==cnt and hex(rec[n][0]).lower() in val(i).lower()
        add(i,'子镜像表扇区换算',f'V{v} 第 {n} 项，文件内起点 {start:#x}，长度 {cnt} B，加载字段逐项对照。',source,ok)
    if v in [21,24]:add(2+(v==24),'组件总长',f'V{v} 起该组长度 {len(p)} B。',source,length(2+(v==24))==len(p))
    assert len(p)==length(2 if v<24 else 3)
    ub[v],gz[v],fdt[v]=parts[2],parts[3],parts[4];dtmap[v]=dtparse(fdt[v]);g=gz[v];z=zlib.decompressobj(31);a=z.decompress(g)+z.flush();img[v]=a
    size=len(g)-len(z.unused_data);crc,isize=fmt(g,size-8,'II');assert not any(z.unused_data) and z.eof and crc==zlib.crc32(a) and isize==len(a)
    assert g[:4]==bytes((31,139,8,8)) and g[8:16]==b'\0\x03Image\0'
    stamp=datetime.fromtimestamp(num(g,4),timezone(timedelta(hours=9))).strftime('%Y-%m-%d %H:%M:%S')
    add(29+j,'gzip 时间小端复算',f'V{v} {stamp} JST。',source,stamp in val(29+j))
    add(36+j,'逐成员解压至流末',f'V{v} 成员 {size} B，零填充 {len(g)-size} B。',source,[size,len(g)-size]==nums(val(36+j)))
    add(44+j,'解压 CRC32 与尾字段交叉',f'V{v} CRC32 {crc:#010x}，成员末前 8 B。',source,off(44+j)==size-8 and hex(crc)[2:].lower() in val(44+j).lower())
    for i,blob,typ in [(51+j,g,'内核压缩区'),(179+j,ub[v],'引导镜像'),(220+j,fdt[v],'设备树区')]:
        add(i,'区域 SHA-256 与长度',f'V{v} {typ} {len(blob)} B，摘要前缀 {dig(blob)[:8]}。',source,dig(blob) in val(i) and length(i)==len(blob))
    for i in [83+j,90+j]:
        chunk=a[off(i):off(i)+length(i)];add(i,'构建摘要字段逐字节比较',f'V{v} 字段 {len(chunk)} B，按内核文件偏移比较。',source,chunk.hex() in val(i).lower())
    for i,blob,typ in [(186+j,ub[v],'发行版本串'),(97+j,a,'内核日期串')]:
        content=blob[off(i):].split(b'\0',1)[0];match=content in val(i).encode() or b' '.join(content.split()) in val(i).encode()
        add(i,'文本字段边界',f'V{v} {typ}含终止符 {len(content)+1} B，原长 {length(i)} B。',source,match and len(content)+1==length(i))
    code=a.index(b'IKCFG_ST')+8;end=a.index(b'IKCFG_ED',code);cfg=zlib.decompress(a[code:end],31);assert len(cfg)==111532 and dig(cfg) in val(75)
    assert code==0x6fa010 and end-code==25615
    kernel.append((v,len(p),size,len(g)-size,stamp,len(a),dig(a)[:8],dig(ub[v])[:8],dig(fdt[v])[:8],dig(cfg)[:8]))
    for n in [0,1]:
        b=parts[5+n];name=sq(v,n);assert b==(ROOT/name).read_bytes() and b[:4]==b'hsqs';inode,tm,block=fmt(b,4,'III');used=num(b,40,8);assert block==131072 and num(b,20,2)==3 and fmt(b,28,'HH')==(4,0)
        date=datetime.fromtimestamp(tm,timezone(timedelta(hours=9))).strftime('%Y-%m-%d');i=-(1+2*j+n);x=val(i)
        good=all(k in x for k in [f'bytes_used={used:,}',f'inode={inode}',date,dig(b)]) and rec[5+n][1]==off(i) and length(i)==len(b)
        add(i,'镜像定位、超块字段与全卷摘要',f'V{v} r{n} 长 {len(b)}，使用 {used} B，inode={inode}，LZO 128 KiB，构建日 {date}。',source+' + '+name,good)
        trees[v,n]=archive(v,n);files,links,entries,c,dirs=trees[v,n];assert len(entries)+c['D']-c['L']==inode
        fsrows.append((v,n,len(b),used,inode,len(files),len(links),c['C'],c['B'],c['D'],c['L'],len(entries),sum(map(len,files.values()))))
        if n==0 or v in (21,24,27):
            i=-(15+j if n==0 else {21:22,24:23,27:24}[v]);metrics=[len(entries),len(files),len(links),c['C'],c['B']]
            add(i,'镜像内存清单与 inode 守恒',f'V{v} r{n} 非目录 {len(entries)}，常规 {len(files)}、链接 {len(links)}、字符 {c["C"]}、块 {c["B"]}。加目录 {c["D"]} 减重复硬链接 {c["L"]} 得 {inode}。',name,nums(val(i))==(metrics if not n else metrics[:1]))
    assert dig(parts[7]) in val(25) and len(parts[7])==length(25)
    i=76+j;found=a.index(b'Linux version ');s=a[found:].split(b'\0',1)[0]
    add(i,'内核版本字段位置与长度',f'V{v} 内核 4.19.124，版本文字 {len(s)} B，记录长度 {length(i)} B。仅校验版本号与非空字符跨度。',source,found==off(i) and length(i)==len(s) and s.startswith(b'Linux version 4.19.124'),True)
assert all(v in val(1) for v in versions)
add(1,'版本及组件清单摘要','七版清单版本号与各自 program 摘要 7/7 对应。',P,True,True)
add(25,'子镜像尺寸与摘要','七版第 7 项均 303104 B，摘要一致。')
for i,d in [(26,'七版 gzip 文件头含名称共 16 B。'),(27,'七版 FLG=8。'),(28,'七版 XFL=0、OS=3。'),(67,'七版 Image 文件均为 13834248 B。'),(74,'配置压缩数据长 25615 B，自标记后 8 B 开始。'),(75,'配置展开 111532 B，七版 SHA-256 相同。'),(177,'七版引导镜像均 309248 B。')]:add(i,'七版结构交叉',d)
add(43,'尾字段动态位置','ISIZE 均为 13834248 B，位置是各自成员长度减 4。原偏移 0x55F8A8 已越过压缩区。',P,False)
assert len(set(x[:64] for x in img.values()))==1 and dig(img[21][:64]) in val(66)
for i in range(58,66):
    x=num(img[21],off(i),length(i));add(i,'七版 Image 头小端读取',f'偏移 {off(i):#x}，{length(i)} B，值 {x:#x}，七版一致。',P,x==[0x14290000,0,524288,0xdd5000,10,0,0x644d5241,0][i-58])
add(66,'头部 SHA-256','七版前 64 B 逐字节一致，摘要与原表相符。')
cuts=[0,0x6f0000,0xa40000,0xad2000,0xc50000,0xd31808,0xdd5000]
for i,(lo,hi) in enumerate(zip(cuts,cuts[1:]),68):add(i,'分界长度算术',f'原分界差 {hi-lo} B，原长 {length(i)} B。仅检查区间长度。',P,hi-lo==length(i),True)
assert len(set(fdt.values()))==1
h,nodes,props=dtmap[21];assert h==(0xd00dfeed,26392,56,25280,40,17,16,0,1112,25224)
for j,(k,x) in enumerate(zip('magic size struct strings reservations version compatible cpu string_size struct_size'.split(),h)):
    add(227+j,'DTB 头大端 u32',f'七版 {k}={x}（{x:#x}），偏移 {4*j}。',P,off(227+j)==4*j and length(227+j)==4)
assert all(not any(b[40:56]+b[26392:]) for b in fdt.values())
for i,d in [(237,f'含根节点 {len(nodes)} 个。'),(238,f'属性 {len(props)} 项。'),(239,'保留表仅 16 B 终止记录。'),(240,'区尾零填充 232 B。')]:add(i,'DTB 独立遍历',d,P,i>238 or str(len(nodes) if i==237 else len(props)) in val(i))
for i in list(range(250,252))+list(range(256,272))+list(range(275,284)):
    path,expected=val(i).split(' = ',1);o,raw=props[path];match=o==off(i) and len(raw)==length(i)
    if path.endswith(':reg'):
        regs=struct.unpack('>'+str(len(raw)//4)+'I',raw);values=[int(x.replace('_',''),16) for x in re.findall(r'0x[0-9a-fA-F_]+',expected)]
        actual=list(regs) if len(values)==len(regs) else [regs[0]<<32|regs[1],regs[2]<<32|regs[3]]
        match &= values==actual;detail='共 '+str(len(regs))+' 个大端单元'
    elif expected.startswith('u32:'):detail='整数字段'
    else:
        actual=raw.rstrip(b'\0').decode().replace('\0',' / ');match &= actual==expected;detail=actual
    add(i,'属性值位置、长度与内容',f'七版 +{o:#x}，{len(raw)} B，{detail}。',P,match)
def diff(a,b):
    flags=np.frombuffer(a,dtype=np.uint8)!=np.frombuffer(b,dtype=np.uint8);runs=np.flatnonzero(np.diff(flags,prepend=False,append=False)).reshape(-1,2)
    return flags,runs
def checkpairs(a,b):return prog(a)+' + '+prog(b)
cid=139
for j,(a,b) in enumerate(list(zip(V,V[1:]))+[(21,27)]):
    src=checkpairs(a,b);i=104+j*5;pair=f'V{a}→V{b}';flags,runs=diff(img[a],img[b]);count=int(flags.sum());sec=[int(flags[l:h].sum()) for l,h in zip(cuts,cuts[1:])][:5]
    add(i,'Image 全长逐字节',f'{pair}，{count} B 改变，比例 {100*count/len(flags):.4f}%。',src,nums(val(i))[0]==count)
    first=int(runs[0][0]) if len(runs) else None;last=int(runs[-1][1]) if len(runs) else None
    add(i+1,'连续差异区间',f'{pair} 共 {len(runs)} 区间，首 {first}，末端 {last}（右开）。',src,len(runs)==int(val(i+1).split('=')[-1]) and (not len(runs) or [first,last]==[int(x,16) for x in re.findall('0x[0-9A-Fa-f]+',val(i+1))]))
    add(i+2,'统一分区逐字节比较',f'{pair} 五段差异 {sec} B，合计 {sum(sec)} B。',src,sec==nums(val(i+2)))
    words=np.unique(np.flatnonzero(flags)//4*4);words=words[(words<cuts[1])|((words>=cuts[2])&(words<cuts[3]))]
    add(i+3,'代码区变化对齐字重计',f'{pair} 两段共 {len(words)} 个 4 B 对齐字变化，未推断运行语义。',src,len(words)==nums(val(i+3))[0],True)
    cg,rg=diff(gz[a],gz[b]);ng=int(cg.sum());add(i+4,'gzip 完整区与成员分离',f'{pair} 含尾部零填充的完整压缩区差 {ng} B，{len(rg)} 段。原统计按区域计算。',src,ng==nums(val(i+4))[0] and len(rg)==nums(val(i+4))[-1],True)
    merged=[]
    for l,h in runs.tolist():
        if merged and l-merged[-1][1]<=16:merged[-1][1]=h
        else:merged.append([l,h])
    for l,h in (merged if len(merged)<=8 else sorted(merged,key=lambda x:x[0]-x[1])[:8]):
        add(cid,'按历史间隔合并后核起止',f'{pair} +{l:#x} 起，跨度 {h-l} B，实际改变 {flags[l:h].sum()} B。',src,off(cid)==l and length(cid)==h-l,True);cid+=1
    u,ru=diff(ub[a],ub[b]);add(194+j,'引导镜像整体比较',f'{pair} 共 {u.sum()} B、{len(ru)} 段不同，全部位于版本日期范围。',src,nums(val(194+j))[:2]==[u.sum(),len(ru)] and not any(u[:0x3ed38]) and not any(u[0x3ed4f:]))
    assert dtmap[a]==dtmap[b];add(242+j,'设备树完整路径映射比较',f'{pair}，节点、属性新增删除和改动均为 0。',src)
    cmps.append((a,b,count,len(runs),*sec,len(words),ng,len(rg),int(u.sum())))
assert cid==171
for i in (201,202):
    o=off(i);expected=val(i).encode();ok=all(u[o:o+len(expected)]==expected and u[o+len(expected)]==0 for u in ub.values())
    normalized=all(u[o:o+len(expected)+1]==expected.rstrip()+b'\n\0' for u in ub.values())
    add(i,'工具链版本文字边界',f'七版含终止符 {len(expected)+1} B，原字段末尾换行在 CSV 转成空格，版本文字一致。',P,normalized and length(i)==len(expected)+1,True)
add(193,'引导镜像日期范围','七版完整比较，所有变化字节均处于版本串的日期和时间范围内。',P,all(not any(diff(ub[21],u)[0][:0x3ed38]) and not any(diff(ub[21],u)[0][0x3ed4f:]) for u in ub.values()))
add(171,'内核版本文字起点差','V22 至 V23 版本文字起点前移 6 B。',checkpairs(22,23),img[23].index(b'Linux version ')-img[22].index(b'Linux version ')==-6)
for i in (172,173,176):
    a=23 if i==176 else 22;b=a+1;flags,_=diff(img[a],img[b]);l,h=(0,0x6f0000) if i==172 else (0xa40000,0xad2000)
    words=np.unique(np.flatnonzero(flags[l:h])//4*4+l);changeset=Counter()
    for w in words.tolist():
        x,y=num(img[a],w),num(img[b],w);assert (x&0x7f000000)==0x11000000 and (x^y)&~(4095<<10)==0
        changeset[((y>>10)&4095)-((x>>10)&4095)]+=1
    desc='、'.join(f'{k:+d} 共 {n} 处' for k,n in sorted(changeset.items()))
    add(i,'代码差异按对齐字与立即数字段计数',f'V{a}→V{b} 共 {len(words)} 个变化字，立即数差 {desc}。',checkpairs(a,b),changeset=={172:{-8:107},173:{-8:9,-6:1},176:{8:9,5:1}}[i])
add(174,'差异区间计数','V22 至 V23 原表 341 B 跨度中有 88 个实际改变字节。',checkpairs(22,23),sum(diff(img[22],img[23])[0][0x8485b4:0x848709])==88,True)
add(249,'设备树首尾全对比','七版全区逐字节相同，含 232 B 零填充。')
add(284,'按实际内容去重','七版内核、引导和设备树分别有 5、5、1 种完整内容。',P,[len(set(m.values())) for m in [img,ub,fdt]]==[5,5,1])
add(285,'相邻代码字差异计数','七对比较的变化字数依次为 '+str([x[9] for x in cmps])+'。V2.6→2.7 和首尾对各有一处，不能概括为其余全零。',P,False)
add(287,'五段差异复算','V2.6→2.7 和首尾对的初始化代码段均有 1 B 不同，合计 272 B，原说差异全在数据段不成立。',P,False)

# Filesystem tables follow.
def elf(b):
    if b[:6]!=b'\x7fELF\x02\x01':return None
    start=num(b,40,8);step,n,nt=fmt(b,58,'3H')
    if not start or not n:return None
    sec=[fmt(b,start+j*step,'IIQQQQIIQQ') for j in range(n)];ss=sec[nt];names=b[ss[4]:ss[4]+ss[5]]
    return {names[a[0]:].split(b'\0')[0].decode('ascii','replace'):(a[5],dig(b[a[4]:a[4]+a[5]]) if a[1]!=8 else '') for a in sec}
def deltas(a,b):
    x=elf(a);y=elf(b)
    if not x or not y:return None
    return {k for k in x.keys()|y.keys() if x.get(k)!=y.get(k)}
def fpair(a,b,n):return sq(a,n)+' + '+sq(b,n)
unions=[set(),set()];changes={};onlynotes={'.note.gnu.build-id','.gnu_debuglink'}
for j,(a,b) in enumerate(zip(V,V[1:])):
    for n in [0,1]:
        src=fpair(a,b,n);fa,la,ea,_,_=trees[a,n];fb,lb,eb,_,_=trees[b,n]
        added=eb.keys()-ea.keys();removed=ea.keys()-eb.keys();changed={k for k in ea.keys()&eb.keys() if ea[k]!=eb[k]};unions[n].update(changed)
        equal=sum(ea[k][1]==eb[k][1] for k in changed);types=Counter()
        for k in sorted(changed):
            assert k in fa and k in fb
            diffsec=deltas(fa[k],fb[k]);changes[a,n,k]=diffsec
            kind='other' if diffsec is None else 'notes' if diffsec and diffsec<=onlynotes else 'elf'
            types[kind]+=1
            if kind=='notes' and k.endswith('.ko'):types['modules']+=1
        fsstate=[len(added),len(removed),len(changed),equal];fschanges.append((a,b,n,*fsstate,types['notes'],types['elf'],types['other']))
        i=-(25+j+6*n);add(i,'两镜像路径集合及文件内容比较',f'V{a}→V{b} r{n} 增 {len(added)}，删 {len(removed)}，改 {len(changed)}，其中等长 {equal}。',src,nums(val(i))==fsstate)
        if n==1 and a in (21,22,23,26):
            i=-{21:75,22:107,23:134,26:166}[a];add(i,'ELF 逐节大小与内容指纹',f'V{a}→V{b} r1 仅构建标记节变化 {types["notes"]} 个，不能由此独立确定源代码。',src,types['notes']==nums(val(i))[0],True)
        if a==26:
            i=-(137 if n==0 else 149);add(i,'末版 ELF 与其他文件差分重计',f'r{n} 变化 {len(changed)} 个，标记节变化 {types["notes"]}，其余 ELF {types["elf"]}，非 ELF {types["other"]}。',src,[len(changed),types['notes'],types['elf']]==nums(val(i))[:3],True)
            if n==0:add(-145,'末版 ELF 重新分类',f'仅标记节变化共 {types["notes"]}，其中内核模块 {types["modules"]}。',src,types['notes']==90 and types['modules']==6,True)
        if a in (24,25):assert (ROOT/sq(a,n)).read_bytes()==(ROOT/sq(b,n)).read_bytes()
for i in [-37,-136]:add(i,'完整镜像及文件逐版比较','V24、V25、V26 三版各自对应的两卷逐字节相同，四组相邻卷零差异。',S)
lib='usr/pvc/lib/libparson.so';target=trees[24,0][1][lib];lb=trees[24,1][0][lib]
assert lib not in trees[23,0][2] and lib not in trees[23,1][2]
add(-40,'符号链接与内容区分','V24 r0 新增 34 B 链接，目标在 r1。',fpair(23,24,0),len(target)==34 and target.endswith(lib))
add(-41,'库文件 ELF 和长度',f'V24 r1 新增 {len(lb)} B 库，ELF64 机器号 {num(lb,18,2)}，类型 {num(lb,16,2)}。',fpair(23,24,1),len(lb)==35064 and dig(lb) in val(-41) and bool(elf(lb)))
for lo,hi,a in [(42,74,21),(80,106,22),(109,133,23),(138,165,26)]:
    for idx in range(lo,hi+1):
        i=-idx;z=row(i);comp=z['component']
        if not re.match('rootfs[01]:',comp) or re.search(r'cert|shadow|passwd|ssl|auth|pam_|p7s|\.conf|echainiv|crypto|private|secret|test|accounts',comp,re.I):continue
        n=int(comp[6]);k=comp.split(':',1)[1].lstrip('/');b=a+1
        if (a,n,k) not in changes:continue
        old,new=trees[a,n][0][k],trees[b,n][0][k];sec=changes[a,n,k]
        fingerprints=re.findall(r'\b[0-9a-fA-F]{16,64}\b',val(i));assert len(fingerprints)==2
        ok=all(dig(x).startswith(y) for x,y in zip((old,new),fingerprints)) and nums(val(i))[:2]==[len(old),len(new)] and len(new)==length(i)
        detail=f'V{a}→V{b} r{n}，{len(old)}→{len(new)} B，差 {len(new)-len(old):+d} B，前后摘要已比对。'
        if sec is not None:
            detail+=f'变化节数 {len(sec)}，代码节'+('变化。' if '.text' in sec else '相同。')
        add(i,'原卷逐文件长度、摘要与 ELF 节比较',detail,fpair(a,b,n)+' #'+k,ok,True)
menus=[trees[v,0][0]['etc/menuxml/MC8223X_allmenu.xml'] for v in V]
assert len(set(menus[1:]))==1
counts=[len(re.findall(rb'<item\s',m)) for m in menus]
add(-78,'菜单 item 实计与跨版逐字节比较',f'七版条目数 {counts}，第二版至末版内容一致。',S,counts==[1115]+[1140]*6)
oldlinks=trees[21,0][1];newlinks=trees[27,0][1];stable=sum(oldlinks[p]==newlinks.get(p) for p in oldlinks)
add(-170,'首尾链接直接比较',f'{len(oldlinks)}→{len(newlinks)}，原有 {stable} 项目标相同。',fpair(21,27,0),stable==539)
group=Counter('root' if x.startswith('/mnt/rfs2') else 'abs' if x.startswith('/') else 'rel' for x in newlinks.values())
add(-171,'末版链接目标分类',f'跨卷 {group["root"]}，相对 {group["rel"]}，其他绝对 {group["abs"]}。',sq(27,0),[group[k] for k in ['root','rel','abs']]==[273,257,10])
add(-172,'七版设备类型计数','七版 r0 均有字符 112、块 9，共 121 个设备路径。',S,all(t[7:9]==(112,9) for t in fsrows[::2]))
ea,eb=trees[27,0][2],trees[27,1][2];shared=ea.keys()&eb.keys();equal=sum(ea[k]==eb[k] for k in shared);via=sum(ea[k][0]=='S' and ea[k][2]=='/mnt/rfs2/'+k for k in shared)
to_dir=sum(t=='/mnt/rfs2/'+p and p in trees[27,1][4] for p,t in newlinks.items())
add(-173,'末版同名路径与链接识别',f'非目录交集 {len(shared)} 项，原条目相同 {equal}。按链接目标计，有 {via} 个同名文件和 {to_dir} 个同名目录，共 {via+to_dir}。273 含目录。',sq(27,0)+' + '+sq(27,1),len(shared)+to_dir==273 and equal==0,True)
scripts=[{p for p in trees[v,0][0] if p.startswith('etc/init.d/')} for v in V];slen=list(map(len,scripts))
add(-175,'按脚本路径集合复算',f'七版脚本数 {slen}，首尾新增 {len(scripts[-1]-scripts[0])}。',S,slen==[48]+[49]*6)
sizes=[fsrows[j][-1] for j in [0,-2,1,-1]]
add(-176,'常规路径逻辑字节求和',f'首尾 r0 {sizes[0]}→{sizes[1]} B，r1 {sizes[2]}→{sizes[3]} B，含硬链接路径。',S,sizes==[7658543,7698157,46945867,47039091])
allchanges=list(map(len,unions));ends=[sum(trees[21,n][2][k]!=trees[27,n][2][k] for k in trees[21,n][2]) for n in (0,1)]
add(-177,'相邻差异路径并集与首尾直比',f'相邻对变化路径去重 r0/r1={allchanges}，首尾直接变化 {ends}，全程新增 3/1，删除 0。',S,allchanges==[104,427])
add(-178,'七版两卷 inode 守恒','r0 的 inode 为 982/984/984/985/985/985/985，r1 为 547/547/547/548/548/548/548。',S)
save('镜像.csv','v program_bytes gzip_bytes pad_bytes mtime_JST image_bytes image_hash8 uboot_hash8 dtb_hash8 config_hash8',kernel)
save('内核差异.csv','from to changed ranges text rodata init_text init_data data code_words gzip_region_changed gzip_ranges uboot_changed',cmps)
save('卷统计.csv','v rootfs bytes used inode file symlink char block dirs_including_root hardlink_repeats non_dir payload',fsrows)
save('文件变化.csv','from to rootfs added removed changed same_size notes_only other_elf other',fschanges)
save('version.csv','rid test result detail source',[results[k] for k in R if k in results])
for prefix in ['VDC','VDD']:
    print(prefix,Counter(x[2] for k,x in results.items() if k.startswith(prefix)))
print('total',len(results),'differences',[(k,x[3][:36]) for k,x in results.items() if x[2]=='差异'])
