"""Offline WF06 reconciliation against local files, never executes image code."""
from pathlib import Path
import csv,struct,hashlib,re,capstone as cs
from collections import Counter,defaultdict
OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[3];A='work/compress_pr_app.bin';R='work/unpacked/rtos/rtos.bin';E='work/eeprom/eep_fix.bin';GH='work/check443_1215/native/app/'
U=0x11ca36000;V=0x10f926000
md=cs.Cs(cs.CS_ARCH_ARM64,cs.CS_MODE_ARM);md.skipdata=True
def rows(p):
 with (ROOT/p).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(n,head,data):
 with (OUT/n).open('w',encoding='utf-8',newline='') as f:
  wr=csv.writer(f,lineterminator='\n');wr.writerow(head.split(','));wr.writerows(data)
def read(p):return (ROOT/p).read_bytes()
def h(i):return f'0x{i:X}'
def unpack(b,f,fmt):return struct.unpack_from('<'+fmt,b,f)
def q(f):return unpack(a,f,'Q')[0]
def w(f):return unpack(a,f,'I')[0]
def txt(b,f,n=90):return b[f:f+n].split(b'\0')[0].decode('ascii','replace')
def ops(f,n):return {x.address:(x.mnemonic+' '+x.op_str).strip() for x in md.disasm(a[f:f+n],f)}
def sha(s):return hashlib.sha256(s).hexdigest()[:16]
def rid(p,j):return f'{p}-{j:04}'
done={z['rid']for f in OUT.parent.glob('*/rid.csv') if f.parent.name[:2].isdigit() and int(f.parent.name[:2])<=18 for z in rows(f)}
M={x['rid']:x for x in rows('analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')if x['workflow']=='WF06' and x['rid']not in done}
priority='B2BIT CERG CEC CNRI B2 ELFB XCOL MPROD'.split()
a,r,e=map(read,[A,R,E]);assert len(a)==36160000
out={};tg=set();ok='吻合';lim='限定';diff='差异';unc='未决'
def put(p,j,test,result,detail,src=A,f=0):
 k=rid(p,j)
 if k not in M:return
 assert k not in out,k
 out[k]=(k,test,result,detail,src)
 if f and 0<f<len(a) and f%4==0:tg.add((k,'app',h(f),test))
def row(p,j):return M[rid(p,j)]
def emit():
 save('rid.csv','rid,test,result,detail,source',[out[k]for k in sorted(out)])
 save('targets.csv','rid,module,offset,topic',sorted(tg))
 left=[(k,x['stage'],x['confidence'])for k,x in M.items()if k not in out];save('remaining.csv','rid,stage,old_confidence',left)
 print(len(M),len(out),len(left),len(tg),Counter(x[2]for x in out.values()),'priority',Counter(k.split('-')[0]for k in out))
 print('priority gaps',[k for k,x,y in left if k.split('-')[0]in priority])
# SDM and product mapping.
T0=unpack(a,0x209e810,'96I');movie=defaultdict(list)
for group in range(18):
 p,n=unpack(a,0x209ebb8+16*group,'QQ')
 for j in range(n):
  f=p-U+24*j;key,fl,es,fps,ptr=unpack(a,f,'4IQ');movie[T0[es]].append((group,j,es,fps))
assert sum(map(len,movie.values()))==516
modes=[]
for sdm in range(24):
 f=q(0x20c4328+16*sdm)-U;slot=(f-0x20c3120)//192;d=q(f+8)-U;assert d==0x20c44b0+slot*40
 y=unpack(a,f,'96H');x=row('MPROD',slot+1);m=x['meaning'];w0,h0,ww,hh,u,v,bits,stride=[y[z//2]for z in (20,26,62,64,36,38,132,136)]
 refs=len(movie[sdm]);elements=[f'SDM{sdm}',f'{w0}×{h0}',f'{ww}×{hh}',f'{u*ww}×{v*hh}',f'h,v={u},{v}',f'class84={bits}',f'stride={stride}',f'T0 引用 {refs} 行']
 misses=[i for i in elements if i not in m];status=unc if x['confidence']=='○' else lim
 desc=f'SDM{sdm} 槽{slot} 窗{w0}×{h0} 有效{ww}×{hh} h/v={u}/{v} class={bits} stride={stride}，516行引用{refs}。'
 put('MPROD',slot+1,'模式置换和菜单引用',status if not misses else diff,desc+('正文缺少相同表述 '+','.join(misses) if misses else '仅证读出和静态引用，不由零引用指定用途'),A+' '+h(f)+' / '+h(d)+' / 0x209EBB8 / 0x209E810')
 modes.append([sdm,slot,h(f),h(d),w0,h0,ww,hh,u,v,bits,stride,refs,','.join(map(str,sorted(set(j[2] for j in movie[sdm]))))])
save('modes.csv','sdm,slot,record,descriptor,hwin,vwin,hact,vact,h,v,class,stride,menu_count,esm',modes)
# WNR cross-component parameter table.
assert q(0xe31f78)==V+0x18dd20
wnr=[txt(r,0x18dd20+50*i,50) for i in range(59)];assert [i for i,x in enumerate(wnr)if not x]==[13,14,15]
put('B2BIT',1028,'跨组件名字池',ok,'59×50 B，空13/14/15，共56名',A+' 0xE31F78 | '+R+' 0x18DD20',0xe31d54)
for j in range(1029,1085):
 x=row('B2BIT',j);idx=int(x['meaning'].split('.')[2]);name=wnr[idx];assert name
 put('B2BIT',j,'WNR编号和名称',lim if name in x['meaning'] and h(idx*4).lower() in x['meaning'].lower() else diff,f'[{idx}] {name} 字段步长4 B，按原低位基址得{h(0x172a2000+idx*4)}。原register列只填基址，名称实际在RTOS',R+' '+h(0x18dd20+idx*50)+' | '+A+' 0xE31F78',0xe31d54)
# Compare direct B2B and B2R slots. Units are selected at run time.
units='analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv';reg=rows(units);groups={}
for name,lo in [('B2B',0x16200000),('B2R',0x16220000)]:
 z=[x for x in reg if x['name'].startswith(('IO_PRO.'if name=='B2B'else 'IO_')+name+'[')];groups[name]=z
 for x in z:
  if x['base_slot']:assert q(int(x['base_slot'],0)) in (0x16000000,0x16220000,0x16200000)
 print(name,len(z))
for j in [4,5,7,*range(8,24),*range(1086,1093)]:
 x=row('B2BIT',j);term=x['meaning'].split('：')[0].split('.')[1];z=groups['B2B'];g=[v for v in z if '.'+term in v['name']]
 if j in [4,5,7,8,1091]:g=z
 if not g:continue
 c=sum('dword' in v['name'] for v in g);f=int(g[0]['print_file'],0)
 put('B2BIT',j,'B2B名字与类型',unc if x['confidence']=='○'else lim,f'{term} 匹配{len(g)}条，dword后缀{c}，首项{g[0]["name"]}。打印跨度不能推断位域、物理用途和通道绑定',units+' | '+A+' '+h(f),f)
for j in range(1,105):
 if rid('B2',j)not in M:continue
 x=row('B2',j);m=x['meaning'];kind='B2R'if m.startswith('B2R')else 'B2B';z=groups[kind];base=0x16220000 if kind=='B2R'else 0x16200000
 if j in range(96,105):
  vals=[unpack(a,0x11499c8+i*40,'5Q')for i in range(3)];note='，'.join(f'{txt(a,v[0]-U,12)} {h(v[2])}..{h(v[3])} 差{v[3]-v[2]} B' for v in vals)
  put('B2',j,'LUTL元组',unc if x['confidence']=='○'else lim,note+'。字段宽度、源表内容与使用条件未定',A+' 0x11499C8');continue
 if j in range(53,67):
  nums=[int(i,0) for i in re.findall('0x162[0-9a-fA-F]{5}',m)];g=[v for v in z if nums and nums[0]<=int(v['pa'],0)<=nums[-1]]
 elif '.key.' in m:
  term=m.split('：')[0].split('.')[-1];g=[v for v in z if term in v['name']]
 else:g=z
 if not g:continue
 f=int(g[0]['print_file'],0);cnt=re.search(r'(\d+) 条',x['evidence']);old=int(cnt[1])if cnt and 53<=j<=66 else None
 note=f'{kind} 匹配{len(g)}个打印点，{g[0]["name"]} @ {g[0]["pa"]}，实例步长{g[0]["stride"]}。'
 put('B2',j,'实例0地址和数量',unc if x['confidence']=='○' else diff if old and old!=len(g) else lim,note+('旧计数'+str(old) if old else '未据此确认算法语义'),units+' | '+A+' '+h(f),f)
# R2Y message handler, signed halfword dispatch. Examine the first control block for every case.
start=0xa6eba0;ops0=ops(start,0x2d10);assert '0x24' in ops0[0xa6ec70]
slots=unpack(a,0x20f1370,'37h');targets=[0xa6ecbc+4*z for z in slots];cases=[]
for i,(v,f) in enumerate(zip(slots,targets)):
 near=[]
 for g in range(f,f+256,4):
  if g!=f and g in targets:break
  op=ops0.get(g,'')
  if op.startswith('bl #'):near.append(op[4:])
  if op.startswith(('b ','br ','ret')):break
 cases.append([i,h(0x20f1370+2*i),v,h(f),' '.join(near)])
 x=row('CERG',12+i);put('CERG',12+i,'有符号消息跳表',ok if int(x['register'],0)==f else diff,f'ID{i} s16={v}，0xA6ECBC+4×{v}→{h(f)}。近端直接调用{near}，只核目标',A+' '+h(0x20f1370+2*i),start)
save('cases.csv','id,table_file,s16,entry,near_calls',cases)
assert ops(0x9c5bc4,4)[0x9c5bc4]==ops(0x9c6070,4)[0x9c6070]=='bl #0xa6eba0'
for j in (7,8,9,10,11):put('CERG',j,'两级分派',lim,f'模块13字节项{a[0x20d9974+13]}/{a[0x20d998c+13]}，0x9C5BC4与0x9C6070均调用0xA6EBA0。37槽中{slots.count(-17)}项同指向0xA6EC78',A+' 0x20D9974 / 0x20D998C / 0x20F1370',start)
for j in range(48,72):
 m=row('CEC',j)['meaning'];ids=[int(n,0) for n in re.findall(r'0x[0-9a-fA-F]{2}',m.split('：')[0])];ids=list(range(29,35)) if j==70 else ids
 if not ids:continue
 put('CEC',j,'分支与近端调用',lim,'，'.join(f'ID{i}→{cases[i][3]} 近端{cases[i][4] or "未见BL"}'for i in ids)+'。共享尾与间接路径未展开',A+' 0x20F1370',start)
funcs=[0xa61c60,0xa65ca0,0xa67d80,0xa68a60,0xa69790,0xa6ca90,0xa6eba0];sizes=[0x2860,0x660,0xce0,0x2f0,0x3300,0x2110,0x2d10]
for j in range(1,19):
 i=sum(j>=n for n in [4,7,10,12,15,18]);f=funcs[i];z=ops(f,sizes[i]);bls=[v for v in z.values() if v.startswith('bl #')];gh=GH+h(f)+'.c';native=read(gh)
 put('CEC',j,'原区间反汇编与伪代码',lim,f'{h(f)} 原跨度{sizes[i]} B，起点{z[f].split()[0]}，直接BL编码{len(bls)}处，伪代码{len(native.splitlines())}行。范围可能含池，参数含义另核',A+' '+h(f)+' | '+gh,f)
put('CEC',73,'七段算术',ok if sum(sizes)==43696 else diff,f'按原七段长度求和={h(sum(sizes))}，{sum(sizes)} B，含池',A+' 0xA61C60..0xA718B0')
for j in [6,*range(49,72)]:
 x=row('CERG',j);g=x['register'];
 if not g.startswith('0x'):continue
 f=int(g,0)
 if not (0x900000<=f<0xb00000 and f%4==0):continue
 pos=ops(f,28);refs=[z for z,b in ops0.items()if b=='bl #'+hex(f)];put('CERG',j,'函数或调用点复读',lim,f'file {h(f)}，首条{pos[f].split()[0]}，通知区内直接调用此址{len(refs)}处。内联标签不充当独立入口',A+' '+h(f),f)
for j in (1,2,3,4,5,72,73,74):
 needle=b'iefw_'if j==4 else b'ce_imgpipe_r2y_' if j>5 else b'ce_imgpipe_'
 put('CERG',j,'命名范围',diff if j==4 and a.count(needle) else lim,f'全镜像{needle.decode()}字面出现{a.count(needle)}处，单凭字符串无法确认注册方式',A)
# Cross-model, same record and same slot only.
models=['S5M2X','S5M2','G9M2','S1R2','S9','S5'];paths=[A,'work/keytest2/compare/s5m2_v37_app.bin','work/af-global/w4a/g9m2_v27_app.bin','work/crackflow/s1r2_compress_pr_app.bin','work/s9unpack/compress_pr.app.bin','work/s5_all/03_program.bin'];xc=[]
rcg=a[0x1e8f8a0:0x1e8f8e0];lut=a[0x1e91fb0:0x1e91fb0+0xacb90];base=0x1d13800;order=[0,1,3,4,2];mcbase=0x10a07a0;opsMC=[x.mnemonic for x in md.disasm(a[mcbase:mcbase+0x5b88],0)]
for i,(model,path) in enumerate(zip(models,paths)):
 b=read(path);rc=b.find(rcg);ll=b.find(lut);prefix=b.count(lut[:256]);marker='XCOL'
 def cross(j,detail,res=lim):put(marker,j,'跨镜像逐字节',res,model+' '+detail,path)
 cross(7+i,f'镜像长度{len(b)} B，按文件偏移对照',unc if i==5 else ok)
 cross(13+i,f'RCG 64 B 命中{b.count(rcg)}处，首偏移{h(rc) if rc>=0 else "无"}',ok if rc>=0 else unc)
 if i==5:
  for j,pattern in [(51,a[mcbase:mcbase+0x5b88]),(59,a[base:base+64]),(66,a[base+1024:base+1060]),(72,rcg)]:cross(j,f'基准{len(pattern)} B 完整片段命中{b.count(pattern)}处，老平台结构未定',unc)
  continue
 idx=order[i];cross([22,23,25,26,24][i],f'LUT {len(lut)} B全体定位{h(ll) if ll>=0 else "未命中"}，256 B前缀{prefix}处，装载方式未定',unc if ll<0 else lim)
 go=[0x1d0d1a0,0x1ced710,0x1d326d8,0x1e90e30,0x1d32050][i];n=[126,126,129,139,129][i];block=b[go:go+n*208];d=sha(block);vlog=block[109*208:110*208];vd=sha(vlog)
 cross(34+idx,f'按原{n}条×208 B，摘要前16位{d}，长度边界由原表给定',lim if d in row(marker,34+idx)['meaning'] else diff)
 cross(39+idx,f'同索引109 file {h(go+109*208)} Y最大{max(unpack(vlog,110,"49H"))}，摘要{vd}。同索引不证明同风格',lim if vd in row(marker,39+idx)['meaning'] else diff)
 po=[base,0x1cf3d70,0x1d397f0,0x1e98b8c,0x1d38920][i];num=19 if i==3 else 20;counts=[]
 for j,ofs,leng in [(54,0,64),(61,1024,36)]:
  cnt=sum(a[base+m*1060+ofs:base+m*1060+ofs+leng]==b[po+m*1060+ofs:po+m*1060+ofs+leng]for m in range(num));counts.append(cnt);cross(j+idx,f'按0x424步长+{h(ofs)}取{leng} B，同序号逐字节相同{cnt}/{num}。未对风格重排')
 mo=[mcbase,0x1080d80,0x1078230,0x11ca620,0x109bdb0][i];cand=[x.mnemonic for x in md.disasm(b[mo:mo+0x5b88],0)];same=sum(x==y for x,y in zip(opsMC,cand));cross(46+i,f'MC区0x5B88 B助记符同位相同{same}/{len(opsMC)}，操作数及系数另核')
 if i:cross([0,68,70,71,69][i],f'RCG命中{b.count(rcg)}次，同序CC0/CC2相同数{counts}，MC助记符{same}/{len(opsMC)}')
 xg=[0x81d6f0,0x8073e0,0,0x8bd280,0x84a870][i];cross(29+i,f'GM原入口首64 B相同={b[xg:xg+64]==a[0x81d6f0:0x81d730]}' if xg else f'基准GM前64 B匹配{b.count(a[0x81d6f0:0x81d730])}处，入口未定',lim if xg else unc)
 xc.append((model,len(b),h(rc),h(ll)if ll>=0 else '',n,d,vd,*counts,num,same))
save('cross.csv','model,bytes,rcg_file,lut_file,gamma_count,gamma_sha16,record109_sha16,cc0_same,cc2_same,style_count,mc_mnemonic_same',xc)
for j in [1,6,19,27,28,44,45,52,53,60,67,73,74,75,76,77]:
 put('XCOL',j,'五机型同序比较',unc if j in [52,77]else lim,f'五镜像RCG命中{sum(v[2]!="0x-1"for v in xc)}，LUT全体命中{sum(bool(v[3])for v in xc)}，CC0/CC2相同数{[(v[7],v[8])for v in xc]}。MC系数未确定','cross.csv | '+A)
# Exact image locations from each claim. Limit to actual named code windows.
elf=ops(0x8114f0,0x2f38);freq=Counter(s.split()[0]for s in elf.values());assert len(elf)==3022
for j in range(1,62):
 x=row('ELFB',j);st=x['evidence']+' '+x['meaning'];points=sorted({int(z,16)for z in re.findall(r'0x(81[1-4][\da-fA-F]{3})',st)if int(z,16)in elf})
 if 41<=j<=46:
  off=int(x['register'],0);put('ELFB',j,'EEP首字段',lim,f'偏移{h(off)}，首u16={unpack(e,off,"H")[0]}。仅核原始字段，不推定映射',E+' '+h(off),0x8114f0);continue
 if j in [18,19,20,21,53]:points=[z for z,s in elf.items()if '#0x918]' in s]
 if j in [35,36,37,38,39,60]:points=[z for z,s in elf.items()if s.startswith('ubfx ')]
 detail='，'.join(h(z)+' '+elf[z]for z in points[:4])
 if not detail:detail='ELF相关目的字段访问 '+','.join(h(z)for z,s in elf.items()if '#0x918]' in s)
 put('ELFB',j,'ELF构造器代码点',unc if j==21 else lim,detail+f'。3022槽中bfi={freq["bfi"]} ubfx={freq["ubfx"]}，未推断算法位义',A+' 0x8114F0..0x814428',0x8114f0)
assert q(0x1051b28)==0x16400000
for p0,low,high in [('CNRI',1,64),('CEC',19,72)]:
 for j in range(low,high+1):
  if rid(p0,j)in out or (p0=='CNRI' and j in [2,3,51]):continue
  x=row(p0,j);text=x['evidence']+' '+x['meaning'];points=[]
  for item in re.findall(r'0x[0-9a-fA-F]{6,10}',text):
   pos=int(item,0);pos=pos-U if pos>=U else pos
   if 0x7f0000<=pos<=0x10cc000 and pos%4==0 and pos not in points:points.append(pos)
  if p0=='CNRI' and 34<=j<=42:
   put(p0,j,'RTOS设备名与常量核对',lim,f'CNROFL名字{r.count(b"CNROFL")}处，0x16400000精确u32命中{r.count(struct.pack("<I",0x16400000))}处。无直接字面量不能排除计算寻址',R);continue
  if not points:points=[0x1072ef0,0x1051940] if p0=='CNRI' else [0xa61ca8,0xa697e4,0xa6ebd8]
  data='，'.join(h(z)+' '+ops(z,4)[z]for z in points[:3]);data+=('。HDR打包与CNR写者分开，CNR槽0x1051B28=0x16400000' if p0=='CNRI' else '。仅核所列访问，结构含义需逐分支确认')
  f=(0x1072d60 if j<25 else 0x1051940 if j<52 else 0x803a20 if j<58 else 0x1052640)if p0=='CNRI' else 0xa6eba0
  put(p0,j,'原证据代码点',unc if x['confidence']=='○' else lim,data,A+' '+h(points[0]),f)
for j,term in [(9,'ELF'),(10,'LGM'),(11,'AKICK')]:
 z=[v for v in groups['B2B']if term in v['name']];put('B2BIT',j,'打印项计数',lim,f'{term}包含匹配{len(z)}条，以实例0打印明细为限',units)
for j,kind in [(71,'B2B'),(88,'B2R')]:
 x=row('B2',j);term=x['meaning'].split('：')[0].split('.')[-1];put('B2',j,'名字负结果',unc,f'{kind}打印项无完全相同子串{term}，不能确认原命名',units)
emit()
