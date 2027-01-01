"""Offline V27 ISP cross-check. Python3 + capstone 5. No device or emulator access."""
from pathlib import Path
from collections import defaultdict as DD, Counter as C
from functools import lru_cache
import struct, csv, re, hashlib, capstone, io
O=Path(__file__).resolve().parent
R=O.parents[3]; D=R/'analysis/443-data'; P=R/'analysis/443-S5M2X_V27_交付包'
E=P/'36_全面深挖20261213/04_ISP拍照/evidence'
AP='work/compress_pr_app.bin'; A=(R/AP).read_bytes(); VA=0x11ca36000
assert len(A)==36160000 and hashlib.sha256(A).hexdigest().startswith('75a4946f')
def rd(p):
    with p.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def out(name,cols,rows):
    f=io.StringIO(newline='');w=csv.writer(f,lineterminator='\n');w.writerow(cols.split());w.writerows(rows)
    dest=O/(name+'.csv');data=f.getvalue().encode('utf8')
    if not dest.exists() or dest.read_bytes()!=data:dest.write_bytes(data)
def h(n):return '' if n is None else f'0x{n:X}'
def u(i):return struct.unpack_from('<I',A,i)[0]
def q(i):return struct.unpack_from('<Q',A,i)[0]
def text(v):
    j=v-VA
    return A[j:j+150].split(b'\0')[0].decode('ascii','ignore') if 0<j<len(A) else ''
master={r['rid']:r for r in rd(P/'05_数据/master_rows.csv')};tests=[]
def test(rid,method,result,detail,src=AP):
    assert rid in master and result in ('吻合','差异','限定','未决')
    tests.append((rid,method,result,detail,src))
# Rebuild print args. Check both tail BR and BLR, ADR as well as ADRP. For
# variable pipe prints, x4 is evaluated at unit=0 and the shift recorded separately.
def prints():
    for pc in range(0xe00000,0x1010000,4):
        if u(pc)&0xfffffc1f not in (0xd63f0000,0xd61f0000):continue
        x={};slot={};shift=site=width=0
        for j in range(pc-108,pc,4):
            w=u(j);rd0=w&31;rn=w>>5&31;rm=w>>16&31;im=w>>10&4095
            if w&0x1f000000==0x10000000:
                k=(w>>5&0x7ffff)*4+(w>>29&3); k=k if k<1<<20 else k-2**21
                x[rd0]=(j&-4096)+(k<<12) if w>>31 else j+k
            elif w&0xffc00000==0xf9400000 and rn in x and 0<(t:=x[rn]+im*8)<len(A)-8:
                x[rd0]=q(t);slot[rd0]=t
            elif w&0xff000000==0x91000000 and rn in x:x[rd0]=x[rn]+(im<<(12 if w&0x400000 else 0))
            elif w&0xff000000==0x8b000000 and rn in x and rm in x:x[rd0]=x[rn]+x[rm]
            elif w&0xffc00000==0xd3400000:x[rd0]=0;shift=64-(w>>16&63);site=j
            elif w&0xfffffc1f==0xd63f0000 or w&0xfc000000==0x94000000:x.clear();slot.clear();shift=site=width=0
            if rd0==3 and w&0xbfc00000==0xb9400000:width=64 if w>>30==3 else 32
        n=text(x.get(1,0))
        if not n.startswith('IO_'):continue
        dyn=n.endswith('[');suffix=text(x.get(3,0)) if dyn else '';ar=4 if dyn else 2
        yield n,x.get(ar),pc,slot.get(1),slot.get(ar),width,shift,site,suffix
old={r['name']:int(r['addr'],16) for r in rd(P/'23_ISP寄存器字典/registers_clean.csv')}
fixed=DD(dict);dyn=DD(dict);bad=[];at=DD(set); records=[]
for n,a,pc,sp,ap,bits,shift,site,suf in prints():
    if not a or not 0x16000000<=a<0x17000000:bad.append((n,pc));continue
    if n.endswith('['):dyn[n][a,suf]=(site,shift,pc,ap)
    else:
        fixed[n][a]=pc;at[a].add(n);records.append((n,a,pc,sp,ap,bits))
assert not bad
print('fixed',len(fixed),len(at),len(records),sum(map(len,fixed.values())),C(len(v) for v in fixed.values()))
out('calls','name pa print_file name_slot pa_slot load_bits in_old',[(n,h(a),h(pc),h(sp),h(ap),bits or '',int(old.get(n)==a)) for n,a,pc,sp,ap,bits in records])
def block(n):return '.'.join(n.split('.')[:3]) if n.startswith('IO_PRO.') else n.split('[')[0].split('.')[0]
fixed_pa=set(at);var=[]
for pre,dct in dyn.items():
    for (a,suf),(site,shift,pc,ap) in sorted(dct.items()):
        n=pre+'0'+suf;at[a].add(n);var.append([n,h(a),h(1<<shift),h(site),h(pc),h(ap)])
out('unit0','name pa stride shift_file print_file base_slot',var)
print('dyn',[(n,len(v),len(set(a for a,s in v)),C(k for _,k,_,_ in v.values())) for n,v in dyn.items()])
pa17={};pa11={};pages=[];cnt={};own=DD(set)
for a,names in at.items():
    own[a].update(names)
    for n in names:
        if '.dword' in n:own[a+4].add(n+'(hi)')
for tag,folder,view in [('17','ISP/base',pa17),('11+','20261207',pa11)]:
    for p in sorted((R/'work/realread'/folder).glob('page_16*.bin')):
        a=int(p.stem[5:],16)
        if a>=0x16440000 and a!=0x1668c000:continue
        buf=p.read_bytes();dup=P/('17_ISP页' if tag=='17' else '11_真机服务模式')/p.name
        if dup.exists():assert buf==dup.read_bytes()
        vals=struct.unpack('<256I',buf);nz=sum(bool(v) for v in vals);cnt[tag,a]=nz
        view.update((a+4*i,v)for i,v in enumerate(vals))
        addrs=range(a,a+1024,4);covered=sum(i in own for i in addrs);unknown=sum(i not in own and bool(view[i]) for i in addrs)
        pages.append([tag,h(a),nz,covered,unknown,hashlib.sha256(buf).hexdigest()[:12],str(p.relative_to(R)),int(dup.exists())])
        if tag=='17':
            rid=f'ISP-{(a-0x16000000)//1024+1:04d}';r=master[rid];assert int(r['value'])==nz and int(r['register'],16)==a
            assert all(view[a+int(k,16)]==int(v,16) for k,v in re.findall(r'\+0x(\w+)=0x([a-fA-F0-9]+)',r['meaning']))
            msg={3:'SG[0..3]，旧称 LVDS，实际 LVDS 起点 0x16000C00',13:'LDIV 每路42名，旧称40',15:'LNR 每路49名，旧称约47'}.get(int(rid[-2:]),'')
            test(rid,'原页小端u32+固件名表','差异' if msg else '吻合',f'{h(a)} 非零{nz}/256，命名或显式高半{covered}字。{msg}',str(p.relative_to(R)))
out('pages','batch pa nz named_words nonzero_no_name sha12 source copy_equal',pages)
out('words','pa base17 service_dec7 changed names',[(h(a),h(pa17.get(a)),h(pa11.get(a)),int(pa17[a]!=pa11[a]) if a in pa17 and a in pa11 else '', '|'.join(sorted(own.get(a,()))))for a in sorted(pa17.keys()|pa11.keys())])
print('pages',len(pages),len(pa17),len(pa11),len(pa17.keys()&pa11.keys()),sum(pa17[a]!=pa11[a] for a in pa17.keys()&pa11.keys()))
def values(m,keys):return '|'.join(h(m[a]) for a in keys if a in m)
dic=[]
for n,a in old.items():
    f=fixed.get(n,{});status='前缀' if not f else '错配' if a not in f else '同名多址' if len(f)>1 else '对应'
    dic.append((n,h(a),status,'|'.join(map(h,f)),'|'.join(map(h,f.values())),values(pa17,f),values(pa11,f),'|'.join(sorted(at.get(a,())))))
out('dictionary','name old_pa verdict print_pa call_file base17 dec7 names_at_old_pa',dic)
print('dict',C(x[2] for x in dic),'page hits',sum(a in pa17 or a in pa11 for a in old.values()),sum(a in pa17 or a in pa11 for n,a in old.items() if a in fixed.get(n,{})))
blocks=[]
for r in rd(P/'23_ISP寄存器字典/blocks.csv'):
    b=r['block'];L=[a for n,a in old.items() if block(n)==b];N=[n for n in fixed if block(n)==b];U={a for n in N for a in fixed[n]}
    assert (len(L),min(L),max(L))==(int(r['reg_count']),int(r['addr_min'],16),int(r['addr_max'],16))
    blocks.append((b,len(L),h(min(L)),h(max(L)),len(N),len(U),len(U&pa17.keys()),len(U&pa11.keys()),len(U-(pa17.keys()|pa11.keys()))))
out('blocks','block old_n old_min old_max print_names print_pa base17 dec7 unsampled_pa',blocks)
for i,key in enumerate('CNR AF[0] AF[1] SDC PHYCTL SENTOP AEAWB HIST FLCK OBD OBT P2M PWCH PRCH PTG FSHD AFPB LRSB LINKMG LBUF PG SG M2P'.split(),1):
    rid=f'ISPD-{i:04d}';r=master[rid];prefix='IO_CNR.' if i==1 else ('IO_PRO.STAT.' if i in (2,3,7,8,9,20,21) else 'IO_PRO.SEN.')+key
    names=[n for n in fixed if n.startswith(prefix)];addrs={a for n in names for a in fixed[n]};oldn=sum(n.startswith(prefix) for n in old)
    test(rid,'块级命名数/地址去重','差异' if len(names)!=int(r['value'].split()[0]) else '吻合',f'{key} 旧CSV {oldn}名，打印{len(names)}名/{len(addrs)}址 {h(min(addrs))}..{h(max(addrs))}，采到{len(addrs&(pa17.keys()|pa11.keys()))}址')
for i,offsets in {44:[0x220],45:[0x210,0x214,0x218,0x21c],46:[0],47:[0,4,8],49:[16,40,48],50:list(range(0x28,0x40,4)),51:[4,8,12,24,32],52:[4,8,12],53:[4,8,12,28],54:[8,12,16,20,256,260,264,268,272],55:[4,16,20,64],56:[8,12,16,24,32],57:[8,16,32,36],58:[0,4,8,16,100,128,160],59:[0,32,36],62:[0]}.items():
    rid=f'RR-{i:04d}';r=master[rid];a=int(r['register'][:10],16)&-1024
    detail=' '.join(f'+{h(j)}={h(pa11[a+j])}' for j in offsets)
    extra={46:'首25字为0，不足证只写',49:'另有 +0x28=3',55:'若按32个字，+0x40非零。按32字节则无冲突',62:'三页各256字全0，不能推出整个 pipe 状态',50:'同名打印相邻两字，H/V 语义未由原页证明',58:'与17页 +0x10=3050 不同'}.get(i,'')
    if i==62:assert not any(pa11[a+j]for a in (0x16380000,0x16382000,0x16382c00)for j in range(0,1024,4))
    if i==46:assert not any(pa11[a+j] for j in range(0,100,4))
    test(rid,'服务模式原页读值','差异' if i==49 else '限定' if extra or i in (52,53) else '吻合',f'{h(a)} {detail}。{extra}',r['evidence'])
test('RR-0027','原页计数','吻合','四页非零数 '+str([cnt['11+',0x16000000+i*4096]for i in range(4)]),'work/realread/20261207/page_1600*.bin')
grp=C();writers=C()
for i,r in enumerate(rd(D/'64-r2y-regs/regs.csv'),1):
    rid=f'R2YREG-{i:04d}';mr=master[rid];n=r['name'];a=int(r['addr'],16); b,pc=next(iter(fixed[n].items()));mirror=n.replace('[0]','[1]',1)
    assert b+0x80000 in fixed[mirror] and int(mr['register'],16)==a and n in mr['meaning']
    grp[r['group']]+=1;writers[r['group']]+=bool(r['writer'])
    test(rid,'打印名称/地址/双pipe','吻合' if a==b else '差异',f'{n} 原{h(a)}，file {h(pc)} 打印{h(b)}，pipe1 {h(b+0x80000)}，原页{h(pa11.get(b)) or "未采"}。仅名称与地址')
print('r2y',len(grp),sum(writers.values()),writers['OUT'])
# Function and instruction anchors for offline decompilation. Associate shared
# entry points with all relevant master records. Dump sites only resolve names.
targets=[]
def anchor(rid,pc,topic):
    assert rid in master and pc%4==0 and 0<pc<0x1800000
    targets.append((rid,'app',h(pc),topic))
for rid,fs,name in [
 ('ISP-0013',[0x1089280,0x1089350,0x1089240,0x10944d0,0xA85028,0xA13770,0xD51830],'LDIV参数和门控'),
 ('ISP-0015',[0x10893d0,0x10893e0,0x1089880],'LNR启停与状态'),
 ('ISP-0010',[0x10888b0],'MIPID控制'),('ISP-0011',[0x1089060],'MPIMBRD控制'),
 ('WGT-0004',[0x10A6590,0x109cc10,0x109cc40,0x109cc70,0x109cca0,0x81c490],'WGT参数和单比特使能'),
 ('WGT-0002',[0x10afc1c],'FGRCTL'),('WGT-0003',[0x10afcbc],'SECCTL'),
 ('WGT-0014',[0x827d60],'R2Y调度'),('WGT-0015',[0x81ce10,0x10a07a0,0x10a63e0],'MC入口'),
 ('B2BIT-1085',[0x107ef60,0x107efb0,0x107f3d0,0x107f450],'B2BTOP未决位域'),
 ('B2BIT-1091',[0x108351c,0x107f034,0x107f090],'PWCH和PRCH通道对应'),
 ('B2BIT-1093',[0x108a248,0x108a26c],'PZOFST位宽'),('B2-0079',[0x8114f0],'ELF参数builder'),
 ('ISP-8006',[0x109cb50],'RAMAEN'),('ISP-8007',[0x10b3f00],'RSZ写者'),
 ('ISP-8008',[0x1052640],'CNR OTF'),('ISP-8009',[0x1051940],'CNR OFL'),
 ('B2-0092',[0x104c3d0,0x104c400,0x104f030],'B2R setter'),
 ('ISP-8015',[0xea5c18,0xea5c5c,0xea5ca8],'AKICK A2打印地址复用'),
 ('RR-0050',[0x1052640],'CNR阈值')]:
    for pc in fs:anchor(rid,pc,name)
for rid,r in master.items():
    if rid.startswith('B2M-'):
        m=re.search(r'(?:helper|site)=(0x[\da-fA-F]+)',r['evidence'])
        if m:anchor(rid,int(m[1],16),'B2B helper或store '+r['value'])
    if rid.startswith('B2BL-'):anchor(rid,int(r['file_offset'],16),'历史写入PC '+r['pa'])
    if rid.startswith('IPUF-') and (m:=re.match(r'func_(0x[0-9A-Fa-f]+)',r['meaning'])):anchor(rid,int(m[1],16),'IPU参数函数')
    if rid.startswith('CEC-') and 'file/size/args' in r['meaning']:anchor(rid,int(r['register'],16),r['meaning'].split(' ')[0])
    if rid.startswith('R2YIQ-') and 7<=int(rid[-2:])<=23 and (m:=re.search(r'file (0x[0-9A-Fa-f]+)',r['meaning'])):anchor(rid,int(m[1],16),'IQ '+r['meaning'].split('：')[0])
for i,r in enumerate(rd(D/'64-r2y-regs/regs.csv'),1):
    rid=f'R2YREG-{i:04d}';g=r['group'];n=r['name'];a=int(r['addr'],16)
    if g=='MC':anchor(rid,0x10a63e0 if a>=0x16301c88 else 0x10a07a0,'MC '+n)
    elif g=='WGT':anchor(rid,0x10a6590,'WGT '+n)
    elif r['writer']:anchor(rid,int(r['writer'].split()[0],16),'上游或写者 '+n)
    elif g=='AKICK':anchor(rid,next(iter(fixed[n].values())),'AKICK打印 '+n)
for i,sub in enumerate(('FF[0]','LGM','MTX','FSHD','P2M[0]','PWCH[0]','PGAIN2R'),1086):
    pc=next(v[0]for (a,s),v in dyn['IO_PRO.B2B['].items() if s.split('.')[1]==sub)
    anchor(f'B2BIT-{i:04d}',pc,sub+'打印参数')
print('targets',len(targets),len(set(t[2] for t in targets)))
out('targets','rid module offset topic',list(dict.fromkeys(targets)))

md=capstone.Cs(capstone.CS_ARCH_ARM64,capstone.CS_MODE_ARM);md.detail=True
@lru_cache(None)
def ins(pc):return next(md.disasm(A[pc:pc+4],pc),None)
def rn(name):return name.replace('w','x',1) if name.startswith('w') else name
def fieldstr(fields):return '|'.join(f'b{l}..{l+w-1}={src}@{h(pc)}'for l,w,src,pc in sorted(fields))
def mask(fields):
    m=0
    for l,w,src,pc in fields:m|=((1<<w)-1)<<l
    return m
# Backward slice in the same basic block only. Incoming param references describe
# the register in the load instruction, not an assumed C structure offset.
@lru_cache(None)
def slice_store(pc):
    store=ins(pc); assert store and store.mnemonic in ('str','stur'),(hex(pc),store)
    rt=store.op_str.split(',')[0];reg=rn(rt);limit=32 if rt[0]=='w' else 64
    region=[]
    for k in range(pc-4,pc-4*161,-4):
        i=ins(k)
        if not i or i.mnemonic in ('bl','blr','b','br','ret','cbz','cbnz','tbz','tbnz','udf') or i.mnemonic.startswith('b.'):break
        region.append(i)
    pending={};known={};last={}
    for i in reversed(region):
        op=i.mnemonic;vals=i.op_str.split(', ');dest=rn(vals[0]);x=i.address
        if not re.fullmatch(r'x\d+',dest):continue
        if op.startswith('st') or op in ('cmp','cmn','tst','ccmp'):continue
        if op in ('bfi','bfxil','bfc'):
            l,w=[int(v[1:],0) for v in vals[-2:]]
            src='0' if op=='bfc' else known.get(rn(vals[1]),vals[1])
            if op=='bfxil' and l:src+='>>'+str(l);l=0
            oldf=pending.get(dest,[])
            pending[dest]=[f for f in oldf if f[0]+f[1]<=l or f[0]>=l+w]+[(l,w,src,x)]
        elif op=='lsr':
            s=int(vals[-1][1:],0);pending[dest]=[(l-s,w,src,pp) for l,w,src,pp in pending.get(rn(vals[1]),[]) if l>=s]
        elif op=='mov' and vals[1][0] in 'wx':pending[dest]=pending.get(rn(vals[1]),[])[:]
        else:pending[dest]=[]
        if op in ('ldp','ldpsw'):pending.pop(rn(vals[1]),None);known[rn(vals[1])]='pair2@'+h(x)
        known[dest]=op+' '+','.join(vals[1:]) if op.startswith('ld') else vals[0]
        last[dest]=op+'@'+h(x)
    return tuple(f for f in pending.get(reg,[]) if f[0]+f[1]<=limit),last.get(reg,'?'),limit
B=0x16200000;BR=0x16220000
names={a:s for (a,s) in dyn['IO_PRO.B2B[']}; subs=DD(list);high={};bm=[]
for a,s in names.items():
    subs[s.split('.')[1]].append(a)
    if '.dword' in s:high[a+4]=a
assert not names.keys()&high.keys()
def norm(a):return high.get(a,a)
def bname(a):return names.get(norm(a),'')
for k,r in master.items():
    if k.startswith('B2BIT-') and r['meaning'].startswith('REG.'):
        a=int(r['register'],16);s=names[a];site,sh,pc,ap=dyn['IO_PRO.B2B['][a,s]
        ok=(s==r['evidence'].split('suffix ')[-1] and site==int(re.search(r'site file (0x\w+)',r['evidence'])[1],16) and ('d64' in r['meaning'])==('.dword' in s))
        test(k,'dump实参/宽度/单元步长','吻合' if ok else '差异',f'{h(site)}→{h(pc)} {h(a)}+unit×{h(1<<sh)} {s}。原页首字{h(pa11.get(a)) or "未采"}')
    if k.startswith('B2BIT-') and r['meaning'].startswith('SUB.'):
        sub=r['meaning'][4:].split('：')[0];v=subs[sub];n64=sum('.dword' in names[a] for a in v)
        test(k,'子块范围/宽度分解','吻合' if 'n='+str(len(v)) in r['meaning'] else '差异',f'{sub} {h(min(v))}..{h(max(v))} = {len(v)-n64}个32位+{n64}个64位。只核结构')
    if k.startswith('B2-') and 13<=int(k[-2:])<=52:
        pre,sub=r['meaning'].split('：')[0].split('.',1);L=subs[sub] if pre=='B2B' else [a for a,s in dyn['IO_B2R['] if s.split('.')[1]==sub]
        vals=[int(v,16) for v in re.findall(r'0x[0-9a-fA-F]{8}',r['meaning'])[:2]]
        if L:test(k,'变址打印覆盖范围','吻合' if vals==[min(L),max(L)] else '差异',f'{pre}.{sub} {len(L)}址，{h(min(L))}..{h(max(L))}')
for rid,detail,verdict in [
 ('ISP2-0001','B2B 实参966，旧559','差异'),('ISP2-0002','B2R 实参247，旧176','差异'),('ISP2-0003','LTM 217，shift=13','吻合'),('ISP2-0008','TDNR 217，旧154','差异'),
 ('B2-0008','B2B 966，旧559','差异'),('B2-0012','B2R 247，旧176','差异'),('B2-0105','B2B 直接写见 file 0x107F004、0x107F034','差异'),
 ('B2BIT-0001','B2B 0x16000000+0x200000 = 0x16200000','吻合'),('B2BIT-0002','966 站点 shift=15，硬件单元数量另证','吻合'),('B2BIT-0003','966 首址、38 组','吻合'),
 ('B2BIT-0006','file 0x107F004、0x107F034、0x107F090 已见写者，早期零写者说失效','差异'),
 ('ISP-8012','13,318 中 82 个 AKICK 地址错配、3 个名称仅前缀，13,233 有打印实参支持','差异'),('ISP-8013','CNR 2124 名，52 名对应多址，统计同名数与地址数有别','限定'),
 ('ISP-8014','RSZ 2035 名，0x16420000..0x16432818','吻合'),('ISP2-0006','RSZ 2035 名，0x16420000..0x16432818','吻合'),
 ('ISP-8020','966 首址/38 子块','吻合'),('ISP-8021',f'{len(names)-len(high)} word，{len(high)} dword','吻合'),
 ('ISP-8040','旧27组共1439，独立打印各1441名，新增两个 AKICK 名','限定'),('ISP-8041','631 行有写者标签，但 OUT 有两行且标签含调度与打印函数','差异')]:test(rid,'独立打印调用和代码比对',verdict,detail)
for rid in ('ISP2-0004','ISP2-0005','ISP-8015'):test(rid,'双pipe名址复核','限定','每路1439唯一地址，1441名，AKICK 中2对别名，41个旧名址不符')
for i,slot,expected in [(2,0xe151b8,0x16000000),(3,0xe355a0,BR),(7,0x10b4010,0x16420000),(8,0x10529c0,0x16400000),(9,0x1051b28,0x16400000),(10,0x107aef0,0x16a40000),(11,0x10ad628,0x16b00000)]:
    test(f'ISP-{8000+i}','原app小端u64槽','吻合' if q(slot)==expected else '差异',f'file {h(slot)} 目标为{h(q(slot))}，原述{h(expected)}')
for i in [1,4,5]:test(f'ISP-{8000+i}','地址式步长','吻合',{1:'B2B 966处 unit<<15，加0x200000和公共基址',4:'LTM 217处 pipe<<13 与0x16240000',5:'R2Y两路名表镜像差0x80000，+0x8000仅相应局部窗口'}[i])
test('ISP-8006','地址与访问类型','差异','0x109CB64 是读取，0x109CB68 合入低1位，真正写入为0x109CB6C，0x16300000+0x8000+0x1058=0x16309058')
# Recover static helper fields independently of the previous last-BFI heuristic.
st_off=DD(set);st_fields=DD(set);kind=DD(set);static_rows=[]
for i,r in enumerate(rd(D/'103-b2b-masks/bm.csv'),1):
    k=f'B2M-{i:04d}';ev=r['evidence'];ty=r['item']
    if ty not in ('STORE','FIELD','HELPER'):continue
    a=B+int(r['address_or_value'].split('+')[1],16);helper=re.search(r'helper=(0x\w+)',ev)
    check='';entry='';effective=None
    if helper:
        entry=int(helper[1],16);branch=int(re.search(r'wrapper=(0x\w+)',ev)[1],16)
        if ins(branch).mnemonic not in ('b','bl') or ins(branch).operands[0].imm!=entry:check+='分支未证 '
        if ty=='HELPER':
            test(k,'wrapper尾调','限定',f'{h(branch)}→{h(entry)} {check}无表列写点，未计mask');continue
    site=int(re.search(r'site=(0x\w+)',ev)[1],16);w=ins(site);fields,last,width=slice_store(site)
    disp=w.operands[1].mem.disp
    if helper:
        adds=[j for j in range(branch-68,branch,4) if (u(j)&0xffc003ff)==0x91400000 and ((u(j)>>10)&4095) in (0x200,0x201)]
        if adds:
            effective=0x16000000+(((u(adds[-1])>>10)&4095)<<12)+sum((u(j)>>10)&4095 for j in range(adds[-1]+4,branch,4) if (u(j)&0xffc003ff)==0x91000000)+disp
            if effective!=a:check+='地址不合 '
        else:check+='基址未证 '
    elif disp!=a-B and not(a==B+0x7814 and disp==0x3814):check+='复合基未证 '
    prev=re.search(r'lsb=(\d+),w(?:idth)?=(\d+)',ev)
    oldfield='';oldhigh=False
    if prev:
        l,ww=map(int,prev.groups());oldfield=f'{l}+{ww}';oldhigh=(l+ww>width)
    st_off[norm(a)].add(site);kind[ty].add(a)
    for l,ww,src,pp in fields:st_fields[norm(a)].add((l+(a-norm(a))*8,ww,src,pp))
    static_rows.append([k,ty,h(a),h(norm(a)),bname(a),h(site),h(effective),width,oldfield,h(mask(fields)),fieldstr(fields),last,check])
    test(k,'写点+同基本块位段追溯','差异' if oldhigh or '不合' in check else '限定' if check or not fields else '吻合',f'{h(site)}→{h(a)}，{width}位。'+(f'旧尾段{oldfield}超过该次写宽，需分开高低字。' if oldhigh else '')+(f'可追合入掩码{h(mask(fields))}' if fields else '未追到本地拼接段')+f' {check}{bname(a)}')
out('static_fields','rid item pa named_pa suffix store_file wrapper_calc store_width old_lsb_width local_mask local_fields last caveat',static_rows)
print('static',C(r[-1]for r in static_rows),len(st_off),len(st_fields),len(kind['STORE']),len(kind['FIELD']),len(kind['STORE']|kind['FIELD']))

LOG='work/realread/20261208/b2b_writes';streams=[];event=DD(list);local=DD(set);per=DD(set)
for tag in ('','_v2'):
    raw=(R/(LOG+tag+'.log')).read_text(errors='ignore')
    seq=[]
    for match in re.finditer(r'^B2BW (\d+) cpu=(\d+) pa=(0x\w+) pc=(0x\w+) sz=(\d+)(?: rt=(-?\d+))? val=(\??0x\w+)',raw,re.M):
        j,c,a,pc,sz,rt,v=match.groups();a=int(a,16);pc=int(pc,16)-VA;sz=int(sz);j=int(j)
        assert j==len(seq)+1 and c=='3' and B<=a<BR+0x1000
        assert ins(pc).mnemonic=='str' and sz==(8 if ins(pc).op_str.startswith('x') else 4)
        if rt:assert int(rt)==u(pc)&31
        seq.append((a,pc,sz,int(v.lstrip('?'),16)))
        if tag:
            f,last,width=slice_store(pc);event[a].append((pc,sz));local[a].update(f);per[a,pc].update(f)
    streams.append(seq)
v1,v2=streams;assert len(v1)==4255 and len(v2)==4951
for arow in rd(D/'122-b2b-seq/b2b_write_addrs.csv'):
    a=int(arow['pa'],16);sub=[t for t in v1 if t[0]==a];assert len(sub)==int(arow['writes']) and sub[0][1]==int(arow['first_pc_file'],16)
vals=rd(D/'122-b2b-seq/b2b_writes_values.csv');assert len(vals)==len(v2)
for data,row in zip(v2,vals):assert data[:3]==tuple(int(row[c],0) for c in ('pa','pc_file','sz'))
assert set(a for a,*_ in v1)==set(event)
out('writes','pa block name file bytes v1_n v2_n mask segments',[(h(a),'B2B' if a<BR else 'B2R','|'.join(sorted(own.get(a,()))),h(pc),sz,n,C((aa,pp,ss)for aa,pp,ss,v in v2)[a,pc,sz],h(mask(per[a,pc])),fieldstr(per[a,pc]))for (a,pc,sz),n in sorted(C(row[:3] for row in v1).items())])
logsrc=f'{LOG}.log + {LOG}_v2.log + {AP}'
for idx,L in enumerate(streams):
    print('trace',idx,len(L),len({pc for a,pc,sz,v in L}),C(a<BR for a,pc,sz,v in L),C(a<BR for a in {r[0]for r in L}))
for i in (1,2,3):
    text_trace=['v1 4255笔/574址/314个PC，cpu3。v2 4951笔，同一地址集合','0x1620段2741笔，0x1622段1514笔。旧unit4其实落在B2R','v1 前6写点 '+','.join(f'{h(p)}×{n}' for p,n in C(t[1]for t in v1).most_common(6))][i-1]
    test(f'B2BS-{i:04d}','历史日志逐笔解析','差异' if i==2 else '限定',text_trace,logsrc)
for i in range(10,50):
    k=f'B2BS-{i:04d}';r=master[k];a=int(r['register'].split()[-1],16);matches=[(j+1,h(pc))for j,(p,pc,sz,v) in enumerate(v1) if p==a][:3]
    assert a>=BR and matches
    test(k,'按物理地址分模块','差异',f'{h(a)} 属B2R，非B2B单元4。v1 序号/PC {matches}，值不作证据',logsrc)
allm=DD(set);mrows=[];missing=C()
for r in rd(D/'124-b2b-live-masks/b2b_fields.csv'):
    a,l,w,reported=[int(r[t],0) for t in ('pa','lsb','width','mask')];assert ((1<<w)-1)<<l==reported
    allm[a].add((l,w));evidence=sorted({h(pc)for ll,ww,src,pc in local[a] if (ll,ww)==(l,w)})
    mrows.append((h(a),'B2B' if a<BR else 'B2R',l,w,h(reported),len(event[a]),'|'.join(evidence),h(mask(local[a])),h(pa11.get(a))))
out('masks','pa block lsb width old_mask v2_writes supporting_bfi_file repacked_union dec7_u32',mrows)
for k,r in master.items():
    if not k.startswith('B2BL-'):continue
    a=int(r['pa'],16);assert int(r['file_offset'],16) in {p for p,s in event[a]}
    union=0
    for l,w in allm[a]:union|=((1<<w)-1)<<l
    assert union==int(r['value'],16) and int(r['bits'].split()[0])==len(allm[a])
    current=mask(local[a]);block='B2R' if a>=BR else 'B2B';other=union&~current
    status='差异' if a>=BR else '未决' if other else '限定';missing[block,'未复现' if other else '更多' if current!=union else '重合']+=1
    explain='0x104F59C 的 LDP 第二目的 W2 已覆盖前值，0x104F5A4 不能继承前次拼接。' if a==0x162200b4 else ''
    test(k,'日志PA+源寄存器拼接复查',status,f'{h(a)} 属{block}，记录{len(event[a])}笔。旧{h(union)}，同基本块可见{h(current)}，旧段未复得{h(other)}。{explain}不能视作硬件完整掩码',logsrc)
print('mask',C('B2B' if a<BR else 'B2R' for a in allm),C(r[1] for r in mrows),missing,C(a<BR for a,v in local.items() if v))
test('ISP-8023','逐段数与地址去重','差异',f'{len(mrows)}段/{len(allm)}址，B2B {sum(a<BR for a in allm)}址，B2R {sum(a>=BR for a in allm)}址，折叠低15位才有{len({a&32767 for a in allm})}偏移',logsrc)
test('ISP-8024','按offset去重','吻合',f'STORE={len(kind["STORE"])} FIELD={len(kind["FIELD"])} 并集{len(kind["STORE"]|kind["FIELD"])}，需另判有无位域','analysis/443-data/103-b2b-masks/bm.csv')
# Model APP.* offset sets explicitly. Conditions can prevent individual stores.
for a,pc in [(B,0x107f004)]+[(B+x+0x100*j,p)for x,count,p in [(0x2a10,4,0x107f034),(0x3604,7,0x107f090),(0x3614,7,0x108351c)] for j in range(count)]:
    assert ins(pc).mnemonic=='str';st_off[a].add(pc)
prior={int(r['addr'],16):r for r in rd(E/'isp_b2b_ledger.csv')};assert len(prior)==966
out('b2b','pa suffix old_width raw_u32 raw_hi old_static old_live old_field static_store_files static_local_mask v2_n v2_local_mask',[(h(a),s,prior[a]['width'],h(pa11.get(a)),h(pa11.get(a+4)) if '.dword' in s else '',prior[a]['writer_static'],prior[a]['writer_live'],prior[a]['bitfield_static'],'|'.join(h(p) for p in sorted(st_off.get(a,()))),h(mask(st_fields.get(a,()))),len(event.get(a,())),h(mask(local.get(a,()))))for a,s in sorted(names.items())])
def cover(A0):
    return [len(A0),sum(a in pa11 for a in A0),sum(a in st_off for a in A0),sum(bool(st_fields.get(a)) for a in A0),sum(a in event for a in A0),sum(bool(local.get(a)) for a in A0),sum(a in event or a in st_off for a in A0),sum(a in allm for a in A0)]
covrows=[]
for i,r in enumerate(rd(D/'119-b2b-mask2/bm2.csv'),1):
    if not r['item'].startswith('COVER.'):continue
    s=r['item'][6:];v=subs[s];n,raw,sw,sf,vw,vf,anyw,prev=cover(v);wm,wn,bm,bn=map(int,re.findall(r'\d+',r['evidence']))
    covrows.append([s,n,raw,sw,sf,vw,vf,anyw,prev,wm,bm])
    test(f'BM2-{i:04d}','子块按命名首址去重','差异' if n!=wn or n!=bn or sw!=wm else '限定',f'{s} {n}名。旧写者/位域{wm}/{bm}，重算静态写点/局部合入{sw}/{sf}，历史模拟器写点/局部合入{vw}/{vf}，实采{raw}',logsrc)
out('coverage','subblock n dec7 static_site static_bfi trace_site trace_bfi union_site old_124_only old_119_site old_119_field',covrows+[['TOTAL']+[sum(x[i]for x in covrows)for i in range(1,11)]])
print('coverage',cover(names),[sum(x[i]for x in covrows)for i in (9,10)],C(v['width']for v in prior.values()))
print('trace unknown',[(h(a),len(event[a]))for a in event if a<BR and a not in names][:10]);print('B2B old ledger',C((prior[a]['writer_live'],a in allm)for a in names),C((prior[a]['writer_static'],a in st_off)for a in names))
for k in ('ISP-8022','BM2-0071'):
    test(k,'子项加总与写点独立去重','差异' if k=='ISP-8022' else '限定',f'119分项合计{sum(x[9] for x in covrows)}写址/{sum(x[10] for x in covrows)}位域。147另含+8/+10，名址交集重算静态{cover(names)[2]}，局部BFI/BFXIL {cover(names)[3]}。统计定义见专题','analysis/443-data/119-b2b-mask2/bm2.csv + '+AP)
# Selected register packers, including direct proof for WGT and LDIV.
wp=[]
for index,pc,expected in [(2,0x10afc38,1),(3,0x10afcd8,1),(4,0x10a65fc,0x7f37),(5,0x10a6610,0x7fff7fff),(6,0x10a6628,0x3ff03ff),(7,0x10a6640,0x7f7f),(8,0x10a6650,0xff),(9,0x10a6668,0x3fff3fff),(10,0x10a6680,0x7fff7fff),(11,0x10a6698,0xff3fff)]:
    addr=0x16300000+ins(pc).operands[1].mem.disp;f,last,width=slice_store(pc);m=mask(f)
    assert m==expected and addr==int(master[f'WGT-{index:04d}']['register'],16),(h(pc),h(m),h(addr))
    v=pa11.get(addr);fields=' '.join(f'b{l+w-1}..{l}'+('='+str((v>>l)&((1<<w)-1)) if v is not None else '') for l,w,src,code in sorted(f))
    wp.append([h(addr),h(pc),h(m),fieldstr(f),h(v),fields])
    detail={7:'旧高段22..16应为14..8',11:'低段14位，旧注u15错误'}.get(index,'仅核位段')
    test(f'WGT-{index:04d}','BFI/BFXIL局部数据流','差异' if index in (7,11) else '吻合',f'file {h(pc)}→{h(addr)}，合入{h(m)} {fields}。{detail}',AP+(' + work/realread/20261207/page_16302000.bin' if v is not None else ''))
for index in range(4):
    pc=0x109cc28+index*0x30;f,_,_=slice_store(pc);assert mask(f)==1<<(16+index)
    wp.append(['0x16302000',h(pc),h(mask(f)),fieldstr(f),h(pa11[0x16302000]),f'bit{16+index}'])
out('wgt','pa store_file mask sources dec7 fields',wp)
ld=[]
for ch in range(4):
    base=0x16003000+ch*0x200
    for off in range(0,0x200,4):
        a=base+off
        if a not in at and not pa17[a] and not pa11.get(a):continue
        fp={8:0x10892ac,12:0x10892bc,16:0x10892cc,0xa0:0x10892e0,0xac:0x1089338,0xb0:0x108933c}.get(off)
        if 0x20<=off<0xa0:fp=[0x1089260,0x1089318,0x1089310,0x1089314][(off-0x20)//32]
        fields=slice_store(fp)[0] if fp else ()
        ld.append([ch,h(off),h(a),'|'.join(sorted(at.get(a,()))),h(fp),h(mask(fields)) if fields else '',fieldstr(fields),pa17[a],pa11.get(a,''),h(pa17[a]&~mask(fields)) if fields else ''])
out('ldiv','ch off pa name store_file pack_mask fields base17 dec7 base17_outside_pack',ld)
for off,expect in [(8,0x733),(12,0x3ff),(16,0x3fff),(32,1),(64,15),(96,0x3fff),(128,0x3fff),(160,0xffff)]:
    assert next(x[5] for x in ld if x[2]==h(0x16003000+off))==h(expect)
test('ISP-0013','LDIV driver→打印→两批页','限定','+8 两批0x602，代码合入b1..0=2、b5..4=0、b10..8=6。+10/+64/+80/+A0=3050/3042/3004/2052与2032/2028/2008/1376，不能据此确认 hmix','work/realread/ISP/base/page_16003000.bin + work/realread/20261207/page_16003000.bin + '+AP)
test('B2BIT-1093','同一写者与五个地址','限定','0x108A268 取低17位，0x108A26C 写。五路 +304/+1004/+1104/+1204/+1C04 均有日志。符号和单位未明',logsrc)
assert all((B+x,0x108a26c) in per and mask(per[B+x,0x108a26c])==0x1ffff for x in (0x304,0x1004,0x1104,0x1204,0x1c04))
for rid,detail in [('B2BIT-1085','0x107F27C 合入0x303，0x107F280 合入0x11，0x107F450 合入0x10000000。其余位定义未定'),('ISP-8025','B2BTOP 写者13/18。直接合入有4址，原分项位域0未包含这些指令'),('ISP-8026','ELF 190写址，旧114按末段口径。同基本块合入166址'),('ISP-8027','LGM与AKICK当前静态集0/1，历史写日志1/67个命名地址'),('ISP-8028','P2M静态列0，写日志四路各16址。M2P分路为0/0/8/8/1/1'),('ISP-8029','名表交集PWCH静态每路2，写日志各19。PRCH静态每路2，历史均见不等量写点'),('BM2-0021','0x107EF7C和0x107F004为SR直接写，+0与动态日志吻合'),('BM2-0023','0x107F034循环4路PWCH，+0x2A10..0x2D10，日志4址'),('BM2-0024','0x107F090 PRCH步长0x100上限7，带条件跳过，不能等同每次七路全写'),('BM2-0025','0x1083534..354C四路参数。103表本身已有4个STORE，非只含+0x2A20'),('BM2-0026','0x1083504..3520循环7次，+0x3614..3C14。旧深挖ledger漏4个中间偏移'),('BM2-0027','0x108352C +0x204000，0x1083554 再+0x3814，对应AKICK +0x7814')]:
    test(rid,'子块/代码点与历史日志','差异' if rid=='BM2-0025' else '限定',detail,logsrc)
# Data-source consistency: independently decoded values at historical raw addresses.
for rid,expected in {'RR-0044':{0x16302220:0xd1},'RR-0045':{0x16302210:0x5b2d305b,0x16302214:0x9a1b2aba,0x16302218:0x219c529b,0x1630221c:0x911e8a2b},'RR-0047':{0x16302c00:0x200000,0x16302c04:0x600040,0x16302c08:0xa00080},'RR-0054':{B+8:0x200010,B+12:0x300,B+16:0x10002000,B+20:12,B+256:2,B+260:1,B+264:2,B+268:2,B+272:1}}.items():
    assert all(pa11[a]==v for a,v in expected.items()),rid
assert len(old)==len(dic)==13318 and len(blocks)==162 and len(subs)==38 and len(names)==966 and len(high)==169
assert sum(a in fixed.get(n,()) for n,a in old.items())==13233 and len(mrows)==294 and len(allm)==283
assert len(pages)==37 and len(pa17.keys()|pa11.keys())==7936
assert not any(not t.strip() for row in tests for t in row)
out('rid','rid test result detail source',sorted(tests))
print('RID',len(tests),len(set(t[0]for t in tests)),C(r[2] for r in tests),C(master[k]['workflow']for k in set(t[0]for t in tests)))
