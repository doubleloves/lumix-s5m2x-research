"""离线检查旧专题的独立参数与证据。默认核验，--emit 仅建立本目录尚未生成的CSV。"""
from pathlib import Path
from collections import Counter
import csv, re, struct, io, sys, hashlib
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[3]
SRC=ROOT/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
APP=ROOT/'work/compress_pr_app.bin'
APPBASE=0x11ca36000
A=APP.read_bytes()
E=(ROOT/'analysis/comps/18_eep_fix.bin').read_bytes()
B=(ROOT/'analysis/comps/07_postboot1_r.bin').read_bytes()
P=(ROOT/'work/upd_tools/out/v27_plain/14_postboot5_r_2.bin').read_bytes()
assert hashlib.sha256(A).hexdigest().startswith('75a4946f2b762f0b')
assert __debug__ and sys.argv[1:] in ([],['--emit'])
cs=Cs(CS_ARCH_ARM64,CS_MODE_ARM)
def read(p):
    with p.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def hexn(n):return f'0x{n:X}'
def U(b,o,t='I'):return struct.unpack_from('<'+t,b,o)
def Q(b,o):return U(b,o,'Q')[0]
def S(b,o):return b[o:b.index(0,o)].decode('ascii')
def dis(o,size=4,b=A):return [(i.address,i.mnemonic,i.op_str) for i in cs.disasm(b[o:o+size],o)]
def text(o,b=A):
    h=dis(o,b=b)
    return ' '.join(h[0][1:]) if h else '不可单独解码'
def calls(o,n):return [(pos,int(t[1:],16)) for pos,m,t in dis(o,n) if m=='bl' and t.startswith('#0x')]
def out(name,cols,rows):
    rows=list(rows)
    hdr=cols.split()
    assert rows and all(len(r)==len(hdr) and all(str(v).strip() for v in r) for r in rows), name
    f=io.StringIO();w=csv.writer(f,lineterminator='\n');w.writerow(hdr);w.writerows(rows)
    body=f.getvalue();assert not re.search(r'[a-fA-F0-9]{32}|https?://|/Users/|--apply|(?:\d+\.){3}\d+',body)
    raw=body.encode('utf-8-sig');p=OUT/name
    if sys.argv[1:] and not p.exists():
        with p.open('xb') as dst:dst.write(raw)
    assert p.read_bytes()==raw,name
    print(name,len(rows))
covered={r['rid'] for p in OUT.parent.glob('0[1-8]_*/rid.csv') for r in read(p)}
M={r['rid']:r for r in read(SRC) if r['rid'] not in covered and (r['rid'].startswith(('AF','LENS-','AWB2-')) or (r['rid'].startswith('MED2-') and r['stage']=='VdOut 格式表'))}
assert len(M)==681,len(M)
def family(f):return [(int(k.split('-')[1]),r) for k,r in sorted(M.items()) if k.startswith(f+'-')]
report={};targets={}
def note(k,what,decision,detail,source,offs='',module='app'):
    assert k in M,k
    report[k]=(k,what,decision,detail,source)
    for off in offs.split():
        pos=int(off,16);assert pos%4==0 and 0<pos<len(A if module=='app' else B)
        targets.setdefault((module,pos),(k,module,hexn(pos),what))
def group(g,n,q,detail,off='',source='',what='',module='app'):
    k=f'{g}-{n:04}'
    if k not in M and g=='AFTLV':return
    note(k,what or M[k]['stage'],q,detail,source or ('V27 '+module+' 文件 '+off if off else '443 第119章'),off,module)

# VdOut 基址取自读取者的指针槽，核对原生S5表与主表的三方一致性。
vd=Q(A,0x97eda0)-APPBASE
assert vd==0x20bb280
fields={0:('97E278','按plan加14的u32键匹配，最多24项'),4:('97E29C','32位分支值，等于1时选特殊配置，原生24项均0'),8:('无','在本函数中未见读取，原生仅索引9为1'),12:('97E2BC','第一组宽，组内位置0'),16:('97E2CC','第一组字段2，与高度低位同时检偶'),20:('97E2C4','第一组字段1，与第二组24原生逐行相等'),24:('97E298','第一组高，组内位置3'),28:('97E294','第二组字段0，和24相邻存放'),32:('97E2AC','第二组字段2，存在偶数校验'),36:('97E2A4','第二组水平起点候选，随裁剪描述符转交'),40:('97E2B4','第二组字段3，随几何族变化，存在偶数校验')}
W=[r for r in read(ROOT/'work/machinemap/vdout_compare.csv') if r['model']=='S5']
assert len(W)==24
vdrows=[]
for n,r in family('MED2'):
    m=re.fullmatch(r'VdOut\[(\d+)\]\+([\da-fA-F]+)',r['register']);i=int(m[1]);j=int(m[2],16)
    p=vd+i*44+j;val=U(A,p)[0];assert int(W[i][f'+{j:02x}'],16)==val==int(r['value'],16)
    readat,reason=fields[j];width=32 if j<=4 else 0 if j==8 else 16
    if width:
        instr=text(int(readat,16));assert instr.startswith('ldrh ' if width==16 else 'ldr ')
    row=(r['rid'],i,hexn(j),hexn(p),val,hexn(val),width,'0x'+readat if width else '未见',reason)
    vdrows.append(row)
    note(r['rid'],'VdOut表值与读取宽度','吻合' if width else '限定',f'索引{i} 加{hexn(j)}，原生u32={val}。'+(f'读低{width}位。' if width else '')+reason,'app '+hexn(p)+'，0x97E190.c 第142–158及529–551行','97E190')
out('显示读取.csv','rid 索引 行内偏移 文件偏移 原值 原值hex 该消费者读取位数 读取点 解释',vdrows)

# 独立重解历史AF Info与外置模式描述表，只输出聚合，不复制帧内容。
samples=[]
for root in ('work/pdaf_verify','work/rmread'):
    for p in sorted((ROOT/root).rglob('*')):
        if not p.is_file() or p.stat().st_size!=4936:continue
        data=p.read_bytes()
        if U(data,0,'II')!=(0x1000011,4):continue
        pos=0;fields1=[]
        for i in range(13):
            tag,size=U(data,pos,'II');assert tag==0x1000011+i
            fields1.append((pos,tag,data[pos+8:pos+8+size]));pos+=8+size
        assert pos==4936;samples.append(fields1)
assert len(samples)==146
tlv=[]
assert U(P,0xb4228)[0]==0x1000010
for i in range(13):
    a=0xb4240+i*24;tag,typ,kind,size,count,ptr=U(P,a,'IIHHIQ');hdr,actual,payload=samples[0][i];assert tag==actual
    v=[r[i][2] for r in samples];assert all(r[i][0]==hdr and len(r[i][2])==len(payload) for r in samples)
    tlv.append((i,hexn(tag),hexn(hdr),hexn(hdr+8),len(payload),sum(any(b) for b in v),len(set(v)),hexn(a),typ,kind,size,count,'非空' if ptr else '空'))
out('AF汇总.csv','序号 标签 头偏移 载荷起点 长度 非全零份数 不同载荷数 模式表偏移 类型 kind size count 引用',tlv)
status=Counter(U(r[0][2],0)[0] for r in samples)
assert status=={0:96,65534:24,65535:26}
assert all((U(r[0][2],0)[0]==0)==(U(r[1][2],0)[0]==1) and not any(r[1][2][8:]) for r in samples)
faces=[r[2][2] for r in samples];assert Counter(U(b,4,'H')[0] for b in faces)=={3:129,0:17}
assert all(U(b,0,'HH')==(1000,1000) and U(b,16,'H')[0]==15 and not any(b[18:]) for b in faces)
assert all(not any(r[3][2]) and not any(r[10][2]) and U(r[6][2],0,'HH')==(1000,1000) for r in samples)
for g,n in [('AFLENS',11),('AF',8),('AF4',306)]:group(g,n,'吻合','146份均为13组8 B头和4832 B载荷，共4936 B。PDAFFrame的3120 B全为零，仅代表本批导出值',source='AF汇总.csv与93-af-tlv')
for n,detail in enumerate(['头B4228，成员B4240起每24B。size与count未直接给字节数','12项指针属于显示注册对象，非人脸坐标','1B项指针对应另一注册节点','注册节点12和1B相隔24B','跨版本冻结未由本轮V27抽核重证','标签12缓存须分离静态声明和活动值','1C载荷为2字节，静态缓存与导出实值分开','1D载荷为2字节，静态缓存与导出实值分开','18载荷为2字节，帧间确见变化','头宽高1000，状态3和0各129和17份，未见正人脸样本','332B尾部146份全零，不能推断有效记录布局','双1000共头，64B与350B长度分别统计','状态0与显示头1精确共现96次，另50份未置','3120=4+779×4，全零不等于内部无相位数据','成员首项B4240，13项后末边界B4378','加14是64位引用高字，非独立启用标志','本批按标签和长度匹配，函数命名不能由空载荷反推','146份精确闭合，但生产序列化函数仍未定位'],42):group('AFTLV',n,'未决' if n in (46,58,59) else '限定',detail,source='146份历史帧，AF汇总.csv与93-af-tlv')
for n,detail in enumerate(['头504与载荷50C，长度350B','宽u16恒1000','高u16恒1000','加4值3或0，不能当作人数','加6至C为四个半字哨兵','加E为0','加10恒15，业务语义未知','加12起332B全部为0','350也等于7×50，仅有总长和空样本，无法唯一解出记录步长','两个载荷均从1000×1000开始，后续长度不同','正确成员起点B4240。AFFace项在B4270且指针为空，上一项的指针不指向人脸载荷','全量返回中存在该字段，单项接口语义未独立证明'],12):group('AFLENS',n,'差异' if n==22 else '未决' if n in (18,20) else '限定' if n in (15,21,23) else '吻合',detail,source='AF汇总.csv与93-af-tlv第18–25行')

# 对镜头读取函数仅保留数据字段及使用点，不导出控制帧和设备操作。
lens=[]
for n,r in family('LENS'):
    if not 46<=n<=68:continue
    start=int(r['register'],16);desc=r['meaning'];name=desc.split('：')[0];expected=int(re.search(r'数据 ID (0x[0-9A-F]+)',desc)[1],16)
    nameoff=int(re.search(r'assert (0x[0-9A-F]+)',desc)[1],16);assert name in S(A,nameoff)
    pc=None;arg={};anchor={};dest=''
    for pos,m,t in dis(start,0x100):
        if m=='bl' and t=='#0x7a32f0':pc=pos;break
        if m=='adrp':reg,addr=t.split(', #');anchor[reg]=int(addr,16)
        if m=='mov' and t.startswith('w0, #'):arg[0]=int(t.split('#')[1],0)
        if m=='ldp' and t.startswith('w2, w3,'):
            arg[2]=int(t.split('#')[1][:-1],0);arg[3]=arg[2]+4
        if m=='ldr' and t[:3] in ('w2,','w3,'):arg[int(t[1])]=int(t.split('#')[1][:-1],0) if '#' in t else 0
        if m=='ldr' and t.startswith('x4,'):
            base=t.split('[')[1].split(',')[0];v=int(t.split('#')[1][:-1],0)
            dest='管理器字段+0x90' if n==57 else hexn(Q(A,anchor[base]+v))
    assert pc and expected==arg[0] and arg[2]+4==arg[3],(r['rid'],arg)
    assert n==57 or dest=='0x110AAC080',(n,dest)
    offsets=re.search(r'cmd/len \+?(0x[0-9A-F]+)/\+?(0x[0-9A-F]+)',desc)
    assert offsets and int(offsets[1],16)==arg[2] and int(offsets[2],16)==arg[3],r['rid']
    lens.append((r['rid'],name,hexn(start),hexn(pc),hexn(expected),hexn(arg[2]),hexn(arg[3]),dest))
    group('LENS',n,'差异' if n==57 else '吻合',f'{name} 数据ID {hexn(expected)}，对象内两字段{hexn(arg[2])}与{hexn(arg[3])}。'+('实际目的取管理器加90的指针，检查对象与目的分开' if n==57 else '共享输出。运行期镜头能力值未知'),hexn(start),'镜头字段.csv，app '+hexn(pc),'镜头能力记录')
out('镜头字段.csv','rid 数据名 入口 文件调用点 数据ID 字段1偏移 长度字段偏移 输出',lens)

curve=[]
for i in range(27):
    K,m,p1,p2=U(A,0x1cb8398+i*24,'IIQQ');off=0x300+4*i;u,v=U(E,off,'HH');assert p1==0x10f870000+off and p2==p1+2
    assert (65536000000+K//2)//K==m and (65536000000+m//2)//m==K
    curve.append((i,K,m,u,v,u-v,hexn(off),hexn(0x1cb8398+i*24)))
assert all(x[3]<y[3] and x[4]<y[4] for x,y in zip(curve,curve[1:]))
assert [(x[1],y[1]) for x,y in zip(curve,curve[1:]) if x[5]*y[5]<0]==[(3000,3200),(4500,5000)]
out('白平衡节点.csv','序号 Kelvin miredQ16 A B A减B eep偏移 描述符偏移',curve)
assert set(t for _,t in calls(0x434fe0,0xc4))=={0x434f20,0x4ce910}
assert [x for _,x in calls(0x435440,0x30)]==[0x435240,0x4353a0]
assert Q(A,0x77a9c0)==0x116d2a790 and Q(A,0x7a33b8)==0x10fa55e00
assert Q(A,0x38ab50)==0x10f870000 and U(E,0x5c20,'11h')==(48,800,20,800,12850,2000,25620,80,-60,1389,80)
assert U(A,0x1500ce0,'6I')==(4,0,0,6,5,4)
mode=[U(A,0x1500dc0+j*20,'5I') for j in range(7)];assert [r[0] for r in mode]==list(range(7))
out('PD模式.csv','索引 加4 加8 加C 加10',mode)
assert U(A,0x2248ce0+48)[0]==8 and U(E,0xad72,'HH')==(5,86)
assert B[:4]==b'LOAD';bases=U(B,8,'6Q');assert bases[0]-bases[2]==0x26eab0
assert Q(B,0x1a9d18)==bases[4]+0x3e8b18 and S(B,0x3e8b18).rstrip()=='ucFlickerRd'
assert Q(B,0x1a8788)==0x12131b988
for i in (6,7):
    x,y,z=U(B,0x3621d0+24*(i-2),'QQQ');assert i==x and z==0 and S(B,y-bases[4]).startswith('FLICKER FREQ')
assert Q(A,0x587fc0)==0x115d96bc0
assert all(0<=x-APPBASE<len(A) for x in U(A,0x21deef0,'36Q') if x)

# 人工语义交叉。每项写出本次核准的范围，不把控制帧或镜头私有数据作为产物。
def batch(g,raw):
    for line in raw.strip().splitlines():
        nums,state,off,detail=line.split('|');mod='pb1' if off.startswith('pb:') else 'app';off=off.removeprefix('pb:')
        for n in map(int,nums.split(',')):
            if f'{g}-{n:04}' in M:group(g,n,state,detail,off,module=mod)
batch('AWB2','''
3|差异|434FE0 4CE910|三个分支实际均调4CE910，边界外返回端点。旧称4CEA10并线性外插不成立
4|吻合|435240|B单调递增，区间内取描述符加4的Q16 mired。两端钳位1800及11500K对应倒数
5|吻合|4353A0|27项按65536000000除以mired并就近取整，全部恢复原Kelvin
6|吻合|435440|先按B查mired，再转K，最后加50经整除100并乘100
7|限定|4356B0|参考曲线与实际A的残差参与偏色，固定缩放系数仍依运行参数
8|限定|435AC0 4CEA10|端点1712与2112相差400。两路分别取参数0和2、1和3。负输出另钳至0
9|限定|4406A0|两维temp经后续缩放和限幅生成三增益，不能将坐标直接当寄存器增益
10|限定|43C7D0 435960|色温偏色与增益共用temp。调用关系见43C838，最终活动值未采
11|限定|43C7D0|日志区分temp、gain及Kelvin。不能从格式串反推颜色通道物理比例
13|限定|4356B0|A减B在3000至3200K以及4500至5000K两次变号，交叉不足以独自判定色彩物理量
31|限定|43CC20|白平衡控制入口，函数名引用范围不能当作全部算法边界
32|限定|43B6C0|转换层内存在temp和白平衡参数流，名字指针槽不能当作处理函数入口
40|限定|E892D0|镜像加48和4C参与增益提交，WBGA控制与后续CC矩阵分段
41|吻合|587B00|同一32位容器以两个16位分量准备，通道顺序仍依生产者
42|限定|EC6EF0|整包提交和单段调度入口分开。静态36段不能表示每帧36段均运行
43|吻合|EC7580|21DEEF0起36个u64，第7号解析到E892D0，指针不直接表示增益值
44|限定|EC7580|按索引取8B指针再间接转交，只有非空项可调用
45|吻合|587B00|文件587FC0指针槽为0x115D96BC0，只证明全局对象来源
46|限定|587B00|输入参数子对象与最终32位镜像之间有重排，快照不能补出运行增益
47|未决|43B6C0 587B00|两端可定位，缺同一代参数对象从AWB输出到R2Y镜像的唯一关系
50,51,52,53|吻合|pb:1040|LOAD头六个u64将代码与资源分开。p0减p2为0x26EAB0，资源字符串按p4加文件偏移解析
54|未决|pb:1040|入口区与本地函数分开。外部符号绑定依运行映射，未从字符串补名
55|吻合|pb:1A9D70|目录起点3621D0，项宽24B。编号6和7分别从362230和362248开始，指针在记录加8
56,57|差异|pb:1A9D70|资源35FA40和35FA58的文本长度分别23和24字节，另需NUL。362238和362250是指针槽
58,59|吻合|pb:1A9714|名称表索引19的指针槽1A9D18落在资源3E8B18，字段名末尾另带两个制表符
60|限定|pb:1A9714|取状态加5B后与FF比较，导出码BB9。条件表示非FF，与原字节非零不同
61|差异|pb:1A82C0|1A82D0为字段存储点。入口还要回看前面取基址和归一条件，不能把12B尾段当完整函数
62|限定|pb:1A9D70|状态对象初值和单字段赋值有时序差，初始化无法证明防闪烁已激活
63|未决|pb:1A9714|仅有状态与文案。未找到可将频率读数换算成曝光量化周期的确定链路
64|限定|4FDCD0|DriveInfo打印路径只能证明可输出eFlicker，不能证明50或60Hz判决
65|限定|pb:1A9714|相邻文案位于自检消息目录。未确认上报事件和算法源
66,67|限定|pb:1040|代码和资源解释应依据LOAD映像界限。文件尾填充不属于自证有效区
70,71|限定|434FE0|文件偏移和字符串归属可复查。负检索不证明动态功能不存在
''')
batch('AFLENS','''
1,2,3,4,6|吻合|38AA80|5C22为800，消费者38AA80在38AABC及38AAFC两次读取。与5C26同值而消费者不同
5|差异|38AA80 356AC0|6F0不等于2时直接返回1。仅等于2且状态C0为空才取AF上下文726，否则取帧槽6278
7,8|吻合|374450|5C26是默认光圈限值，独立于5C22。静态800，历史活值1800
9,10|限定|38AA80|相同指令位移不能绑定EEP。已核两处5C22消费均满足EEP基址加4000
24|吻合|1005370|表第12个零基索引对应端口8
25,26|限定|7486B0 749230|按长度解析应答，存在性判据与后续镜头能力记录分开
27,28,29,30|限定|374450|镜头信息指针和AF上下文为不同对象。加28为有符号光圈编码，2A与2C另有边界判定
31|差异|374450|37453C取AF全局加720。原文将基址记作lens_info，读取对象错误
32|限定|382C70|加68与6A来自第一实参。函数局部未能证明该对象恒为lens_info
33|差异|382CF0 389390|D0由第一参数取32位。389390的直接调用传状态对象，不能一律标为镜头结构
34,37|限定|7A32F0|21项vRead加2项OIS，数据编号在函数内，长度取对象字段。参见镜头字段表
35|未决|749230 7A32F0|ID入口与能力读取入口分开，未证实按ID索引的连续镜头能力表
36|限定|374450|EEP镜头控制邻域属于静态默认值，不能推断具体镜头状态
''')
batch('LENS','''
1|吻合|1005370|逻辑编号12通过32位通道数组映射为8
2|限定|7486B0|限定历史两字节返回场景。通用路径另有四字节数据长度
3,4,5,6|限定|7486B0 748540 748870 749230|读取、传输与状态判断属于不同函数层次，成功返回值不能互换
7,8,9,10,11|限定|749230|镜头存在性检查包含分支和响应条件，未据此推定运行中的镜头身份
12|未决|748350|历史样例只能说明该类帧出现过，未在对应初始化分支确认固定值
13,14|吻合|7A32F0|7A33B8指向请求表。按0x28字节步长匹配数据ID，FFFF为结束标识
15,16,17|限定|7A27C0 77A9A0|请求字段分开传递，77A9C0指向0x116D2A790。后续消费者仍未完全绑定
18,19,20|限定|7A7FF0|管理器字面量0x116D2F6F0，Av取其加10指针。未与所有状态下的lens_info恒等绑定
21,22,23,24,25,26,27,28|限定|374450|光圈路径从相机对象加3070取指针。另一条使用AF全局加720，不能混合解释
29|差异|382CF0|当前D0字段按32位加载，来源为传入状态记录。旧称镜头结构s16不成立
30,31,32,33,34,35,36,37,38,39,40,41,42,43|限定|7A32F0|以镜头字段表逐项交叉。偏移相同还须核对具体子对象，运行期命令值未从常量推定
44,45|限定|7A32F0|静态函数指针与请求队列表分开，表容量不表示在线支持种类
69|差异|7A8C00|22项使用公共缓冲。DFD项经管理器加90取动态目的指针，0x116D2F290用于独立状态判断
70|限定|7A32F0|读取者先取数据编号及对象字段，实际请求长度需要结合运行对象
71|限定|7A8C00|0x2800是清空的字节数，静态清空长度不足以证明镜头真实载荷上限
72|限定|7AA400|后处理的拷贝长度不应外推为全部镜头标定表的线长
73,74|未决|7A32F0|23条均见独立数据ID和两个对象字段。实际镜头应答及能力值未定
''')
batch('AF4','''
1|差异|37AF10|AF全局管理状态。快照源是独立七槽PD_CTX，单槽步长E2B8
2,3,4|限定|374450 389390|cam、镜头和AF状态分开。状态98和9C还可被主计算成对写入6及5
5|差异|38DEF0 38E1C0|事件60C存在应用侧写者及复位路径，不应只归于ISP或DSP
6,7,8,9,10|限定|33F920 3408B0 33F7F0|请求状态等于3才进入，7槽各80B。平面描述8项，另有AF结果16槽，三者不能合并
11|吻合|38A020|六个u32按模式减1索引，依次4/0/0/6/5/4
12|差异|389390|1500DC0实际连续7项各20B，首列0至6。六项表在另一位置1500CE0
23,30,33|限定|A13770 A1DE20|请求区校验与相位统计数据生成分开。44B A路先看模式记录C5
39|差异|379AE0|完整PD_CTX宽高在AEB3和AEB4，载荷基址需减8
42|限定|37DCD0|AC重复会在实际入环前返回。命中函数不代表更新槽
47,159|差异|385CE0|该处重建区域描述符，帧网格源和覆盖图按37AF10与379AE0另追
91,149|限定|389390|主计算可由多路触发。6FB.bit1置位清除当前w20，模式5另有后置条件
92|限定|389390|还原稿116至125行需录制态、分母条件并且商至少31才走减半
96|差异|382CF0|D0来自调用者状态对象，实际32位加载，镜头活值需另作绑定
103,104,105,106,107,108|限定|33F920 836AE0|状态3进入DFD，七槽记录内分别引用两张平面。描述符按8项和0x2C0步长解释
112,110,111|限定|3408B0|请求队列由独立索引轮转。状态3仅表明请求，尚未证明实际处理成功
114,166|吻合|340AC0|1500A10按16个小端u32解码为0/1/2/0/6/0/0/0/0/0/0/0/4/4/5/5
118|限定|CF3C20 CF48C0|DFD ZM与ME是两路统计输出，不能归为相位双面
130,131|限定|389390 388310|返回非零可写6D并参与后续状态，单次失败不能推导所有后续帧
137|限定|3915B0|13乘5是区域量化，不能代换41乘19相位格
180|差异|379730|静照B入口379730，379738为函数内部。视频A入口3796D0
181|差异|A13770|A13C94是内部回退点，读取请求加24与28。不能直接解读为传感器模式字段
268,269|限定|434F20 434FE0|B轴查找后取相邻节点，实际调用4CE910且越界钳位
270|吻合|1005370|数组第12号元素为8
271,272,273,274,275,276|限定|7486B0|两字节应答和四字节场景分开。固定8B说法需限制命令类型
281,282,283,284,285,286|限定|749230|存在性、通道就绪和传输函数返回分层判定。读函数成功为零不能与状态码直接等同
287|未决|749230|三档开关与AF菜单语义缺少同一时刻的双向核验
307,308,309,310,311,312,313|限定|38DEF0|本轮只解析既有AF信息，未独立复现控制行为、计时或实时属性
334,335|未决|38A020 937050|有模式映射和活动状态，尚无菜单到字段的逐一绑定
336|未决|7A32F0|已核23个镜头数据请求，具体镜头是否支持须有运行能力记录
337|限定|37DC50 37DE40|旧样本已见产品交付，未见同帧AF消费。8C、8E和B64分别解释
''')
batch('AF','''
7|限定|37AF10|原始统计到AF需经过PBLM、作业载荷、双面网格、快照及帧环
9,10,11|限定|376940|任务存在与活动帧命中分开。历史AF头仅能复核导出状态
12|限定|7A32F0|能力见镜头字段表，连续ID索引尚未验证
13|未决|ACDFB0|统计窗口有地址，测光模式权重系数与曝光组合表仍未绑定
14|限定|435AC0|两个内部坐标用不同端点插值，负输出另钳零
726,728|吻合|434F20 434FE0|指针表每条24字节，B键加10，A值加8，两端钳位
727|差异|434FE0 4CE910|边界三个分支均走4CE910，实际端点钳位，未外插
744|限定|587B00 E892D0|白平衡镜像写入者已定位，参数块重排后由第7号调度函数提交
756|限定|ACDFB0|统计字段、DMA与AWB主计算分层，不由模块名推断逐帧调用顺序
772,776|未决|4FDCD0|字段打印和错误显示均非算法，未见频率到快门量化的直接证据
773,774,775|限定|pb:1A9714|按P4资源解释字段名和错误文本，导出仅检查加5B是否等于FF
780,781|限定|434FE0|按V27本地app静态映射，不能由名称锚点推断执行频度
''')
batch('AF2','''
1,2,3,4,5|限定|376940|模式控制与帧内阶段分开。现有AF信息不能唯一确定所有UI状态
6,7|未决|385CE0|导出1000画布、315显示槽、内部779格各自独立，完整区域映射仍未知
8,9,10,11,13|限定|7A32F0|存在性、镜头数据和实际运动量须分开。参见23组请求的调用点与字段宽度
12|限定|389390|状态机能由DFD路径触发首次相位资格判断，单一函数计数不足以定通道
14,15|未决|ACDFB0|统计驱动可定位，测光权重选择和曝光组合对应未定
16|限定|435AC0 587B00|双分量坐标与R2Y镜像的实际增益区别记录
17|未决|pb:1A9714|导出状态仅作有效性判别，不携带50或60Hz数值
''')
batch('AF3','''
17|未决|ACDFB0|模式枚举到权重表的消费者未见直接绑定
23|限定|389390|直接消费帧数据前需同键有效槽与资格通过
24|限定|37BF50|散焦核存在无解分支，结果使用另看帧状态
25|限定|382CF0|驱动函数读入32位状态位置，稳定判据包含正负3和活动条件
26|限定|374450|706的bit2为零时走AF上下文720，否则受相机态与镜头指针条件限制
''')
batch('AF5','''
22|差异|7F3D50|1D229D50为虚拟地址低字，按本地基址还原文件偏移7F3D50。旧file列超文件范围
23|差异|748350|镜头状态为运行对象，不能用1D02AD0当app内的对象实例偏移
24|限定|7A32F0|21个vRead外另见2个OIS，均可独立核到登记调用
29|差异|89AD40|后续计数已见47个产品和有效末地址，不能概括为恒空
30|未决|389390|模式映射与两组光圈参数可核，真实画面及AF消费仍须同帧证据
''')
def data(k,d,s,q='限定'):note(k,M[k]['stage'],q,d,s)
for n in (764,765,766,767,768,769):
    k=f'AF-{n:04}';a=int(M[k]['file_offset'],16);count={764:6,765:18,766:8,767:16,768:3,769:32}[n]
    vals=U(E,a,f'{count}H');data(k,f'从{hexn(a)}起按连续{count}个u16重读。'+'/'.join(map(str,vals))+'。连续范围不保证每项均有消费者','EEP原生表与08e-awb')
for n in (760,761,762,763):
    k=f'AF-{n:04}';a=int(M[k]['file_offset'],16);v=U(A,a,'8B') if n!=763 else U(A,a,'4Q');data(k,'起始样本'+('/'.join(map(hexn,v)))+'。指针与内容分开，分区含义仍须数据流确认','app '+hexn(a))
for n in (99,100,136,289,290):
    k=f'AF4-{n:04}';a=int(M[k]['file_offset'],16);data(k,f'字符串锚点{hexn(a)}，到首个NUL共{len(A[a:A.index(0,a)])}字节。用途须由相邻处理函数判定','app数据区')
group('AF4',102,'吻合','原生EEP两个半字为5与86，值本身不指示运动方向',source='eep AD72及AD74')
group('AF4',288,'限定','设备字段不使用app文件地址映射，传输指令与单帧影像参数分开','1005370')
data('AF3-0016','1D1A378为字段名数据区，不能用作直接消费函数入口','app 0x1D1A378与AF-0754')
for n in [*range(20,31),33]:
    k=f'AWB2-{n:04}';a=int(M[k]['file_offset'],16)
    section={20:0x434070,21:0x434fe0,22:0x437440,23:0x43a838,24:0x43b6c0,25:0x43cc20,26:0x4406a0,27:0x442560,28:0x442bc0,29:0x444058,30:0x4452e0,33:0x434f20}[n]
    group('AWB2',n,'限定',f'模块锚点{hexn(a)}，另核处理位置{hexn(section)}。首条局部指令为{text(section)}。名称池、处理点与函数首址分别判定',hexn(section))
for n in (701,702,754,755,770,740):
    k=f'AF-{n:04}';a=int(M[k]['file_offset'],16);data(k,f'名字或路径串锚点{hexn(a)}，到首个NUL共{len(A[a:A.index(0,a)])}字节。仅凭名字不证消费','app数据区')
for n in (703,704,739):
    k=f'AF-{n:04}';a=int(M[k]['file_offset'],16);data(k,f'锚点{hexn(a)}。须结合关联调用区分代码、字面量池和映射数组。','08e-awb与V27')
for n in (730,731,732,733,734,735,736,737,738,741,742,743):
    k=f'AF-{n:04}';a=int(M[k]['file_offset'],16);group('AF',n,'限定',f'本地{hexn(a)}对应{text(a)}。段提交函数与寄存器值本身分别记录。第7号指针对应E892D0','E892D0 EC7580')
# 其余 AF 函数对照：从原始代码按文件点复取，在给定跨度内枚举本地直接调用。
for k in sorted(set(M)-set(report)):
    r=M[k];a=int(r['file_offset'],16);assert a%4==0 and a<len(A),k
    declared=int(r['length'],0) if r['length'] else 0
    span=min(0x3000,declared or 0x40);section=dis(a,span);assert section,k
    bl=[t for _,m,t in section if m=='bl'];shape=text(a);v=r['va'].replace('_','')
    code='限定' if not v or int(v,16)==a+APPBASE else '差异'
    detail=f'文件点{hexn(a)}为{shape}。从此处顺序可解{len(section)}条，直接调用{len(bl)}次。'
    if bl:detail+='首个调用目标'+bl[0].replace('#','')+'。'
    detail+='只核位置和局部指令，不把给定跨度当完整函数。'
    off=hexn(a) if shape.startswith(('stp ','str x30','adrp ')) or declared>=60 else ''
    note(k,r['stage']+'局部解码',code,detail,'V27 app，输入窗口'+str(span)+'B',off)
assert set(report)==set(M)
assert all(v[2] in ('差异','吻合','未决','限定') for v in report.values())
out('rid.csv','rid test result detail source',(report[k] for k in sorted(report)))
out('targets.csv','rid module offset topic',targets.values())
print(Counter(v[2] for v in report.values()),len(samples))
