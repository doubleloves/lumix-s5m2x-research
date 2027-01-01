"""Offline WF08 recomputation. Run via python3 -B recalc.py. No image exports."""
import csv, re, struct, math, io, sys
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
import capstone as cs

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
PACK = 'analysis/443-S5M2X_V27_交付包/'
J = 'work/photos/P1074903.JPG'
R = 'work/photos/P1074777.RW2'
A = 'work/compress_pr_app.bin'
P1 = 'work/sdlogic/upd_v27_plain/07_postboot1_r.bin'
P5 = 'work/sdlogic/upd_v27_plain/11_postboot5_r.bin'
OLD = 'analysis/443-data/18-makernote/makernote_197.csv'
def rows(name):
    with (ROOT/name).open(encoding='utf-8-sig',newline='') as f:
        return list(csv.DictReader(f))
def binary(name):
    return (ROOT/name).read_bytes()
master = {r['rid']:r for r in rows(PACK+'05_数据/master_rows.csv') if r['workflow']=='WF08'}
assert __debug__ and len(master)==632
if not __debug__: raise RuntimeError('enable assertions')
rid = {}
def record(key, test, detail, source, result='吻合'):
    for k in key.split():
        assert k in master and k not in rid and result in ('吻合','差异','限定','未决')
        rid[k] = [k,test,result,detail,source]
output = {}
def table(name,header,data):
    s = io.StringIO(newline='')
    w = csv.writer(s,lineterminator='\n')
    w.writerow(header.split())
    for row in data:
        assert len(row)==len(header.split())
        w.writerow(row)
    output[name]=s.getvalue()
def hx(x): return f'0x{x:X}'
def u16(b,p): return struct.unpack_from('<H',b,p)[0]
def u32(b,p): return struct.unpack_from('<I',b,p)[0]
def big(b,p): return struct.unpack_from('>H',b,p)[0]
def nums(t): return ' '.join(map(str,t))
def dims(t): return '×'.join(map(str,t))

sizes = {1:1,2:1,3:2,4:4,5:8,6:1,7:1,8:2,9:4,10:8,11:4,12:8,257:1,258:4}
@dataclass
class Entry:
    tag:int
    typ:int
    count:int
    entry:int
    pos:int
    data:bytes
    endian:str
    def num(self):
        f={1:'B',3:'H',4:'I',5:'II',6:'b',8:'h',9:'i',10:'ii',257:'B',258:'I'}[self.typ]
        return struct.unpack(self.endian+f*self.count,self.data)
    def one(self):
        x,=self.num()
        return x
    def text(self): return self.data.strip(b'\0 ')
    def shape(self): return self.tag,self.typ,self.count
    def storage(self): return 'inline' if len(self.data)<=4 else 'data'

def directory(b,t,p,end,order='<',has_next=True):
    assert t<=p<end<=len(b)
    n,=struct.unpack_from(order+'H',b,p)
    q=p+2+12*n
    assert q+4*has_next<=end
    d={}
    for h in range(p+2,q,12):
        tag,y,c,v=struct.unpack_from(order+'HHII',b,h)
        z=sizes[y]*c
        j=h+8 if z<=4 else t+v
        assert t<=j<=j+z<=end and tag not in d
        d[tag]=Entry(tag,y,c,h,j,b[j:j+z],order)
    nxt=struct.unpack_from(order+'I',b,q)[0] if has_next else None
    return d,nxt

def jpeg(b,start,stop):
    """Respect segment lengths (including nested JPEGs), byte stuffing and restarts."""
    assert b[start:start+2]==b'\xff\xd8' and stop<=len(b)
    m={'start':start,'slot':stop-start,'app':0,'app_len':0,'jfif':False,'scan':0}
    p=start+2
    while p<stop:
        assert b[p]==255
        while b[p+1]==255: p+=1
        code=b[p+1]
        if code==0xd9:
            assert m['scan'] and 'wh' in m
            m.update(end=p+2,size=p+2-start,tail=stop-p-2)
            return m
        n=big(b,p+2)
        assert 2<=n and p+2+n<=stop
        if code==0xe1 and b[p+4:p+10]==b'Exif\0\0':
            m.update(app=p,app_len=n,tiff=p+10,limit=p+2+n)
        if code==0xe0 and b[p+4:p+9]==b'JFIF\0': m['jfif']=True
        if code in (0xc0,0xc1,0xc2):
            m.update(sof=p,mode=code,wh=(big(b,p+7),big(b,p+5)),precision=b[p+4],components=b[p+9])
        p+=2+n
        if code==0xda:
            if not m['scan']:m['scan']=p
            while True:
                p=b.find(b'\xff',p,stop)
                assert 0<=p<stop-1
                if b[p+1]!=0 and not 0xd0<=b[p+1]<=0xd7: break
                p+=2
    raise ValueError('no complete JPEG')

def meta(b,m):
    t=m['tiff']; end=m['limit']
    order={b'II':'<',b'MM':'>'}[b[t:t+2]]
    sig,off=struct.unpack_from(order+'HI',b,t+2)
    assert sig==42
    d,nxt=directory(b,t,t+off,end,order)
    m.update(IFD0=d,Exif={},Interop={},IFD1={},Maker={},off=off,nxt=nxt)
    if 0x8769 in d:
        e,m['ex_next']=directory(b,t,t+d[0x8769].one(),end,order)
        m['Exif']=e
        if 0xa005 in e:
            m['Interop'],_=directory(b,t,t+e[0xa005].one(),end,order)
        if 0x927c in e:
            f=e[0x927c]
            assert f.data[:12]==b'Panasonic\0\0\0'
            mn,_=directory(b,t,f.pos+12,f.pos+f.count,order,False)
            a=sorted((x.pos,x.pos+len(x.data)) for x in mn.values() if x.storage()=='data')
            assert a[0][0]==f.pos+14+12*len(mn) and a[-1][1]==f.pos+f.count
            assert all(l[1]==r[0] for l,r in zip(a,a[1:]))
            m.update(Maker=mn,external=len(a),external_bytes=sum(y-x for x,y in a))
    if nxt:
        d,m['th_next']=directory(b,t,t+nxt,end,order)
        q=t+d[0x201].one()
        assert q+d[0x202].one()<=end
        m.update(IFD1=d,thumb=jpeg(b,q,q+d[0x202].one()))
    return m

j,r,a,p1,p5=map(binary,(J,R,A,P1,P5))
assert r[:4]==b'IIU\0'
top,nxt=directory(r,0,u32(r,4),len(r))
sub,snxt=directory(r,0,top[0x64].one(),len(r))
cblock=sub[0x120]; base=cblock.pos
assert cblock.data[:8]==b'II*\0\x08\0\0\0'
cif,_=directory(r,base,base+u32(r,base+4),base+cblock.count,has_next=False)
rexf,_=directory(r,0,top[0x8769].one(),len(r))
def preview(tag):
    x=top[tag]
    return jpeg(r,x.pos,x.pos+x.count)
main=meta(j,jpeg(j,0,len(j)))
pr=meta(r,preview(0x2e)); second=preview(0x127)
images={'J':main,'R1':pr}
backup=sorted((ROOT/'work/sdcard_backup/LUMIX_20261209/DCIM/106_PANA').glob('P*.JPG'))
assert len(backup)==14
for idx,path in enumerate(backup,1):
    b=path.read_bytes()
    images[f'B{idx:02d}']=meta(b,jpeg(b,0,len(b)))
del b
def ds(m): return tuple(len(m[k]) for k in ('IFD0','Exif','Interop','IFD1','Maker'))
def array21(m):
    x=m['Maker'][0x21]
    return struct.unpack('<'+'H'*(x.count//2),x.data)
summary=[]
for k,m in images.items():
    d,e,mn=m['IFD0'],m['Exif'],m['Maker']
    assert d[0x110].text()==b'DC-S5M2X' and d[0x131].text()==b'Ver.2.7'
    assert e[0xa434].text()==mn[0x51].text() and m['thumb']['tail']==0
    assert (len(mn),m['external'],m['external_bytes'])==(197,47,26890)
    av=array21(m)
    summary.append([k,m['slot'],m['size'],m['tail'],dims(m['wh']),m['app_len'],*ds(m),
                    dims((e[0xa002].one(),e[0xa003].one())),dims(m['thumb']['wh']),m['thumb']['size'],
                    *('/'.join(map(str,e[tag].num())) for tag in (0x829a,0x829d,0x920a)),e[0x8827].one(),
                    mn[0xc6].one(),sum(bool(n) for n in av),sum(bool(n) for n in mn[0x25].data),m['external_bytes']])
table('samples.csv','sample slot_B jpeg_B trailing_B SOF APP1_length IFD0 Exif Interop IFD1 Maker Exif_dimensions thumb thumb_B exposure_s aperture focal_mm ISO MN_C6 MN_21_nonzero_u16 MN_25_nonzero_bytes MN_external_B',summary)
d,e,mn,th=(main[k] for k in ('IFD0','Exif','Maker','IFD1'))
old=rows(OLD)
assert len(old)==len(mn)
comparison=[]
for x,z in zip(mn.values(),old):
    assert x.shape()==(int(z['tag'],0),int(z['type']),int(z['count'])) and len(x.data)==int(z['size'])
    # Compare in memory. Do not copy any metadata payloads to the audit files.
    oldpos=e[0x927c].pos+int(z['value_offset'],0)
    assert oldpos==x.pos+(e[0x927c].pos-main['tiff'] if x.storage()=='data' else 0)
    assert z['hex_prefix']==j[oldpos:oldpos+min(32,len(x.data))].hex()
    match=z['hex_prefix']==x.data[:32].hex()
    count=sum(any(y.shape()==x.shape() for y in m['Maker'].values()) for m in images.values())
    comparison.append([hx(x.tag),x.typ,x.count,hx(x.entry),x.storage(),hx(x.pos),len(x.data),hx(oldpos),int(match),count])
table('maker.csv','tag type count entry_J storage value_J bytes old_read_J old_prefix_equal shape_matches_of_16',comparison)
print('Maker checks',Counter((x[4],x[-2]) for x in comparison),'across profiles',Counter(x[-1] for x in comparison))
print('profile shapes',Counter(ds(x) for x in images.values()),'ranges',min(mn),max(mn),'tag intersections',len(set(mn)&set(cif)))

# Display only approved numerical fields. Other entries retain their shape and bounds only.
allowed={'IFD0':{0x112,0x11a,0x11b,0x128,0x213,0x8769},'IFD1':{0x103,0x112,0x11a,0x11b,0x128,0x201,0x202,0x213},
         'Exif':{0x829a,0x829d,0x8822,0x8827,0x8830,0x9201,0x9202,0x9204,0x9205,0x9207,0x9208,0x9209,0x920a,0xa001,0xa002,0xa003,0xa005,0xa402,0xa403,0xa405},
         'RAW':{2,3,4,5,6,7,9,10,0x64,0x118,0x8769},'Sub':{0x121,0x122,0x125}}
def entries(label,name,di):
    for x in di.values():
        v=nums(x.num()) if x.tag in allowed.get(name,set()) and x.typ in (3,4,5,8,9,10) else ''
        yield [label,name,hx(x.tag),x.typ,x.count,hx(x.entry),hx(x.pos),len(x.data),x.storage(),v]
detail=list(entries('R','RAW',top))+list(entries('R','Sub',sub))+list(entries('R','Exif',rexf))
for k,m in images.items():
    for area in ('IFD0','Exif','Interop','IFD1'):
        detail.extend(entries(k,area,m[area]))
table('directories.csv','sample directory tag type count entry_file value_file bytes storage approved_numbers',detail)

# Compare the *decoded* per-call constants, not an imported writer table.
dis=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM)
def decode(b,lo,hi):
    return {i.address:(i.mnemonic,i.op_str) for i in dis.disasm(b[lo:hi],lo)}
ins=decode(a,0x99ad90,0x99b988)
assert ins[0x99adac]==('mov','w22, #8')
calls=[];regs={'w22':8}; src=None
for pc,(op,opnd) in ins.items():
    if op=='mov' and opnd.startswith(('w1, ','w2, ','w3, ','w22, ')):
        dst,arg=opnd.split(', ')
        regs[dst]=int(arg[1:],0) if arg.startswith('#') else regs[arg]
    if op=='add' and opnd.startswith(('x6, x21, #','x6, sp, #')):
        _,reg,off=opnd.split(', ')
        src=f'{reg}+{int(off[1:],0):#x}'
    if op=='bl':
        if opnd=='#0x999610':
            assert src
            calls.append((pc,regs['w1'],regs['w2'],regs['w3'],src))
        regs={'w22':regs['w22']};src=None
assert len(calls)==len(cif)==89 and sum(v[-1].startswith('sp') for v in calls)==3
assert all(v.shape()==c[1:4] for v,c in zip(cif.values(),calls))
assert sum(x.storage()=='data' for x in cif.values())==5
assert set(mn).isdisjoint(cif) and len(set(mn))==197
writer=rows('analysis/443-data/09n-exif/evidence/meta_writer_fields.csv')
prior=rows('analysis/443-data/39-cameraifd/cif.csv')
assert len(writer)==len(prior)==89
candidates={int(v['meaning'].split(' ')[0],0):k for k,v in master.items() if k.startswith('CIFT-')}
assert len(candidates)==70 and set(candidates)<set(cif)
assert Counter(master[k]['confidence'] for k in candidates.values())=={'◆':1,'◇':28,'○':41}
named=set(cif)-set(candidates)
assert named=={0x1001,0x1100,0x1101,0x1102,0x1105,0x1200,0x1201,0x1202,0x1203,0x1301,0x1302,0x1303,0x1305,0x1412,0x3300,0x3420,0x3421,0x3501,0x3600}
assert {int(row['file_tag'],0) for row in prior if row['exiftool_name']}==named
def unpack_candidate(s):
    if '×' in s:
        v,n=s.split('×');return (int(v),)*int(n)
    return tuple(map(int,s.strip('()').split(',')))
cif_detail=[]
for i,(x,(pc,t,y,c,src),w,h) in enumerate(zip(cif.values(),calls,writer,prior),1):
    assert all(abs(q)<=65535 for q in x.num())
    assert (pc,t,y,c,src)==tuple(int(w[k],0) for k in ('call_file_offset','tag_id','type_code','count'))+(w['value_source'],)
    assert (t,y,c,x.entry,x.pos)==tuple(int(h[k],0) for k in ('file_tag','file_type','file_count','file_entry_off','file_value_offset'))
    k1=f'EXIF2-{i+6:04}';k2=f'CIFV-{i:04}';k3=candidates.get(t,'')
    s=master[k1]
    assert s['value'].lower()==f'tag={t:#06x} type={y:#05x} count={c} src={src}' and int(s['file_offset'],0)==pc
    assert f'每元素 {sizes[y]} B' in s['meaning']
    s=master[k2]
    assert s['value']==nums(x.num()) and int(s['file_offset'],0)==x.entry
    assert f'tag 0x{t:04X} type 0x{y:03X} count {c}' in s['meaning']
    fileloc=f'{R}@{hx(x.entry)}';observed=f'tag={hx(t)} type={hx(y)}×{c}，{x.storage()} @{hx(x.pos)}，值={nums(x.num())}'
    record(k1,'逐调用解码 w1/w2/w3/x6，与 RW2 按序比对',f'BL @{hx(pc)}，来源 {src}，每元素 {sizes[y]} B。'+observed,f'{A}@{hx(pc)} + {fileloc}')
    record(k2,'小端解析 12 B 项并核对原表值',observed,fileloc)
    if k3:
        s=master[k3]
        z=re.fullmatch(r'type=(0x[0-9A-F]+); count=(\d+); value=(.*); (data|inline) (0x[0-9A-F]+)',s['value'])
        assert z and (int(z[1],0),int(z[2]),unpack_candidate(z[3]),z[4],int(z[5],0))==(y,c,x.num(),x.storage(),x.pos)
        oldsrc=re.search(r'src=((?:x21|sp)\+0x[0-9a-f]+)',s['meaning'].lower())[1]
        note='候选名未据单帧确证'
        if t in (0x3505,0x3506):
            target={0x3505:0x1300,0x3506:0x3500}[t]
            assert x.num()==cif[target].num()
            note=f'与 {hx(target)} 本帧等值，不能推定所有模式恒等'
        elif t in (0x1411,0x2009,0x140b): note='写出来源是栈内常量，物理单位待证'
        if src!=oldsrc:
            note=f'原表来源 {oldsrc} 错。file {hx(pc)} 调用前的 x6 取 {src}，与 {k1} 一致。样本值一致。'
        record(k3,'核对值、位置和源操作数，保留原语义等级',observed+f'，{src}。'+note,fileloc+' + '+A+'@'+hx(pc),'差异' if src!=oldsrc else '限定')
    cif_detail.append([i,hx(t),hx(y),c,sizes[y],hx(x.entry),x.storage(),hx(x.pos),nums(x.num()),hx(pc),src,k1,k2,k3,master[k3]['confidence'] if k3 else '旧表有名'])
table('camera.csv','index tag type count width entry_file storage value_file values call_file source_arg writer_rid value_rid candidate_rid semantic_class',cif_detail)

# Structural claims: independently check writer header, type-size dispatch, copies and terminus.
def check_ins(data,truth):
    for pc,s in truth.items():
        assert ' '.join(decode(data,pc,pc+4)[pc]).strip()==s, hx(pc)
check_ins(a,{0x99ade4:'mov w0, #0x4949',0x99ade8:'movk w0, #0x2a, lsl #16',0x99ae00:'stp w0, w22, [x19]',
             0x99add0:'add x23, x19, #0xa',0x99adc0:'mov w1, #0x712',0x99b934:'strh w0, [x19, #8]',0x99b940:'cmp w0, #0x96',
             0x99ae04:'adrp x0, #0x99b000',0x99ae08:'ldr x21, [x0, #0x9a0]',0x999648:'bl #0x999580',0x999650:'mul w1, w22, w1',
             0x999658:'cmp w1, #4',0x99965c:'b.hi #0x9996b8',0x999570:'add x5, x5, #0xc',0x99ad9c:'strh wzr, [sp, #0x32]',
             0x99ada4:'ldr x1, [x1, #0x998]',0x99adb0:'ldp x2, x1, [x1]',0x99adb4:'stp x2, x1, [sp, #0x40]',0x99adb8:'stp x2, x1, [sp, #0x50]'})
assert struct.unpack_from('<Q',a,0x99b9a0)[0]==0x111f92d88
constpos=struct.unpack_from('<Q',a,0x99b998)[0]-0x11ca36000
assert a[constpos:constpos+16]==cif[0x1411].data==cif[0x2009].data==struct.pack('<8H',*([2048]*8))
assert cif[0x140b].one()==0
helper=decode(a,0x999580,0x999608)
def width(y):
    pc=0x999584
    for _ in range(24):
        op,s=helper[pc];pc+=4
        if op=='cmp': test=y-int(s.split('#')[1],0)
        elif op.startswith('b.'):
            if {'b.eq':test==0,'b.ne':test!=0,'b.ls':test<=0}[op]:pc=int(s[1:],0)
        elif op=='mov':return int(s.split('#')[1],0)
        else:raise ValueError('unexpected width dispatch')
for ty in (1,3,4,6,8,9,0x101,0x102):assert width(ty)==sizes[ty]
store=[s for op,s in decode(a,0x999520,0x99957c).values() if op=='strb']
assert len(store)==12 and all(store[n].startswith('wzr, ') for n in (5,6,7))
record('MED-0852 EXIF2-0001 DNGCIF-0001','重读构造器和实际头部','file 0x99ADE4–0x99AE00 合成 II* 头和偏移 8。实物块 0x6D2 内 89 项。容器链接位于外层 0x692。',A+' + '+R)
record('MED-0853 EXIF2-0002','回填指令与目录项长','file 0x99B934 写 +8，0x99B940 比较 150。实物 (0xB08−0x6DC)/12=89。',A+' + '+R)
record('MED-0854 EXIF2-0003','读取长度比较与分支','0x999648 取宽度，0x999650 乘计数，0x999658 比 4。实物有 84 项内联、5 项外置。',A+' + '+R)
record('MED-0855 EXIF2-0004','复查 12 次字节存储和游标步幅','+0/+2/+4/+8 对应 tag/type/count/value。0x999544 只写 count 低字节，+5..7 写零，当前实物 count 最大 8。',A+'@0x999520 + '+R,'限定')
record('MED-0856 EXIF2-0005 MED-8032','按实际 cmp 与条件分支逐类型取宽','类型 1/3/4/6/8/9/0x101/0x102 对应 1/2/4/1/2/4/1/4 B。实物私有类型各 15、5 项。',A+'@0x999580 + '+R)
record('MED-0857','首字段与实物交叉','0x99AE14 写 0x1000 type 0x101×1，x21+0x20，本帧 0，未证字符串或版本。',A+' + '+R,'限定')
record('MED-0858','末字段与实物交叉','0x99B914 写第 89 项 0x4003 type 0x102×1，x21+0x234。',A+' + '+R)
record('MED-0861','追溯 86 个 x21 源','0x99AE04/08 取 file 0x99B9A0 的指针 0x111F92D88，另有 3 个栈内源。',A)
for ks,pc,dest in [('EXIF2-0006 MED-0860 DNGCIF-0002',0x4aa45c,0x99ad90),('DNGCIF-0004',0x3c6cf0,0x4aa2c0),('DNGCIF-0006',0x3c95d8,0x3c6b00),('DNGCIF-0008',0x3c9654,0x3c9460)]:
    check_ins(a,{pc:f'bl #{dest:#x}'})
    record(ks,'取局部调用指令并按 file 坐标计算目标',f'file {hx(pc)} BL→{hx(dest)}，本项只确认静态调用边，未核全局唯一性或运行触发。',A,'限定')

print('writer triple matches',len(calls),'candidate fields',len(candidates),'literal',hx(constpos))

# File-level observations. Inline fields and blob values have distinct coordinate origins.
assert d[0x10f].text()==b'Panasonic' and main['app']==2 and main['tiff']==12 and main['app_len']==51612
assert main['off']==8 and d[0x8769].one()==708 and main['nxt']==30776 and ds(main)==(15,45,2,8,197)
assert (e[0x829a].num(),e[0x829d].num(),e[0x8827].one(),e[0x8830].one(),e[0x920a].num(),e[0xa405].one())==((10,600),(36,10),400,1,(210,10),21)
assert (e[0xa002].one(),e[0xa003].one())==main['wh']==(6000,4000)
assert e[0xa434].count==61 and e[0xa434].text()==b'LUMIX S 20-60/F3.5-5.6'
thumb=main['thumb']
assert (th[0x201].one(),th[0x202].one(),thumb['start'],thumb['size'],thumb['wh'])==(32244,5421,32256,5421,(160,120))
assert j[thumb['start']:thumb['end']]==binary('work/photos/thumb_P1074903.jpg')
assert (e[0x927c].pos,e[0x927c].count)==(0x5ca,29268)
assert mn[0x21].shape()==(0x21,7,24584) and mn[0x21].pos==0x1816
assert mn[0x25].pos==0xf14 and len(mn[0x25].data)==16 and sum(bool(b) for b in mn[0x25].data)==13 and mn[0x26].data==b'0423'
real=array21(main);wrong=struct.unpack_from('<12292H',j,0x1dd4)
assert (len(real),min(real),max(real),sum(map(bool,real)),sum(map(bool,wrong)))==(12292,0,65535,6664,6815)
assert not any(j[0xf14+0x5be:0xf14+0x5be+16]) and sum(1 for z in comparison if z[4]=='data' and not z[-2])==40
assert len(r)==33309184 and u32(r,4)==24 and (top[2].one(),top[3].one())==(6008,4008)
assert (top[7].one()-top[5].one(),top[6].one()-top[4].one())==sub[0x125].num()==(6000,4000)
assert (len(top),len(rexf),nxt,snxt,len(sub))==(59,31,0,0,6) and 0x120 not in top and 0x120 not in rexf
assert list(sub)==[0x38,0x120,0x121,0x122,0x124,0x125] and (top[0x64].entry,top[0x64].one(),list(top).index(0x64))==(0x236,0x684,45)
assert (cblock.entry,cblock.typ,cblock.count,base,sub[0x125].pos)==(0x692,7,2048,0x6d2,0xed2)
assert sub[0x122].one()==len(r) and sub[0x121].one()==cif[0x1001].one()==0
assert Counter(x.count for x in cif.values())=={1:82,2:2,4:3,8:2}
assert (pr['start'],pr['size'],pr['tail'],pr['wh'])==(0x1800,466711,0,(1920,1280))
assert (second['start'],second['size'],second['tail'],second['wh'])==(0x73800,4191269,475,(6000,4000))
assert not {0x111,0x117}&set(top) and top[0x118].one()==second['start']+second['slot']
for n,desc in enumerate([
  'IFD0 0x010F=Panasonic。','IFD0 0x0110=DC-S5M2X，0x0131=Ver.2.7。仅核机型及版本。',
  'TIFF 基址 0xC。ExifIFD +708，45 项。IFD1 +30776，8 项。','Exif 0x829A=10/600=1/60 s。',
  'Exif 0x829D=36/10=F3.6。','0x8827=400，0x8830=1。','0x920A=210/10 mm，0xA405=21 mm。',
  '0xA002/0xA003 与 SOF0 均 6000×4000。','0xA434 为 61 B，LUMIX S 20-60/F3.5-5.6，与 MN 0x51 去填充后相等。',
  'IFD1 0x0201=32244 加 TIFF 起点 12 得 file 0x7E00，0x0202=5421 B，SOI/EOI 完整。',
  'Exif 0x927C 为 29268 B，file 0x5CA 起有 Panasonic 标识。',
  '33309184 B，IIU 小端头，IFD0@0x18。私有 0x0002/3=6008×4008，0x002E 指完整预览。',
  '12 B 标识后 u16=197，12 B/项，共 150 内联、47 外置。'],1):
    record(f'PH-{n:04}','独立解析目录及相关字段',desc,R if n==12 else J)
record('PH-0014','复现旧读法并比对正确起点','0x0021 是 type 7、24584 B。旧前缀来自错址 0x1DD4，TIFF 基址 0xC 加 0x180A 得 0x1816。未确认 AF 语义。',J+' + work/photos/build_mn_map.py','差异')
record('PH-0015','核对相邻外置与内联值','0x0025 在 file 0xF14，16 B 中 13 B 非零。旧错址 0x14D2 才全零。0x0026 内联的四字节仍吻合。',J+' + work/photos/build_mn_map.py','差异')
record('MED-8020','SOI 后读取 APP1','file 0x2 是 FFE1，长度字段 51612，Exif 标识后 TIFF@0xC。',J)
record('MED-8021','沿 Exif 指针与后继目录读取计数','IFD0/Exif/Interop/IFD1 分别 15/45/2/8 项。',J)
record('MED-8022','解析 Exif 0x927C','file 0x5CA 起 29268 B，+12 读到 197。',J)
record('MED-8023','两种基址下逐 u16 重算','0x0021 实际 file 0x1816，6664/12292 非零，范围 0..65535。0x1DD4 错址可复现旧 6815。',J+' + '+OLD,'差异')
record('MED-8024','排列 47 个外置区间并验证首尾相接','12+2+197×12+26890=29268。47 段恰好覆盖 file [0xF14,0x781E)，无多余 2 B，也无 4 B 后继指针。',J,'差异')
record('MED-8025','IFD1 指针、SOF 与缩略图逐字节比对','file 0x7E00 起 5421 B，160×120，与另存缩略图逐字节相等。',J+' + work/photos/thumb_P1074903.jpg')
record('MED-8010','解析 8 B 文件头','小端 magic=0x55，首目录偏移 0x18。',R)
record('MED-8011 DNGCIF-0018','遍历顶层及 Exif','IFD0@0x18 共 59 项，第 46 项 0x0064。IFD0 与 Exif 31 项均无直接 0x0120。',R)
record('DNGCIF-0019','复读 0x0064 条目','entry@0x236，value@0x23E=0x684。只核实物链接，未复核外部工具。',R,'限定')
record('MED-8012 DNGCIF-0020','解析子目录及两处后继指针','0x684 起 6 项，0x0038/0120/0121/0122/0124/0125。顶层 0x2DE 和子目录 0x6CE 后继均 0。',R)
record('DNGCIF-0021','读取子目录 0x0120','entry@0x692，type=7 count=2048，指向 0x6D2。',R)
record('DNGCIF-0022','核私有长度与文件实际长度','0x0122 type=4×1，0x1FC4200=33309184 B，等于文件大小。',R)
record('DNGCIF-0023','交叉计算上下左右边界','0x0125 在 0xED2 的两项 u32 为 6000×4000。顶层 6004−4=6000，4004−4=4000，与第二 JPEG 同尺寸。',R)
record('DNGCIF-0024','计数与类型直方图','89 项，count 1/2/4/8 对应 82/2/3/2 项，类型 1/3/4/8/257/258 对应 12/41/5/11/15/5 项。',R+' + '+A)
record('DNGCIF-0025','区分目录尾、数据尾与槽尾','0x6D2+10+89×12=0xB08 仅为条目尾。5 段外置值至 0xE1C，整个槽止于 0xED2。',R,'限定')
record('DNGCIF-0027','复核 E28 两层指针','顶层无直接 0x0120。经 0x0064→0x684→0x0120 可达 0x6D2。',R)
record('DNGCIF-0043 DNGCIF-0044 DNGCIF-0045','以现有 RW2 检验模式断言','0x0121 与 0x1001 均为 0，此帧有间接 0x0120。仅 1 个 RW2 样本，不能据此涵盖所有模式或高分辨率取值。',R,'限定')
record('MED-8013 MED-8030','从 89 个 BL 重新解码实参并逐项核对','0x6D2 的 2048 B 块含 89 项，顺序、tag、type、count 全部吻合。',R+' + '+A+'@0x99AD90')
record('MED-8031','按原始等级和标签集合复点','19 有名 + 28 可提名 + 1 仅镜像候选（0x3506）+ 41 未明=89。70 项原等级为 1◆、28◇、41○。',R+' + analysis/443-data/92-cif-tags/section.md §①','限定')
record('MED-0895 EXIF2-0206','核对旧表有名集合与样本','旧表有名 19/89，MakerNote 与 CameraIFD 的 tag 交集 0。经私有子目录取 0x0120，外部名称只沿用旧映射。',R+' + analysis/443-data/39-cameraifd/cif.csv','限定')
record('MED-8014','从标签到 JPEG EOI','0x002E→0x1800，1920×1280，SOI 至 EOI 466711 B，与 count 相等。',R)
record('MED-8015','区分预留槽和 EOI','0x0127→0x73800，槽长 4191744 B，6000×4000 JPEG 到 EOI 为 4191269 B，其后 475 B 用途未定。',R,'限定')
record('MED-8016 MED-0896 EXIF2-0207 EXIF2-0208','遍历顶层并解析两条预览','本帧无 0x0111/0x0117。0x002E 和 0x0127 各含完整 JPEG，0x0118=4664832 恰为第二槽末端。写出代码未由文件证实。',R,'限定')
record('EXIF2-0209','比对文件头与内部块','RW2 开头 u16=0x4949，+2 为 0x55，和 0xB400 不同。仅核实文件头，内部块是否实际落盘未决。',R,'限定')

# Parse the MP index rather than attributing the entire tail to padding.
mp=[]
for label,path in [('J',ROOT/J)]+[(f'B{i:02d}',s) for i,s in enumerate(backup,1)]:
    b=path.read_bytes();m=images[label];z=b.index(b'MPF\0',0,m['sof'])+4
    assert b[z-8:z-6]==b'\xff\xe2'
    order={b'II':'<',b'MM':'>'}[b[z:z+2]]
    q=struct.unpack_from(order+'I',b,z+4)[0]
    di,_=directory(b,z,z+q,z-6+big(b,z-6),order)
    assert di[0xb001].one()==2
    sizes2=[(v[1],v[2]) for v in struct.iter_unpack(order+'IIIHH',di[0xb002].data)]
    assert sizes2[0]==(m['size'],0)
    length,rel=sizes2[1];off=z+rel
    aux=jpeg(b,off,len(b))
    assert aux['size']==length and off>=m['end']
    mp.append([label,hx(z),m['size'],off-m['end'],hx(off),length,dims(aux['wh']),aux['tail']])
table('mpf.csv','sample MP_tiff main_jpeg_B gap_B aux_file aux_jpeg_B aux_SOF tail_B',mp)

pe,pm=pr['Exif'],pr['Maker']
for tag in (0x829a,0x829d,0x8827,0x920a,0xa405):assert pe[tag].num()==rexf[tag].num()
assert (pe[0x829a].num(),pe[0x829d].num(),pe[0x8827].one(),pe[0x920a].num(),pe[0xa405].one())==((10,600),(38,10),2500,(250,10),25)
assert cif[0x3420].one()==pm[0x8004].one()==4*top[0x24].one()==2564
assert cif[0x3421].one()==pm[0x8006].one()==4*top[0x26].one()==1560
assert pm[0x8005].one()==4*top[0x25].one()==1024
assert cif[0x1100].one()==cif[0x1105].one()==pm[0xc6].one()==246
assert cif[0x1202].one()==pm[0xc5].one()==0x400b and cif[0x1203].one()==25
fv=2**(cif[0x1301].one()/512); tv=2**(-cif[0x1302].one()/256); iso=100*2**(cif[0x1303].one()/256)
print('aperture, time, ISO candidates',[(round(x,6),round(mul*math.log2(x/ref),6)) for x,ref,mul in ((fv,3.8,2),(tv,1/60,1),(iso,2500,1))])

# Firmware JPEGs: enumerate Exif identifiers, recover the surrounding JPEG and walk to EOI.
tpl={};oldtpl=rows('analysis/443-data/09n-exif/evidence/jpeg_templates.csv');tpldata=[]
for code,b in [('pb1',p1),('pb5',p5)]:
    for match in re.finditer(b'Exif\0\0',b):
        off=b.rfind(b'\xff\xd8\xff',0,match.start())
        m=meta(b,jpeg(b,off,len(b)))
        assert m['tiff']==match.end()
        tpl[code,off]=m
        oldrow,=[z for z in oldtpl if int(z['soi'],0)==off]
        assert int(oldrow['jpeg_size'])==m['scan']-off+2 and int(oldrow['jpeg_size'])!=m['size']
        tpldata.append([code,hx(off),m['size'],oldrow['jpeg_size'],dims(m['wh']),m['app_len'],*ds(m),
                        m['thumb']['size'] if 'thumb' in m else '',dims(m['thumb']['wh']) if 'thumb' in m else ''])
assert Counter(k[0] for k in tpl)=={'pb1':23,'pb5':9} and sum(not m['IFD0'] for m in tpl.values())==30
table('templates.csv','module start measured_jpeg_B historic_scan_cursor_plus_2 SOF APP1_length IFD0 Exif Interop IFD1 Maker thumb_B thumb_SOF',tpldata)
tpl1=tpl['pb1',0x315da0];tpl2=tpl['pb1',0x567940];tpl3=jpeg(p5,0x11c0d0,len(p5));tpl4=tpl['pb5',0x11c710]
assert ds(tpl1)==(10,9,2,8,0) and tpl1['wh']==tpl1['thumb']['wh']==(160,120)
assert tpl1['size']==9374 and tpl1['thumb']['size']==4428 and tpl1['thumb']['start']==0x315fa8
assert tpl2['size']==36342 and tpl2['wh']==(240,240) and tpl2['thumb']['size']==11105 and tpl2['IFD1'][0x201].one()==0x20e
assert tpl3['jfif'] and tpl3['wh']==(320,180) and tpl3['size']==1587 and not tpl3['app'] and tpl3['sof']==0x11c16e
assert tpl4['jfif'] and tpl4['wh']==(240,240) and tpl4['size']==1551 and tpl4['app_len']==22 and tpl4['sof']==0x11c7c6 and not tpl4['IFD0']
assert p1[0x315da0:0x315dac]==bytes.fromhex('ff d8 ff e1 13 50')+b'Exif\0\0' and p1[0x315dac:0x315db4]==b'II*\0\x08\0\0\0'
assert p1[0x3170f4:0x3170f6]==b'\xff\xdb' and tpl1['end']==0x31823e
record('EXIF2-0157','按完整 JPEG 包含的 Exif 目录计数','pb1 23 张、pb5 9 张，其中 30 张 IFD0 计数为零，2 张有 IFD1 缩略图。旧附表 jpeg_size 列实际取 SOS 结束游标+2。',P1+' + '+P5)
record('EXIF2-0158 MED-0801','主模板 SOI 与 APP1','0x315DA0，SOI 后 FFE1，长度 0x1350，标识 Exif。',P1)
record('EXIF2-0159 MED-0802','主模板 TIFF 头','0x315DAC，小端 magic=42，IFD0 相对 +8。',P1)
for n,at,num,width_ in [(803,0x315db4,10,2),(814,0x315e2e,0x186,4),(815,0x315e7a,9,2),(825,0x315ee8,0,4),
                       (826,0x315f14,2,2),(829,0x315f32,8,2),(838,0x315f94,0,4)]:
    key=f'MED-{n:04}';s=master[key]
    assert int(s['file_offset'],0)==at and int(s['length'])==width_ and int(s['value'],0)==num
    assert int.from_bytes(p1[at:at+width_],'little')==num
    record(key,'主模板目录计数或后继指针',f'file {hx(at)}，{width_} B 小端={num}。',P1)
template_rows=[]
for label,topm in [('T1',tpl1),('T2',tpl2)]:
    for area in ('IFD0','Exif','Interop','IFD1'):
        template_rows.extend(entries(label,area,topm[area]))
table('template_directories.csv','template directory tag type count entry_file value_file bytes storage approved_numbers',template_rows)
for area,num in [('IFD0',804),('Exif',816),('Interop',827),('IFD1',830)]:
    for n,v in enumerate(tpl1[area].values(),num):
        ks=f'MED-{n:04}';s=master[ks];val=s['value']
        assert int(s['file_offset'],0)==v.entry and int(s['length'])==12
        if area!='Interop':assert int(val.split()[0],0)==v.tag
        ty={2:'ASCII',3:'SHORT',4:'LONG',5:'RATIONAL',7:'UNDEF'}[v.typ]
        assert f'{ty} count={v.count}' in val
        if 'TIFF+' in val:assert int(re.search(r'TIFF\+(0x[0-9A-F]+)',val)[1],0)==v.pos-tpl1['tiff']
        if v.typ in (3,4):
            assert int(re.search(r'value=(0x[0-9A-F]+|\d+)',val)[1],0)==v.one()
            explanation=str(v.one())
        elif v.typ==5:
            assert v.num()==(72,1) and '72/1' in val
            explanation='72/1'
        elif n in (811,817,818):
            assert v.text()==tpl1['IFD0'][0x132].text() and tpl1['IFD0'][0x132].text().decode() in master['MED-0811']['value']
            explanation='模板时间字段内部相同'
        elif n==819:
            assert v.data==bytes((1,2,3,0));explanation='分量序列 1/2/3/0'
        else:
            expected={804:'Panasonic',805:'PHOTOfunSTUDIO',810:'2.01L013',816:'0210',820:'0100',827:'R98',828:'0100'}[n]
            assert v.text()==expected.encode() and expected in val
            explanation=expected
        text=f'{area} {hx(v.tag)} {ty}×{v.count}，entry={hx(v.entry)}，数据@{hx(v.pos)}，{explanation}。'
        if n==812:text+='值 2 表示 co-sited，原表标成居中，居中值为 1。'
        record(ks,'静态模板逐项解析并比对偏移、类型、计数及值',text,P1,'差异' if n==812 else '吻合')
record('EXIF2-0160','读取 IFD1 的缩略图指针','0x315F70 的 0x0201 值 0x1FC，加 TIFF 基址得 0x315FA8。',P1)
record('EXIF2-0161','读取 IFD1 的缩略图长度','0x315F7C 的 0x0202 值 0x114C=4428 B。',P1)
record('EXIF2-0162 MED-0839 MED-8042','沿 IFD1 读取并扫描内图至 EOI','file [0x315FA8,0x3170F4) 4428 B，160×120，完整 JPEG。',P1)
record('MED-0840','检查 APP1 后主码流','0x3170F4 起为 FFDB。',P1)
record('MED-0841 MED-8040','扫描主图至 EOI','0x315DA0 至 0x31823C 的 EOI 末尾共 9374 B。Exif 目录 10/9/2/8 项。',P1)
record('MED-8041','主模板 IFD0 与实物对照','10 项，模板标注 PHOTOfunSTUDIO，实拍为 DC-S5M2X，二者分列。',P1+' + '+J)
record('EXIF2-0163','第二完整模板起止与 IFD1','0x567940 起 36342 B，主图 240×240，缩略图相对 +0x20E，11105 B，160×120。',P1)
record('EXIF2-0190 MED-0891','解析 JFIF 无 Exif 占位图','0x11C0D0，1587 B，SOF0@0x11C16E，320×180，无 Exif。',P5)
record('EXIF2-0191 MED-0892','解析 JFIF 空 Exif 占位图','0x11C710，1551 B，SOF0@0x11C7C6，240×240，APP1 长 22，IFD0 无项。',P5)
p12name='work/sdlogic/upd_v27_plain/12_postboot1_r_2.bin'
p12=binary(p12name); t12=p12.index(b'II*\0');dd,_=directory(p12,t12,t12+u32(p12,t12+4),len(p12))
assert len(dd)==13 and 0x8769 not in dd and not p12.count(b'Exif\0\0')
record('EXIF2-0196','独立 TIFF 目录','小端 TIFF 头在 '+hx(t12)+'，13 项，未见 0x8769 或 Exif 标识。其确切用途未证。',p12name,'限定')
record('EXIF2-0201','将完整模板与独立 TIFF 分开','pb1 两张完整模板分别 160×120、240×240。独立 TIFF 另计 13 项。实拍动态填充点未由模板定位。',P1+' + '+p12name,'限定')

check_ins(p1,{0x8a670:'adrp x0, #0x8a000',0x8a674:'ldr x0, [x0, #0x680]',0x8a678:'ret',0x8a690:'mov w0, #0x249e',0x8a694:'ret',
              0x94434:'bl #0x8a670',0x9443c:'add x19, x19, #0x18, lsl #12',0x94440:'ldr x21, [x19, #0x3b78]',0x94444:'bl #0x8a690',0x94460:'bl #0x26c',
              0x8b660:'sub sp, sp, #0x310',0x8b738:'add x26, x27, #0x18, lsl #12',0x8b78c:'str x1, [x26, #0x3b78]',0x8b790:'str w0, [x26, #0x3b80]',0x8b804:'bl #0x94410'})
assert struct.unpack_from('<Q',p1,0x8a680)[0]==0x11edb6000+0x315da0
def bl_to(b,p,base=0):
    word=u32(b,p);assert word>>26==37
    return base+p+(((word&0x3ffffff)^0x2000000)-0x2000000)*4
assert bl_to(p1,0x944a4,0x11edb6000)==0x11ca36000+0x758390
record('EXIF2-0164 MED-0842 MED-8043','读 getter 三指令及 literal','pb1+0x8A670 返回 [0x8A680]=0x11F0CBDA0，减模块基址 0x11EDB6000 得 0x315DA0。',P1)
record('EXIF2-0165 MED-0843','getter 与实测 EOI 比对','0x8A690 返回 0x249E，等于 JPEG 完整长度 9374 B。',P1)
record('MED-0844','重建复制目的地址','0x9443C 先加 0x18000，再从 +0x3B78 取指针。相对传入 ctx 是 +0x1BB78，原表少 0x18000。',P1,'差异')
record('EXIF2-0166','跨模块 BL 与复制长度','0x94434/44 读取地址及 9374 B 长度，+0x1BB78 取缓冲指针，0x944A4 转 app 0x758390。',P1+' + '+A)
record('EXIF2-0167','复原调用者栈帧起点','0x8B804 确为 BL 0x94410。上层函数序言从 0x8B660 分配栈 0x310，旧称起点 0x8B700 已在函数中段。',P1,'差异')
record('EXIF2-0168','还原对象子基址','0x8B738 先加 0x18000，0x8B78C/790 存子对象 +0x3B78/+0x3B80，等于完整 ctx +0x1BB78/+0x1BB80。',P1,'限定')

# Check the internal raw-header constructor without projecting it onto a user file.
def qword(data,p):return struct.unpack_from('<Q',data,p)[0]
check_ins(a,{0x73b254:'mov w28, #0',0x73b2a8:'mov w27, #0',0x73b2b0:'strb w23, [sp]',0x73b2c0:'mov w1, w27',
 0x73b2c4:'add x0, x22, w28, uxtw',0x73b2d0:'str w20, [sp, #8]',0x73b2d4:'bl #0x833900',0x73b2d8:'add w28, w28, w0',
 0x73b2dc:'add w8, w27, #1',0x73b2e4:'cbnz w0, #0x73b2b0',0x833900:'stp x19, x20, [sp, #-0x90]!',0x833904:'ands w1, w1, #0xffff',
 0x83390c:'stp x5, x4, [sp, #0x78]',0x833910:'str x3, [sp, #0x88]',0x833914:'b.eq #0x83395c',0x833918:'sub w2, w1, #1',0x833920:'cmp w3, #7',
 0x833924:'b.ls #0x833c3c',0x833928:'sub w2, w1, #9',0x833930:'cmp w3, #0x1f',0x833934:'b.ls #0x833bf8',
 0x833938:'sub w1, w1, #0x29',0x833940:'mov w2, #0',0x833944:'cmp w3, #3',0x833948:'b.ls #0x833c8c',0x83394c:'mov w0, w2',
 0x83398c:'mov x2, #0x400',0x833994:'ldp w3, w28, [sp, #0x78]',0x833998:'ldp w5, w4, [sp, #0x80]',0x83399c:'ldp w27, w20, [sp, #0x88]',
 0x8339ac:'mov w0, #-0x4c00',0x833a84:'ldrb w0, [sp, #0x90]',0x833b78:'mov x2, #0x200',0x833b7c:'ldr w0, [sp, #0x98]',
 0x833bb8:'csel w0, w0, w1, ls',0x833bc0:'mov w0, #0x2000000',0x833bc4:'mov x1, x22',0x833bcc:'add x0, x19, x2',0x833bd0:'bl #0x10a4',
 0x833bd4:'mov w2, #0x400',0x833bfc:'mov x2, #0x400',0x833c40:'mov x2, #0x400',0x833c90:'mov x2, #0x400'})
assert struct.unpack_from('<QQQ',a,0x833da0)==(0x10f810000,0x10f850000,0x115d5fef0)
assert qword(a,0x833d30)==0x1172bc3e0 and qword(a,0x833d38)==0x115ca5bd0
assert qword(a,0x833d68)==0x10f936008 and qword(a,0x833d88)==0x10f88c020
def literal(at,expect):
    pos=qword(a,at)-0x11ca36000
    assert a[pos:pos+len(expect)+1]==expect+b'\0'
for at,w in zip((0x833d40,0x833d48,0x833d50,0x833d58,0x833d60,0x833d70,0x833d78,0x833d80,0x833d90,0x833d98),
                (b'RGGB',b'GRBG',b'BGGR',b'GBRG',b'rec_cam_rawheader.c',b'MANUFACTURE_NAME',b'Panasonic',b'CAMERA_NAME',b'CCDFORMAT_NAME',b'VENUS 12bit CCD IMAGE')):
    literal(at,w)
assert not r.count(b'MANUFACTURE_NAME') and not r.count(b'VENUS 12bit CCD IMAGE')
record('EXIF2-0096 MED-0870','逐分支还原内部头构造器','selector 低 16 位为 0 时清 0x400 B 并填头，1..44 选预置块，超过 44 返回 0。实拍 RW2 未见两个固定键值串。',A+'@0x833900 + '+R,'限定')
record('EXIF2-0138','按无符号立即数与分支算组数','1..8、9..40、41..44 三组各 8/32/4 块，每块步长及拷贝量均 0x400 B。',A+'@0x833918')
record('EXIF2-0139','复读三个指针','0x833DA0 起依次 0x10F810000、0x10F850000、0x115D5FEF0，未核运行期对象身份。',A,'限定')
record('EXIF2-0140','还原上下游调用与循环','0x73B2D4 调用返回后累计长度并递增 selector，0..44 返回 0x400，45 返回 0。累计 45×1024=46080=0xB400。不能由此认定落在最终 RW2 条带。',A+' + '+R,'限定')
record('EXIF2-0141','解引用源名','0x833D60 指向 file 0x209C888 的 rec_cam_rawheader.c。',A)
record('EXIF2-0142 MED-0871','CFA 字符串与分支交叉','0x1D19C80 起四串每条步长 8。第一 CFA 域按选择 0..3 映射 BGGR/GRBG/GBRG/RGGB。',A)
record('EXIF2-0143 MED-0875','复读指针池并回查字面值','0x833D30/38 取两组全局对象，0x833D40..58 取 CFA，0x833D70..98 取键值或运行指针。',A)
record('MED-0872','按目的偏移复读三处字符串拷贝','+0x48/+0x68/+0x88 存厂商键、Panasonic 和相机名键，+0xA8 另拷 26 B。',A)
record('MED-0873','格式串与复制点','+0xC8 为格式键，+0xE8 有 21 字符，加终止符共 22 B。',A)
record('MED-0874','追踪 memcpy 参数 x2','0x833B78 置 x2=0x200，0x833BCC 取 dst+0x200，0x833BD0 拷 512 B。主表称复制 0x400 B，与 EXIF2-0137 冲突。',A,'差异')
rawparts=[
 (0,2,'0xB400，等于外层累计长度'),(2,2,'x4 的 bit 0..15'),(4,2,'x4 的 bit 32..47'),(6,2,'x5 的 bit 0..15'),
 (8,2,'x5 的 bit 32..47'),(10,2,'x3 的 bit 0..15'),(12,2,'x3 的 bit 32..47'),(14,5,'第一 CFA 串由对象子表 +8 选择'),
 (0x13,1,'状态字节 +0x138 是否为 1'),(0x14,1,'w6 低 8 位'),(0x15,1,'0x82 + (w7 低 8 位非零)'),(0x16,2,'0x48'),(0x18,2,'0x400'),
 (0x1a,2,'0xFFFF'),(0x1c,2,'0xFFFF'),(0x1e,8,'4 个 u16 分别写 +0x1E..+0x24'),(0x26,2,'0xB400'),(0x28,1,'0x10'),
 (0x2a,2,'配置对象 +0xA8'),(0x2c,2,'配置对象 +0xAA'),(0x32,2,'配置对象 +0x40'),(0x34,2,'配置对象 +0x42'),(0x38,5,'第二 CFA 串由对象子表 +0 选择'),
 (0x40,4,'0x3FF'),(0x44,4,'0xFFF'),(0x48,17,'厂商名键含末零'),(0x68,10,'Panasonic 含末零'),(0x88,12,'相机名键含末零'),
 (0xa8,26,'memcpy 长 26 B'),(0xc8,15,'格式键含末零'),(0xe8,22,'21 个字符，加终止符共写 22 B。原 length=21 只计字符'),
 (0x108,2,'分配 0x90 栈帧后取 sp+0x98，即入口 sp+8。调用者另在入口 sp 放第一个栈参，按通用参数位置该项是第 10 个'),(0x10c,4,'入参 w2'),
 (0x1ec,4,'状态对象 +0x94'),(0x1f0,4,'状态对象 +0x130'),(0x1f4,2,'状态对象 +0xA4'),(0x1f6,2,'状态对象 +0xB4'),(0x1f8,2,'状态对象 +0xBC'),
 (0x1fa,2,'min(状态 +0x2F0,65535)'),(0x1fc,4,'0x02000000'),(0x200,512,'0x200 B 状态副本')]
assert len(rawparts)==41
rawlog=[]
for n,(off,length,desc) in enumerate(rawparts,97):
    key=f'EXIF2-{n:04}';v=master[key];p=int(v['file_offset'],0)
    assert int(v['length'])==length-(n==127) and int(re.search(r'\+(0x[0-9A-F]+)',v['meaning'])[1],0)==off
    op,oper=decode(a,p,p+4)[p]
    if op=='bl':
        assert oper==('#0x10a4' if n in (125,137) else '#0x1374')
        if n not in (104,119,137):check_ins(a,{p-4:f'add x0, x19, #{off:#x}'})
    elif n==119:assert op=='adrp' and decode(a,p+12,p+16)[p+12]==('bl','#0x1374')
    else:
        assert op=={1:'strb',2:'strh',4:'str',8:'strh'}[length]
        assert oper.endswith('[x19]') if off==0 else (oper.endswith(f'[x19, #{off:#x}]') or oper.endswith(f'[x19, #{off}]'))
    status='差异' if n in (127,128) else ('限定' if n in (97,104,107,119) else '吻合')
    record(key,'内部头逐项复读存储或复制指令',f'file {hx(p)}，头 +{hx(off)}，{length} B。{desc}。',A,status)
    rawlog.append([key,hx(p),hx(off),length,desc,status])
table('raw_header.csv','rid instruction_file block_offset bytes evidence result',rawlog)

check_ins(a,{0x4aa2e8:'bl #0x2f8cf0',0x4aa2f0:'cmp w2, #0x55',0x4aa2f4:'b.eq #0x4aa560',0x4aa2fc:'mov w25, #0x285',
 0x4aa300:'cmp w2, #0xab',0x4aa304:'b.eq #0x4aa314',0x4aa308:'mov w25, #0x200',0x4aa30c:'cmp w2, #0x100',0x4aa310:'b.ne #0x4aa538',
 0x4aa530:'mov w25, #0x400',0x4aa534:'cbz w2, #0x4aa314',0x4aa560:'mov w25, #0x32d',0x4aa484:'mov w3, #0x200',
 0x4aa488:'cmp w25, #0x400',0x4aa4b0:'b.eq #0x4aa518',0x4aa4c8:'add w2, w1, w2, lsr #10',0x4aa4d8:'add w1, w6, w1, lsr #10',0x4aa4e8:'add w0, w5, w0, lsr #10',
 0x4ac040:'sub w1, w0, #8',0x4ac044:'cmp w1, #0xfd',0x4ac050:'mov w2, #0x128',0x4ac054:'mov x1, #0x68',0x4ac2fc:'mov w1, #0x5c',0x4ac300:'umull x0, w0, w1'})
record('MED-0859','逐支还原比例常量','格式码 0/0x55/0xAB/0x100 对应 0x400/0x32D/0x285/0x200。旧表后三项错位。先保存基线再将 +0x58/68/78 写 0x200。',A+'@0x4AA2C0','差异')
record('DNGCIF-0016','检查比例码与调用次序','0x4AA2E8 取码，0x4AA45C 已调用 CameraIFD，0x4AA4C8/D8/E8 再对三路做 Q10 缩放。',A,'限定')
record('DNGCIF-0011','复查各模式表实际乘数','4 处先检查 (mode−8)≤253。前三处乘 (mode−8)，步长 0xE34/0x128/0x28。0x4AC300 实际乘原 mode×0x5C，未减 8。',A,'差异')
record('DNGCIF-0012','重建输出表寻址','file 0x4AC040，基址+(mode−8)×0x128+0x68。',A)

# JPEG reader: compare actual marker-relative offsets and bytes in the test file.
check_ins(a,{0x7582ec:'mov w20, #0x64',0x758358:'add x0, x0, #2',0x758388+0x38:'cmp w0, #0xdb',
 0x7583cc:'cmp w0, #0xc4',0x7583d8:'cmp w0, #0xc0',0x7583e8:'add x23, x19, #5',0x7583fc:'str w0, [x21, #4]',
 0x758400:'add x0, x19, #7',0x75840c:'str w0, [x21]',0x758414:'cmp w0, #3',0x75841c:'ldrb w1, [x19, #0xa]',
 0x758428:'ldrb w2, [x19, #0xd]',0x758434:'ldrb w3, [x19, #0x10]',0x758444:'ldrb w4, [x19, #0xb]',
 0x75844c:'ldrb w1, [x19, #0xe]',0x758454:'ldrb w1, [x19, #0x11]',0x758460:'cmp w0, #0x21',0x758468:'cmp w0, #0x22',0x758470:'cmp w0, #0x11',
 0x758588:'bl #0x7582e0',0x758594:'bl #0x7582e0',0x7585d0:'cmp x1, #6',0x758638:'sub x23, x19, #4',0x7586d0:'cmp w0, #0x202',
 0x7586dc:'add x0, x19, #8',0x7586e4:'str w0, [x26]',0x758730:'cmp w0, #0x201',0x758748:'add w0, w0, #0xc',0x75874c:'add x23, x23, x0',
 0x75875c:'mov w1, #0xffd8',0x758760:'cmp w1, w0, uxth'})
ids=[j[main['sof']+x] for x in (10,13,16)];sample=[j[main['sof']+x] for x in (11,14,17)]
assert ids==[1,2,3] and sample[1:]==[17,17]
record('MED-0846','复读扫描步数和返回点','0x7582EC 置 100，匹配时 0x758358 返回标志起点 +2，即标志后的长度位置。',A,'限定')
record('MED-0847 EXIF2-0177','核对 SOF0 读取及采样立即数','先检查 0xDB/0xC4/0xC0，SOF0 +5 取高、+7 取宽，检查 3 分量和 0x11/0x21/0x22。',A)
record('MED-0848','SOF0 字段与固件占位图交叉','pb5 0x11C16E 的 +5 为 180，+7 为 320。app 0x7583FC/40C 分别写 out+4 与 out。',A+' + '+P5)
record('MED-0849','核 SOF0 分量描述三元组','+0xA/D/10 为分量编号 1/2/3。采样在 +0xB/E/11，实物为 '+','.join(map(hx,sample))+'。',A+'@0x75841C + '+J,'差异')
record('EXIF2-0172 EXIF2-0173','缩略图读侧路径','0x758588、594 搜 SOI 与 APP1，0x7585D0 比对 6 B 标识，再扫 12 B 项。实物提取长度 5421 B。',A+' + '+J)
record('EXIF2-0174','核缩略图长度读取','0x7586D0 比 0x0202，0x7586DC 取项 +8，0x7586E4 写输出长度。',A)
record('EXIF2-0175','代回实际 APP1 标志坐标','0x758638 取 x23=APP1 标志+2−4，随后加 12。指针实际为 APP1 标志+10+offset。本帧 2+10+32244=32256。原 +12 表达式多 2 B。',A+' + '+J,'差异')
record('EXIF2-0176','复读 SOI 校验','0x75875C 置比较常量 0xFFD8，0x758760 执行比较。实物缩略图 0x7E00 命中。',A+' + '+J)
assert a.count(b'Exif\0\0')==1 and a.index(b'Exif\0\0')==0x1dbaa60 and a.index(b'jpeg_header.c')==0x1dbaa68
assert qword(a,0x7587d0)==0x11ca36000+0x1dbaa60 and a.count(struct.pack('<Q',qword(a,0x7587d0)))==1
record('EXIF2-0192 EXIF2-0193 MED-0851','全 app 检索标识与绝对指针','Exif 标识仅在 0x1DBAA60，邻接 0x1DBAA68 的源名，唯一对应 qword 指针在 0x7587D0。',A)
assert all(a.count(k)==0 for k in [b'IIU\0',b'II*\0',b'MM\0*'])
record('EXIF2-0151','仅核 app 字面标记','IIU、II*、大端 TIFF 的完整四字节标记各 0。0x99ADE4..E8 以两条指令合成小端 TIFF。',A)
record('EXIF2-0194 MED-8044 MED-0894','分别核常量、提取器与片段写入','app 标准 TIFF 头字面量 0，Exif 标识 1 个，由读取器引用。仍无法确定量产 JPEG IFD0 逐项动态写出位置。',A,'未决')

P3='work/sdlogic/upd_v27_plain/09_postboot3_r.bin'; B3='work/sdlogic/upd_v27_plain/13_postboot3_r_2.bin'
p3,b3=map(binary,(P3,B3))
for i,(name,frag) in enumerate([('SOI',b'\xff\xd8'),('APP1',b'\xff\xe1'),('APP2',b'\xff\xe2'),('Exif',b'Exif\0\0'),('MPF',b'MPF\0')]):
    get=0x4b9be0+32*i;send=0x4c3b30+112*i
    at=qword(p3,get+24)-0x121576000
    assert b3[at:at+len(frag)]==frag
    check_ins(p3,{get:f'mov w1, #{len(frag)}',get+4:'str w1, [x0]',get+12:f'ldr x0, [x0, #{(get+24)&0xfff:#x}]',get+16:'ret',
                  send+24:f'bl #{get:#x}',send+56:'bl #0x15c',send+64:'str w0, [x19]'})
    record(f'EXIF2-{178+i:04}','解引用片段指针并核长度',f'pb3 {hx(get)} 取 B3 {hx(at)}，{name} 长度 {len(frag)} B。',P3+' + '+B3)
    record(f'EXIF2-{183+i:04}','复核访问器和拷贝调用',f'pb3 {hx(send)} 调 {hx(get)} 获取 {name}，长度 {len(frag)} B，调用 file 0x15C 并写回长度。',P3)
record('EXIF2-0202','核五个片段装配入口','0x4C3B30 起五处步长 0x70，分别取得 SOI/APP1/APP2/Exif/MPF，未由此证明整套 JPEG 动态写入链。',P3+' + '+B3,'限定')
check_ins(p3,{0x4c3d70:'sub w19, w19, #0xc',0x4c3d98:'sub w2, w2, #2',0x4c3dd0:'mov w1, #-1',0x4c3dd8:'bl #0x4cb0e0',
              0x4c3de4:'mov w1, #-1',0x4c3dec:'bl #0x4cb0e0',0x4cb0f4:'and w22, w1, #0xff'})
record('EXIF2-0198','追踪两处调用入参和目的区间','0x4C3D60 比较间隙长度，两次按需用 0xFF 填充，0x4C3DD8/DEC 调 0x4CB0E0。此段未见写 APP 长度字段的指令。',P3,'差异')
assert p3[0x57ff58:0x57ff58+200].find(b'makeJpegHeader')!=-1
record('MED-0888','检查类型与文本','0x57FF58 附近为 makeJpegHeader 签名，无法单凭字符地址指定可执行函数。',P3,'限定')
assert a.index(b'CE_JPEG_Encode_Start')==0x21694fe and a.index(b'ce_jpeg.c')==0x21694eb
record('MED-0889 MED-8003','区分源名、日志和函数地址','ce_jpeg.c@0x21694EB，CE_JPEG_Encode_Start@0x21694FE。只是文本，不能直接推断编码入口或复用关系。',A,'限定')
check_ins(a,{0x119170:'mov w0, #0x25c',0x119190:'mov w0, #0x2ce',0x1191a0:'mov w0, #0x2cf',0x119240:'mov w0, #0x25d',
             0x1191fc:'bl #0x5e65e0',0x29da00:'mov w1, #0xffff',0x29da20:'ldrh w0, [x19, #0x10]!',0x29da38:'ldrb w0, [x19, #2]',
             0x29da3c:'cbz w0, #0x29da2c',0x29da40:'strb w21, [x19, #2]'})
assert qword(a,0x1192e8)==0x10fa080c0
for k,tag,at1,at2 in [(863,0x10f,0x1191e4,0x1192c8),(864,0x110,0x119284,0x119214),(865,0x111,0x1191f4,0x1192d8),(866,0x112,0x119294,0x119224)]:
    for loc,v in [(at1,2),(at2,4)]:
        check_ins(a,{loc-4:f'mov w1, #{v}',loc:f'mov w0, #{tag:#x}',loc+4:'bl #0x29d9d0'})
    measured=f'实物 TIFF type={top[tag].typ}' if tag in top else '本帧无该项'
    record(f'MED-{k:04}','检查选择器双分支与文件类型',f'{hx(tag)} 在 {hx(at1)}/{hx(at2)} 传参 2/4，{measured}。描述符字节不宜直接命名为 TIFF type。',A+' + '+R,'限定')
record('MED-0862 EXIF2-0203','描述符与实物交叉','配置 0x10F/110/111/112 等八个编号，取 2 或 4。但实物 0x112 type 3 且 0x111 缺失，不能认定描述符 +2 为原样 TIFF 类型。',A+' + '+R,'限定')
record('MED-0867 EXIF2-0204','重读查找及写条件','按 0x10 B 步长找 u16 编号，遇 0xFFFF 结束。命中后仅在原 +2 非零时写 1 B，字段语义待证。',A+'@0x29D9D0','限定')
record('MED-0868 EXIF2-0205','复读描述符指针','0x1192E8 小端 qword 为 0x10FA080C0，表内容及动态身份未验证。',A,'限定')
record('MED-0869','计算直接调用目的','0x1191FC 调用 file 0x5E65E0，加 app 基址得 0x11D01C5E0，结果关联 0x0110 和 0x0112。',A)

# Scope is the app and selected postboot components, not an all-firmware absence claim.
terms='DNGVersion/DNGPrivateData/OpcodeList/DefaultCrop/ColorMatrix/AsShotNeutral/CameraCalibration/JpgFromRaw/Adobe/LJPEG/Huffman/SOF3'.split('/')
assert len(a)==36160000 and all(term.encode() not in a for term in terms) and p1.count(b'Adobe')==88
record('EXIF2-0150 MED-0881 MED-8050','全 app 逐字节搜主表指定字符串','36160000 B 内 12 个大小写敏感 token 均为 0。不能由此断言所有固件路径或编码器均不存在。',A,'限定')
record('DNGR-0028 EXIF2-0156','按组件分别计数','Adobe 在 pb1 为 88 次，app 为 0 次。本次未将该字符串当作 DNG 写出证据。',P1+' + '+A,'限定')
for ks,source,b,at,token in [('EXIF2-0144 MED-0880',A,a,0x1d19c48,b'COMPRESSED_DNG'),('MED-0876',A,a,0x21a4ea7,b'raw_compress = %d (0:uncomp, 4:dng)'),
    ('EXIF2-0146 MED-0879',A,a,0x2187888,b'STL_DNG_RAW_ENCODE'),('EXIF2-0147',A,a,0x21878a0,b'STL_DNG_RAW_DECODE'),
    ('EXIF2-0152 MED-0882',P3,p3,0x592e08,b'.DNG'),('EXIF2-0153 MED-0883',P5,p5,0x139220,b'<format>dng</format>'),
    ('EXIF2-0154',P5,p5,0x119a10,b'/DO%s.DNG'),('EXIF2-0155 MED-0884',A,a,0x20b6318,b'RAW_DNG')]:
    assert b[at:at+len(token)]==token
    record(ks,'逐字节比对字面串',f'file {hx(at)} 可读 {token.decode()}，仅证字面量，未验证运行期使用或内存分配。',source,'限定')
assert a.find(b'raw_compress = %d (0:uncomp, 4:dng)')==0x21a4ea7
record('EXIF2-0145','对比字符串起点与子串','raw_compress 子串实际自 0x21A4EA7 起，比所引 0x21A4E90 晚 23 B。该址是日志上下文。',A,'限定')
check_ins(a,{0xd81174:'mov w1, #0x19',0xd8117c:'ldr w0, [x0, #0x18]',0xd81180:'cmp w0, #4',0xd81184:'mov w0, #0x18',
             0xd81188:'csel w0, w0, w1, eq',0xd8118c:'strh w0, [x21, #8]',0xd814a4:'add w0, w5, #0x1f',0xd814a8:'and w0, w0, #0xffffffe0',0xd814ac:'cmp w6, w0, lsl #1'})
record('EXIF2-0148 MED-0877 MED-8051','复读 raw worker 选择器','0xD81174 开始装参，0xD81180 比 4。相等则 0x18，否则 0x19，写 +8 的半字。不能判断产品可达性。',A,'限定')
record('EXIF2-0149 MED-0878','行宽换算与位移核对','0xD814A4..AC 比较 2×((width+31)&~31) 与行距，按宽 6008 试算为 12032 B。',A)
assert a.count(b'.JPG')==a.count(b'.RW2')==0
record('MED-8052','核大写扩展名字面量','app 内大写 .JPG 和 .RW2 分别 0 次，无法反推出落盘命名实现。',A,'限定')

table('rid.csv','rid test result detail source',[rid[k] for k in sorted(rid)])
def safe_output(text):
    assert not re.search(r'(?i)(?:[a-f0-9]{32}|\d{4}:\d\d:\d\d|\b(?:\d{1,3}\.){3}\d{1,3}\b|/Users/|(?:https?|ssh)://)',text)
    assert not any(i in text.lower() for i in ('serialnumber','uniqueid','gpslatitude','gpslongitude'))
for txt in output.values():safe_output(txt)
def finish():
    assert sys.argv[1:] in ([],['--check'])
    path=HERE/'明细'
    if not sys.argv[1:]:path.mkdir(exist_ok=True)
    for name,txt in output.items():
        dest=(HERE if name=='rid.csv' else path)/name
        assert dest.resolve().is_relative_to(HERE)
        if sys.argv[1:]: assert dest.read_bytes()==txt.encode(),name
        elif not dest.exists() or dest.read_bytes()!=txt.encode():dest.write_bytes(txt.encode())
    print('WF08',len(rid),len(master),Counter(z[2] for z in rid.values()))
    print('discrepancies',sorted(k for k,v in rid.items() if v[2]=='差异'))
    print('per table',[(k,len(v.splitlines())-1) for k,v in output.items()])
if __name__=='__main__':finish()
