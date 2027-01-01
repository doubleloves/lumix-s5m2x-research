"""V27 离线取证。只读取仓内数据。输出仅限本目录。需要 capstone 5。"""
from pathlib import Path
import csv, re, struct, hashlib
from collections import Counter, defaultdict
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[3]
PKG=ROOT/'analysis/443-S5M2X_V27_交付包'
WD=ROOT/'work'
SUB=OUT/'复算明细'
SUB.mkdir(exist_ok=True)
APP='work/compress_pr_app.bin'
EEP='work/upd_tools/out/v27_plain/18_eep_fix.bin'
PB='work/upd_tools/out/v27_plain/14_postboot5_r_2.bin'
LIVE='work/realread/20261207/af_thresholds.txt'
FR='work/pdaf_verify + work/rmread 4936 B .bin'
D,E,P=[(ROOT/p).read_bytes() for p in (APP,EEP,PB)]
B=0x11CA36000
L=bytes.fromhex((ROOT/LIVE).read_text('utf-16'))
hx=lambda x:f'0x{x:X}'
seq=lambda a:','.join(map(str,a))
sha=lambda a:hashlib.sha256(a).hexdigest()[:16]
assert sha(D)=='75a4946f2b762f0b' and sha(E)=='43a58802a3a37536'
def u(o,fmt='H',d=D):return struct.unpack_from('<'+fmt,d,o)
def q(o):return u(o,'Q')[0]-B
def src(*oo):return APP+'@'+','.join(hx(o) for o in oo)
def write(name,cols,rows):
    p=OUT/'rid.csv' if name=='rid' else SUB/(name+'.csv')
    with p.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f,lineterminator='\n'); w.writerow(cols.split()); w.writerows(rows)
    with p.open(encoding='utf-8',newline='') as f:
        z=list(csv.reader(f)); assert len(z)>1 and all(len(r)==len(z[0]) for r in z)
    print(name,len(z)-1)
with (PKG/'05_数据/master_rows.csv').open(encoding='utf-8-sig') as f:
    master={r['rid']:r for r in csv.DictReader(f) if r['workflow'] in ('WF05','WF07')}
checks=[]
def rid(k,i):return f'{k}-{i:04d}'
def check(key,test,detail,source,result='吻合'):
    assert key in master and result in ('差异','吻合','限定','未决')
    checks.append((key,test,result,detail,source))
def note(keys,method,detail,source,result='吻合'):
    for k in keys.split():check(k,method,detail,source,result)
def cmp(key,test,expected,actual,source):
    err=expected!=actual
    check(key,test,('主表 '+str(expected)+'，复算 ' if err else '')+str(actual),source,'差异' if err else '吻合')
def position(key,o):
    r=master[key]; return int(r['file_offset'],16)==o and all(not r[t] or int(r[t],16)==a for t,a in [('va',B+o),('pa',B+o+0x300000000)])
dis=Cs(CS_ARCH_ARM64,CS_MODE_ARM)
def ins(o):
    _,_,m,r=next(dis.disasm_lite(D[o:o+4],o));return (m+' '+r).strip()
def anchor(key,o,pattern,detail,status='吻合',ref=None):
    v=ins(o);assert re.search(pattern,v),(hex(o),v,pattern)
    note(key,'A64 指令与控制流复核',f'{hx(o)} {v}。{detail}',ref or src(o),status)

# SDM 指针反解。主表用于比对，绝不用它求模式偏移。
S={}; slot={}; so={}; desc=[]; raw=[]; areas=[]; vd=[]
fields={'H_win':0x14,'H_start':0x16,'V_start':0x18,'V_win':0x1a,'H_total':0x1e,'h':0x24,'v':0x26,'V_total':0x36,'Hact':0x3e,'Vact':0x40,'H_act_half':0x42,'row_off':0x3c,'crop0':0x44,'crop1':0x46,'buf_h':0x82,'class':0x84,'stride':0x88}
for i in range(24):
    idx,pad,p=u(0x20c4320+i*16,'IIQ');o=p-B;sl,rem=divmod(o-0x20c3120,192)
    assert idx==i and pad==rem==0 and 0<=sl<24
    so[i]=o;slot[i]=sl;h=u(o,'96H'); s=S[i]={k*2:x for k,x in enumerate(h)}
    dp=q(o+8);assert dp==0x20c44b0+40*sl
    cl,gt,bg,ti,ar=u(dp,'5Q');assert bg==0x10fa680b0+sl*0x530 and gt==0 and ti==0x11eaf3140 and ar==0x11eaf3120
    assert cl-B==(0x20c5e08 if i==0 else 0x20c5dd0)
    x,y=s[62]*s[36],s[64]*s[38]
    assert x in (4160,6060,6064) and s[20]*s[36] in (4164,6084) and s[136]==((s[62]+127)//128)*64
    cb=u(o+104,'2Q'); divisors={0x7eb0:1,0x7ec0:1,0x7ed0:2,0x7f50:3,0x8010:3,0x8110:6,0x8210:12,0x8340:3}
    assert [divisors[z&65535] for z in cb]==[s[36],s[38]]
    desc.append([i,sl,hx(o),hx(dp),hx(cl),gt,hx(bg),hx(ti),hx(ar),s[132],u(cl-B+24,'I')[0],x,y,hx(cb[0]),hx(cb[1])])
    raw.append([i,sl,hx(o),sha(D[o:o+192]),*h]); areas.append([i,s[36],s[38],*D[o+138:o+144],*h[72:79],seq(h[79:86]),seq(h[86:93]),seq(h[93:96]),seq(h[80:94])])
    f={k:s[v] for k,v in fields.items()};f.update(conv68=cb[0],conv70=cb[1],desc=dp+B)
    k=rid('SEN4',4+i);r=master[k];a,b=r['value'].split(' | ')
    labels={n:int(v,0)for n,v in re.findall(r'(\w+)=(0x\w+|\d+)',b)}
    assert a.startswith('raw192=') and len(labels)==len(f)
    ok=labels==f and bytes.fromhex(a[7:])==D[o:o+192] and position(k,o) and f'slot={sl}' in r['register']
    check(k,'24×192 B 全量比对，另解 20 个标签、slot 与坐标',f'id={i},slot={sl}, H×V={s[20]}×{s[26]}, h/v={s[36]}/{s[38]}, 交付={x}×{y}, SHA前缀={sha(D[o:o+192])}',src(o),'吻合' if ok else '差异')
    k=rid('SEN2',7*i+1);r=master[k]; ff={n:int(v) for n,v in re.findall(r'(\w+)=(\d+)',r['meaning'])}
    f.update(id=i,W=x,H=y,x50=s[80],x5c=s[92],stride88=s[136]);assert len(ff)>=17 and position(k,o)
    cmp(k,'逐键复算几何、类别及步长',seq(f'{n}={v}' for n,v in ff.items()),seq(f'{n}={f[n]}'for n in ff),src(o))
    for j,n in enumerate(('H_win','V_win','h','v','Hact','Vact')):
        k=rid('SEN2',i*7+2+j);r=master[k];assert position(k,o) and r['register']==f'SDM[{i}].{n}'
        cmp(k,f'id{i} slot{sl}，从结构基址+{hx(fields[n])} 解 u16 {n}',int(r['value']),f[n],src(o+fields[n]))
    v=u(0x20bb280+44*i,'11I');assert v[:7]==(i,0,int(i==9),s[20],s[22]-2,s[24],s[26]-2)
    assert v[9:]==(s[32],max(0,s[34]-2));vd.append([i,hx(0x20bb280+44*i),*v,s[30],v[7]+v[8]-s[30],s[32],s[34]])
assert sorted(slot.values())==list(range(24))
write('sdm','id slot file sha16 '+' '.join(f'u16_{j:02X}' for j in range(0,192,2)),raw)
write('desc','id slot body desc class_va gate bigcfg_va timing_va area_va class_body class_desc W H conv68_va conv70_va',desc)
write('pd','id h v b8A b8B b8C b8D b8E b8F X Y intH intV0 intV1 w9A w9C R1_9E R2_AC end_BA legacy_A0',areas)
write('vdout','id file '+' '.join(f'w{j:02X}'for j in range(0,44,4))+' Htotal sum1C20_minus_Htotal sdm20 sdm22',vd)
perm=seq(slot.values());inv=seq(sorted(slot,key=slot.get));a=src(0x20c4320,0x20c3120,0x20c44b0)
note('SEN-0001 SEN4-0001 SEN5-0001','指针还原模式体区域','24 个不重复的 192 B 结构从 0x20C3120 到 0x20C4320 前一字节，共 4608 B',a)
note('SEN-0002 SEN4-0002 SEN5-0002','逐条解 IIQ',f'id=下标，pad=0，24 项 id→slot={perm}',a)
note('SEN4-0003','按物理位置排序',f'slot→id={inv}',a)
note('SEN5-0003','对置换求逆',f'value 误标方向。所列为 slot→id。id→slot 应为 {perm}，例如 id4→5、id23→4',a,'差异')
note('SEN-0003 SEN4-0028 SEN5-0004','检查结构 +8 指针','24/24 指向 0x20C44B0+40×slot，5 个 64 位字段逐项核对',a)
for j,msg in enumerate(('class_ptr 23×0x11EAFBDD0，1×0x11EAFBE08','静态 gate=0，运行态无由此直接推定','bigcfg 首地址 0x10FA680B0，差 0x530 共 24 项','timing_ptr=0x11EAF3140，+0x70 首记录','area_ptr=0x11EAF3120，+0x18 四个 16')):
    check(rid('SEN4',29+j),'跨 24 槽提取描述符',msg,src(0x20c44b0+8*j),'限定' if j==1 else '吻合')
note('SEN-0005 SEN4-0238','按 slot 检查 bigcfg 指针','24 项从 0x10FA680B0 起步进 0x530。镜像不能复原运行期内容',a,'限定')
assert u(0x20bd120,'16H')==(0,)*12+(16,)*4
note('SEN5-0056','面积模板解 16 个半字','前 24 B=0，+0x18 四个 u16 均为 16',src(0x20bd120))
note('SEN4-0034','逐项读类块',seq(hex(v)for v in u(0x20c5dd0,'12IQ')),src(0x20c5dd0))
note('SEN4-0035','56 B 双块逐字节比较','唯一差异 +0x18=12/14，+0x00 同为 1，原文额外列 +0x00',src(0x20c5dd0,0x20c5e08),'差异')
cmp('SEN4-0036','16×u32 小表',tuple(int(v,0)for v in master['SEN4-0036']['value'].split(',')),u(0x20c5d50,'16I'),src(0x20c5d50))
anchor('SEN4-0037',0x8ae47c,'mul','0x8AE474..4A4 以 +3E×24、+40×26 写交付宽高。表列 40 B 仅覆盖前导，未覆盖乘法','限定')
note('SEN4-0038','宽度乘相数','交付宽 4160/6060/6064，窗口×h=4164/6084，24/24',a)
note('SEN4-0039','按 64 向上对齐','stride=ceil(Hact/128)×64，24/24',a)
note('SEN4-0040 SEN4-0041','双回调地址归族','48 个指针落在 8 个回调。按历史除数标签核对 h/v 全同，未动态执行',a,'限定')
note('SEN-0004','复读两个回调','原始 SDM10 +68/+70 均 0x11D3B7EB0。文中其它地址不作原值',src(so[10]+104),'限定')
note('SEN4-0044 SEN5-0017','SDM23 全字段比对','6084×1352，Vst24，Htot6104，Vtot1358，6064×1342，h1v3，class12，stride3072，+62=65535，conv70=0x11D3B8340',src(so[23]))
note('SEN-0012','交付高度及 TG 主索引联查','交付 6064×4026。主表 74..77 存在 5994/5000/4795/4800，不能由未见录制行推断无 TG',src(so[23],0x20c4d50-64),'限定')
sets={k:[i for i in S if D[so[i]+k]==1] for k in (0x24,0x8c,0x8d,0x8e)}
assert sets[142]==[i for i in S if any(D[so[i]+160:so[i]+188])]==[1,12,13,23]
note('SEN5-0005 SEN5-0006 SEN-0013','h/v 与标志交叉','h∈{1,2,3}，v∈{1,2,3,6,12}。h=1 有10项，+8E=1 仅4项，不能仅据几何认定相位及分条实际生效',a,'限定')
note('SEN5-0007 SEN5-0009','对照字节 getter 与请求门',f'+8E=1 见 {sets[142]}。0x98365C 读 u8，首条请求依赖 +8C，后者为 1 的 id 为 {sets[140]}，+8E 不能单独证明输出',src(0x983630,0x896e84,0x8a5b94),'限定')
note('SEN5-0008','+24 取值过滤',f'h=1 共 10 项 {sets[36]}',a)
note('SEN5-0010 SEN4-0043','两组边界比较','+A0..BB 非零 id 1/12/13/23。0x9839B0 实取 +9E/+AC 各14 B，少看首字、多看 +BA 会错列。共现不证独立使能',src(0x9839d4,0x9839e4,so[23]),'限定')
for j,i in enumerate(sets[142]):
    k=rid('SEN5',11+j);r=master[k];assert r['value']==seq(u(so[i]+160,'14H'))
    check(k,'复核旧 tail 值及 file/length',f"14 值吻合。file={hx(so[i])} 是基址，列长 28 B 在该处取不到 tail，首字实际位于 {hx(so[i]+160)}。R1={areas[i][-4]}，R2={areas[i][-3]}",src(so[i]+160),'差异')
note('SEN5-0015','逐项取 +8A','24/24 字节均为 0。未比较其它机型',a,'限定')
for i,j in [(13,16),(7,18),(18,19),(11,20)]:
    s=S[i];check(rid('SEN5',j),'窗口、有效区、标志复算',f'id{i} {s[20]}×{s[26]}，有效 {s[62]}×{s[64]}，h{s[36]}v{s[38]}，class{s[132]}，+8C/+8D/+8E={seq(D[so[i]+140:so[i]+143])}。静态值不能单证相位产出或只差一个字段',src(so[i]),'限定')
note('SEN-0011','SDM11 + TG 联查','6084×2388，h1v1，索引 38=5994。+8C=1、+8E=0',src(so[11],0x20c4870+38*16))
note('SEN4-0249','全 24 项反算','+C/10/14/18=窗口宽、水平起点−2、垂直起点、窗口高−2。+24 等于 SDM+20，原厂也等于 +18',src(0x20bb280))
note('SEN5-0033','比较 VdOut 对应字段','id9 +8=1。+20=Htotal 只在 h=1 的 10 项成立，其余 14 项为 512。+28=max(0,SDM+22−2) 满足24/24',src(0x20bb280),'差异')
for i,j in [(7,34),(18,35),(23,36),(10,37),(9,38)]:
    k=rid('SEN5',j);r=master[k];o=0x20bb280+44*i
    check(k,'按 id×44 比地址和全部11值',f"id{i} 表列 {r['file_offset']}，实址 {hx(o)}，记录={seq(vd[i][2:13])}",src(o),'吻合' if position(k,o) else '差异')
note('SEN4-0251','VdOut[10] 原值',seq(vd[10][2:13]),src(0x20bb438))
anchor('SEN4-0250 SEN5-0039',0x97e258,'ldr w1','key 源 +14，0x97E26C/270 步长44、界限24，0x97E294..2CC 读取含 +1C/+20/+24/+28 的 8 个半字，非仅四项','限定')

# TG。主表与 VFR 均包含物理终止项，后者的 p2 是运行时指针，禁止视为 file。
ti,tv,base,ext=0x20c4870,0x20c4d60,0x20bd1b0,0x20bdde0
assert q(0x9824b8)==ti and q(0x9824c0)==tv
timing=[]; tg={}; bad=[]; vkeys=defaultdict(list); records=[]; pools=set(); blocks=[]
for i in range(78):
    o=base+40*i; r=u(o,'II4HIIQQ');records.append(r)
    assert r[0]==96000 and r[5:7]==(0,0)
assert len(set(records))==78 and {r[8]-B for r in records if r[8]}==set(range(ext,0x20c3120,0x378))
write('tg_pool','rec file clock flagA HD HD2 VD w0E w10 linebase extVA flagB sha16',[[i,hx(base+40*i),r[0],hx(r[1]),*r[2:8],hx(r[8]),hx(r[9]),sha(D[base+i*40:base+(i+1)*40])]for i,r in enumerate(records)])
for i in range(24):
    o=ext+0x378*i
    mono=lambda start:all(u(o+j)[0]>=u(o+j+2)[0] for j in range(start,0x12c,2))
    blocks.append([i,hx(o),seq(j for j,r in enumerate(records)if r[8]==B+o),*(hx(u(o+j,'I')[0]) for j in [20,24,28,32,40,68]),mono(196),mono(204),sha(D[o:o+0x378])])
assert not any(z[-3] for z in blocks) and all(z[-2] for z in blocks)
write('tg_ext','block file rec x14 x18 x1C x20 x28 x44 desc_C4_12C desc_CC_12C sha16',blocks)
for kind,start,n,step in [('T',ti,79,16),('V',tv,104,24)]:
    for i in range(n):
        o=start+i*step;m,f,p=u(o,'IIQ');p-=B; rec,rem=divmod(p-base,40); assert 0<=rec<78 and not rem
        clk,fa,hd,h2,v,rep,_,lb,xp,fb=records[rec]; p2=q(o+16) if kind=='V' else None
        if kind=='T':
            k=rid('SEN2',169+i);r=master[k];assert position(k,p)
            mt=re.search(r'#(\d+).*?mode=(\d+) fps=(\d+) param_file=(\d+)',r['meaning']);assert mt and r['value']==f'mode={m} fps={f}'
            cmp(k,'索引序号、mode、fps×100、指针反算文件十进制偏移',tuple(map(int,mt.groups())),(i,m,f,p),src(o,p));tg[m,f]=(i,rec,p)
        if m==24:
            assert i==n-1 and f==0 and p==0x20bd548 and (p2 is None or p2+B==0x1172ca618)
            continue
        if kind=='V':
            assert 0x20c5720<=p2<0x20c5d50 and (p2-0x20c5720)%16==0
            pools.add(p2);vkeys[m,f].append(i);hd,h2,v,z,lb,z2=u(p2,'4HII');assert z==z2==0
            k=rid('SEN4',74+i);assert position(k,o)
            cmp(k,'VFR 双指针回溯，覆盖参数逐值比较',master[k]['value'],f'mode={m} fps={f} HD={hd} HD2={h2} VD={v} linebase={lb} p1={hx(p)} p2={hx(p2)}',src(o,p,p2))
        s=S[m]; assert s[4]==100 and s[6]==1
        rate=clk*1000/(hd*v);err=(rate*100/f-1)*100 if f else None
        if f and abs(err)>=1:bad.append((kind,i,m,f,rate,err))
        # 982A30..982B14，字段宽度取自 strh/str/strb。+1A/1B 未写。
        b=(s[70]+lb+s[60])*s[4]//100;end=(s[64]+b-1)*s[4]//100
        phys=[hd,h2,v,lb,s[68],s[76]*s[74]+s[72],v-s[76]*s[78],s[80],s[82],s[88]*s[86]+s[84],v-s[88]*s[90],s[92],s[94]]
        timing.append([kind,i,hx(o),m,f,rec,hx(p),hx(p2)if p2 else '',vkeys[m,f][0] if kind=='V' else i,f'{rate:.8f}',f'{err:.6f}' if f else '',*[w&65535 for w in phys],clk,b,end,s[132]+s[134]*65536,0])
assert len(timing)==181 and len(vkeys)==99 and len(pools)==99 and len(bad)==1
write('tg_synth','type idx file id fps100 rec p1 p2 first_idx fps_est err_pct '+' '.join(f'out{j:02X}' for j in range(0,26,2))+' clock1C base20 end22 class24 flag28',timing)
print('TG errors',bad,'duplicate VFR',[(k,v)for k,v in vkeys.items() if len(v)>1])
a=src(ti,tv,base); t=src(0x9823d0,0x9829a0)
note('SEN-0007 SEN5-0021 SEN4-0048','索引边界与终止项','79 个物理项含 idx78=(24,0)，78 个正规模式项。主表末端紧邻 VFR[0]',a,'限定')
note('SEN-0008 SEN5-0022 SEN4-0050','收集 79 个 p 及 103 个 p1','指向 78 个不同文件地址，步长40，解出78个不同字段组，主表78条+VFR103条=181条非终止记录',a)
note('SEN4-0049','读主表首条','mode=0 fps=5994 param=0x20BD1D8，0x98242C 取 fps 低16位',src(ti,0x98242c))
note('SEN4-0051','时钟复算','78/78 u32 clock=96000，按 kHz 推算',a)
note('SEN4-0052','按主表 mode 归并 flagA','FFFC0000 在 mode23。FFFE0000 在 5/15/16，7/19/21 的 flagA=0',a,'差异')
note('SEN4-0053','计算主池 HD 极值','448..1232。索引 60/68/70 都是 448，原下界455过高',a,'差异')
note('SEN4-0054','对比 HD 与 HD2','75/78 相等。idx30=457/460，56、66=488/483',a)
note('SEN4-0055','计算主池 VD 极值','440..15038，idx34/5',a)
note('SEN4-0056','主池 linebase 完整值域',seq(sorted({r[7]for r in records}))+'。原列仅 8 值',a,'差异')
note('SEN4-0057','ext_ptr 归一化','24 个非空地址覆盖连续 24×0x378，从 0x20BDDE0 起',a)
note('SEN4-0058','flagB 取值',seq(hx(n) for n in sorted({r[9]for r in records})),a)
note('SEN4-0059','逐块查锚点及单调性','+14=7FFF，+18/+20 均零。+1C=10010 有19块，+28=2A 有12块，+44=210D07 有10块。+C4..12C 非增仅0/24，+CC..12C 非增24/24',src(ext),'差异')
note('SEN4-0060 SEN4-0068','只对原始 SDM10 与 TG(10,5994) 复算','idx36 rec61 616/616/2600，linebase=320。base=20+320+42=382，end=4421。未验证历史变体',src(0x20bdb38,so[10]),'限定')
note('SEN4-0061 SEN5-0028','查 VFR 物理/逻辑键','103 个非终止项，99 个不同(mode,fps)与99个p2。+8/+10 为 p1/p2 指针，HD 等来自 p2',src(tv,0x982b28))
note('SEN4-0062 SEN4-0063 SEN4-0073','VFR[0] 解两个指针','0x20C4D60 与主表假想第80条重合。18/3200，p1=0x20BD778，p2=0x20C58A0，600/600/5000/180',src(tv,0x20c58a0))
note('SEN4-0064','遍历 p2 取最小值',f'min={hx(min(pools))}，VFR94 指向 {hx(q(tv+94*24+16))} 覆盖 {u(min(pools),"4HII")}',src(tv+94*24,min(pools)))
note('SEN4-0065 SEN4-0072 SEN5-0023','两个终止项与 TGi18 同指针','两项 mode24/fps0，p1 均指 rec23=0x20BD548。idx18 mode4/5994=800/800/2002/120。VFR 终止项 p2 为运行期地址',src(0x20c5708,0x20c4d50,0x20bd548))
anchor('SEN4-0066',0x982434,'b.ne','匹配先于停止。若直接查询(24,0)，两表均可返回成功和末索引，SDM resolver 仍返错。未匹配才走 0x9824A8','限定',t)
anchor('SEN4-0067',0x982b00,'strb wzr','另写 +28 清零，至少触及 41 B。+1A/B 未见写入，主/VFR 合成输出见 tg_synth','差异',t)
note('SEN4-0069','96 MHz/(HD×VD) 估计正标称记录','179 个正值中 178 个相对误差<1%%。主 idx37 存 34.67，算 %.7f，偏差 %.5f%%'%bad[0][-2:],a)
note('SEN4-0070','表长核算','主79含末项，VFR104含末项，物理183，非末项181，正标称179',a)
note('SEN4-0071','SDM 与 TG 输入区分','TG 的 40 B 参数不能单推宽高和 h/v。例如 mode7/23 的 5994 同 HD/VD，h=2/1',a,'限定')
for m,j in [(23,24),(7,25),(13,29),(11,30),(18,31),(10,32)]:
    i,r,p=tg[m,5994];k=rid('SEN5',j);v=records[r];assert position(k,p)
    check(k,'按 5994 查索引再取 40 B',f'mode{m} idx{i} rec{r} {seq(v[2:5])} linebase={v[7]} ext={hx(v[8])} A/B={hx(v[1])}/{hx(v[9])} sha16={sha(D[p:p+40])}',src(ti+i*16,p))
p=tg[7,5994][2];q23=tg[23,5994][2];delta=[hx(j)for j in range(40)if D[p+j]!=D[q23+j]]
note('SEN5-0026','异或定位 40 B 差异',f'差 {len(delta)} B，偏移 {seq(delta)}',src(p,q23))
note('SEN5-0027','flagA/B 按模式分别核对','双 FFFC0000 确属 rec18..21。4/7 的 FFFE0000 在 B 且 A=0，15/16 才有 FFFE0000/FFFF0000 组合',a,'限定')

# 五张并行表与影片容器全部行。
tabs=[u(o,f'96{w}')for o,w in [(0x209e810,'I'),(0x209e990,'I'),(0x20a1db0,'I'),(0x20a2050,'H'),(0x20a2130,'H')]]
MQ=[];refs=Counter();T=tabs[0]
for i in range(18):
    o=0x209ebb8+i*16;p,n=u(o,'QQ');k=rid('SEN4',217+i);assert position(k,o)
    cmp(k,'影片组指针与行数',master[k]['value'],f'ptr={hx(p)}（file {hx(p-B)}）count={n}',src(o))
    for j in range(n):
        f=p-B+24*j;ky,fl,es,fps,r=u(f,'4IQ');m=T[es];refs[es]+=1
        MQ.append([i,j,hx(f),ky,fl,es,fps,hx(r),m,slot[m],tabs[3][es],tg.get((m,tabs[3][es]),[''])[0]])
        if i==1 and j in (109,66):
            k=rid('SEN4',235 if j==109 else 236);assert position(k,f)
            cmp(k,'影片行 4I+Q，联查 T0='+str(m),master[k]['value'],f'key={ky} f4={fl} eSM={es} fps={fps} res={hx(r)}',src(f,0x209e810+es*4))
assert len(MQ)==516
write('movie','group row file key f4 eSM fps res_va id slot T3 match_TGi',MQ)
write('esm','eSM T0 T1 T2 T3 T4 movie_refs',[[i,T[i],hx(tabs[1][i]),tabs[2][i],tabs[3][i],tabs[4][i],refs[i]]for i in range(96)])
note('SEN4-0216','遍历 18 组 Q+Q','共516行，按组累计行数 '+seq(sum(r[0]==i for r in MQ)for i in range(18)),src(0x209ebb8))
note('SEN-0006 SEN4-0046 SEN5-0048','96 个 u32 全解','T0[42..49]='+seq(T[42:50])+'，未引用模式 '+seq(sorted(set(range(24))-set(T))),src(0x209e810))
for j,o in enumerate([0x209e990,0x20a1db0,0x20a2050,0x20a2130],1):
    check(rid('SEN5',48+j),'按 96 项并行解表',f'T{j}[42..49]='+seq(hx(v)if j<3 else v for v in tabs[j][42:50]),src(o))
for i,j in [(42,53),(46,54)]:check(rid('SEN5',j),'查 T0',f'eSM{i}→SDM{T[i]}，slot{slot[T[i]]}，T3={tabs[3][i]}',src(0x209e810+i*4))

# ims 双级分派。先从 jump 分支取真实描述符，再解析 map 跳转，避免用命名顺序猜测。
mp=q(0x97a540);jump=q(0x73d160);assert mp==0x20badc8 and jump==0x1db73c0
ims={};calls=[];reg=[];handlers=[];dlist=[];order={};idpreset=[]
for p,j in enumerate(u(jump,'26h')):
    o=0x73cd08+4*j
    if ins(o).startswith('mov w2,'):
        assert ins(o+16)=='bl #0x98b440';calls.append([p,j,hx(o),'log','','','','','']);continue
    assert ins(o)=='ldrb w0, [x19, #4]' and ins(o+16)=='bl #0x73ca20'
    alt=int(ins(o+4).split('#')[-1],16);assert ins(alt+8)=='bl #0x73bfe0'
    ptr=lambda a:q(int(ins(a).split('#')[-1],16)+int(ins(a+4).split('#')[-1][:-1],16))
    d=ptr(o+8);assert d==ptr(alt);n,z,a=u(d,'IIQ');a-=B;order[d]=p
    ims[p]=[u(a+4*i,'HH') for i in range(n)]
    for i,(r,v) in enumerate(ims[p]):reg.append((p,i,hx(a+i*4),hx(r),v))
    calls.append([p,j,hx(o),hx(alt),hx(d),hx(a),n,dict(ims[p])[1],max(v for r,v in ims[p])])
for o in range(0x1db9cb0,0x1db9eb0,16):
    n,z,a=u(o,'IIQ');a-=B
    assert 1<=n<=181 and z==0 and 0x1db7448<=a<0x1db9cb0
    dlist.append([hx(o),n,z,hx(a),order.get(o,''),sha(D[a:a+4*n])])
for i in range(24):
    b=D[mp+i];o=0x97a49c+4*b
    if ins(o)=='str wzr, [x1]':p=0
    else:
        p=int(ins(o).split('#')[-1],16);assert ins(o+4)=='str w0, [x1]'
    idpreset.append(p);regs=dict(ims[p]);handlers.append([i,slot[i],S[i][36],hx(b),hx(o),p,*calls[p][4:7],*[regs.get(n,'')for n in (1,5,22,28,*range(0x734,0x73b))]])
assert len(reg)==2483 and set(idpreset)==set(ims) and len(ims)==14
assert idpreset==[0,1,4,6,8,9,13,19,20,15,2,2,5,5,7,9,9,9,19,20,20,20,20,25]
write('ims_map','id slot h map handler preset desc body n MDSEL reg005 reg016 reg01C reg734 reg735 reg736 reg737 reg738 reg739 reg73A',handlers)
write('ims_jump','preset rel entry alt_or_log desc body n MDSEL peak',calls)
write('ims_desc','file n word04 body preset sha16',dlist)
write('ims_values','preset index file reg value',reg)
aa=src(mp,0x97a49c,jump,0x1db9d40)
for k in ['SEN4-0177','SEN5-0040']:cmp(k,'24 字节 map 逐项复核',master[k]['value'],D[mp:mp+24].hex(' ').upper(),src(mp))
note('SEN4-0178','map10→handler→描述符','0x23→0x97A528→preset2→MDSEL42，原厂值',src(mp+10,0x97a528))
note('SEN4-0179','统计跳转目标及长度','14 个不同 handler，13×12+8=164 B。preset0 仅 str wzr 和 ret。原文 15×12 不成立',aa,'差异')
cmp('SEN4-0180','26 个 s16 分支位移',master['SEN4-0180']['value'],' '.join(str(j) for j in u(jump,'26h')),src(jump))
note('SEN4-0181 SEN5-0043','连续描述符界限核查','最大连续相同结构 32 项=9 前+14 主+9 后。22/26 项描述均截断，末项在 0x1DB9EA0，count=3、ptr 指向 file 0x1DB9CA0。未证32项同属一个数组',src(0x1db9cb0,0x1db9ea0),'限定')
note('SEN-0009','分清 map 与主体','0x20BADC8 为 24 B 跳转偏移，主表从 0x1DB7500 起。14 实现、12 日志分支，13×181+130=2483',aa,'限定')
note('SEN4-0182','按 count 汇总，不含填充','2483×4=9932 B，峰值240，preset19/20 的 reg72A；无 ≥256',aa)
note('SEN5-0044','按主表逐对统计','有效9932 B，含表间对齐跨度0x26FC=9980 B，列长2900不覆盖全表。全局峰值240，仅 preset25 峰值238',aa,'差异')
v25=[v for r,v in ims[25]];assert (len(v25),max(v25),min(v25),v25.count(0))==(181,238,0,28)
note('SEN4-0183','按 preset25 逐项查数值','181 项，最大238，最小0，28个零值。邻接寄存器合并后 246/247=6080、24E/24F=6104、250/251=6104，不能以单值范围排除宽度编码',src(0x1db8060),'限定')
note('SEN4-0184','分派两臂目标追踪','0x73CA20 为非零臂，另有零臂至 0x73BFE0，均指同一描述符。未验证后级发送',src(0x73cf50,0x73d05c),'限定')
note('SEN4-0185','分派两臂目标追踪','14/14 非零臂调用 0x73CA20、零臂调用 0x73BFE0，引用同描述符。以 preset25 为例 0x73CF54 零臂到 0x73D05C，不能概括为 flag4=0 跳过装表',src(0x73cf50,0x73d05c),'差异')
for j in range(187,214):
    k=rid('SEN4',j);r=master[k];o=int(r['file_offset'],16);a=int(calls[25][5],16);i,rem=divmod(o-a,4);assert not rem and 0<=i<181
    cmp(k,f'preset25 条目{i}，核 reg 和 val',(int(r['register'].split(':')[-1],16),int(r['value'])),ims[25][i],src(o))
for p,j in [(19,214),(8,215)]:
    k=rid('SEN4',j);assert position(k,int(calls[p][5],16))
    check(k,'按 preset 聚合寄存器',f'preset{p} MDSEL={dict(ims[p])[1]}，734..73A='+seq(dict(ims[p])[r]for r in range(0x734,0x73b)),aa)
anchor('SEN5-0041',0x97a478,'mov w0','越界写入 u32 0x0000FFFF=65535，非 u32 -1，未把状态码作为返回值','差异')
note('SEN5-0042','24 次 map 和 26 次分派交叉检查','id→preset='+seq(idpreset),aa)
note('SEN5-0045','按寄存器键查 preset25','001/734/735/736/739/73A='+seq(dict(ims[25])[r]for r in [1,0x734,0x735,0x736,0x739,0x73a]),aa)
note('SEN5-0046','全模式分层','preset19/20 的 734/735=5/5。h1 的 3/1 只在 id23，其余九项为1/1。h3 也有3/1',aa,'限定')
anchor('SEN5-0047',0x73ca48,'cmp w6','0x73CA3C/+54 取 count/ptr，检查累计数 0x3FF。静态不证装表发生','限定')
anchor('SEN5-0079',0x982948,'cmp w2','resolver 24项，0x97A470 以23为末 id，0x97E270 扫24项')

# PD 请求与机身模式体的对应关系。
for i,j in ((13,15),(18,16)):
    k=rid('AF4',j);cmp(k,f'SDM{i} 窗和有效区',master[k]['value'],'/'.join(str(S[i][o])for o in (20,26,62,64)),src(so[i]))
note('AF4-0013 AF4-0014','核对 h 与 v','SDM13=1/1，SDM18=2/2。+26 对应 Vact 乘数 v，独立第二组 h2/v2 位于+28/+2A',src(so[13],so[18],0x8ae488),'限定')
for i,j in [(42,18),(30,19),(66,20)]:
    check(rid('AF4',j),'eSM→SDM→标志',f'eSM{i}→{T[i]}，h={S[T[i]][36]}，+8C/+8E={S[T[i]][140]&255}/{S[T[i]][142]}，不直接证明实际相位输出',src(0x209e810+4*i,so[T[i]]),'限定')
anchor('AF4-0017 AF3-0019',0xa13784,'mov x19, x2','0xA13C94 取 x19+24/+28 两个 u32，源是请求 payload。SDM +24/+26 是相邻 u16，不能直接认作同一结构','差异',src(0xa13784,0xa13c94,0x8a5c20))
anchor('SEN5-0066',0xa13c94,'ldp w5, w6','x19 源自 x2，0x8A5C20 计算 x3+4。此层不能直接称为 SDM 读取')
anchor('SEN5-0064',0xa13770,'cbz x2','0xA1E020 和 0xA1E0D0 的目标为 0xA13770。0xA13774 是第二条。此处仅验入口','限定')
note('AF4-0028 AF4-0175','入口地址','原行给 0xA13774，漏掉入口 0xA13770 空值判断',src(0xa13770,0xa1e020),'差异')
anchor('SEN5-0062 SEN5-0078',0x8a5b8c,'ldrb w0','x3=record+C4，+1=C5，0x8A5B94 为0返回。SDM +8C 经 0x98364C、0x896E84、0x8CDEC0 的条件写入，与 +8E 分离',ref=src(0x98364c,0x896e84,0x8cdec0,0x8a5b8c))
anchor('SEN5-0072',0x8a5d5c,'ldrb w0','第二路 x3=record+F8，读 [x3]，与第一路 [x3+1] 偏移不同','限定')
anchor('SEN5-0063',0xa1de3c,'tbz w0','bit0=0 进 0xA1DEB0，+18 与 64 比较。仅核校验路径与入口，未把后续函数计入本体','限定')
anchor('SEN5-0065',0xa13798,'ldp w22, w21','payload +18/+1C 与 +20 分别读 3 个 u32，SDM +94/+96/+98 为 u16',ref=src(0x983808,0xa13798))
for key,o,st in [('SEN5-0068',0x20e6388,'ActiveH(%d) > IntervalH'),('AF4-0026 SEN5-0069',0x20e8760,'lrsb/ldivhmix on'),('AF4-0027',0x20e87b0,'lrsb on')]:
    assert st.encode() in D[o:o+128].split(b'\0')[0];note(key,'核对错误串及条件范围',st+' 字符串存在，不证明每一模式实走该分支',src(o),'限定')
anchor('SEN5-0074 AF4-0021',0x5cc67c,'strb','写入低字节，未见限制为 bit0，2 与1不可按 bit0 推断。见 §119.36.1','差异')
anchor('AF4-0024',0x5cc688,'strb','同路径先在 0x5CC67C 写 +B64，再写 +998')
anchor('AF4-0025 SEN5-0075',0x205808,'ldrh','后续 0x20580C 调 0x5CC650。只证读点和调用')
anchor('SEN5-0076',0x204df4,'cmp','分支比较 0x5E。事件源由其它链路决定','限定')
note('AF4-0022','比对 H3 顶部更正与新章','旧 +E64 说法已撤销，4 项候选偏移 +C98/CA4/CB0/CBC，不能用状态值替代统计输出证据','HANDOVER/H3-取景监视.md L5，443 §119','差异')

# 光圈门及帧快照。比较 48 个存档半字，无设备依赖。
ft=q(0x374688);ep=u(0x374698,'Q')[0];assert ft==0x14f4df0 and ep==0x10f870000 and len(L)==96
ftab=u(ft,'28H');byidx=defaultdict(list)
for enc in range(-32768,32768):
    x=enc+42;i=0 if x<0 else 27 if x>2304 else 3*(x>>8)+(((x&255)*0xc0c0c0c1)>>38)
    assert all((0<=i<28, ((x&255)*0xc0c0c0c1)>>38==(x&255)//85))
    byidx[i].append(enc)
assert sorted(byidx)==list(range(28))
write('aperture','i file f100 raw_min raw_max gt800 gt1800',[[i,hx(ft+i*2),v,min(byidx[i]),max(byidx[i]),v>800,v>1800]for i,v in enumerate(ftab)])
diffs=[o for o in range(0x5c26,0x5c86,2)if u(o,'H',E)!=u(o-0x5c26,'H',L)]
assert diffs==[0x5c26] and L.count(b'\x08\x07')==3
write('gate_compare','offset rom_u16 archived_u16 equal',[[hx(o),u(o,'H',E)[0],u(o-0x5c26,'H',L)[0],o not in diffs]for o in range(0x5c26,0x5c86,2)])
a=src(0x374450,0x374688,ft);e=EEP+'@0x5C26 + '+LIVE
cmp('AF5-0005','经代码指针重读 28 项',master['AF5-0005']['value'],seq(ftab),a)
note('AF3-0001 AF4-0238 AF-0002','28×u16 与 65536 个编码核算',f'table={hx(B+ft)}，F×100={seq(ftab)}。实际覆盖下标0..27',a)
note('AF-0006','解字面量指针','0x3744B0 读 0x374688 指向 VA 0x11DF2ADF0，主表 VA 0x11CDB9E00 对应 file 0x383E00 首值 19，非100',a,'差异')
note('AF5-0006','静态与96 B存档逐半字对齐','48个 u16 中仅 +5C26 不同，静态800、存档1800。存档含 0x0708 共三次',e)
note('RR-0030','UTF-16 hex 解码，按 u16 LE 重读','前4值 '+seq(hx(x)for x in u(0,'4H',L))+'，第4项为0x6414，原表0x0550',LIVE,'差异')
note('AF5-0007','特殊门组分别对照原厂及存档','+5C40/42/46/7E=1800/1835/0/1800，48项对齐中各项相等',e)
note('AF-0004 AF-0005','EEP 原始值与实采比较','+5C26 静态800，存档1800。+5C40、+5C7E 均1800。未比较跨机型或实际 AF 通道',e,'限定')
note('AF5-0003 AF4-0069 AF5-0008','三路门限及最终返回','中间0/1/2，末端 (*ptr818 &16)非零强制0。0 只表示此门放行，2还可来自有符号曝光检查',src(0x374450,0x3745ec),'限定')
note('AF5-0004','指令常数与穷举','0xC0C0C0C1×lo8 右移38，0..255 每项等于 floor(lo8/85)。movk 在 0x374494',src(0x374490))
gate=[('ldrb','+706 bit2=0 时 0x37453C 读同一 ctx+720，主表写成 lens+720','差异'),('ldrb','cam+DE4 bit0=1 跳到 0x374524','吻合'),('ldrb','须先 DE4.bit0=1，CD5/CDB 非零才形成候选1，仍受末门限制','限定'),('ldr x3','cam+3070 指针取 +28/+2C/+2A','吻合'),('ldrsh','s16 编码加42，负数走首项','吻合'),('cmp','偏置后 x>2304 取 +36 即下标27','吻合'),('mov','C0C1 与高半 C0C0，umull 后 lsr 38','吻合'),('add','idx=3×(x>>8)+floor((x&255)/85)，非整段 x/85','吻合'),('ldrh','按 sxtw #1 读取半字，表地址由 374688 解出','吻合'),('cmp','cam+14F8==257 且 BA4>0x401F 进入特殊分支','吻合'),('ldrh','0x3744DC b.ls 走默认，特殊分支另需 14F8==257','限定'),('ldrh','默认800，存档1800。0x3745B4 b.hi，等号不过界','限定'),('ldrh','5C40 为特殊分支的兜底，值1800，具体条件见特殊分支更正','限定'),('ldrh','5C7E 的独立分支是 10A=1 且 D19≠0 且 1E2=0。另有 CA8=5 或 111=2 且(10A=1 或2A4=1)，原文布尔条件反向','差异'),('ldrsh','s16 门限1835，0x3745C8 b.lt 在 w5>1835 时形成候选2','吻合'),('ldrsh','s16 门限0，0x3745D4 cset gt 在 w6<0 时形成候选2','吻合'),('ldrb','先 ldr x1,[ctx,+818] 再读 *x1。csel w0,w0,wzr,eq 在 bit4=1 时强制0，原文反向并漏解引用','差异')]
for j,(pat,msg,res)in enumerate(gate,52):
    k=rid('AF4',j);anchor(k,int(master[k]['file_offset'],16),pat,msg,res)
anchor('AF4-0070 AF4-0143',0x3746a4,'bl #0x374450','包装6条，0x3746AC cset ne，为非0时返回真')
assert len(list(dis.disasm_lite(D[0x374450:0x374674],0x374450)))==137
note('AF4-0142','函数代码长度','0x374450..0x374670 含末条，137 条，共548 B',a)
for j in range(314,334):
    k=rid('AF4',j);r=master[k];o=int(r['file_offset'],16);v=u(o,'H',E)[0];assert v==int(r['value'])
    n={328:3,329:3,330:8,331:3}.get(j,1);msg=f'{hx(o)} u16={seq(u(o,f"{n}H",E))}'
    res='吻合'if j in [314,321,323,324]else'限定'
    if j==322:msg+='。ldrsh 和 s16 对比有据，直接命名 F18.35 缺缩放证据'
    elif j==317:msg+='。历史存档1800，800仅静态'
    elif j==314:msg+='。0x37C570 读出后相乘再右移5'
    elif j==333:msg+='。若居中线性宽高保留80%，面积为64%，未验实际画面'
    elif res=='限定':msg+='。仅核静态值与范围，语义不升级'
    check(k,'EEP 小端原值与相邻项',msg,EEP+'@'+hx(o),res)

# AF 判区、快照和帧环，控制流不等价于实机命中。
anchor('AF-0003 AF5-0009',0x388114,'bl','门非零早退。0x388144..15C 可跳 0x3882D0，不要求所有通过者都读图','限定')
quota=['门值写到独立的 x2+9C','门!=0 返回1','区数/模式/形态分别 +56/+B8/+58','0xF 在正常模式比较前即分流','mode6 或 cam+AA0=8→3882D0','网格步幅41','坐标减41/19','坐标加9/20','row×41+col，条件分支适用','x21 从第二参 x1 得，图基址为 x1+3188。status 来自第三参 x2，二者不可混用','有有效矩形但无命中才会记3','码4来自形态或区尺寸不合','0x38824C 分支首区有效即通过，首区无效且多区时可由第二区通过。原文任一为零即失败不成立','shape≤1 时已进入检查的区宽、高须有效，count>1 还查第二组。count=0 的录像支路可放行','码0仅表示资格，无区也能过。未证明帧产生了 PD','先查环再调用 3746A0。门非零即返回0','mode 在1..6 才索引表，越界令 w22=0','x20 取自全局对象，37DE40 返回写 status+C0，空则失败','mode≠5 则走 0x38A0C8→3768D0','两臂均 and 255 后 eor 1']
for j,msg in enumerate(quota,71):
    k=rid('AF4',j);anchor(k,int(master[k]['file_offset'],16),'.',msg,'差异' if j in (80,83) else '限定' if j in (79,81,84,85,86) else '吻合')
note('AF5-0011 AF3-0022','判区写值路径','0x388118 初存0/1/2，0x38828C/274 可设3/4，0只证本判据通过。录像路径可跳过图',src(0x388100),'限定')
note('AF5-0010 AF3-0018','带符号半格舍入','0x3881B0..1D4 对差值 d 用 (d+(d>0)) ASR 1，即半格向远离0取整。41×19 仅图分支',src(0x388180),'限定')
anchor('AF5-0014 AF4-0152',0x38a064,'bl','先查帧环，再调光圈包装，然后两路 388100 并取反。该函数不负责生成相位','限定')
anchor('AF4-0151',0x3882f0,'b ','入口到此125条，包括空区支路')
note('AF3-0020 AF4-0034 AF4-0153','两次拷贝复核','23条。+AEAC→+B0 拷0x30D8，+DF86→+3188 拷0x30B，目的区前后相邻',src(0x37dc50))
note('AF4-0035 AF4-0038 AF5-0012','复算字节预算','0x30B0=779×16，0x30D8=779×16+40。若两面每格各16，需24968 B，已超拷贝数12504。两面组织须区分每面步长与单次快照',src(0x37dc60,0x37d3dc),'差异')
anchor('AF4-0043',0x37d3dc,'mov','0x30B0 即单面 779×16。0x37D3FC 比较0x30B。两面在初始化层的布局不能套用单次快照','限定')
anchor('AF4-0036',0x37dc74,'mov','0x30B=779，第二段 +DF86→+3188')
anchor('AF4-0037',0x37dc90,'ldrh','+C000+1F84→+A8，+8→+AC。具体时序语义留待运行证据','限定')
anchor('AF4-0040',0x38a628,'bl','0x38A65C 尾转 37DCD0，实际入槽由下游处理','限定')
anchor('AF4-0154',0x38a65c,'b #0x37dcd0','入口至尾转共 0x40 B=16 条，非 98 条','差异')
anchor('AF4-0041 AF5-0013',0x37de44,'mov','按当前游标逆向扫最多16槽，负下标+16。比较槽+4 与输入+6C，相等再判有效字节。原文 frame&15 无此指令','差异')
anchor('AF4-0045',0x37c570,'ldrh','+4000+1C20=5C20，48 参与乘法后右移5')
note('AF3-0021','帧环字节预算','16×0x96B8=617344 B 是运行期容量，0x38A620 函数本身只有64 B',src(0x37de40,0x38a620),'限定')
anchor('AF4-0031',0x83cc40,'ldrh','0x83CCA0 非空参数跳转 83CC20，+1C 选 u16 T4，未复点调用数量','限定')
anchor('AF4-0032',0x83cd04,'ldr','+1C 索引 T0。0x34D870 经 83EC90 间接到此，不能从直接调用数推断 AF 不读模式','限定')
assert q(0x83cd10)==0x209e810 and q(0x83cc90)==0x20a2130 and u(0x34d8a0,'Q')[0]+28==u(0x374680,'Q')[0]+0x17e4
anchor('SEN5-0007',0x34d890,'ldrb','sp+17 为五字节 getter 输出 sp+13 的第5字节 +8E。0x37947C 通过前置条件后返回它，说明 +8E 有 pathB 判据用途','限定',src(0x379430,0x34d870,0x983630))

# 其它 WF07 数值表。只比较固件值、位置、单位换算，不赋予未证的用途。
iso=[];pairs=defaultdict(list)
for j in range(52):
    o=0x14f3e30+j*8;code,frac,val=u(o,'HhI');pairs[val].append((j,code,frac));iso.append([j,hx(o),code,frac,val])
    k=rid('AF4',184+j);assert position(k,o)
    cmp(k,'8 B 记录 HhI 解码',master[k]['value'],f'ISO={val};code={code};frac={frac}',src(o))
rep=[(v,j)for v,j in pairs.items()if len(j)>1];assert [v for v,j in rep]==[12800,25600,51200,102400,204800]
assert all(b[1]==a[1]+1 and a[2]==b[2]for v,(a,b) in rep)
write('iso','idx file code frac ISO',iso)
note('AF4-0182 AF4-0183 AF5-0019','按 8 B 遍历 ISO 布局','52 个 HhI，从 (2,-256,50) 到 (80,2816,204800)，47 个不同 ISO，416 B',src(0x14f3e30))
note('AF3-0002 AF4-0236','全部重复键分组','五对从 ISO12800 至204800，整数码相差1且 frac 相同。双增益含义未由重复键证明',src(0x14f3e30),'限定')
frac=u(0x14f4050,'84h');assert all(frac[i+6]==0 and all(frac[i+k]==-frac[i+k+1] for k in [0,2,4])for i in range(0,84,7))
write('fraction','file a b c d e f end',[[hx(0x14f4050+2*i),*frac[i:i+7]]for i in range(0,84,7)])
note('AF4-0237 AF3-0003 AF5-0021','对称性与边界检查','160 B 仅 80 个 s16，最后一组中途截断。追加 0x14F40F0..F7 的 1280/−1920/1920/0 后正好12组×7半字=168 B，紧邻 ae_rec.c。逻辑总长需消费者确认',src(0x14f4050,0x14f40f0),'限定')
for j in range(4,16):
    k=rid('AF3',j);r=master[k];o=int(r['file_offset'],16);v=r['value'];st=D[o:o+128].split(b'\0')[0]
    if j in (13,14):
        check(k,'比较完整名称',f'{hx(o)} 对应 {st.decode()}。0x2192FA0 为 calcStatAeAwb，0x2192FC0 为 StatAeAwb，两行互换',src(o),'差异')
    else:check(k,'字符串锚点复核',f'{v} 在所列偏移字符串中'+('出现。仅核名称' if v.encode() in st else '未出现'),src(o),'限定' if v.encode() in st else '差异')
wb=[]
for j in range(27):
    o=0x1cb8398+24*j; K,mi,pa,pb=u(o,'IIQQ');assert pa-ep==0x300+4*j and pb==pa+2
    av,bv=u(pa-ep,'HH',E); k=rid('AF4',241+j);assert position(k,o)
    assert mi==(65536000000+K//2)//K
    wb.append([j,hx(o),K,mi,mi/65536,hx(pa-ep),av,hx(pb-ep),bv,av-bv]);assert not j or (av>wb[-2][6]and bv>wb[-2][8])
    cmp(k,'mired Q16与EEP指针对查',master[k]['value'],f'K={K};mired={mi/65536:.2f};A={av};B={bv}',src(o)+' + '+EEP+'@'+hx(pa-ep))
write('awb','idx file K mired16 mired A_off A B_off B A_minus_B',wb)
wbsrc=src(0x1cb8398)+' + '+EEP+'@0x300'
note('AF4-0239 AF5-0020 AWB2-0002 AF-0720','27 项双指针回溯及 Q16 换算','K=1800..11500。27/27 mired16=round(65536000000/K)，A/B 指针到连续半字对',wbsrc)
note('AF4-0240 AF-0723 AWB2-0001','27 对温度数据单调性','A 1158→2602，B 799→2294，均严格递增。+300..36B，108B',wbsrc)
note('AF-0721','首项定点数值','1800K，mired16=0x22B8E39，实际555.55556，若保留两位四舍五入为555.56',wbsrc,'限定')
note('AF-0722','27 项边界','首地址加648=0x1CB8620，其后首两字 '+seq(hx(x)for x in u(0x1cb8620,'II')),wbsrc)
note('AF-0724','末项小端方向','2294=0x08F6，低字节在+36A，+36B为高字节08，原行低字节说法颠倒',wbsrc,'差异')
note('AF-0725','5000K 对应值','第12项+32C A=2060 B=2054。固定参考用途未由表独立证明',wbsrc,'限定')
note('AWB2-0012','A−B 对照','4500K 为 −14，5000K 为 +6，符号改变发生于两点间',wbsrc)

# 存档 146 个 TLV 及 schema 复核。输出只含聚合统计。
samples=[];subset=defaultdict(set); stmp=[]
for folder in ['pdaf_verify','rmread']:
    for f in sorted((WD/folder).rglob('*.bin')):
        if f.stat().st_size!=4936:continue
        data=f.read_bytes();o=0;tags=[];row=[]
        while o<len(data):
            t,n=u(o,'II',data);assert 0<n<=4936-o-8
            tags.append((o,t,n));row.append(data[o+8:o+8+n]);o+=8+n
        assert o==4936 and len(tags)==13 and (not samples or tags==stmp)
        samples.append(row);stmp=tags
        if f.parent.name.startswith('frames'):subset[f.parent.name].add(sha(data))
assert len(samples)==146 and len(subset)==3 and all(len(t)==3 and t==subset['frames'] for t in subset.values())
assert u(0xb4228,'IIHHIQ',P)==(0x1000010,0,0,0,13,0)
assert all((r[0]==bytes(4))==any(r[1]) and not any(r[1][8:]) and not any(r[2][18:]) and not any(r[9]+r[10]) for r in samples)
assert all((u(4,'H',r[2])[0]==3)==(u(0,'H',r[7])[0]==1)for r in samples)
TL=[]
for j,(o,t,n)in enumerate(stmp):
    pos=0xb4240+24*j;t2,ty,knd,size,count,p=u(pos,'IIHHIQ',P);assert t2==t==0x1000011+j
    v=[r[j] for r in samples];non=sum(map(any,v));histo=Counter(int.from_bytes(b,'little') for b in v)if n<=4 else Counter()
    hist=seq(f'{hx(a)}×{cnt}'for a,cnt in sorted(histo.items()))
    msg=f'tag {hx(t)} 头 {hx(o)}，payload {hx(o+8)} 长{n}，非零 {non}/146，'+(hist or f'{len(set(v))} 种内容')
    TL.append([hx(o),hx(t),n,non,len(set(v)),hist,hx(pos),ty,knd,size,count,int(bool(p))])
    key=rid('AFTLV',j+2);assert int(master[key]['register'],16)==o
    check(key,'146 份 TLV 链式步进并比对 schema',msg,FR+' + '+PB+'@'+hx(pos))
    check(rid('AF4',293+j),'146 份 TLV 长度与值分布',msg+('。本组无 0x0531，旧样本独立' if j==12 else ''),FR,'限定' if j in [1,2,6,10,12]else'吻合')
    check(rid('AFTLV',15+j),'按标签统计，语义不外推',msg+('。+4 取3共129，取0共17，+18字节至末均0' if j==2 else ''),FR,'限定')
    k=rid('AFTLV',29+j);assert int(master[k]['register'],16)==pos
    check(k,'postboot5 逐成员解 IIHHIQ',f'tag={hx(t)} type={ty} kind={knd} size={size} count={count} ptr={hx(p)}。数据在 postboot5，component 标作 app',PB+'@'+hx(pos),'差异')
write('tlv','header tag length nonzero distinct histogram schema_file type kind size count ptr_present',TL)
note('AFTLV-0001 AF4-0291 AF4-0292 AF5-0025','完整帧解析','146 份均13个头+4832 B 载荷=4936，首项 tag 0x1000011，长4',FR)
note('AF5-0026','固件 schema 组头和成员','组头 0xB4228 count13，首成员 0xB4240，步长24，全部 tag 与存档一致',PB)
note('AFTLV-0028','核组件归属','组头位于 14_postboot5_r_2.bin，0xB4228 count13。主表 component 为 app',PB,'差异')
note('AF5-0027','检查三组帧文件内容集合','frames/frames_APSC/frames_FF 各 41 份，三组均相同的3种内容，1A/1B 均全0，无法证明运行期状态',FR)
note('AF5-0028','比较 350 B 载荷','146 份中 129 份 +4=3、14个非零字节，17份 +4=0、13个非零字节。+18 字节以后均0，不含可核实坐标',FR,'限定')

# LVDS：从代码恢复打印的 x2 地址和 x1 名字，核实 x19+立即数读值。
lv=[];dis.skipdata=True
def addr(stream,i):
    page=int(stream[i-1][3].split('#')[-1],16);r=stream[i][3]
    return page+(int(r.split('#')[-1][:-1],0) if '#'in r else 0)
for ch,start in enumerate([0xf143a0,0xf171e0,0xf1a020,0xf1ce60]):
    stream=list(dis.disasm_lite(D[start-0x1910:start-32],start-0x1910));chbase=0x16000c00+ch*512;head=258+96*ch
    seen=[]
    for j,(a,n,m,r)in enumerate(stream):
        if not(m=='ldr' and r.startswith('x2, [x0') and stream[j-1][2]=='adrp'):continue
        pa=addr(stream,j);nm=addr(stream,j+2);assert nm==pa+8
        nameo=q(nm);name=D[nameo:nameo+100].split(b'\0')[0].decode();assert name.startswith(f'IO_PRO.SEN.LVDS[{ch}].')
        mmio=u(pa,'Q')[0];val=int(stream[j+5][3].split('#')[-1][:-1],16)+0x16000000
        assert mmio==val and stream[j+5][3].startswith('w3, [x19,') and stream[j+6][3].startswith('w4, [x19,')
        i=len(seen);seen.append(mmio);k='';old=''
        if i in range(1,94):
            k=rid('HW',head+1+i);old=master[k]['register'];assert int(master[k]['file_offset'],16)==nm and int(old,16)==u(nm+8,'Q')[0]!=mmio
            check(k,'从打印 x2/x1 和 x19 取值地址三方配对',f'{name} 实为 {hx(mmio)}，原表 {old} 是后一名称的地址。x2 文件字面量位于名字前8B',src(a,a+8,a+20,pa,nm),'差异')
        lv.append([ch,i,name,hx(mmio),hx(a),hx(pa),hx(nm),hx(a+20),old,k])
    assert len(seen)==95 and seen[0]==chbase and seen[-1]==chbase+0x17c and len(set(seen))==95
    check(rid('HW',head),'通道名表及跨度',f'ch{ch} 首址 {hx(chbase)}，通道跨度512，每路95项。最后地址 {hx(seen[-1])}',src(start-32))
    check(rid('HW',head+1),'首两项实参复核',f'{hx(chbase)} LVDSTRG，{hx(chbase+4)} LVDSPAEN。+0/+4 均有名称',src(start-32,start-24,start-8,start),'差异')
    check(rid('HW',head+95),'末项边界复核',f'末项 EABO[3].word[1] 位于 {hx(seen[-1])}，+180 后无本段名称，保留语义未证',src(start+93*16),'限定')
write('lvds','ch i name address code_pa addr_slot name_slot code_read old_addr rid',lv)
cross=OUT.parent/'03_ISP/calls.csv'
if cross.is_file():
    with cross.open(encoding='utf-8-sig') as h:
        peer={(r['name'],int(r['pa'],16),int(r['name_slot'],16),int(r['pa_slot'],16)) for r in csv.DictReader(h) if r['name'].startswith('IO_PRO.SEN.LVDS[')}
    assert {(r[2],int(r[3],16),int(r[6],16),int(r[5],16))for r in lv}==peer
    print('LVDS peer cross-check',len(peer))
dis.skipdata=False
anchor('HW-0732 SEN4-0242 SEN4-0243',0x1087958,'bfxil','0x1087958/5C 插入低14位并写 +54/+58，分别为 LHSADD、LHSIZE')
anchor('HW-0733 SEN4-0247',0x10931c8,'b #0x1087950','ch≤3，参数裁为16位。0x10931D8 读出基址0x16000000，加0xC00+ch×512 后尾转')
anchor('HW-0734 SEN-0015',0xac16bc,'bl #0x10931a0','0xAC1574/15E4/1654 比较3、0x3000、0x3FFF')
anchor('HW-0735 SEN4-0248',0x10100e4,'ldr','首参数与配置+8 都为0才进入主体。未测运行期 gate','限定')
anchor('HW-0736 SEN4-0246 SEN5-0055',0x108bd08,'str w1','两次循环各写15个32位字，源 +14..8A，另取 +10 写 +C0。0xC4 为输出占用范围，输入 x1 的类型须另证','限定')
note('SEN4-0244 SEN4-0245','24 项 area 常量一致','+00 四个 u32 零，+10 四个 u16 零，+18 四个 u16 16',src(0x20bd120,0x20c44b0))
anchor('SEN4-0241',0x1010100,'ldr x23','+10 得 bigcfg，复核 +160/180/278/28C/2A4/2BC/2EC/304/352/384..398 的 add/ldr 操作数。完整语义未证','限定')
for i,off in [(239,10),(240,42)]:
    k=rid('SEN4',i);bg=u(0x20c44b0+11*40+16,'Q')[0]; assert int(master[k]['va'],16)==bg+off
    check(k,'按描述符算运行期字段地址',f'id18 slot11，bigcfg+{hx(off)}={hx(bg+off)}。SDM18 H_total=3052，非现场内存读回',src(0x20c44b0+11*40+16,so[18]+30),'限定')
anchor('SEN4-0237',0x83b2c4,'ldr w0','从 +8 取 eSM。T0 消费者 83CCF0 从上下文 +1C 索引','限定')
anchor('SEN4-0042',0x982d70,'ldp','批读 +68/+70 作为比较输入，未证唯一性','限定')
anchor('SEN4-0045',0x97b3d0,'lsr','11..22 各支路常量分布见 0x97B3C4..5F8，读取 +40 右移1。原列代码跨度256不足以覆盖全部','限定')
anchor('SEN5-0077',0x1589b8,'ldrh','字面量 1589C0 指向 '+hx(u(0x1589c0,'Q')[0])+'，仅证读取宽度与地址','限定')
note('AF-0015','对照 24 项与光圈门和路径 B','h=1 有10项而 +8E 仅4项，+8C 另判。0x374450 和 0x379430 属不同条件，不能单由 h、光圈推出 AF 结果',src(0x374450,0x379430,0x983630),'限定')
def finish():
    targets=list(csv.DictReader((OUT/'targets.csv').open(encoding='utf-8')))
    assert len(targets)==103 and all(t['rid'] in master and t['module']=='app' and not ins(int(t['offset'],16)).startswith('udf')for t in targets)
    assert all(len(x)==5 and all(x)for x in checks)
    write('rid','rid test result detail source',sorted(checks))
    print('unique',len({z[0] for z in checks}),Counter(x[2]for x in checks))
    print('WF counts',Counter(master[k]['workflow']for k in {z[0]for z in checks}))
finish()
