"""Only reads local stock components and old tables, emits audit CSVs here."""
from pathlib import Path
import csv, collections, hashlib, re, struct, capstone, numpy as np
out=Path(__file__).resolve().parent
A='work/compress_pr_app.bin'; R='work/unpacked/rtos/rtos.bin'; E='analysis/comps/18_eep_fix.bin';base=0x11ca36000
a,r,e=(Path(f).read_bytes() for f in [A,R,E]);assert hashlib.sha256(a).hexdigest()[:16]=='75a4946f2b762f0b'
raw='analysis/443-data/';table={'MCB':'65-mc-banks/mc.csv','LT':'80-ltm-tdnr/lt.csv','WNRC':'77-wnr-consumer/wnrc.csv'}
def data(f):
 with open(f,encoding='utf-8-sig') as fin:return list(csv.DictReader(fin))
def write(f,head,rows):
 with (out/f).open('w',encoding='utf-8',newline='') as dest:
  w=csv.writer(dest,lineterminator='\n');w.writerow(head.split());w.writerows(rows)
rows={f'{k}-{i:04}':x for k,v in table.items() for i,x in enumerate(data(raw+v),1)}
master={x['rid']:x for x in data('analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv') if x['rid'] in rows and x['workflow']=='WF06'}
assert len(rows)==len(master)==1317
q=lambda o:struct.unpack_from('<Q',a,o)[0]
hx=lambda n:f'0x{n:X}'
md=capstone.Cs(capstone.CS_ARCH_ARM64,capstone.CS_MODE_ARM);md.detail=True
ops=lambda o,n:list(md.disasm(a[o:o+n],o))
records=[];yes='吻合';no='差异';part='限定';unknown='未决'
def add(rid,text,result=yes,source=A,test='原值与A64指令交叉复算'):
 assert rid in master
 records.append([rid,test,result,text,source+' + '+raw+table[rid.split('-')[0]]])
def one(x):return next(md.disasm(a[x:x+4],x))
def expect(x,pattern):assert pattern in one(x).op_str,(hex(x),one(x).op_str)
# Register-label addresses are recovered from the literal loads at each manufacturer's dump routine.
dump=[]
for k,start,stop in [('LT',39,409),('WNRC',34,260)]:
 for idx in range(start,stop+1):
  rid=f'{k}-{idx:04}';row=rows[rid];elf=k=='WNRC';islt=idx<256 and not elf
  name=row['item'];site=int(re.search(r'file (0x[0-9A-Fa-f]+)' if elf else 'site=(\\d+)',row['evidence'])[1],0)
  goal='].ELF.'+name[8:] if elf else name.split('[',1)[1];code=ops(site-32,92);pages={};imm=0;step=0;src={};mem=[]
  for ins in code:
   s=ins.op_str;t=ins.operands;mn=ins.mnemonic
   if mn=='adrp':pages[t[0].reg]=t[1].imm
   if mn=='ubfiz' and ins.address<=site:step=t[2].imm
   if mn=='add' and ins.address<=site and t[2].type==capstone.CS_OP_IMM and not t[2].shift.value and 'x0, x0,' in s or (mn=='add' and ins.address<=site and 'x1, x1, #' in s):imm=t[2].imm
   if mn=='ldr' and s.startswith(('x4,','x3,')) and t[1].mem.base in pages:
    slot=pages[t[1].mem.base]+t[1].mem.disp
    if 0<=slot<len(a)-8:src[s[:2]]=(slot,q(slot))
   if mn=='ldr' and s.startswith(('w5,','x5,','w6,','x6,')):mem.append((t[1].mem.disp,64 if s[0]=='x' else 32))
  b=src.get('x4',(0,0))[1]+(0x200000 if elf else 0);o=src.get('x3',(0,0))[1]-base
  label=a[o:o+120].split(b'\0')[0].decode('ascii','replace') if 0<=o<len(a) else ''
  addr=b+imm;expected=int(master[rid]['register'],16);bits=64 if 'dword' in name else 32
  rel=imm-0x800 if islt and imm>=0x800 else imm
  audit=[b==(0x16200000 if elf else 0x16240000 if islt else 0x162c0000),addr==expected,step==(15 if elf else 13 if islt else 12),label==goal,(rel,bits) in mem]
  dump.append([rid,name,hx(site),hx(o),label,hx(b),step,hx(imm),hx(addr),hx(addr+(1<<step)),bits,str(mem),''.join('1' if x else '0' for x in audit)])
print('dump',collections.Counter(z[-1] for z in dump));print('examples',list({t[-1]:t for t in dump}.values())[:8]);write('dump.csv','rid name site string_file decoded base shift offset unit0 unit1 width load audit',dump)
# Recover literal pairs from the R2Y name and address tables, then fetch the MC producer offsets.
name_at={m.start():m[0].decode() for m in re.finditer(rb'IO_R2Y\[[01]\]\.F_R2Y/.MC[^\x00 ]+',a)}
labels={name_at[q(j)-base]:(q(j-8),j-8) for j in range(0xe70000,0xf00000,8) if q(j)-base in name_at}
print('numMC',len(labels));main=ops(0x10a07a0,0x10a632c-0x10a07a0);tail=ops(0x10a63e0,0xfc)
wr={i.operands[1].mem.disp:i.address for i in main+tail if i.mnemonic=='str' and i.op_str.startswith('w') and '[x' in i.op_str and 0x1000<=i.operands[1].mem.disp<0x1cb0}
load=[(i.address,i.operands[1].mem.disp) for i in main if i.mnemonic=='ldrh' and '[x1,' in i.op_str and i.operands[1].mem.disp>=70];print('store',len(wr),'mc_inputs',len(load),len(set(x[1] for x in load)))
mc=[]
for j in range(23,649):
 rid=f'MCB-{j:04}';name=rows[rid]['item'];expected=int(master[rid]['register'],16);v0,f0=labels.get('IO_R2Y[0].F_R2Y.'+name,(0,0));v1,f1=labels.get('IO_R2Y[1].F_R2Y.'+name,(0,0))
 if j<28:reg=0x1000+4*(j-23);inp=4*(j-23);n=1 if j==27 else 2;bits=9
 elif j<36:reg=0x1020+4*(j-28);inp=18+4*(j-28);n=2;bits=14
 elif j<39:reg=0x1040+4*(j-36);inp=50+8*(j-36);n=4 if j==38 else 8;bits=4
 elif j<639:
  g,c=divmod(j-39,5);bank,s=divmod(g,5);reg=0x1080+128*bank+20*s+4*c;inp=70+18*g+4*c;bits=12;n=1 if c==4 else 2
  assert name==f'MCK{bank//12}{chr(65+bank%12)}{s}[{c}]'
 else:reg=0x1c88+4*(j-639);inp=0x8b6+4*(j-639);n=1 if j==648 else 2;bits=[12,14,13,10,15][(j-639)//2]
 site=0x10a09d4 if 28<=j<36 else wr.get(reg,0);good=v0==expected==reg+0x16300000 and v1==v0+0x80000 and site>0
 mc.append([rid,name,hx(f0),hx(v0),hx(v1),hx(site),hx(inp),n,bits,good]);
print('MC result',collections.Counter(j[-1] for j in mc),[j for j in mc if not j[-1]][:3]);write('mc.csv','rid name literal_file pipe0 pipe1 store_file input_offset count bits verified',mc)
assert [v[1] for v in load]==list(range(70,0x8b6,2))
assert collections.Counter(i.operands[-1].imm for i in main if i.mnemonic in ('bfxil','bfi'))=={12:1080,4:20,14:16,9:9}
assert q(0x10a6378)==q(0x10a6530)==0x16300000
for x in mc:
 rid,name,slot,v0,v1,site,inp,n,bits,good=x
 status=yes if good else no
 if rid=='MCB-0038':status=no
 add(rid,f'{name} 两路 {v0}/{v1}，参数块+{inp} 起取{n}项×{bits}位，存储点 {site}。'+('末字仅4字节输入，旧证据标+8B。' if rid=='MCB-0038' else ''),status,A,'两路名称和地址对、组索引、输入位宽与目的字')
for x in dump:
 rid,name,site,sfile,desc,b,step,off,v0,v1,bits,mem,flags=x
 assert flags[:4]=='1111'
 status=yes if flags=='11111' else part
 if rid=='LT-0251':status=part
 add(rid,f'{desc} 名称@{sfile}，代码点{site}，{b}+{off}={v0}，实例步幅{1<<step} B，{bits}位。'+('仅核地址，曲线来源另证。' if rid=='LT-0251' else ''),status,A,'转储指令追踪名称槽、基址、位移、偏移和访存宽度')
for x,pat in [(0x81ce24,'0x10a07a0'),(0x81ce38,'0x10a6390'),(0x81ce30,'#0x8b6'),(0x828114,'#0x81ce10'),(0x8282cc,'#0x81ce10'),(0x10a09dc,'#8'),(0x803ca4,'#0x7faba0'),(0x1078978,'#0xbe0'),(0x1078980,'#0xbe8'),(0x811820,'#0x768'),(0x8115b4,'#0x900'),(0x811670,'wzr'),(0x81209c,'wzr')]:expect(x,pat)
def group(k,ns,s,result=yes,src=A):
 for i in ns:add(f'{k}-{i:04}',s,result,src)
group('MCB',[1,16,21],'两套各626条。24 bank×5组×5字=600。连续1080个半字取12位，余26字为非MCK项。')
group('MCB',[2,4],'0x81CE24/38调用0x10A07A0和0x10A6390，后者输入+0x8B6，实例步幅0x80000。')
group('MCB',[3],'第二入口0x10A6390，0x10A63E0为指针及实例检查通过后的内部块。',no)
group('MCB',[5,6],'0x828114与0x8282CC均调用0x81CE10，前8 B分别加x26或x25的0x120。旧归属0x820930未由此证实。',part)
group('MCB',[7],'单独分派入口0x81CE10，两处调用均未指向0x81CF10。',part)
for i,o in enumerate([0x49aba0,0x49b4c8,0x7505b4],8):group('MCB',[i],f'{hx(o)} {one(o).mnemonic}，与MC主路径32位目的字访问形态不同。',part)
group('MCB',[11,12,17,18],'MCK末项起始0x8B4，结束界0x8B6。第二段19个半字，实读止于0x8DC不含，0x8DE含对齐余量的说法未证。',part)
group('MCB',[13,14],'MCYC共9次取9位，MCB共16次取14位，后者8次循环写，实际存储点0x10A09D4。')
group('MCB',[15],'0x10A09E8至0x10A0AD4读取20个字节的低4位，旧证据称10字节。',no)
group('MCB',[19],'截取9/12/14/4位及尾块12/14/13/10/15位，不能反推出硬件有无符号。',part)
group('MCB',[20,22],'120组3×3位置及位宽可复核，色轴、定点格式未在字面量和打包代码中确证。',unknown)
lt=[x for x in dump if x[0].startswith('LT')];td=lt[217:]
group('LT',[1],'路由串含B2R、LTM、TDNR、MEM与R2Y。只证存在连接，格式逐例选择未证。',part)
group('LT',[2,3,4],'217条，基址0x16240000，移位13即8192 B。app中64位基址字面量260处。')
for i,x in enumerate([lt[:43],lt[43:101],lt[101:217]],5):group('LT',[i],f'{len(x)}条，{x[0][8]}至{x[-1][8]}，仅核名表与跨度。',part)
for i,o,n in [(8,0x17d30,7),(9,0x17d22,4)]:group('LT',[i],f'eep+{hx(o)}={struct.unpack_from("<%dH"%n,e,o)}。BLD/CG为12/8节点，未证一一关联。',part,E)
for i,o in [(10,0x135860),(11,0x135230)]:
 v=struct.unpack_from('<257H',r,o);assert list(v)==sorted(v);group('LT',[i],f'RTOS+{hx(o)}，257个u16，{min(v)}..{max(v)}。',yes,R)
group('LT',[12],'0x806088→0x11E8C58A0，32个u16，0..59151。')
group('LT',[13,14],'RTOS YLOG两份含末点68160，MAP两份+1024处均1065。512项之外有末点，公式仅近似。',part,R)
group('LT',[15,16],'0x1078930内0x1078978/80分别写KNE与CSSMD，旧“无直接写”已失效。',no)
group('LT',[17,18,19],'TDNR 154项，基址0x162C0000，移位12即4096 B，117处64位字面量。')
for i,(lo,hi) in enumerate(zip([0,256,640,1024,1536,1664,1920,1988,2048],[256,640,1024,1536,1664,1920,1988,2048,4096]),20):
 x=[z for z in td if lo<=int(z[7],0)<hi];group('LT',[i],f'{len(x)}项，{x[0][8]}至{x[-1][8]}，事件含义需另证。',part)
group('LT',[29,30],'TDNR读6写4个64位地址槽。WGHT名项数='+str(sum('WGHT' in x[1] for x in td))+'。历史帧顺序不可据此确定。',part)
group('LT',[31,32,33,34],'0x803CA4 调0x7FABA0再调0x7F76A0，+9/+10选套，+0x1FA增益键进入7节点插值。',part)
group('LT',[35,36],'117处TDNR基址64位字面量及转储代码不能证明最终消费者和实际电源路由。',unknown)
group('LT',[37,38],'本次复核371项的原始转储指令和对应名串，未以符号等级代替原值。',part)
group('WNRC',[1,3,4],'构造器0x8114F0，0x811820给WNR加0x768，0x8115B4给ELF加0x900。')
group('WNRC',[2,13,14,17,30,31,32],'可见0x803CA4调用3DNR。WNR +0x768和ELF +0x900的最终消费路径不能用同一槽假设或缺直接调用证明。',unknown)
group('WNRC',[5,6,7,8,9,10,11,12],'0x803A20分派，槽基址字面量0x803FC8='+hx(q(0x803fc8))+'，步0x9A00，+0x6638传0x7FABA0。只确认该调用路径。',part)
group('WNRC',[15],'0x16200000按4字节对齐为2处，非对齐搜索共17处。仅字面量不能排除地址运算。',part)
group('WNRC',[16],'RTOS按8字节对齐扫描目标VA区间，数量='+str(sum(base<=v<0x11e000000 for v, in struct.iter_unpack('<Q',r))),yes,R)
group('WNRC',[18,19,20,21,23],'ELF名表227项，从B2B+0x800到+0xCA0，实例步0x8000，逐个指令验证。')
group('WNRC',[22],'ELFRWNR @0x16200818。参数+0x918两条路径置0。0x814无独立名，不能认定为物理空洞。',part)
group('WNRC',[24,25,26],'app内WNR大写子串9次，含CE接口和两个dump组名。未据此推导逐寄存器名。',part)
group('WNRC',[27,33],'同一构造器目的+0x768与+0x900分开，ELFRWNR仅关联名。将整个WNR等同ELF不成立。',no)
group('WNRC',[28,29],'ELF的227个名称对应B2B，WNR系数相对+0x768。未建立与CNR地址或ELF逐项对应。',part)
assert len(records)==len(set(x[0] for x in records))==1317
write('rid.csv','rid test result detail source',sorted(records));print('final',collections.Counter(x[2] for x in records))
