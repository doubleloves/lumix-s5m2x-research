from core import *
from clips import S
src=APP+' @0x149fc0/0x141050/0x141000'
pool=0x14dfa0
names=[title(pool+8*i) for i in range(1358)]
assert names==[m[0].decode() for m in re.finditer(rb'RCP_MODE_[^\0]+',A[0x11f7dd8:0x120957a])]
def slot(pc):
    ins=dis(A,pc,8);assert [r[2] for r in ins]==['adrp','ldr']
    return sum(int(m.group(1),0) for r in ins for m in re.finditer(r'#(0x[\da-f]+|\d+)',r[-1]))
def entry(base,table,num):return base+4*unpack(A,table+2*num,'h')[0]
data={};full=[];counts=[]
for sec,(n,table,base) in enumerate([(578,0x116bc00,0x141084),(576,0x116c084,0x1410b8),(186,0x116c504,0x1410ec),(148,0x116c678,0x14111c)]):
    ok=0
    for pos in range(n):
        id_=sec*4096+pos+1;dp=entry(base,table,pos);np=entry(0x149ff4,0x116d524,id_-1)
        if code(A,dp+8,4)!='bl #0x141000' and code(A,dp+8,4)!='b #0x141000':continue
        assert code(A,np+8,4).strip()=='ret'
        ix,rem=divmod(slot(np)-pool,8);assert rem==0 and 0<=ix<1358
        fo=u(A,slot(dp),8)-BASE;pa,pb,pc=[v-BASE for v in unpack(A,fo,'3Q')]
        a,b,c=unpack(A,pa,'4I'),unpack(A,pb,'4I'),unpack(A,pc,'24I');ok+=1
        data[id_]=ix,fo,a,b,c;full.append((hex(id_),ix,hex(fo),hex(pa),hex(pb),hex(pc),*a,*b,*c))
    counts.append(ok)
assert counts==[545,479,186,148] and len({x[0] for x in data.values()})==1358
with (ROOT/'work/hiddenfeat/rcp_table.tsv').open() as f:
    tsv=list(csv.reader(f,delimiter='\t'))[1:]
    assert len(tsv)==len(data)
    for mid,nm,desc,a,b,c in tsv:
        assert data[int(mid,0)]==(names.index(nm),int(desc,0)-BASE,*(tuple(int(q,16) for q in v.split()) for v in [a,b]),tuple(map(int,c.split())))
save('编码1358.csv','id index desc_file A_file B_file C_file '+' '.join(f'{f}{i}' for f,n in [('A',4),('B',4),('C',24)] for i in range(n)),full)
def note(ids,detail,state='吻合'):group(ids,'双分派解码和32参数交叉',state,detail,src)
def v(i,detail,state='吻合'):note(name('VID2',i),detail,state)
abc=list(data.values());aa=[x[2] for x in abc];bb=[x[3] for x in abc];cc=[x[4] for x in abc]
matches=Counter(n.split('_')[2] for n in names);geo=[(int(m[1]),int(m[2]))==c[1:3] for ix,_,_,_,c in abc if (m:=re.search(r'(\d+)x(\d+)',names[ix]))]
assert len(geo)==1356 and all(geo)
note('VID-0001 VID2-0001 MF4-0022 VID-0009 VID-0010','串池0x11f7dd8..0x120957a 共1358项，首尾AVC 1080/ProRes 3328，池长0x117a2。')
note('VID-0002 VID2-0002 MF4-0023 DEEP-05-0023',f'1358个u64逐条命中，MP4/MOV/AVC={matches["MP4"]}/{matches["MOV"]}/{matches["AVC"]}。')
note('VID-0003 VID2-0003','0x14e038−0x14dfa0=19×8，余1339项为同数组后缀。')
note('VID-0004 VID2-0004 VID-0005 VID2-0005 VID-0006 VID2-0006','名分派按id−1索引0x116d524，范围1..0x3094，基址0x149ff4加4×有符号半字，1358个有效参数ID均命中名字。')
note('VID-0007 VID2-0007 VID-0008',f'回退/表指针两槽={u(A,0x150a10,8):#x}/{u(A,0x150a18,8):#x}，后者减基址得0x116d524。','限定')
note('VID-0011 VID2-0008 MF4-0024',f'参数四段有效数{counts}，合计1358。与旧TSV比对全部名字、ID、描述指针和43456个u32均相同。')
for i,(s,n) in enumerate(zip(counts,[578,576,186,148])):note(f'VID-{i+12:04} VID2-{i+9:04}',f'第{i+1}段，{n}个候选槽中{s}个命中三指针描述记录。')
note('VID-0017 VID-0018 VID2-0013 VID2-0014 VID2-0028','0x141000仅取 +0/8/16 三指针，复制16+16+96 B，1358组均解为4+4+24个u32。')
adj=sum(y[1]-x[1]==24 for x,y in zip(abc,abc[1:]));assert adj==1190
note('VID-0019 VID2-0015','0x141000仅读3个指针。1190对相邻ID的描述地址相差24 B，后24 B常为下一条。不能一律按每条48 B双制式。','差异')
note('VID-0020 VID2-0016','0x3003三指针文件偏移为 '+','.join(hex(x-BASE) for x in unpack(A,0x12f51d0,'3Q'))+'。仅此三指针得到物化函数支持。','限定')
v(17,'四段有效545/479/186/148，末段含0x3094，全1358个可解。','差异')
v(18,'A全四字非零4076，其中3052为MiB倍数，排除A1才是3052/3072。','差异')
v(19,'0x1024 A='+str(data[0x1024][2]));v(20,'A全零共'+str(aa.count((0,0,0,0)))+'档，旧147只含部分。','差异')
v(21,'A1='+str(dict(Counter(x[1] for x in aa))),'限定')
assert all(i>>12==z[3][0] for i,z in data.items())
v(22,'1358个B0均等于ID高4位，未确定其他字段语义。','限定');v(23,'B0按段计数545/479/186/148，末段多1。','差异')
v(24,'B1档位分布'+str(dict(Counter(x[1] for x in bb)))+'，枚举集一致。','限定')
for i in (26,41):v(i,'B2=C12×1000有582项，另400项C12非零但不满足等式，376项C12为零。','差异' if i==26 else '限定')
v(27,'B3为零701项，原700。','差异');v(29,'C0取值分布'+str(dict(Counter(x[0] for x in cc))),'限定')
note('VID-0021 VID-0022','名字可解析几何1356条，宽和高全部等于C1/C2，1920×1080且C3=14有71条。')
for i in (30,31):v(i,'含数字宽高的1356/1356项匹配C1/2，原分母1355。','差异')
for i,j in [(32,3),(33,4),(34,5),(35,6),(36,7),(37,8),(39,10),(43,14),(44,15),(47,17)]:
    v(i,f'C{j}的值与出现次数='+str(dict(sorted(Counter(x[j] for x in cc).items())))+'。不据数值确认语义。','差异' if i in (33,43,44) else '限定')
v(38,'C9=1共23条，21条名字含CABAC。另有362条含CABAC但C9=0，不能推定该位等价熵编码。','差异')
v(42,'C13非零52档，26档×3=2WH，26档=WH。')
note('VID-0030','RAW 52档非零，只有26档为WH×2/3，其余26档为WH。','差异')
v(45,'单核949/949满足C16=ceil(H/16)，原656为选定子集。','限定')
assert sum(c[15]==2 and c[16]==c[2]//32 for c in cc)==149
assert sum(c[15]==2 and c[18]==(c[2]+31)//32 for c in cc)==250
v(46,'全347个双核中149个C16=floor(H/32)。原115/158限HEVC子集。','限定')
v(48,'全347个双核中250个C18=ceil(H/32)，其余97个不同。150/158不能用于全域。','限定')
assert all(c[19]*16==c[1]*c[16] for c in cc if c[15]>1) and all(c[16]==(c[2]+15)//16 for c in cc if c[15]==1)
note('VID-0029 VID2-0049','409个多核项C19=W×C16/16，含4K=16080、6K=46128。单核不可套用。')
v(50,'C20、C21各62项非零，value正确，meaning仍称76项。','差异')
v(51,'C22=35和C23=24000同现4项，其余为零。','限定')
for j,mid in enumerate([1,0x1001,0x1024,0x1136,0x1002,0x3003,0x3007,0x220,0x58]):
    ix,fo,a,b,c=data[mid];desc=f'{mid:#x} @{fo:#x} B1={b[1]} C={c}'
    v(52+j,desc+('。C11与C12×1000相差−333147 bps。' if mid==0x3003 else ''),'差异' if mid==0x3003 else '吻合')
    if mid in [0x1001,0x1024,0x1136,0x3003,0x3007,0x220]:note(name('VID',36+[0x1001,0x1024,0x1136,0x3003,0x3007,0x220].index(mid)),desc)
for ids,col in [('VID-0024 VID2-0040',11),('VID-0025',12)]:note(ids,','.join(f'{i:#x}:C{col}={data[i][4][col]}' for i in (0x1001,0x1024,0x3003,0x3007)))
for j,(mid,bad) in enumerate(zip([0x44,0xa7,0x1026],[349,829,3077])):
    rid=name('DEEP-05',24+j);ix,fo,a,b,c=data[mid];assert master[rid]['register']==names[ix]
    detail=f'id={mid:#x} 名表零基索引={ix} 槽@{pool+8*ix:#x}。原{bad}'+('越界' if bad>=1358 else '对应另一项')+f'。C1/2/6/8={c[1]}/{c[2]}/{c[6]}/{c[8]}，C11={c[11]}。'
    add(rid,'按ID和名称双向查槽、文件交叉','差异',detail,src+' + '+S[j]);add(name('MF4',29+j),'RCP分派与样片交叉','限定',detail.split('原')[0]+'只证名称和索引。样片无法绑定运行ID。',src+' + '+S[j])
note('VID-0033 VID2-0061 MED-0034',f'0x151388槽={u(A,0x151388,8):#x}，区间内同值共{A[0x150bd0:0x151b20].count(struct.pack("<Q",0x1150ce178))}个，5×0x1268={5*0x1268:#x}。')
ctl=code(A,0x151270,0x118)
assert 'ccmp w3, #1, #4, hi b.eq' in ctl and 'umulh x1, x1, x2' in ctl and ctl.count('lsr x1, x1, #2')==2
magic=0x28f5c28f5c28f5c3;assert 25*magic-4*2**64==11
def enabled(i,b,c):return i<=8191 and c[10]==1 and i not in (88,89,120,121,135,136) and b[1]!=1
def estimate(c,b,k):
    x=c[15]*96000000*k;v=((x>>2)*magic)>>66;assert v==x//100
    avg=min(c[11],v&0xffffffff);return avg,(avg*b[2]//c[11])&0xffffffff if c[11] else 0
budget=[]
for i,(ix,fo,a,b,c) in data.items():
    yes=enabled(i,b,c);budget.append((hex(i),c[10],b[1],int(yes),*([item for k in [50,100,400] for item in estimate(c,b,k)] if yes else ['']*6)))
save('预算门限.csv','id C10 B1 enabled avg50 max50 avg100 max100 avg400 max400',budget)
def ctrl(ids,text,res='吻合'):group(ids,'条件比较还原、整数定点复算',res,text,APP+' @0x151270..0x151384')
ctrl('VID-0032','键在ctx+0，读取的RCP ID在+4，传给0x141050两次。原记用+4匹配查找键有误。','差异')
ctrl('VID-0034 VID2-0062 VID2-0063 VID2-0064 VID2-0065 VID2-0074 VID2-0081','0x151270按键查5槽，步0x1268，+4为ID，物化至+0x11d0与栈。参数偏移0x14/18/48/4c/5c对应B1/B2/C10/C11/C15。','限定')
ctrl('VID-0035 VID2-0078 VID2-0079','定点常数=ceil(4×2^64/25)，乘高再计两次右移2，净除100。预算50、C15=2时为96000000，除400会得24000000。','差异')
ctrl('VID2-0076',f'二次ccmp的NZCV=4置Z，b.eq跳过。要求ID≤8191且不在6项排除集、C10=1、B1≠1，满足{sum(x[3] for x in budget)}/1358。','差异')
ctrl('VID2-0077','0x5b8d800=96000000，与C15先做32位乘，再乘预算。')
ctrl('VID2-0080','平均预算按B2/C11换算，0x1024预算50时 96000000×200000000/192000000=100000000。')
ctrl('VID2-0082','0x1024预算100即达192M/200M。400也满足，过大预算需考虑取低32位。','限定')
