"""Offline V2.7 comparison. Use the repository interpreter with Capstone 5."""
from pathlib import Path as P
from collections import Counter,defaultdict
from hashlib import sha256
import csv,json,struct,re,tarfile,capstone

OUT=P(__file__).resolve().parent
BASE=OUT.parents[3]
PACK='analysis/443-S5M2X_V27_交付包/'
UP='work/unpacked/'
GPL='work/oss/panasonic/linux-4.19.124/'
PB='analysis/comps/11_postboot5_r.bin'
def read(p):return (BASE/p).read_bytes()
def text(p):return read(p).decode('utf-8-sig','replace')
def table(p):
    with (BASE/p).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(name,head,rows):
    p=OUT/name
    assert p.resolve().parent==OUT and not p.is_symlink()
    with p.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(head.split());w.writerows(rows)
def fmt(b,i,s):return struct.unpack_from('<'+s,b,i)
def num(b,i,n):return int.from_bytes(b[i:i+n],'little')
def digest(b):return sha256(b).hexdigest()
R={z['rid']:z for z in table(PACK+'05_数据/master_rows.csv') if z['workflow'] in ['WF12','WF13','WF15','WF17']}
assert len(R)==1621
out={}; OK='吻合'; D='差异'; L='限定'; U='未决'
def add(ids,t,d,s,r=OK):
    for a in ids.split():
        assert a in R and a not in out and R[a]['workflow']!='WF17',a
        assert all((t,d,s)) and r in (OK,D,L,U)
        out[a]=(a,t,r,d,s)
def claims(pre,m,t,s):
    for i,v in m.items():
        detail,status=v if isinstance(v,tuple) else (v,OK)
        add(f'{pre}-{i:04d}',t,detail,s,status)

# File entries and inode counts are different units. Hash exact tar members without extracting.
fs={}; stats=[]; agg=[]
devsrc='analysis/443-deep-data/07-linux-debug/evidence/out_e1_devnodes.csv'
dev=Counter(x['type'] for x in table(devsrc));assert dev=={'c':112,'b':9}
for n in range(2):
    bdir=UP+f'rootfs{n}/';m=table(bdir+'manifest.csv');count=Counter(x['type'] for x in m)
    files={x['path']:x for x in m if x['type']=='file'}; folded=Counter(k.casefold() for k in files)
    with tarfile.open(BASE/(bdir+'tree.tar.gz')) as tf:
        links=sum(x.islnk() for x in tf)
        tar={x.name[2:] if x.name.startswith('./') else x.name:tf.extractfile(x).read() for x in tf if x.isfile() or x.islnk()}
    assert tar.keys()==files.keys()
    mismatches=0
    for k,b in tar.items():
        assert len(b)==int(files[k]['size']) and digest(b)==files[k]['sha256']
        f=BASE/(bdir+'tree')/k
        assert f.resolve().is_relative_to((BASE/bdir).resolve())
        if not f.exists() or digest(f.read_bytes())!=files[k]['sha256']:
            assert folded[k.casefold()]>1
            mismatches+=1
    fs[n]=tar
    sq=f'work/v11v27/apps/v27_img{5+n}.sqfs';raw=read(sq)
    assert raw[:4]==b'hsqs' and raw==read(f'work/program_decomp/sub/0{5+n}_rootfs_slram{n}.bin')
    inode=num(raw,4,4);compression=num(raw,20,2);devices=sum(dev.values()) if n==0 else 0
    assert inode==len(m)+devices+1-links
    mods=sum(k.endswith('.ko') for k in files)
    stats.append((n,len(raw),inode,compression,len(m),count['file'],count['dir'],count['symlink'],devices,links,mods,len(tar),sum(c>1 for c in folded.values()),mismatches))
    add(f'LD-{n+1:04}','SquashFS 超块与归档硬链接复算',f'镜像 {len(raw)} B，压缩编号 {compression}。超块 +4 的 inode={inode}，清单 {len(m)} 项（文件 {len(files)}、目录 {count["dir"]}、符号链接 {count["symlink"]}）+节点 {devices}+根 1−硬链接重复 {links}。主表把不含根的路径计数当成 inode。',sq+' + '+bdir+'manifest.csv + '+bdir+'tree.tar.gz'+(' + '+devsrc if not n else ''),D)
    if n==0:
        pvc=[x for x in m if x['path'].startswith('usr/pvc/bin/')];links2=[x for x in pvc if x['type']=='symlink']
        assert len(links2)==38 and all(x['link_target'].startswith('/mnt/rfs2/usr/pvc/bin/') for x in links2)
        assert {P(x['path']).name for x in pvc if x['type']=='file'}=={'dfs','nwa'}
        add('LD-0003','清单类型与链接目标','usr/pvc/bin 下 2 实体文件（nwa 18912 B、dfs 481832 B）与 38 条指向第二卷的链接。',bdir+'manifest.csv')
        add('LD-0004','逐文件长度与摘要','清单 238 个文件路径逐个匹配归档，含 2 条硬链接，实体内容计数与路径有别。',bdir+'manifest.csv + '+bdir+'tree.tar.gz',L)
assert 712==sum(len(t) for t in fs.values())
add('LIN-0268','设备清单按类型重计','节点清单 112 字符 + 9 块 = 121，不代表当时已就绪。',devsrc)
dis=list((BASE/UP/'kernel/modules').glob('*.dis'));assert len(dis)==25 and sum(p.stat().st_size>0 for p in dis)==18
add('SW-0369','两卷归档与历史抽样计数','两卷 .ko 实体路径 9+63=72，排除符号链接。R137 的 18 指 25 份分析样本中 18 份非空，运行时加载数另计。',UP+'rootfs0/manifest.csv + '+UP+'rootfs1/manifest.csv + analysis/137-内核与模块深度分析.md L299',D)
scripts={k:b for k,b in fs[0].items() if k.startswith('etc/init.d/')};assert len(scripts)==49
base26='work/alldiff/rootfs/v26_r0_x/';base27='work/alldiff/rootfs/v27_r0_x/'
for i in range(377,426):
    a=f'SW-{i:04d}';z=R[a];k=z['component'].split(':/')[1];v=scripts[k]
    assert v==read(base26+k)==read(base27+k) and len(v)==int(z['length'])
    add(a,'归档成员与跨版逐字节比对',f'V2.7 清单、归档和展开副本长度 {len(v)} B，较 V2.6 内容相同。仅核文件，不推断已执行。',UP+'rootfs0/manifest.csv#'+k+' + '+base26+k)
add('LD-0042','跨版文件逐一比较','V2.7 的 49 个脚本在 V2.6 同路径下均逐字节相同。',base26+'etc/init.d/ + '+base27+'etc/init.d/')
keys=[k for k in fs[0] if P(k).name in 'finit init.sysvinit nwa dfs iefwcpuiccdrv.ko iefwcpuicsmdrv.ko sdd.ko pvc_eepromdrv.ko'.split()]
for k in sorted(keys):
    a=read(base26+k);b=read(base27+k);assert b==fs[0][k]
    agg.append((P(k).name,len(a),len(b),'相同' if a==b else '改变'))
assert len(agg)==8 and sum(x[3]=='改变' for x in agg)==6
add('LD-0043','跨版二进制逐字节比较','8 个文件中 6 变 2 同，仅 finit 和 nwa 不变。5 个文件等长仍有变化，仅 ICC 模块长度变化。value 所列 4 变 2 同与正文冲突。',base26+' + '+base27,D)
init=UP+'rootfs0/tree/etc/init.d/'
assert b'/etc/init.d/S??*' in scripts['etc/init.d/rc.local']
assert sorted(P(k).name for k in scripts if P(k).name.startswith('S'))==['S02-mount','S03-modules','S10-ifup']
add('LIN-0023 LD-0011','脚本模式与归档匹配','rc.local 407 B，S??* 只命中 S02-mount、S03-modules、S10-ifup。',init+'rc.local')
for i,k,v,detail in [(25,'S02-mount',b'mount -t proc -n proc /proc','proc 挂载语句'),(26,'S02-mount',b'mount -a','按文件系统表挂载语句'),(28,'S03-modules',b'load_from_file /etc/modules','按清单加载模块'),(31,'S10-ifup',b'./nwa&','nwa 后台启动语句')]:
    assert v in scripts['etc/init.d/'+k]
    add(f'LIN-{i:04}','脚本文本字段','静态 '+k+'，'+detail+' 1 处。',init+k)
assert fs[0]['etc/modules'].split()==[b'iefwcpuiccdrv',b'iefwcpuicsmdrv']
add('LIN-0029 LIN-0030 LD-0013','模块清单顺序','静态列表共两项，ICC 第 1、ICSM 第 2。',UP+'rootfs0/tree/etc/modules')
assert b'./dfs&' in scripts['etc/init.d/mediastart'] and len(scripts['etc/init.d/mediastart'])==95
assert b'pvc_dfs_lock' in scripts['etc/init.d/mediastart']
add('IO7-0006 LIN-0048 LIN-0049','介质脚本复核','mediastart 95 B，含 DFS 锁模块名与后台启动 dfs 的语句。',init+'mediastart')
assert all('pvc_dfs_lock.ko' in x for x in fs[0]['lib/modules/4.19.124/modules.dep'].decode().splitlines() if re.match(r'extra/(sdd|nvmd|pvc_pci_power[^.]*)\.ko:',x))
add('IO7-0007','模块依赖清单','4 条设备模块依赖行含同一 DFS 锁模块。不能由依赖关系推出所有 I/O 的串行程度。',UP+'rootfs0/tree/lib/modules/4.19.124/modules.dep',L)
add('STOR-0237','脚本逐字节计数',f'49 个脚本中含 ipcufs 字面量的有 {sum(b"ipcufs" in b for b in scripts.values())} 个，仅限脚本层。',init,L)
log='work/hwload/209_meas2.log';data=text(log)
rss={k:int(v) for k,v in re.findall(r'^Q /proc/\d+ (\S+) \d+ \d+ VmRSS:\s+(\d+)',data,re.M)}
cpu=[list(map(int,x.split()[:8])) for x in re.findall(r'^cpu  (.*)',data,re.M)];delta=[b-a for a,b in zip(cpu[0],cpu[1])]
anon=int(re.search(r'^AnonPages:\s*(\d+)',data,re.M)[1]);assert len(rss)==18 and anon==4708
net=fs[1]['usr/pvc/bin/net'];ptrs=fmt(net,0x1070,'11Q');names=[net[i-0x400000:].split(b'\0')[0].decode() for i in ptrs]
assert len(set(names))==11 and set(names)<=set(rss) and names[5]=='bt'
subset=set(names)|{'nwa','net','dfs','usbd','uha'};total=sum(rss[x] for x in subset);assert total==18240
exe=UP+'rootfs1/tree/usr/pvc/bin/net'
add('LIN-0073 SW-0365','静态指针表与历史进程名交集','表 11×8=88 B，历史样本 11/11 名称出现。旧计数 10 漏了第六项 bt，末项 frameio 的字符串从 0xA00 才开始。',exe+' + '+log,D)
add('LD-0025','ELF 文件偏移与地址换算','表首文件偏移 0x1070，虚拟地址 0x411070。共 11 项，主表 file_offset 抄入虚拟地址，超过 6208 B 文件长度。',exe,D)
add('LD-0024','ELF 与历史抽样','net 的入口文件偏移 0x778，代码段 660 B，子项共 11 个。单次采样不证明永久驻留。',exe+' + '+log,L)
add('SW-0370','历史模拟样本重计',f'日志有 RSS 行 {len(rss)} 条，常用 16 进程合计 {total} KiB={total/1024:.4f} MiB，连 init 得 {(total+rss["init"])/1024:.4f} MiB，才约 18.0。AnonPages {anon} KiB。首两次 CPU 差 {sum(delta)-delta[3]}/{sum(delta)}={100*(sum(delta)-delta[3])/sum(delta):.3f}%。',log+' L92–151,204',D)
add('SW-0361','历史报告与样本交叉','209 可选出 16 项业务进程。408 在另一启动条件下未观察到其中多项，不能固定为每次启动的常驻数。',log+' + analysis/408-OH模拟器环境搭建.md L139',L)

# Static menu templates, independently extracted rather than trusting derived item counts.
pb=read(PB);cur='work/facteth/raw3/curmenu.body.bin';xml=base27+'etc/menuxml/MC8223X_allmenu.xml'
def items(b):
    for m in re.finditer(rb'<item\s+[^>\x00]+>',b):
        attrs=dict(re.findall(r'([\w]+)="([^"]*)"',m.group().decode('utf8','replace')))
        if 'id' in attrs:yield (m.start(),attrs['id'],attrs,m.group())
tpl=list(items(pb));liv=list(items(read(cur)));allm=list(items(read(xml)))
T,C,A=({v[1] for v in x} for x in [tpl,liv,allm]);assert (len(tpl),len(T),len(liv),len(C),len(allm),len(A))==(1582,1426,961,959,1140,851)
def counter(g,k):return Counter(a[k] for _,_,a,_ in g if k in a)
def group(k):return re.sub('^menu_item_(?:id_)?','',k).split('_')[0]
G=defaultdict(list);EN=defaultdict(set)
for x in tpl:G[group(x[1])].append(x);EN[x[1]].add(x[2]['enable'])
assert len(G)==58
e=Counter(tuple(sorted(v)) for v in EN.values());ct=counter(liv,'enable');all_src=PB+' + '+cur+' + '+xml
assert (len(T&C),len(T&A),len(A-T),len(T-A))==(919,791,60,635)
assert all('pictsize_' in k and k in A for k in C-T)
assert next(x[0] for x in tpl if x[1]=='menu_item_lc_shut_delay')==0x14b0d0
attrs=set().union(*(x[2].keys() for x in tpl));assert attrs==set('id enable value option active option2'.split())
def dist(field):return '、'.join(f'{k}={v}' for k,v in sorted(counter(tpl,field).items()))
assert pb[0x139390:].startswith(b'<menuinfo ') and pb[0x154958:].startswith(b'netmw_wlv_menu_info.c')
assert len(pb)==1835008 and pb.count(b'menu_item_id')==1581
claims('MENU',{
 1:'组件 1,835,008 B，逐字节出现 1,581 次。',2:f'提取 {len(tpl)} 条模板，其中 1 条前缀拼写不同。',3:f'唯一 {len(T)} 个，标准前缀 1,425 个，多出的重复出现数 {len(tpl)-len(T)}。',4:'拼写不同项在 0x14B0D0，历史菜单未见。',5:f'首末模板起点 {tpl[0][0]:#x} / {tpl[-1][0]:#x}，相差 {tpl[-1][0]-tpl[0][0]} B。',6:'0x139390 的 menuinfo 模板版本 2.0，历史菜单也是 2.0。',7:('0x154958 有菜单生成模块文件名，邻接不能单独证明全部来源。',L),9:dist('enable'),10:f'按 id 分类，纯动态 {e[("%s",)]}、双分支 {e[("no","yes")]}、仅 no {e[("no",)]}、仅 yes {e[("yes",)]}，其余 {len(T)-sum(e[k] for k in [("%s",),("no","yes"),("no",),("yes",)])}。',
 11:(f'样本 yes={ct["yes"]}、no={ct["no"]}。单份菜单不能推导每个模式的可用条件。',L),12:f'仅有 no/yes 两种模板的 id 共 {e[("no","yes")]} 个。',13:('仅 no 的 5 个 id 中 1 个拼写例外，正常前缀 4 个。不能推出全模式永久禁用。',L),14:('仅 yes 的 2 个 id，不直接代表全模式可用。',L),15:dist('active'),16:dist('value'),17:dist('option'),18:dist('option2'),19:f'1,582 条模板共 {len(attrs)} 种属性，所列额外三属性均未见。',
 23:'0x14B0D0 变体未出现在这份菜单中，仅限当前状态。',24:f'结尾无空格的自闭合条目 {sum(not x[3].endswith(b" />") for x in tpl)} 条。',25:f'asprat 出现 {sum(x[1]=="menu_item_id_asprat" for x in tpl)} 次。',26:f'历史样本 {len(liv)} 行，去重 {len(C)} 个，yes {ct["yes"]}、no {ct["no"]}，与模板交集 {len(C&T)}。',27:(f'样本独有 {len(C-T)} 项均为 pictsize，均出现在 allmenu，生成机制未证。',L),28:f'allmenu 共 {len(allm)} 项，去重 {len(A)}，与模板交集 {len(T&A)}，各自独有 {len(A-T)}/{len(T-A)}。',
 },'模板解析与历史菜单集合比较',all_src)
assert b'version="2.0"' in read(cur) and b'version="2.0"' in pb[0x139390:0x1393b8]
for i,key,off in [(20,'crtv_ctrl_cross_proc',0x139c08),(21,'filter_set_cross_proc',0x13a2e8)]:
    k='menu_item_id_'+key;assert any(x[1]==k and x[0]==off for x in tpl)
    add(f'MENU-{i:04}','模板位置与同名采样',f'模板 {off:#x}，历史菜单出现 {sum(x[1]==k for x in liv)} 次，allmenu 出现 {sum(x[1]==k for x in allm)} 次。',all_src)
old={k[23:] for k in T if k.startswith('menu_item_id_crtv_ctrl_')};new={k[24:] for k in T if k.startswith('menu_item_id_filter_set_')}
assert new-old=={'noeffect'} and len(old)==22
add('MENU-0022','新旧模板后缀交集',f'旧族带后缀选项 {len(old)} 个，现行族 {len(new)} 个，后缀交集 {len(old&new)}，新族多 noeffect。旧族另有无后缀总项。',all_src,D)
audio=[x[1] for x in tpl if re.search(r'audio|sound|mic|wind|volume|headphone|speaker',x[1])]
assert all('dynamic' in k for k in audio)
add('MENU-0029','指定词表按 id 重计',f'命中 {len(audio)} 条，全部由 dynamic 子串引起。模板未见对应词条，不能外推整个相机菜单。',PB,L)
for i,g in [(30,'v videoformat videoquality hlg overlay ntsc mov slow 6k4k 4kphoto 4kcrop'),(31,'af afmode focus focusmode focusmode2 focusselect peaking afsettings')]:
    a=[v for k in g.split() for v in G[k]];cnt=counter(a,'enable')
    add(f'MENU-{i:04}','按原组别列表聚合',f'共 {len(a)} 条、去重 {len(set(x[1] for x in a))} 个，动态/no/yes={cnt["%s"]}/{cnt["no"]}/{cnt["yes"]}。',PB+' + analysis/443-data/91-menu/menu.csv')
gr=[]
for i in range(32,90):
    rid=f'MENU-{i:04}';z=R[rid];k=re.search(r'group:([^：]+)',z['meaning'])[1];a=G[k];ids={x[1] for x in a};c=counter(a,'enable')
    metrics=(len(a),len(ids),c['%s'],c['no'],c['yes'],len(C&ids),len(ids));claim=tuple(map(int,re.findall(r'\d+',z['meaning'].split('：',1)[1])))
    gr.append((rid,k,*metrics[:-1],min(x[0] for x in a),max(x[0] for x in a)))
    add(rid,'模板前缀分组与历史菜单交集',f'{k} 组出现 {len(a)} 次，唯一 {len(ids)} 个，动态/禁用/启用 {c["%s"]}/{c["no"]}/{c["yes"]}，实录命中 {len(C&ids)}/{len(ids)}。',PB+' + '+cur,OK if metrics==claim else D)
assert sum(x[2] for x in gr)==len(tpl)

# exFAT: offsets in the captured volume, never apply PartitionOffset again.
vol='work/pico/sdcard_head.img';im=read(vol);assert len(im)==48*1024**2
partition,length,fat,fatlen,heap,nc,rc=fmt(im,64,'QQIIIII')
ss,spc,nf,drive,percent=fmt(im,108,'5B');sector=1<<ss;cluster=sector<<spc
assert im[:3]==b'\xeb\x76\x90' and im[3:11]==b'EXFAT   ' and not any(im[11:64])
assert (ss,spc,nf,drive,percent)==(9,9,1,128,0) and (partition,length,fat,fatlen,heap,nc,rc)==(65536,486866944,32768,32768,65536,950784,4)
assert length==heap+(nc<<spc) and heap==fat+nf*fatlen
def checksum(b,bits=32,exclude=()):
    s=0
    for k,val in enumerate(b):
        if k not in exclude:s=(((s&1)<<(bits-1))+(s>>1)+val)&((1<<bits)-1)
    return s
for i in [0,12*sector]:
    check=checksum(im[i:i+11*sector],32,(106,107,112));assert set(fmt(im,i+11*sector,'128I'))=={check}
assert [i for i in range(6144) if im[i]!=im[i+6144]]==[112] and im[6144+112]==255
assert num(im,106,2)==0 and num(im,104,2)==256 and num(im,510,2)==0xaa55
def ptr(k):return heap*sector+(k-2)*cluster
root=ptr(rc);entries=[im[root+j*32:root+(j+1)*32] for j in range(6)]
assert [e[0] for e in entries]==[131,129,130,133,192,193]
lab,bm,uc,fi,st,na=entries
assert lab[2:2+2*lab[1]].decode('utf-16le')=='LUMIX' and bm[1]==0
bc,bl=fmt(bm,20,'IQ');ucn,ul=fmt(uc,20,'IQ');assert bl==(nc+7)//8 and (bc,ucn,ul)==(2,3,5836)
ub=im[ptr(ucn):ptr(ucn)+ul];ucsum=checksum(ub);assert ucsum==num(uc,4,4)
alloc=im[ptr(bc):ptr(bc)+bl];allocated=sum(bin(v).count('1') for v in alloc);assert allocated==28 and num(alloc,0,4)==(1<<28)-1
fatdata=fmt(im,fat*sector,'16I');assert fatdata[:11]==(0xfffffff8,)+(0xffffffff,)*9+(11,)
name=na[2:2+2*st[3]];assert name.decode('utf-16le')=='DCIM' and checksum(name,16)==num(st,4,2)
assert checksum(fi+st+na,16,(2,3))==num(fi,2,2) and fmt(st,20,'IQ')==(5,262144)
vt='实卡卷头快照逐字段与校验和复算'
claims('IO7',{
108:f'卷头在捕获 +0，跳转 EB 76 90、EXFAT 标记与 53 个零字节。主备校验均 {check:#010x}，每份 128/128。',
109:f'卷头 +0x40 声明 {partition} 扇区，即 {partition*sector//2**20} MiB。镜像从卷头开始。',110:f'卷长 {length} 扇区 = {length*sector/2**30:.5f} GiB。{heap}+{nc}×{1<<spc}={length}。仅捕获 48 MiB。',
111:f'FAT 相对卷头 {fat} 扇区 = {fat*sector//2**20} MiB。',112:(f'FAT 长 {fatlen} 在 +0x54 占 4 B，份数 {nf} 在 +0x6E 占 1 B。FAT 末端与簇堆相接，无第二份空档。',D),
113:f'簇堆从 {heap} 扇区起。',114:f'共 {nc} 簇，覆盖 {(nc*cluster)//2**20} MiB。',115:f'根簇 {rc}，换算 LBA {root//sector}。',
116:('仅复核格式修订 +0x68=0x0100。两字段宽 4+2=6 B，原长 8 B 包含后续标志。',D),
117:('标志 +0x6A 占 2 B，使用率 +0x70 占 1 B。标志为 0，主备使用率 0/255，主备仅此不同。原长 1 B 不能覆盖两字段。',D),
118:f'移位 {ss}/{spc} → {sector} B/扇区、{cluster//1024} KiB/簇，FAT {nf} 份、介质标记 {drive:#x}。',119:'卷尾标记 +0x1FE 的小端 16 位为 0xAA55。',
120:'首项 0xFFFFFFF8，1..9 均为全 1，10 指向 11。',121:f'位图长 {bl} B，共 {allocated} 个分配位，簇 2..29。',122:f'簇 {ucn} 起，{ul} B，校验 {ucsum:#010x}。',
123:'根目录项 0 为 0x83，卷标 LUMIX，长度 5。',124:f'根目录项 1 为 0x81，起始簇 {bc}，{bl} B。',125:f'根目录项 2 为 0x82，起始簇 {ucn}，{ul} B，校验 {ucsum:#010x}。',
126:f'根目录项 3–5 共 96 B，DCIM 簇 5，262144 B，名称哈希 {checksum(name,16):#06x}，项组校验 {num(fi,2,2):#06x}。'},vt,vol)
claims('IO2',{17:'卷头 512 B，簇 256 KiB，卷标在根目录。',18:'FAT 在 32768 扇区，首 16 项小端复核，10→11。',19:'DCIM 三项各 32 B，名称哈希 0x4032。',20:'簇堆相对卷头 32 MiB。'},vt,vol)
add('IO-0011',vt,'样本满足 exFAT 卷头、簇堆和根目录校验，不能外推所有卡格式。',vol,L)
claims('STOR',{87:'3+8+109+390+2=512 B。',88:f'+0x40 u64={partition}。',89:f'+0x48 u64={length}。',90:f'+0x50 两个 u32={fat}/{fatlen}。',91:f'+0x58 两个 u32={heap}/{nc}。',92:'仅核根簇 +0x60 的 u32=4。相邻标识字段不导出。',93:'修订 0x100、标志 0，占 2+2 B。',94:'从 +0x6C 连续 5 B 为 9、9、1、128、0。',95:'根目录相邻项间隔 32 B。'},vt,vol)
for ix,j in enumerate((3,4,5,1,2,0),96):
    add(f'STOR-{ix:04}'+{3:' IO7-0128',5:' IO7-0130'}.get(j,''),vt,f'根目录第 {j} 项，从 +{32*j} 起，类型 {entries[j][0]:#04x}，项长 32 B。',vol)
assert st[1]==1 and im[root+321]==3
xc=GPL+'drivers/staging/exfat/exfat_core.c'
add('IO7-0129','流项标志复核','两个流项分别为 0x01 与 0x03。连续分配由后者区分，NoFatChain 掩码为 0x02，即 bit1。原表写 bit0。',vol+' + '+xc+' L365,410,1812',D)

# Plain PTP only: compare a host capture with FunctionFS templates and kernel branches.
host='work/ptp/usb_descriptors.txt';raw=text(host);assert raw==text(PACK+'10_实机只读/usb_descriptors.txt')
assert raw.startswith('device 04da:2382 bcdUSB=0x210 class=0/0/0 mps0=64')
configs=re.findall(r'config (\d+) total=(\d+) ifaces=(\d+) attr=(0x\w+) power=(\d+)',raw)
assert configs==[('1','39','1','0x80','250'),('2','39','1','0xc0','0')]
eps=[tuple(int(x,0) for x in g) for g in re.findall(r'ep (0x\w+) attr=(0x\w+) mps=(\d+) interval=(\d+)',raw)]
assert eps==[(1,2,512,0),(129,2,512,0),(130,3,64,8)]*2 and raw.count('class=0x06 sub=0x01 proto=0x01 eps=3')==2
usb=UP+'rootfs1/tree/usr/pvc/bin/usbd';usbd=fs[1]['usr/pvc/bin/usbd'];uscript=init+'usbgadget';src=GPL+'drivers/usb/gadget/composite.c'
driver=text(src);g=text(uscript);assert all(x in driver for x in ('0x0210','0x0201','0x0200','0x0320','bMaxPacketSize0 = 9;'))
assert all(x in g for x in ('BUS_MAXPOWR=500','BUS_MAXPOWR_SS=896','SELF_MAXPOWR=0','SELF_MAXPOWR_SS=0','BUS_ATTR=0x80','SELF_ATTR=0xC0','mkdir -p configs/c.2','bcdDevice=0x0100'))
ht='历史主机描述记录逐字段解析'
claims('PTP',{1:'普通 PTP 为 04DA:2382，bcdUSB 0x0210，EP0 64 B。',2:'两个配置均为接口 0、备用设置 0、类别 06/01/01、3 端点。',3:'配置 1 共 39 B，0x80，编码 250×2=500 mA。',4:'配置 2 共 39 B，0xC0，自供电，声明 0 mA。',5:'两配置均 0x01 bulk OUT，512 B。',6:'两配置均 0x81 bulk IN，512 B。',7:('0x82 interrupt IN，64 B，原始 bInterval=8。HS 中断周期 2^(8−1)×125 μs=16 ms。8 ms 适用 FS，不能按该单位解读这份记录。',D)},ht,host)
add('PTP-0008 IO6-0033','实际端点与模板分层','两配置实测 01/81/82，模板 02/81/83。主机实际值可确定，仅凭编号无法判定是不同模式或哪一步分配造成。',host+' + '+usb,L)
add('IO6-0030',ht,'普通 PTP 04DA:2382，两配置均为接口类 06/01/01，端点 01/81/82。',host)
add('STOR-0253',ht,'512 B 批量端点与 HS 相符。该记录只涉及设备侧 PTP，不支持外置 SSD 读速上限的结论。',host,L)
claims('IO2',{21:'EP0 最大包 64 B。',22:'PTP 模板与主机所见 IN 均 0x81，样本 512 B。',23:('模板 OUT 为 0x02，主机实录 0x01。',L),24:('静态事件 IN 为 0x83，主机实录 0x82。',L)},'主机与静态模板分层',host+' + '+usb)
claims('USB2',{
3:('具备 SS 能力而当前低于 SS 走 0x0210，符合实录。SS 为 0x0320。无 SS 能力再按 LPM 区分 0x0201/0x0200。',D),
4:'实录设备类 0，由接口声明类别。',5:'实录设备子类 0。',6:'实录设备协议 0。',7:'实录 EP0 64 B，SS 分支字段值 9，表示 512 B。',8:'实录普通 PTP 的厂商编号 0x04DA。',10:('脚本缺省 bcdDevice=0x0100，实录未列该字段。',L),
14:('BusPower=1 分支建两个配置，其他分支建一个。实录 2 个，单配置推断遗漏条件。',D),18:'模板 FS/HS 30+9=39 B，SS 48+9=57 B。实录均为 39 B。',19:'两配置各 1 个接口。',20:('配置号实录有 1 与 2，自供电单配置走 1。',L),22:('0xC0 仅自供电配置，实录另有 0x80。',L),23:('自供电声明 0，实录总线供电声明 500 mA，均非实耗。',L),24:('SS 自供电 0，总线供电脚本 896 mA，对应编码 112，尚无该样本的 SS 实录。',L)},'配置脚本、内核条件与普通 PTP 实录',src+' L1684–1700 + '+uscript+' L38–116 + '+host)
add('IO6-0024','供电脚本常量','总线供电 500 mA，SS 896 mA，自供电为 0。两类属性 0x80 和 0xC0。',uscript+' L51–61')
ep_rows=[];ffs={}
for typ,off in [('PTP',0x8978),('HID',0x98f8)]:
    magic,size,flags,*counts=fmt(usbd,off,'6I');i=off+24;assert magic==3
    ffs[typ]={}
    for speed,n in zip(('FS','HS','SS'),counts):
        start=i;fields=[]
        for t in range(n):
            size1,dt=usbd[i:i+2];assert size1 in (6,7,9);chunk=usbd[i:i+size1];fields.append(chunk)
            if dt==5:
                ep_rows.append((typ,speed,hex(i),hex(chunk[2]),chunk[3],num(chunk,4,2),chunk[6]))
            i+=size1
        ffs[typ][speed]=fields
    assert i-off==size
    assert (size,flags,counts)==((132,519,[4,4,7]) if typ=='PTP' else (105,7,[3,3,4]))
for n,speed in enumerate(('FS','HS','SS')):
    a,b=ffs['PTP'][speed],ffs['HID'][speed]
    assert a[0]==bytes([9,4,0,0,3,6,1,1,0]) and b[0]==bytes([9,4,0,0,1,3,0,0,0])
    assert b[1]==bytes([9,33,17,1,0,1,34,19,0])
    assert [x[2] for x in a if x[1]==5]==[2,129,131]
    assert [num(x,4,2) for x in a if x[1]==5]==[[64,64,64],[512,512,64],[1024,1024,64]][n]
    assert [x[6] for x in a if x[1]==5]==[0,0,[8,8,5][n]] and b[2][2:]==bytes([131,3,64,0,5])
    for rowid,desc in [(31+n,a),(37+n,b)]:
        rid=f'USB2-{rowid:04}';z=R[rid];o=int(z['file_offset'],16);assert desc[0]==usbd[o:o+9]==bytes.fromhex(z['value'])
        add(rid,'静态接口描述符逐字节比较',f'{speed} 文件 +{o:#x}，9 B，类别 {desc[0][5:8].hex("/")}，端点数 {desc[0][4]}。',usb)
assert fmt(usbd,0x8960,'IIIIH4s')==(2,22,1,1,1033,b'PTP\0')
ft='FunctionFS 长度遍历与端点字段复算'
claims('USB2',{40:'PTP 头 24 B，总长 132，计数 4/4/7。',42:'HID 头 24 B，总长 105，标记 7，计数 3/3/4。',43:'PTP +0x8980 小端字段 0x207。',44:'字符串块 22 B，1 串 1 语言。',45:('语言 0x0409 和 PTP 字符串从 0x8970 开始，原偏移 0x8972 只对字符串本体成立。',D),46:'PTP 静态 OUT 0x02，三速 64/512/1024 B。',47:'PTP 静态 IN 0x81，三速 64/512/1024 B。',48:'事件 IN 0x83，64 B，原始间隔 8/8/5。',52:'HID 静态中断 IN 0x83，三速 64 B，间隔 5。',53:('PTP 模板地址 02/81/83，限静态。',L),54:'PTP 模板两条 bulk 的属性为 2，一条中断属性为 3。',55:'wMaxPacketSize 按小端解析，低 11 位给出包长，样本附加事务位均为 0。',57:'三速 HID 描述符均 9 B，报告长度为 19 B。'},ft,usb)
claims('IO6',{2:'字符串块 magic=2，总长 22，1 串 1 语言。',3:'0x8970 语言 0x0409，后接 PTP 与终止符。',4:('总长 132=24+30+30+48。头部为 3×4 B 固定字段和 3×4 B 计数，正文的 16+12 与总长不符。',D),5:'三速标记 0x207。',6:'三速描述符个数 4/4/7。',7:'FS 接口 06/01/01，3 端点。',8:'FS OUT 0x02，64 B。',9:'FS IN 0x81，64 B。',10:'FS 事件 IN 0x83，64 B，间隔 8。',11:'HS 30 B，两个 512 B 批量端点、一个 64 B 中断端点。',12:('SS 从 0x89CC 至 0x89FB 共 48 B，9+3×(7+6)=48。原 length=44 少 4 B。',D),15:('HID 描述块从 0x98F8 至 0x9960 共 105 B，若自 0x98E0 含前缀则共 129 B，原长 128 少 1 B。',D)},ft,usb)

# PTP DeviceInfo. Stop at the third public string. Do not retain any individual identifier.
devinfo='work/ptp_config/device_info.bin';db=read(devinfo);first=fmt(db,0,'HIHBH');assert first==(100,28,100,0,0)
assert len(db)==235 and all(db[:170]==read(k)[:170] for k in ['work/rmread/census/device_info.bin','work/ptpopcode/device_info.bin'])
p=11;arrays=[]
for start in [11,53,97,103,107]:
    assert start==p
    n=num(db,p,4);arrays.append(fmt(db,p+4,f'{n}H'));p+=4+2*n
ops,events,props,capture,images=arrays
assert (len(ops),len(events),props,capture,images)==(19,20,(0x5001,),(),(0x3001,0x3006,0x300d,0x3800,0x3801))
assert set(range(0xc101,0xc10b))-set(events)=={0xc105} and len(set(events))==20
dt='公开 DeviceInfo 小端字段及数组边界'
for i,(pos,expect) in enumerate([(121,'Panasonic'),(142,'DC-S5M2X'),(161,'2.7')],53):
    assert pos==p
    n=db[pos];p+=1+2*n;assert db[pos+1:p].decode('utf-16le')==expect+'\0'
    rid=f'IO6-{i:04}';oldlen=int(R[rid]['length']);assert oldlen==p-pos+1
    add(rid,dt,f'+{pos:#x} 的 {expect}，长度字节 {n}，含终止符的总长 1+2×{n}={p-pos} B，原 length={oldlen} 多 1。',devinfo,D)
add('IO6-0044 IO2-0025 DEEP-06-0084 PTP2-0001',dt,'数据集 235 B，公开三串为 Panasonic、DC-S5M2X、2.7。五组计数 19/20/1/0/5，计数区结束于 +0x79。',devinfo)
add('PTP-0009 IO6-0045',dt,'标准版本 100，头 +0 的小端 16 位值。',devinfo)
add('PTP-0010 IO6-0046',dt,'+2 扩展 ID 28，+6 版本 100，+9 模式 0。',devinfo)
add('IO6-0047',dt,'+8 长度为 0，+9 的功能模式为 0。模式本身占后续 2 B。',devinfo)
add('IO6-0048',dt,'19 个操作，+0x0B 的 4 B 计数加 38 B 数组，下一项在 +0x35。',devinfo)
add('PTP-0011',dt,'19 个操作码各 16 位，38 B 即 304 位，主表 bits=152 少一半。',devinfo,D)
add('PTP2-0002',dt,'广告数组 19 项。仅从广告缺少某项，不能推论所有拍摄状态均不提供相应数据。',devinfo,L)
add('PTP-0012 IO6-0049',dt,'实录 20 项共 40 B 即 320 位，另有 4 B 计数。C101..C10A 中无 C105，有 C108、C109。原表简写集合不符，PTP-0012 的 bits=160 也少一半。',devinfo,D)
add('PTP-0013 IO6-0050',dt,'+0x61 属性计数 1，仅 0x5001。',devinfo)
add('PTP-0014 IO6-0051',dt,'捕获格式 0 项，图像格式 5 项，代码 3001、3006、300D、3800、3801。两数组含计数共 18 B。',devinfo)
add('IO6-0052',dt,'首 3 串按 1 B 长度加小端双字节字符成功解析，合计 49 B。样本不能证明这种布局为厂商私有。',devinfo,L)
assert db[15:47]==pb[0xfd550:0xfd570] and db[47:53]!=pb[0xfd570:0xfd576]
add('USB2-0108','静态数组与历史应答','静态起点连续 32 B 对应前 16 项，末 3 项共 6 B 在历史数据中补齐。38 B 是输出表长度，不能直接从该起点连续读取。',PB+' + '+devinfo,L)
add('USB2-0110','历史事件逐成员核对','20 项与主表逐项同序。静态标注处未见 40 B 连续数组，按结果长度解读。',PB+' + '+devinfo,L)
assert list(events)==[int(x,16) for x in R['USB2-0110']['value'].split(',')]
for i,det in [(103,'标准版本 100'),(104,'扩展 ID 28'),(105,'扩展版本 100'),(106,'扩展文字为空，功能模式 0'),(107,'操作数 19'),(109,'事件数 20'),(112,'属性数 1，属性 0x5001'),(113,'捕获格式 0，图像格式 5'),(114,'图像格式顺序 3001、3006、300D、3800、3801'),(116,'第一个字符串起点 +0x79')]:
    add(f'USB2-{i:04}',dt,det+'。确认历史输出，未将生成逻辑的代码跨度当作数据宽度。',devinfo,L)
idsrc='work/ptp_config/storage_ids.bin';storage='work/rmread/storage_info.json';slots=fmt(read(idsrc),0,'3I');assert slots==(2,65536,131072)
answers=[(c['params'][0],c['rc'],c['nbytes']) for c in json.loads(text(storage))['calls'] if c['opcode']==0x1005]
assert answers==[(65536,8200,0),(131072,8200,0)]
add('IO6-0057 PTP2-0004 USB2-0122','存储 ID 小端列表','12 B，计数 2，两个标识为 0x10000 和 0x20000，不代表两槽均插卡。',idsrc)
add('IO6-0058 DEEP-06-0085','历史状态与有效载荷长度','两标识均回 0x2008，数据各 0 B，未获得容量。',idsrc+' + '+storage)
add('PTP2-0005','历史状态与有效载荷长度','两标识均为 0x2008，未由这份记录验证第三种筛选。',storage,L)
add('IO2-0026','区分状态码与容量','0x2008 是无效存储标识的响应码。两次数据均为 0 B，不能记成容量字段。',storage,D)

# Compare public AF statistics with the correct static component. No personal image data.
afsrc='work/rmread/census/afinfo_0.bin';af=read(afsrc)
assert all(af==read(afsrc.replace('_0.',f'_{j}.')) for j in [1,2])
schema='analysis/comps/14_postboot5_r.bin';sb=read(schema)
assert sb==read('work/upd_tools/out/v27_plain/14_postboot5_r_2.bin')
assert fmt(sb,0xb4228,'IIII')==(0x1000010,0,0,13) and num(pb,0xb4228,4)!=0x1000010
afrows=[];pos=0;at='历史 AF 结构逐项小端解码与静态标签交叉'
for j in range(13):
    tag,n=fmt(af,pos,'II');srcpos=0xb4240+24*j;stag,ty,kind,width,count=fmt(sb,srcpos,'IIHHI')
    assert tag==stag==0x1000011+j and kind==6
    rid=f'USB2-{129+j:04}';z=R[rid];assert int(z['file_offset'],16)==pos and int(z['length'])==8+n
    val=af[pos+8:pos+8+n];scalar=int.from_bytes(val[:2],'little') if n in (2,4) else ''
    afrows.append((rid,hex(pos),hex(tag),n,hex(srcpos),ty,width,count,scalar))
    d=f'+{pos:#x} tag {tag:#010x}，值 {n} B、含头 {8+n} B。';res=OK
    if n in (2,4):d+=f'首 u16LE={scalar:#06x}（{scalar}）。'
    if j==0:res=D;d+='有效状态为 0xFFFF，后 2 B 为零，若标作 u32LE 应为 0x0000FFFF。'
    if j in (1,10):
        assert not any(val);d+=f'本批全零，长度可分为 4+{(n-4)//4}×4 B，仅验证容纳量。';res=L
    if j==7:res=L;d+='本批 3 份均为 0，不能排除其他样本的 1。'
    if j>=11:res=D;d+=f'原字节 {val.hex(" ")}，原表把显示顺序当成数值。'
    add(rid,at,d,afsrc+' + '+schema,res);pos+=8+n
assert pos==len(af)==4936 and sum(x[3] for x in afrows)==4832
add('USB2-0128 IO-0015 IO2-0028',at,'13 项以 8 B 头各自开头。13×8+4832=4936 B，末端刚好用尽。',afsrc)
add('IO6-0095 DEEP-06-0086',at,'13×8 B 是分散的字段头合计，不存在额外 104 B 前缀。实测 13 个标签顺序与组件 14 同。',afsrc+' + '+schema,L)
add('USB2-0143',at,'同批 3 份均为 4936 B，逐字节相等，不能外推其他状态或动态内容。','work/rmread/census/afinfo_{0,1,2}.bin',L)
both=PB+' + '+schema+' + '+afsrc
add('IO6-0090 USB2-0142',at,'+0xB4228 的组头实际在组件 14，组件 11 同位不匹配。全长 24+13×24=336 B，USB2-0142 的 368 B 多 32。',both,D)
add('IO6-0091',at,'组件 14 而非 11 的 +0xB4240 开始 13 项，每项 24 B。类型序列 '+','.join(str(x[5]) for x in afrows)+'。',both,D)
for rid,j in [('IO6-0092',9),('IO6-0093',1),('IO6-0094',10)]:
    _,_,tag,n,loc,ty,w,c,_=afrows[j];add(rid,at,f'组件 14 的 {loc} 才与 {tag} 对应，宽 {w}、计数 {c}。实录字段 {n} B，宽×数不能通用于长载荷。',both,D)

# Static board description. Read only the named properties from the flattened tree.
dtb=UP+'dtb/devicetree.dtb';dt=read(dtb);dtsi=GPL+'arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dtsi'
magic,total_size,q,string_table=struct.unpack_from('>4I',dt);assert magic==0xd00dfeed and total_size<=len(dt)
stack=[];nodes=defaultdict(dict)
while q<total_size:
    op=struct.unpack_from('>I',dt,q)[0];q+=4
    if op==1:
        end=dt.index(b'\0',q);stack.append(dt[q:end].decode());q=(end+4)&~3
    elif op==2:stack.pop()
    elif op==3:
        n,idx=struct.unpack_from('>II',dt,q);q+=8
        key=dt[string_table+idx:dt.index(b'\0',string_table+idx)].decode()
        nodes[stack[-1]][key]=dt[q:q+n];q=(q+n+3)&~3
    elif op==9:break
    else:assert op==4
def u32s(name,key):
    raw=nodes[name][key];return struct.unpack('>'+str(len(raw)//4)+'I',raw)
def string(name,key):return nodes[name][key].rstrip(b'\0').decode().replace('\0','/')
mmc='mmc0@19830000';dw='dwc3@19880000';usb31='usb31@19880000';ipc='snipcufs_rtos@0'
assert u32s(mmc,'reg')==(0x19830000,0x4000) and u32s(mmc,'interrupts')==(0,186,4)
assert u32s(mmc,'bus-width')==(4,) and string(mmc,'clock-names')=='core/iface' and u32s(mmc,'clocks')==(5,4,5,3)
assert string(mmc,'status')=='okay' and 'max-clock-with-jitter' in nodes[mmc] and 'sd-uhs-sdr25' in nodes[mmc]
assert all(string(e,'status')=='disabled' for e in ['nand-controller@19800000','emmc@19810000','nor_mem@20000000'])
assert u32s('emmc@19810000','max-frequency')==(200000000,) and u32s('emmc@19810000','bus-width')==(8,)
assert u32s(dw,'reg')==(0,0x19880000,0,65536) and u32s(dw,'interrupts')==(0,185,4) and string(dw,'dr_mode')=='peripheral'
assert u32s(usb31,'reg')==(0,0x1ba60000,0,131072) and u32s(usb31,'resets')==(7,8,7,9)
assert u32s(ipc,'ipcu_mb')==(7,6) and u32s(ipc,'ipcu_unit')==(0,) and u32s(ipc,'reg')==(4,0xac000008,0,0x1000)
assert u32s('pinctrl@d151000','interrupts')[1::3]==(189,192,194,197)
assert b'slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000' in nodes['chosen']['bootargs']
assert u32s('nand-controller@19800000','cdns,board-delay-ps')==(4830,) and u32s('nand-controller@19800000','ecc-sec-size')==(1024,)
dtcheck='DTB 大端属性独立解析'
add('DEEP-06-0001',dtcheck,'mmc0 窗口 16 KiB，SPI 编号 186，兼容 SDHCI 3.0。',dtb)
add('DEEP-06-0002',dtcheck,'mmc0 为 okay，4 位，core/iface 两时钟编号 4/3。',dtb)
add('DEEP-06-0003',dtcheck,'mmc0 存在 SD-UHS-SDR25、max-clock-with-jitter 两项。',dtb)
add('IO7-0001 DEEP-06-0005 STOR-0018',dtcheck,'NAND 控制器状态 disabled，保留 2 段资源定义。只核 Linux 设备树配置。',dtb,L)
add('STOR-0019 IO7-0003',dtcheck,'eMMC 节点 disabled，8 位，200 MHz。节点关闭不能证明物理缺件。',dtb,L)
add('STOR-0020',dtcheck,'NOR 的父总线状态 disabled，flash 子节点没有单独的 status，不能据此断言未装配。',dtb,L)
add('IO7-0002 STOR-0021 DEEP-06-0004',dtcheck,'两个内存盘窗口为 4 MiB、32.375 MiB，前者末端与后者起点重合。镜像本身只占 3497984、19226624 B。',dtb)
add('STOR-0238 IO3-0007',dtcheck,'USB 子系统起点 0x1BA60000，长度 128 KiB，复位编号 8、9。',dtb)
add('STOR-0239 IO3-0006',dtcheck,'DWC3 起点 0x19880000，长度 64 KiB，SPI 编号 185，默认 peripheral。',dtb)
add('STOR-0217 LIN-0222 LIN-0223',dtcheck,'ipcufs 设备属性为单元 0、邮箱对 7/6、窗口 4096 B。',dtb)
add('IO7-0042',dtcheck,'ipcu_unit 为 4 个零字节，按设备树大端 u32 为 0，导出文字的空串显示不宜解释为未设置。',dtb,L)
add('DEEP-06-0011',dtcheck,'UHS 命名的 4 路中断依次为 189、192、194、197，不能由名称证明实装和通电。',dtb,L)
gpl_dt=text(dtsi);assert gpl_dt.count('//\t\t\tuhs2-power-limit')==2 or len(re.findall(r'//\s+uhs2-power-limit\s*=\s*<4>',gpl_dt))==2
assert all(k not in nodes for k in ['mmc1@19820000','mmc2@19824000'])
add('DEEP-06-0009','GPL 与固件树差集','GPL 中两套 SDHCI 4.0 定义为注释，固件 DTB 无对应两主机节点。',dtb+' + '+dtsi+' L675–705')
add('DEEP-06-0010','板级注释计数','两处功率字段都在注释，值 4 对应注释 1.80 W，不能视作生效限额。',dtsi+' L687,704',L)
add('DEEP-06-0006',dtcheck,'ECC 单元 1024 B，板级延时 4830 ps，与 GPL 文本相符。',dtb+' + '+dtsi+' L714,717')
conf=UP+'kernel/kernel.config.embedded';cfg=dict(re.findall(r'^CONFIG_(\w+)=(.+)$',text(conf),re.M));defconf=GPL+'arch/arm64/configs/pvc04v_MC8223X_defconfig'
for keys,rids in [('EXFAT_FS','IO7-0134 STOR-0084 DEEP-06-0044'),('EXFAT_DISCARD','STOR-0085'),('EXFAT_DONT_MOUNT_VFAT','STOR-0086'),('IPCU_FS SNI_IPCU','STOR-0216'),('MTD_SLRAM MTD_BLOCK','DEEP-06-0008'),('USB_UAS USB_STORAGE USB_XHCI_HCD','STOR-0246 DEEP-06-0061')]:
    assert all(cfg[k]=='y' for k in keys.split())
    add(rids,'嵌入配置逐键核对','、'.join(k+'=y' for k in keys.split())+'。只说明编译支持。',conf)
assert cfg['MTD_NAND_CADENCE']=='y' and 'MTD_NAND_CDN_HPNFC' not in cfg and 'CONFIG_MTD_NAND_CDN_HPNFC=y' in text(defconf)
add('DEEP-06-0007','默认与实包配置对照','GPL 默认配置有两项。嵌入配置见 MTD_NAND_CADENCE=y，未见 MTD_NAND_CDN_HPNFC 单独生效，设备树节点关闭。',conf+' + '+defconf,L)
phy=GPL+'drivers/usb/dwc3/dwc3-milbeaut.c';source=text(phy)
assert all(x in source for x in ('multiplier = 52','bandwidth = 31','17 << USB_PHY_CFG1_RX_VREF_CTRL_SFT'))
for i,(k,d) in enumerate([('CTRL_CFG0','位 17..14，宽 4'),('PHY_CFG0','位 10、6、5、4、3、1、0'),('MPLLA_CFG0','位 30..15，带宽字段缺省 31'),('MPLLA_CFG1','位 16..9，倍频缺省 52'),('PHY_CFG1','位 27 与位 22..18，参考值 17')],1):
    off=int(re.search(r'#define\s+USB_'+k+r'\s+(0x\w+)',source)[1],16)
    assert int(R[f'IO3-{i:04}']['pa'],16)==u32s(usb31,'reg')[1]+off
    add(f'IO3-{i:04}','DTB 与 GPL 硬件配置核对',f'{k} 相对偏移 +{off:#x}，{d}。仅源码定义。',dtb+' + '+phy+' L41–61,99–121')
sdsrc=GPL+'drivers/mmc/host/sdhci-milbeaut.c';sdtext=text(sdsrc)
clockrows=re.findall(r'\{MMC_TIMING_(\w+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+)\}',sdtext)
assert [int(r[3]) for r in clockrows if int(r[1])==177777778]==[44425000]*4
add('DEEP-06-0032','时钟表源码重读','jitter 计划列为 44.425/80/200 MHz。177777778÷4=44444444.5，首项与名义商差 19444.5 Hz。仅静态计划。',sdsrc+' L141–156',L)
add('DEEP-06-0036','位宽与时钟折算','SDR25 按 44.425 MHz×4÷8=22.2125 MB/s，忽略协议开销。仅适用于这条主机配置，不代表用户卡槽吞吐。',sdsrc+' + '+dtb,L)
assert b'sdhci_milbeaut' in scripts['etc/init.d/netdevstart']
add('DEEP-06-0035 DEEP-06-0114','无线模块脚本与 DTB 对照','4 位 mmc0 和无线模块脚本引用相符。双槽驱动另有两份状态结构，仅能推断归属。',dtb+' + '+init+'netdevstart L101',L)
add('DEEP-06-0031','驱动常量按名称复核','主机时钟、端口、复位与参数共 7 个偏移为 0x1E0/1E4/200/220/224/230/250。',sdsrc+' L28–77')
sdd='lib/modules/4.19.124/extra/sdd.ko';sdmod=fs[0][sdd];sdp=UP+'rootfs0/tree/'+sdd
assert list(struct.iter_unpack('<II',sdmod[0x2e2a0:0x2e2d8]))==[(x,1<<x) for x in range(6,-1,-1)]
assert [num(sdmod,i,4) for i in (0x32b8c,0x32bc8,0x32b94,0x32b98)]==[51610,51610,6,127]
add('STOR-0157 DEEP-06-0028','模块常量按 7 组 u32 对读取','56 B，首列 6 至 0 递减，次列 64 至 1 逐项等于 1 左移首列。位图和分频两种说法仅凭数字不能择一。',sdp,L)
add('IO7-0088 STOR-0160','两份通道初值复算','两个初值都为 51610，四倍 206440。没有据此认定当前工作频率。',sdp,L)
add('STOR-0158','模块 u32 初值','可用位图 0x7F，低七位均为 1。',sdp)
add('STOR-0159','模块 u32 初值','初始档位数值 6。',sdp)
nv=fs[0][sdd.replace('sdd.ko','nvmd.ko')];nvsrc=sdp.replace('sdd.ko','nvmd.ko')
assert b'XQD/CFexpress Device Driver for Linux' in nv and b'depends=pvc_pci_power' in nv
add('DEEP-06-0049 DEEP-06-0050','模块自述与依赖','模块 137048 B，类型 XQD/CFexpress，依赖 PCI 电源模块。未据此判定实装。',nvsrc,L)

# Legacy storage descriptors are separate from the PTP function.
msc=GPL+'drivers/usb/gadget/legacy/pvc_mass_storage.c';ms=text(msc)
assert [int(x) for x in re.findall(r'\.wMaxPacketSize\s*=\s*__constant_cpu_to_le16\((\d+)\)',ms)][:6]==[64,64,512,512,1024,1024]
assert all(x in ms for x in ('0x2834','0x04DA','0x70','0xFA','usblun - 1','USB_CLASS_MASS_STORAGE','USB_SC_SCSI','USB_PR_BULK'))
claims('IO7',{135:('缺省 04DA:2834，USB 2.0、EP0 64 B、单配置。SS 分支改为 0x0310、EP0 编码 9。',L),136:('默认自供电 0xC0/0。充电分支 HS 0xFA×2=500 mA，SS 0x70×8=896 mA，原 224 mA 误用 HS 单位。',D),137:'MSC 类别 08/06/50，2 条批量端点。',138:'FS 批量 64/64 B，间隔 0/0。',139:'HS 批量 512/512 B，间隔 0/1。',140:'SS 批量 1024/1024 B，各有伴随描述符。',141:'模板端点名 ep1out、ep1in，限定描述符 USB 2.0、EP0 64 B。'},'独立 MSC 模板源码核算',msc+' L74–108,142–301,614–628,1206–1210')
add('DEEP-06-0054','模板缺省值','MSC 缺省 04DA:2834，可被配置项覆盖，不替代普通 PTP 主机记录。',msc+' L88–94,2693–2695',L)
add('DEEP-06-0055','LUN 默认公式','缺省逻辑单元数 1，最大编号按数量减 1 得 0。',msc+' L74,1408',L)
assert all(x in scripts['etc/init.d/usbhoststart'] for x in [b'xhci-plat-hcd',b'hostmode=1',b'054c:0cfe:u'])
add('STOR-0240 STOR-0242 DEEP-06-0060','主机脚本读序','USB 主机脚本先有一个设备特例，再加载 xHCI 平台控制器，再选择主机角色，仅是脚本顺序。',init+'usbhoststart L7–16')

# Header layouts and constants, without accessing any device.
ih=GPL+'fs/ipcufs.h';ic=GPL+'fs/ipcufs.c';h=text(ih)
assert re.findall(r'__reserved\[(\d+)\]',h[h.index('struct ipcufs_info_table {'):])==['5','504','5','6136']
assert len(re.findall(r'^\s*IFSA_\w+',h,re.M))==13 and '4 << 20' in h
for k,x in [('IPCUFS_MAX_PATH_LEN',520),('IPCUFS_MAX_NAME_LEN',516),('IPCUFS_READDIR_MAX',44),('IPCUFS_MAX_INODE_NUM',65536),('IPCUFS_MAX_DRV_NUM',16),('IPCU_COMMEM_DOMAIN_SIZE',32768),('IPCUFS_PAGE_BUF_SIZE',8192)]:
    assert int(re.search(r'#define\s+'+k+r'\s+(\w+)',h)[1],0)==x
for rids,det in [('STOR-0218','最多 16 个实例。'),('STOR-0219 IO7-0030','每实例上限 65536 个 inode。'),('STOR-0220 IO7-0031 IO7-0032','路径字段 520 B，名称字段 516 B。'),('STOR-0221 IO7-0033','一批最多 44 个名称。'),('STOR-0222 IO7-0035 DEEP-06-0048','共享区 32768 B 分为 8192+24576 B，另有 4 MiB 缓冲。'),('IO7-0036 STOR-0223 DEEP-06-0047','枚举 13 项，从 0x2000 顺序至 0x200C。'),('IO7-0037','普通消息头 32 B，联合体 504×4=2016 B，共 2048 B。'),('STOR-0225 IO7-0038','目录消息头 32 B，联合体 6136×4=24544 B，共 24576 B。'),('STOR-0226','批量页记录 520+8+64×8+64×4+4=1300 B。'),('STOR-0227 IO7-0039','单页记录 4+520+8+3×4=544 B。'),('STOR-0228','元数据记录 4+520+4+8+8×4=568 B。'),('IO7-0041','目录批量体 1072+44×(516+4+4)=24128 B。')]:
    add(rids,'头文件常量及结构字宽复算',det,ih+' L10–51,62–111,166–206')
add('STOR-0224','联合体字段计数','源码为 504×u32，32+504×4=2048 B。原文 1024×u32 加头将为 4128 B。',ih+' L166–189',D)
add('IO7-0040','元数据结构复算','总长 568 B 正确，时间有 6 个 u32，占 [536,560)，类型从 560 开始，原分界 556 提前 4 B。',ih+' L62–75',D)
assert cfg['ARM64_4K_PAGES']=='y' and 'size > PAGE_SIZE ? PAGE_SIZE : size' in text(ic)
add('LIN-0228','页大小与缓冲区分离','内核 PAGE_SIZE=4 KiB，每次标准读页使用此值。8 KiB 为 IPC 缓冲区，不能写作 8 KiB 页。',conf+' L357 + '+ic+' L1139 + '+ih+' L14',D)

# Static inventory: decode ELF section lengths and offsets without executing any image.
def elf(b):
    assert b[:6]==b'\x7fELF\x02\x01' and num(b,18,2)==183
    off=num(b,40,8);step,n,nt=fmt(b,58,'3H')
    sections=[fmt(b,off+i*step,'IIQQQQIIQQ') for i in range(n)];names=b[sections[nt][4]:sections[nt][4]+sections[nt][5]]
    return {names[a[0]:].split(b'\0')[0].decode():a for a in sections}
def fileoff(b):
    e=num(b,24,8);start=num(b,32,8);size,n=fmt(b,54,'2H')
    for i in range(n):
        t,fl,o,v,p,ln=fmt(b,start+size*i,'IIQQQQ')
        if t==1 and v<=e<v+ln:return o+e-v
    raise ValueError('mapping')
elfrows=[]
for i in [3,4,12,13,32,33,72,77,79,80,91,92,98,103,106,109,111,113,117,118,119,121,122,124,125,126,129,130,132,134]:
    rid=f'LIN-{i:04}';z=R[rid];path,*suffix=z['component'].split();n=int(path[6]);name=path.split(':/')[1]
    b=fs[n][name];sec=elf(b);fo=fileoff(b);entry=num(b,24,8)
    if suffix:
        label=suffix[0];size=sec[label][5];off=sec[label][4];va=sec[label][3];d=f'{label} 长 {size} B。'
    else:
        label='ELF';size=len(b);off=fo;va=entry;d=f'ELF64 文件 {size} B，代码段 {sec[".text"][5]} B，文件偏移和虚拟地址映射已核。'
    good=size==int(z['length']) and (not z['file_offset'] or off==int(z['file_offset'],16)) and (not z['va'] or int(z['va'],16)==va)
    status=OK if good else D
    if i in (79,125):d+='核实本文件的大小，未据此确认全机排名。';status=L if good else D
    src=UP+f'rootfs{n}/tree/'+name;add(rid,'ELF64 文件头及区段长度与位置',d,src,status)
    elfrows.append((rid,P(name).name,label,size,'一致' if good else '不符'))
    other={3:6,32:16,77:27,91:32,98:31,111:33,122:34}.get(i)
    if other:
        z2=R[f'LD-{other:04}'];assert int(z2['file_offset'],16)==fo and int(z2['length'])==len(b)
        add(f'LD-{other:04}','ELF64 文件头与主表复核',d+'仅核静态元数据。',src,L)
assert fileoff(usbd)==0x1bcc
add('IO6-0001','ELF64 起始字段复查','文件头 e_entry 对应文件偏移 0x1BCC。原标 0x1B30 不能按此字段解释，若指主函数需另证。',usb,L)
for i in [232,233,234,235,236,237,238,239,241,242,243]:
    rid=f'LIN-{i:04}';z=R[rid];path=z['component'];n=int(path[6]);name=path[8:];b=fs[n][name];sec=elf(b)
    s=sec['.modinfo'];records=b[s[4]:s[4]+s[5]].split(b'\0')
    assert len(b)==int(z['length']);descr=z['value'].split(';')[0].encode();has_descr=b'description='+descr in records
    detail=f'模块 {len(b)} B，ELF64。'+('自述与引文相符。' if has_descr else '静态自述未逐字匹配。')+'安装不等于加载。'
    add(rid,'模块长度与自述字段',detail,UP+f'rootfs{n}/tree/'+name,L)
assert len(sdmod)==459896 and b'sdd_devinfo\0' in sdmod
sds=elf(sdmod);sym=sds['.symtab'];symstr=sds['.strtab'];namestr=sdmod[symstr[4]:symstr[4]+symstr[5]]
sdsyms={}
for i in range(sym[4],sym[4]+sym[5],sym[9]):
    ni,info,other,shndx,v,sz=fmt(sdmod,i,'IBBHQQ');key=namestr[ni:].split(b'\0')[0].decode('ascii','replace')
    if key:sdsyms[key]=(info&15,v,sz)
assert sdsyms['sdd_devinfo'][2]==0x330
add('DEEP-06-0025','SD 模块数据规模','实例数据总长 0x330，等于两个 0x198。这里只证总长及整除关系。',sdp,L)
add('IO7-0004','SD 模块表项规模',f'模块 {len(sdmod)} B，符号表含空项共 {sym[5]//sym[9]}，按非空唯一名计算函数 {sum(t==2 for t,_,_ in sdsyms.values())}，状态总长 816 B。',sdp,L)
inittab=fs[0]['etc/inittab'];activity=[x for x in inittab.splitlines() if x.strip() and not x.strip().startswith(b'#')]
assert len(activity)==2 and b'id:5:initdefault:' in activity and b'fini::sysinit:/sbin/finit' in activity
add('LD-0005 LIN-0001 LIN-0002','启动配置有效行重计',f'{len(inittab)} B，2 行有效配置，默认级别 5，初始化项指定 finit。',UP+'rootfs0/tree/etc/inittab')
add('SW-0360','启动配置与 ELF 标记','有效配置有 2 行，指定 finit。仅此配置不说明后续运行状态。',UP+'rootfs0/tree/etc/inittab',L)
assert b'/usr/pvc/etc' in scripts['etc/init.d/S02-mount']
add('LIN-0027 LD-0012','文件系统脚本','S02-mount 1262 B，含 proc、sysfs、临时文件系统相关语句。',init+'S02-mount')
add('LD-0014','启动脚本长度','S10-ifup 135 B，含 nwa 启动语句。',init+'S10-ifup')
assert all(x in scripts['etc/init.d/netstart'] for x in [b'/mnt/rfs2',b'wlan_setting',b'bt_setting',b'./net&'])
add('LD-0015','脚本调用关系反例','共 49 个脚本。netstart 中有 2 个显式跨脚本引用，否定“脚本之间不互相调用”的概括。',init+'netstart L9,12',D)
for i,b in [(43,'第二卷只读挂载'),(44,'无线设置脚本'),(45,'蓝牙设置脚本'),(46,'net 启动'),(50,'USB 核心模块'),(51,'主机代理模块'),(52,'主机代理启动'),(59,'xHCI 平台主机'),(60,'主机角色'),(64,'无线配置模块'),(71,'USB 守护进程启动')]:
    rid=f'LIN-{i:04}';z=R[rid];path=z['component'].split(':/')[1];assert path in scripts
    v=z['value'].encode() if i!=43 else b'/mnt/rfs2'
    hits=[k for k,x in enumerate(scripts[path].splitlines(),1) if v in x and not x.strip().startswith((b'#',b'echo'))]
    if hits:add(rid,'脚本有效行引用复核',f'{b}，有效引用 {len(hits)} 处。',UP+'rootfs0/tree/'+path+' L'+','.join(map(str,hits)))
exs=GPL+'drivers/staging/exfat/exfat_super.c';exo=text(exs)
assert all(t in exo for t in ['Opt_discard','opts->discard = 0','opts->discard = 1','Opt_utf8_hack'])
add('DEEP-06-0045 STOR-0109','源码选项与初始值','discard 在选项表存在，默认值 0，解析到该选项时为 1。固件支持不等于样本实际启用。',exs+' L3728–3842',L)

# Two normal filesystem readers. Confirm symbol, machine bytes and selected decoded operands.
kernel=UP+'kernel/vmlinux.elf';img=UP+'kernel/Image';ksym=UP+'kernel/kallsyms.csv';vml=read(kernel);image=read(img)
symbols={s['name']:s for s in table(ksym)}
symrows=[]
for i in [102,103,104,105,106,107,108,230,231,232,233,234,235,247,248]:
    rid=f'STOR-{i:04}';z=R[rid];k=z['value'];sym=symbols[k];off=int(sym['offset'],16);sz=int(sym['size']);elfpos=int(z['file_offset'],16)
    assert sz==int(z['length']) and elfpos==off+4096 and vml[elfpos:elfpos+sz]==image[off:off+sz]
    symrows.append((rid,k,sz,hex(elfpos),hex(off)))
    if i not in (102,104):
        add(rid,'内核符号与两份二进制比对',f'{k} {sz} B，ELF 的文件偏移比 Image 多 4096 B，内容相同。仅核符号范围。',ksym+' + '+kernel+' + '+img,L)
for rid,k in [('IO7-0133','exfat_fill_super'),('LIN-0226','ipcufs_mount'),('LIN-0227','ipcufs_direct_IO'),('LIN-0229','ipcufs_transfer'),('IO7-0043','sn_ipcufs_probe'),('IO7-0044','ipcufs_transfer'),('IO7-0045','ipcufs_direct_IO')]:
    s=symbols[k];assert int(R[rid]['va'],16)==int(s['addr'],16)
    add(rid,'符号大小与静态位置',f'{k} 长 {s["size"]} B，位置与符号清单吻合。未由大小推断功能实际执行。',ksym,L)
md=capstone.Cs(capstone.CS_ARCH_ARM64,0)
def decode(data,off,n):
    a={x.address:(x.mnemonic+' '+x.op_str).strip() for x in md.disasm(data[off:off+n],0)}
    assert len(a)*4==n
    return a
mount=decode(vml,0x560508,224);classify=decode(vml,0x55d638,264)
checks=[('exfat_mount',mount,{0:'ldrb w2, [x1, #0x6e]',16:'ldrb w2, [x1, #0x6d]',0x34:'add w2, w2, w3',0x40:'sub w2, w2, #5',0x44:'ldr w6, [x1, #0x54]',0x50:'ldr w3, [x1, #0x50]',0x68:'csel w3, w3, w6, eq',0x70:'ldr w3, [x1, #0x58]',0x7c:'ldr x3, [x1, #0x48]',0x84:'ldr w3, [x1, #0x5c]',0x88:'add w3, w3, #2',0xa0:'ldr w3, [x1, #0x60]',0xac:'ldrh w1, [x1, #0x6a]'}),('exfat_get_entry_type',classify,{0:'ldrb w1, [x0]',0x1c:'cmp w1, #0x81',0x24:'cmp w1, #0x82',0x2c:'cmp w1, #0x83',0x34:'cmp w1, #0x85',0x3c:'ldrh w0, [x0, #4]',0x40:'mov w1, #0x11f',0x44:'tst x0, #0x10',0x48:'mov w0, #0x104',0x4c:'csel w0, w0, w1, ne',0x88:'cmp w1, #0xc0',0x90:'cmp w1, #0xc1'})]
for name,fun,expect in checks:
    assert all(fun[k]==v for k,v in expect.items()),name
assert num(fi,4,2)==16 and cluster//32==8192
dcsrc=kernel+' + '+img+' + '+xc+' + '+vol
add('STOR-0102 IO7-0131','卷几何函数手工反编译与快照复算','224 B 共 56 条指令。单 FAT 时两内部起点相同，堆起点 65536，簇索引上界 950784+2，每簇 8192 个目录项。',dcsrc)
add('STOR-0104 IO7-0127','目录类型函数手工反编译与实卡六项复算','264 B 共 66 条指令。0x85 项另取 +4 的 u16，按 0x10 区分目录 0x104 与文件 0x11F。样本 DCIM 为目录。',dcsrc)
netloop=decode(net,0x6a0,0xd8);assert netloop[0x74c-0x6a0]=='cmp w19, #0xb'
add('LD-0026','进程计数循环与指针表','循环比较常量 11，与 11 项表一致。主表 file_offset 为运行地址，超过 6208 B 文件长度。',exe,D)

# Save only after all sections pass their local checks.
save('文件统计.csv','rootfs image_bytes inode compression manifest file dir symlink device hardlink module archive_verified case_pairs local_tree_different',stats)
save('跨版.csv','file v26_bytes v27_bytes content',agg)
save('进程样本.csv','name rss_KiB net_child',[(k,rss[k],int(k in names)) for k in sorted(subset)])
save('菜单分组.csv','rid group templates unique dynamic no yes in_sample first_offset last_offset',gr)
save('静态端点.csv','function speed file_offset address attribute mps_bytes bInterval',ep_rows)
save('AF字段.csv','rid capture_offset tag payload_bytes component14_offset type_id width count first_u16_if_scalar',afrows)
save('程序统计.csv','rid file field bytes compared',elfrows)
save('文件系统符号.csv','rid name bytes elf_offset image_offset',symrows)
save('rid.csv','rid test result detail source',[out[k] for k in R if k in out])
for wf in ('WF12','WF13','WF15','WF17'):
    bywf=[v for k,v in out.items() if R[k]['workflow']==wf]
    print(wf,len(bywf),Counter(x[2] for x in bywf))
print('total',len(out),Counter(x[2] for x in out.values()))
