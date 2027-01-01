"""普通相机校准物理字段离线复算。仅产生衍生 CSV。"""
from pathlib import Path
from collections import Counter
import csv,hashlib,struct,math,re,capstone
O=Path(__file__).resolve().parent;root=O.parents[3];plain=root/'work/upd_tools/out'
def load(p):
    with p.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(file,head,rows):
    with (O/file).open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(head.split());w.writerows(rows)
M={x['rid']:x for x in load(root/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv') if x['rid'].split('-')[0] in ['EEPR','EEB','EET','VDSEM']}
V={x['rid']:x for x in load(root/'analysis/444-data/versiondiff_rows.csv') if x['rid'].startswith('VDG-')}
assert len(M)==312 and len(V)==108
vs=[11,12,13,14,15,*range(20,28)]
def component(v,tag):return next((plain/f'v{v}_plain').glob('*_'+tag+'.bin'))
def file(v,tag):return component(v,tag).read_bytes()
def sha(b):return hashlib.sha256(b).hexdigest()[:16]
E={v:file(v,'eep_fix') for v in vs};F=E[27];A=(root/'work/compress_pr_app.bin').read_bytes();B=0x10f870000
assert sha(F)=='43a58802a3a37536' and sha(A)=='75a4946f2b762f0b'
src='work/upd_tools/out/v27_plain/18_eep_fix.bin';allv='work/upd_tools/out/v{11..15,20..27}_plain/*_eep_fix.bin';app='work/compress_pr_app.bin';live='work/eeprom_sd/'
def U(o,n=1,b=F,typ='H'):return struct.unpack_from(f'<{n}{typ}',b,o)
def ptr(o,n=1):return tuple(x-B for x in U(o,n,A,'Q'))
def diff(a,b):return sum(x!=y for x,y in zip(a,b))
def nz(b):return len(b)-b.count(0)
def series(x):return ','.join(str(t) for t in x)
def hx(x):return ','.join(hex(t)for t in x)
def entropy(b):return -sum(n/len(b)*math.log2(n/len(b))for n in Counter(b).values())
def clusters(b,lo,hi):
    z=[]
    for j in range(lo,hi):
        if b[j]:
            if not z or j-z[-1][1]>=16:z.append([j,j+1])
            else:z[-1][1]=j+1
    return z
master={};vers={};tgt=[];head='rid test result detail source'
def check(kind,idx,detail,state='限定',source=src,test='校准表小端字段、长度或边界'):
    for num in (idx if isinstance(idx,(list,tuple)) else [idx]):
        rid=f'{kind}-{num:04d}';tab=vers if kind=='VDG' else master
        assert rid in (V if kind=='VDG' else M) and rid not in tab,rid
        tab[rid]=(rid,test,state,detail,source)
def e(*args):check('EEB',*args)
def r(*args):check('EEPR',*args)
def t(*args):check('EET',*args)
def v(*args):check('VDSEM',*args)
def g(i,msg,state='限定',s=allv):check('VDG',i,msg,state,s,'校准版本序列逐值交叉')
md=capstone.Cs(capstone.CS_ARCH_ARM64,0)
def ins(pc,n):return ' '.join(m+' '+a for _,_,m,a in md.disasm_lite(A[pc:pc+n],pc))
def target(ids,pc,text):
    assert ins(pc,4) and not ins(pc,4).startswith('udf')
    for rid in ids.split():
        assert rid in M;tgt.append((rid,'app',hex(pc),text))
for ids,pc,text in [('EEB-0018 EEPR-0068',0x801c10,'CNR模式参数读取'),('EEB-0020 EEPR-0069',0x7fe0c4,'CNR邻接表0x17800'),('EEB-0020',0x7fef40,'CNR邻接表0x17874'),('EEB-0031 EEB-0032 EEPR-0087',0x3e8aa8,'校准区半字读取0x1ad64'),('EEPR-0034',0x434090,'白平衡调整阈值'),('EEPR-0038',0x4404b8,'白平衡增益限制'),('EEPR-0066 VDSEM-0087',0x81ea20,'R2Y增益键读取'),('EET-0013 EET-0024',0x10a610,'0x19020半字阈值'),('EET-0040 EET-0029',0x155d10,'0x1e000标量'),('EET-0021',0x6ed448,'0x19a02零默认值读取'),('EEPR-0043 VDSEM-0064',0x388100,'光圈值比较'),('EEPR-0043 VDSEM-0102',0x374450,'光圈映射')]:target(ids,pc,text)
save('targets.csv','rid module offset topic',tgt)
area={'A':(0x14b94,0x16e20),'B':(0x16e20,0x17b00),'C':(0x1a000,0x1b200),'D':(0x4a00,0x5600),'E':(0x6600,0x7c00),'R1':(0x17e00,0x18000),'R2':(0x18200,0x1a000),'R3':(0x1bc00,0x1c000),'R4':(0x1c100,0x1d000),'R5':(0x1d200,0x1e400),'R6':(0x1e400,0x20000)}
regions=[];segments=[];region_detail={};deltas={}
for k,(lo,hi) in area.items():
    for idx,ver in enumerate(vs):
        x=E[ver][lo:hi];delta=diff(E[vs[idx-1]][lo:hi],x) if idx else 0;cl=clusters(E[ver],lo,hi)
        if delta:deltas.setdefault(k,[]).append((ver,delta))
        regions.append((k,ver,hex(lo),hex(hi),len(x),nz(x),x.count(255),len(cl),round(entropy(x),5),sha(x),delta))
    segments.extend((k,hex(i),hex(j),j-i,nz(F[i:j]))for i,j in cl)
    region_detail[k]=f'{k} [{lo:#x},{hi:#x}) 长{len(x)}，非零{nz(x)}，熵{entropy(x):.3f}，间隔至少16零字节分{len(cl)}簇。'
save('区间13版.csv','region version start stop length nonzero ff clusters entropy sha16 delta_prev',regions)
save('分簇.csv','region start stop length nonzero',segments)
print('区域',region_detail,'变化',deltas)
for fn,j in [(e,1),(r,1),(t,63)]:fn(j,f'V27长度{len(F)}，摘要前16位{sha(F)}。','吻合' if fn!=t else '限定')
for j,k in [(3,'A'),(17,'B'),(23,'C'),(37,'D'),(42,'E')]:e(j,region_detail[k],'差异' if j!=17 else '吻合')
for j,k in [(1,'R1'),(2,'R2'),(32,'R3'),(33,'R4'),(39,'R5'),(44,'R6')]:t(j,region_detail[k])
grid=[0x14dbe+658*i for i in range(13)];gridout=[]
for i,o in enumerate(grid):
    h=U(o,4);sets=[U(o+8+18*j,9)for j in range(3)];gridout.append((i,hex(o),min(658,0x16e20-o),series(h),*map(series,sets)))
save('A档格.csv','index origin bytes head group0 group1 group2',gridout)
e(4,f'候选网格首址间隔658 B。原称连续4个u16=0x12重复13次，实际按原字节图案命中{F[0x14b94:0x16e20].count(bytes([18,0])*4)}次。','差异')
assert len({F[0x14b9e+30*i:0x14b9e+30*(i+1)]for i in range(6)})==1
e(5,'6×30 B一致，首向量='+series(U(0x14b9e,15)),'吻合');e(6,f'16 B间隔非零{nz(F[0x14c52:0x14c62])}。','吻合')
e(7,'0x14d96−0x14c62=308=14×22，亦覆盖三份18字节键数组。仅长度可分解。','未决')
e(8,'两种数组各3份，首组'+series(U(0x14c62,9))+'，次组'+series(U(0x14d62,9)))
e(9,'12×658+394=8290。0x16e20−0x16c96=394，原写420。','差异')
e(10,'偏移+8已为第一个数列，13项依次'+series(U(o+8)[0] for o in grid)+'，旧表第5个头字固定零不成立。','差异')
e(11,'按+8取5点，首0/1/1/2/5，末48/83/119/160/322。旧+0xa会带入后续键，且第3→4档末点18降12。','差异')
e(12,'+8起每组18 B，首档'+series(U(grid[0]+8,9))+'。分组见A档格，未证通道含义。')
e(13,'V11/12相对V27各差5713 B，V13至V27共11个版本逐字节同，原计10。','差异',allv)
e(14,'6组向量复现及658 B网格支持参数区。'+region_detail['A']);e(15,'同序号5点并非全列单调，字段分档轴未定。','未决')
e(18,'模式表指针@0x1e8edb8→'+hx(ptr(0x1e8edb8,2))+'，0x1e90db8→'+hx(ptr(0x1e90db8,2)),'限定',app)
e(19,'9节点区抽样：'+series(U(0x16e72,8))+'。仅验证内容。');e(20,'0x814428起8个指针依次落在'+hx(ptr(0x814428,8))+'。','限定',app)
e(21,'首非零在奇址0x17901，指针引用0x17900。按对齐u16读取为'+series(U(0x17900,8))+'，原非对齐序列不能认作键。','限定',src+' + '+app+' @0x814430')
e(22,'V11/12相对V27分别差1535/1536 B，V13起逐字节同。','吻合',allv)
codes=F[0x1a401:0x1a50c:2];e(24,f'134个两字节记录，奇字节有{len(set(codes))}种值，缺'+series(sorted(set(range(128))-set(codes)))+'。不据此定ASCII。')
e(25,'0x1a46a处回跳，前后53与81条。只验证切点。')
e(26,'230起十点应从0x1a838读。0x1a83a起实际十点='+series(U(0x1a83a,10)),'差异')
e(27,'键数组='+series(U(0x1a84c,10)),'吻合')
kp=[]
for start,n in [(0x1148d70,10),(0x1e8bba0,6)]:
    for j in range(n):
        k,z=ptr(start+16*j,2);kp.append((hex(start),j,hex(k),U(k)[0],hex(z),U(z)[0]))
save('曲线指针.csv','app_table index key_offset key value_offset value',kp)
e(28,'10项键连续，值指针第9项与第10项均指0x1a84a=2048，故非10个连续值指针。','差异',src+' + '+app+' @0x1148d70')
e(29,'六项逐槽核对，键值从90→280至1500→60，键增值减。','吻合',src+' + '+app+' @0x1e8bba0')
e(30,'0x1b000起float32前六值='+series(round(x,6) for x in U(0x1b000,6,F,'f'))+'。用途未定。')
e([31,32],'app 0x3e8bf8槽值为F基址，0x3e8aa8加0x1a000后读+0xd64，静态u16='+str(U(0x1ad64)[0]),'限定',app+' + '+src)
e(33,'V26→27 C区差5 B，0x1ad8e/92两u32='+series(U(0x1ad8e,2,F,'I'))+'，0x1af79='+str(F[0x1af79]),'吻合',allv)
e(34,'V20→21变更偏移'+hx(i for i in range(0x1a000,0x1b200) if E[20][i]!=E[21][i]),'吻合',allv)
e(35,'混合数据中十点描述表与六组键值可核，字符用途仍未决。','限定');e(36,'0x1d5c6b0起144个u64的引用范围'+hx([min(ptr(0x1d5c6b0,144)),max(ptr(0x1d5c6b0,144))])+'。','限定',app)
for j,k in [(38,'D'),(43,'E')]:e(j,region_detail[k]+'各簇长度见分簇表。')
e(39,'0x5200首8个u16='+hx(U(0x5200,8)));e(44,'0x6810首8个u16='+series(U(0x6810,8)))
for j,k in [(40,'D'),(45,'E')]:e(j,'相邻版本变化（版本、变化字节数）'+str(deltas[k]),'吻合' if j==40 else '差异',allv)
snap={l:(root/live/f'S5M2X{l}.bin').read_bytes() for l in 'AKXUF'}
for i,l in [(5,'U'),(6,'A'),(7,'F'),(8,'K'),(9,'X')]:
    tag=dict(U='eep_ow_a',A='eep_adj',F='eep_fix',K='kizu_data',X='xtk')[l];z=file(27,tag)
    r(i,f'{l}归档长度{len(snap[l])} B，对应静态组件{tag}长度{len(z)} B。仅比尺寸。','限定',live+f'S5M2X{l}.bin + '+str(component(27,tag).relative_to(root)))
r([4,10],'归档U/A/F/K/X长度分别为'+series(len(snap[l])for l in 'UAFKX')+'，合计960 KiB。','吻合',live)
for i,lo,hi in [(14,0x200,0x900),(16,0x18800,0x19a00),(18,0x28000,0x2809d),(26,0,0x32d4),(28,0x3300,0x10000)]:
    letter='A' if i<17 else 'K' if i==18 else 'X';x=snap[letter][lo:hi]
    r(i,f'归档{letter} [{lo:#x},{hi:#x}) {len(x)} B，非零{nz(x)} B。','限定',live+f'S5M2X{letter}.bin')
r(15,'归档A 0x7400起6个330B窗口，步长512，非零字节数='+series(nz(snap['A'][o:o+330])for o in range(0x7400,0x8000,512))+'。单位未证。','限定',live+'S5M2XA.bin')
pts=[v for o,n in [(8192,669),(32768,1467)]for v in struct.iter_unpack('<HH',snap['K'][o:o+4*n])];xs,ys=zip(*pts)
r(17,f'归档K 按u16对分669和1467项。X范围{min(xs)}..{max(xs)}，Y范围{min(ys)}..{max(ys)}。','限定',live+'S5M2XK.bin')
r(19,f'K非零{nz(snap["K"])}字节。原称0x2a74..0x28000全零，实际含第二段，非零{nz(snap["K"][0x2a74:0x28000])}字节。','差异',live+'S5M2XK.bin')
r(21,'[0x16000,0x16b68) 与模板逐字节差='+str(diff(snap['U'][0x16000:0x16b68],file(27,'eep_ow_a')[0x16000:0x16b68])),'限定',live+'S5M2XU.bin + work/upd_tools/out/v27_plain/15_eep_ow_a.bin')
r(27,'归档X在0x400..4bf每64 B前后半非零字节数'+str([(nz(snap['X'][i:i+32]),nz(snap['X'][i+32:i+64]))for i in range(1024,1216,64)]),'限定',live+'S5M2XX.bin')
r(85,'导出64 KiB，模板128 KiB，剩余部分无法据此判断。','未决',live+'S5M2XX.bin')
r(86,'两个模板内容一致='+str(file(27,'eep_ow_a')==file(27,'eep_ow_b'))+'，无法确定归属。','未决','work/upd_tools/out/v27_plain/*_eep_ow_*.bin')
for i in [29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,72,73,76,77,78,79,80,82,83,87,88]:
    text=M[f'EEPR-{i:04}']['meaning'];intervals=[(int(a,16),int(b,16))for a,b in re.findall(r'0x([\da-fA-F]+)[–-]0x([\da-fA-F]+)',text)]
    if i in [41,43,80]:
        loc=0x56a0 if i==41 else 0x5c26;r(i,f'@{loc:#x}静态u16={U(loc)[0]}，已有归档={U(loc,1,snap["F"])[0]}。快照非出厂统一值。','限定',src+' + '+live+'S5M2XF.bin');continue
    if i==83:r(i,'0x144ac在13版的u16依次为'+series(U(0x144ac,1,E[vv])[0]for vv in vs),'吻合',allv);continue
    if i==82:r(i,'0x17d22和0x17d30各7个u16，分别'+series(U(0x17d22,7))+'及'+series(U(0x17d30,7)));continue
    if i==87:r(i,'键描述符和混合浮点字段俱在，整块的唯一含义未定。','未决');continue
    if i==88:r(i,'658 B网格及6×30 B向量已定位，物理分档轴未定。','未决');continue
    if i==37:r(i,'0x690..0x6a0跨度16B，其中首6B三个u16为'+series(U(0x690,3))+'。原跨度与6B不符。','差异');continue
    if i==39:r(i,'原列全零区0x1c060..0x1d080实含41个非零字节，其中R4有31个。','差异');continue
    if i==30 or i==32:
        curves=[U(512,16),U(544,16)] if i==30 else [U(768,54)[j::2]for j in (0,1)]
        r(i,'两列长度/首末/严格递增='+str([(len(x),x[0],x[-1],all(a<b for a,b in zip(x,x[1:])))for x in curves]));continue
    if i==73:r(i,'0x1a400表变化码位于奇地址，u16小端高字节。0x1ad8e/92=500，0x1af79=125。','差异');continue
    if i==78:r(i,'0x12c40−0xc200='+str(0x12c40-0xc200)+' B。对齐后单独核CNR/3DNR/WNR/YSPR，不能由单一布局断言各段意义。');continue
    if intervals:
        vals=[]
        for lo,hi in intervals:
            if 0<=lo<hi<=len(F) and not (lo<0x18200 and hi>0x18000):
                x=F[lo:hi];vals.append(f'[{lo:#x},{hi:#x}) 长{len(x)} 非零{nz(x)} FF={x.count(255)} 摘要{sha(x)[:8]}')
        if vals:r(i,'。'.join(vals[:3])+'。仅核区间及内容量。')
# 固件校准尾表只输出普通读数和聚合量。
for j in [3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,19,20,21,22,34,35,37,38,40,41,42,43,45,46,47,48,49,50,51,52,53,54]:
    text=M[f'EET-{j:04}']['meaning'];m=re.search(r'0x([0-9a-fA-F]+)-0x([0-9a-fA-F]+)',text);assert m,text[:33]
    lo,hi=[int(z,16) for z in m.groups()];x=F[lo:hi];base=f'[{lo:#x},{hi:#x}) 长{len(x)} 非零{nz(x)} B。';extra='';res='限定'
    if j in [3,7,34,54]:assert not any(x);res='吻合'
    elif j==6:extra='首5组小端四元组，全部704×960。'
    elif j==8:extra='V15非零28 B，V20清零。'
    elif j==10:extra='0x18bfc从0变为20发生于V21→V22，非V24。';res='差异'
    elif j==11:extra='8条32B记录。只有6条具有旧称固定七字尾。第6/7条尾前三字44,9,1及40,11,1。';res='差异'
    elif j==19:extra='0x19700起32个8B组均为617,626,0,0。'
    elif j==21:extra='原文1088 B，实为1072 B。';res='差异'
    elif j==38:extra='四个16B记录需要64 B，第四项的末4 B在原区间外。';res='差异'
    elif j==40:extra='读u32=180需要4 B，原区间只有3 B。';res='差异'
    elif j==41:extra='原列54 B，跨度52 B。第9字为9，原序列多列1个0。';res='差异'
    elif j==42:extra='有符号序列'+series(U(lo,13,F,'h'))
    elif j==46:extra='19个16 B后尚余8 B，原长度304。';res='差异'
    elif j==47:extra='原长度208。0x1e604起5个16 B记录，目标尺寸为源的7/8。';res='差异'
    elif j in (48,49):extra='原长度40 B。5个四元组占40 B，余8 B为零。';res='差异'
    elif j==51:extra='原长199 B。尺寸对含1920×1080、2048×1080。';res='差异'
    elif j==52:extra='原长141 B。';res='差异'
    elif j==53:extra='旧举例7组4 B=28 B，末字节已超出27 B区间。';res='差异'
    else:extra='开头u16='+series(U(lo,min(10,len(x)//2)))
    t(j,base+extra,res,allv if j in [8,10] else src)
for j,off in [(23,0x3e8bf8),(26,0x71bf60),(28,0x4478c8),(62,0x447938)]:t(j,f'@{off:#x} 指针相对F基址偏移='+hx(ptr(off,8 if j==26 else 1)),'限定',app)
assert '#0x1020' in ins(0x10a610,16)
t(24,'0x10a610页偏移0x18000加0x1020得到0x19020。只抽核该条半字读取。原统计481个引用仍未重建。','限定',app+' @0x10a610')
t(27,'0x1c920起两个u16='+series(U(0x1c920,2))+'。无法仅由静态字确定门限含义。','未决')
t(29,'已核0x155d10加0x1e000后读取半字并乘1000。未重计全部地址。','限定',app+' @0x155d10')
t(30,'PB1中指向0x1e000的qword数量='+str(file(27,'postboot1_r').count(struct.pack('<Q',B+0x1e000))),'限定','work/upd_tools/out/v27_plain/07_postboot1_r.bin')
t(55,'R1/R3/R4/R5/R6五区13版分别逐字节相同。','吻合',allv)
t(56,'R2改动（版本、字节数）'+str(deltas['R2'])+'。0x18bfc变化发生在V22而非V24，旧文字与其摘要分组冲突。','差异',allv)
t(57,'六个普通参数窗口与既有归档各差'+series(diff(F[lo:hi],snap['F'][lo:hi])for key,(lo,hi) in area.items() if key.startswith('R'))+' B。','限定',src+' + '+live+'S5M2XF.bin')
t(58,region_detail['R4'],'吻合');t(59,region_detail['R5'],'吻合');t(61,'V22/23的实际文件名均为17_eep_fix.bin。','吻合',allv)
extra=[]
for label,o,stride,n,nw in [('rect',0x18a40,8,5,4),('R2',0x18c20,32,8,16),('grid13',0x19400,32,13,11),('grid8',0x19600,32,8,9),('pairs',0x19700,8,32,4),('R6',0x1e440,16,19,8),('scale',0x1e604,16,5,8),('rect1',0x1e660,8,5,4),('rect2',0x1e6a0,8,5,4)]:
    for j in range(n):
        i=o+j*stride;vals=U(i,nw);extra.append((label,j,hex(i),series(vals)))
        if label=='scale':assert vals[0]*7==vals[4]*8 and vals[1]*7==vals[5]*8
        if label=='pairs':assert vals==(617,626,0,0)
save('尾部结构.csv','type index start u16',extra)
def vm(i,msg,res='限定',s=allv):check('VDSEM',i,msg,res,s,'普通校准版本差分')
versions=[];nr=[];stamps={};ad={n:file(n,'eep_adj')for n in range(21,28)}
for n in vs:
    a=E[n];delta=512 if n<=21 else 0
    for base,size in [(0xc800,4096),(0xd800,4096),(0xeb40,4060),(0xfd60,3500),(0x10d20,3500),(0x11ce2,2240),(0x127a0,140),(0x12ba0,160)]:
        i=base+delta;d=a[i:i+size];nr.append((n,hex(base),hex(i),size,sha(d),diff(d,F[base:base+size])))
    if n<21:continue
    old=E[n-1];stamp=U(0x181e2,2,a);assert stamp[0]==stamp[1]
    stampday=a[0x181e6:0x181e8].hex();stamps[n]=f'V{n}双版本字{stamp[0]:#06x}在0x181e2/4，日月BCD={stampday}在0x181e6/7。0x181e8/9={a[0x181e8:0x181ea].hex()}。'
    vals=[U(o,1,a)[0]for o in (0x5c22,0x5c26,0x5c28,0x5c40,0x5c6e,0x5c7e,0x5c9c,0x5db8,0x619c,0x619e)]
    versions.append((n,hex(stamp[0]),stampday,U(0x181f2,1,a,'I')[0],*vals,sha(a[0x5c00:0x5dc0]),diff(old,a),diff(a[:0xc000],old[:0xc000]),diff(a[0xc000:0xc200],old[0xc000:0xc200]),diff(a[0x181e2:0x181f6],old[0x181e2:0x181f6]),diff(a[0x18200:0x1a000],old[0x18200:0x1a000]),diff(a[0x1a000:0x1b200],old[0x1a000:0x1b200])))
save('七版变化.csv','version stamp day_month build_u32 af5c22 af5c26 af5c28 af5c40 af5c6e af5c7e af5c9c af5db8 field619c field619e af_sha16 total_delta head_delta c000_c200 stamp_delta R2_delta C_delta',versions)
save('降噪区对齐.csv','version anchor27 actual length sha16 differing_bytes_vs_v27',nr)
assert [z[-6] for z in versions]==[44,20378,9,264,8,8,15]
for j,n in [(26,22),(39,23),(63,25),(75,26)]:g(j,stamps[n]+'原记日月偏移多2 B。','差异')
g(107,'七版双版本字均在0x181e2、0x181e4。日月在0x181e6、0x181e7，原偏移均多2。','差异')
vm([39,95],'0x181e2/4双版本字依次'+series(z[1] for z in versions)+'，0x181f2按u32递增，日月BCD取0x181e6/7。','吻合')
vm(16,'六对整区相邻差字节依次20378/9/264/8/8/15。V27含五个C区变化字节。','限定')
vm(33,'V22的0..0xbfff差31字节，0xc000..0xc1ff差138字节。0x18bfc同版0→20。','限定')
vm(34,'V23与22差9字节，均在版本窗口。','吻合');vm(35,'V24与23共264 B差异，0..0xbfff差251 B，D区占186 B。')
vm(36,'V25与26相对前一版均只差8 B，均在版本窗口。','吻合')
vm(37,'V27共15 B差异，0x619c/9e分别40/50→65/75。C区5个变化字节。')
vm(104,'V27 0x619c/9e各增加25，0x1ad8e/92各0→500，0x1af79为125，参数单位未知。','未决')
vm(103,'0x2b00首8个i16='+series(U(0x2b00,8,F,'h'))+'。V23→24的D区变化186 B，无法把变化都归给AF。','未决')
adjfile='work/upd_tools/out/v{21..27}_plain/*_eep_adj.bin'
assert [diff(ad[i],ad[i-1])for i in range(22,28)]==[0,0,1,0,0,0] and ad[23][0x18843]==255 and ad[24][0x18843]==15
for fn,ids in [(vm,[17,38]),(g,[41,47])]:fn(ids,'7版A区仅V23→24有1字节变化，0x18843为255→15。含义未定。','限定',adjfile)
g(7,'V20→21共44 B变化，CNR两个窗口无差异。')
g(8,'V21的0xda00与V22的0xd800起4096 B相同，摘要'+sha(F[0xd800:0xe800]),'吻合')
g(9,'V21的0xe91e与V22的0xe71e同为128，仅核标量。')
g([11,15,54],'普通CNR 0xca00→0xc800，V-Log 0xda00→0xd800。0x14b94起A块仍原址，平移仅适用局部。')
g(94,'0x14b94..0x17aff在V21与V22同址不变，不能把尾区一律平移512 B。','差异')
g(28,'169 B=0..0xbfff差31 B加0xc000..0xc1ff差138 B。用途未定。','限定')
g(29,'V23整区差9 B，均位于[0x181e2,0x181f6)。','吻合')
g([30,46,72,86],'V22..27 CNR两个4096 B及R2Y 0x12c40..0x14b94逐版相同。仅核校准窗口。')
g([56,76],'整区仅8个字节发生变化，全部在[0x181e2,0x181f6)。','吻合')
g(87,'V27头部差2 B，但尾13 B中至少5 B位于0x1ad8e/92与0x1af79，版本窗口差7 B。','差异')
afmsg='0x5c26/40/7e及0x5db8，V21..23为0/800/800/0，V24..27为800/1800/1800/100。'
g([10,23,37,44,61,78,97],afmsg+'仅确认模板值。');vm(64,afmsg+'实际影响未证。')
vm(102,afmsg+'旧值0的运行语义未证。','未决')
vm(89,'0x5c00..0x5dc0两态摘要182a16e9、40ddfb8b，仅V24变化。','吻合')
vm(65,'V24起0x5c22/28/6e/9c='+series(U(o)[0]for o in (0x5c22,0x5c28,0x5c6e,0x5c9c))+'，未证具体用途。')
g(45,'V24起0x5c28由0x5f5f变0x3232。0x619c/9e为0/0→40/50→65/75，含义未知。')
vm(88,'V21到22的CNR有512 B偏移，而0x14b94起A块同址不变。')
match=sum(x[-1]==0 for x in nr);freeze=f'13版×8个明示窗口共104个比较，V21及以前加512 B后与V27一致{match}个。'
vm(82,freeze);g(106,freeze)
def positions(n):
    return [o for o in range(0x13140 if n==21 else 0x12f40,0x13600 if n==21 else 0x13490,2) if U(o,1,E[n])[0] in {768,1536,2048,2304,2816} and U(o+2,2,E[n])==(20,64)]
oldpos,newpos=positions(21),positions(22);assert len(oldpos)==len(newpos)==35
rr=[]
for i,(l,m)in enumerate(zip(oldpos,newpos)):
    v0=U(l,15,E[21]);v1=U(m,17,E[22]);rr.append((i,hex(l),hex(m),v0[0],v1[0],v0[8],v1[8],v1[9],int(v0[:9]==v1[:9])))
save('R2Y记录.csv','index file21 file22 key21 key22 V1_21 V1_22 V2_22 same_prefix9',rr)
rtxt='按5键和常量20/64扫描两个对应窗口，各有35个匹配头，30个相邻间隔由30变34 B。中间另有表，不能直接当连续41项。'
g([16,96],rtxt);vm([32,87],rtxt)
g(17,'前5项V1为'+series(x[5] for x in rr[:5])+'，V2为'+series(x[7]for x in rr[:5])+'。仅适用首组。')
g(18,'V21在0x135c8处的30 B向量于V22命中数='+str(E[22].count(E[21][0x135c8:0x135e6]))+'。无法仅据值证明字段继承。','未决')
for dst,tab in [('rid.csv',master),('version.csv',vers)]:
    save(dst,head,sorted(tab.values()));assert len(load(O/dst))==len(tab) and all(all(row) and row[2] in ('吻合','差异','未决','限定') for row in tab.values());print(dst,len(tab),Counter(row[2]for row in tab.values()),Counter(k.split('-')[0]for k in tab))
assert all(z[0]in master for z in tgt)
for f in O.glob('*.csv'):
    assert not re.search(r'[\da-fA-F]{32}|(?:\d{1,3}\.){3}\d{1,3}|/Users/|\ufffd',f.read_text())
print('PASS',match,len(tgt))
