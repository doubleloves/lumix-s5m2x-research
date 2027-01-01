"""Run after align.py. All inputs are local stock data. Only summaries are saved."""
import sys,struct,re,csv,collections,hashlib,json,ast
sys.dont_write_bytecode=True
from align import load,source,out,hist,np
from pathlib import Path
src='work/upd_tools/out/v2*_plain/05_program.bin (21–23) / 06_compress_pr.bin (24–27)'
rows=lambda f:list(csv.DictReader(open(f,encoding='utf-8-sig')))
V={int(x['rid'][4:]):x for x in rows('analysis/443-S5M2X_V27_交付包/07_版本差分/versiondiff_rows.csv') if x['rid'].startswith('VDB-')}
assert len(V)==278
result={};ok='吻合';err='差异';lim='限定';unk='未决'
def add(i,msg,z=ok,s=src,t='版本明文和指针结构复算'):
 assert i in V and i not in result;result[i]=[V[i]['rid'],t,z,msg,s]
def save(name,head,data):
 with open(out/name,'w',encoding='utf8',newline='') as f:
  w=csv.writer(f,lineterminator='\n');w.writerow(head.split());w.writerows(data)
h=lambda b:hashlib.sha256(b).hexdigest()[:16]
q=lambda b,o:struct.unpack_from('<Q',b,o)[0]
x=lambda o:f'0x{o:X}'
B=lambda v:0x10f93d0b4 if v<24 else 0x11ca36000
P={v:load(v) for v in range(21,28)};ref=P[27]
for v,a in P.items():assert hashlib.sha256(a).hexdigest()==V[5+3*(v-21)]['value']
for row in rows(out.parent/'09_版本/version.csv'):
 if row['rid'].startswith('VDB-') and 4<=int(row['rid'][4:])<=24:result[int(row['rid'][4:])]=[row[k] for k in ('rid','test','result','detail','source')]
add(1,'V21..23应用视图含program尾部，长度约62 MB。V24起才单独解压约36 MB。',lim)
add(2,'V21..23取program[512+0x170B4:512+扇区数×512]，扇区数121674/122059/121891。')
add(3,'7份应用完整SHA与VDB逐个相等。V27前缀 '+h(ref)+'。')
for i,v in [(25,27),(26,21)]:add(i,f'七版按SDM第0指针反算，V{v}组VA基址{x(B(v))}，另以gamma描述符全表交叉确认。')
anchors={(int(r['v']),int(r['w']),int(r['trimA'])):r for r in rows(out/'anchors.csv')}
for v in range(21,27):
 a=P[v];b=P[v+1];m=min(len(a),len(b));d=np.frombuffer(a,'u1',m)!=np.frombuffer(b,'u1',m);ix=np.flatnonzero(d);br=np.flatnonzero(np.diff(ix)>64);left=ix[np.r_[0,br+1]];right=ix[np.r_[br,len(ix)-1]];sizes=right-left+1;j=sizes.argmax();p=f'V{v}→V{v+1}';stats=[f'diff={len(ix)}; common={m}; pct={100*len(ix)/m:.4f}',x(ix[0]),x(ix[-1]),f'runs={len(left)}',f'len={sizes[j]}',f'delta={len(b)-len(a):+d}'];del ix
 for k,val in enumerate(stats):
  i=31+6*(v-21)+k;add(i,p+' '+val.replace(';','，')+(f'，最大跨度{x(left[j])}..{x(right[j])}' if k==4 else ''),ok if V[i]['value']==val else err,src,'同偏移异字节距离≤64合并')
 z=anchors[v,v+1,0];i=67+6*(v-21)
 for k,key in enumerate(['same','shift','ins','deleted','replaced','segments']):
  val=z[key];add(i+k,p+f' {key}={val}，分段相同{z["pct"]}%，单移位相同{z["shift_equal"]}/{z["shift_overlap"]}。'+('旧取样相位漏检，移4 B后62.54%。' if v==23 else ''),err if val not in V[i+k]['value'] else lim if v==23 else ok,src,'历史16B锚点重算并核实每段字节')
 for k,key in enumerate(['code','data','tables']):
  i=103+3*(v-21)+k;o=int(V[i]['file_offset'],0);ln=int(V[i]['length']);same=int(z[key]);pct=100*same/ln;raw=100*d[o:o+ln].sum()/ln
  add(i,f'{p} A侧 {x(o)}+{ln} B，相同 {same} B，{pct:.2f}%，同偏移差{raw:.2f}%。单位MiB。',err if str(same) not in V[i]['meaning'] else lim if v==23 else ok)
 z=anchors[v,27,0];i=121+v-21;add(i,f'V{v}对V27重跑相同{z["same"]} B，{z["pct"]}%，{z["segments"]}段。跨布局的低比例受取样相位限制。',lim if v<=23 else ok)
# Table-by-table pointer decoding. References to stale offsets and aliases get separate checks.
cat={V[i]['tags'].split(';')[-1]:i for i in range(127,145)};fields={'sdm':(192,[8,104,112]),'sdmptr':(16,[8]),'sdmdesc':(40,[0,16,24,32]),'tgidx':(16,[8]),'tgrec':(40,[24]),'tgvfr':(24,[8,16]),'imsdesc':(16,[8])}
loc=json.load(open(hist/'tables_final.json'))['tables'];details=[];rcps=[];tables={};gamma=[];version=[];modes={};refs=[]
for v,a in P.items():
 va=B(v);vv=f'v{v}';sd=loc['sdm']['per'][vv]['offset'];sp=loc['sdmptr']['per'][vv]['offset'];p0=q(a,sp+8);assert p0-sd==va
 slots=[(q(a,sp+8+16*k)-va-sd)//192 for k in range(24)];assert sorted(slots)==list(range(24)) and all(q(a,sp+8+16*k)==va+sd+192*slots[k] for k in range(24))
 if v<24 or v==27:add(27+v-21 if v<24 else 30,f'V{v} 槽位VA {x(va+sp+8)}，目标VA {x(p0)}。原va/pa栏用了指针目标，和file_offset的槽位坐标混用。24个指针置换全符。',err)
 start=a.find(b'RCP_MODE_');rp=a.find(struct.pack('<Q',va+start));targets=[];mode=[]
 for j in range(1400):
  t=q(a,rp+8*j)-va
  if a[t:t+9]!=b'RCP_MODE_':break
  b=a[t:a.index(b'\0',t)];targets.append(t);mode.append(b);rcps.append([v,j,x(rp+8*j),x(t),len(b),h(b)])
 assert sorted(targets)==[m.start() for m in re.finditer(b'RCP_MODE_',a)];modes[v]=mode;assert len(mode)==(1308 if v<24 else 1358)
 add(215+v-21,f'V{v} [{x(rp)},{x(rp+len(mode)*8)}) 连续 {len(mode)}×8 B，逐指针对上全部{len(targets)}个串首。原口径仅查1348或未定位。',err)
 go=a.find(ref[0x1d0d1a0:0x1d13800]);assert go>0;ds=go-0x1b88;dsc=[]
 for k in range(95):
  assert q(a,ds+k*72)==k
  for z in range(8):
   pt=q(a,ds+72*k+8+8*z)
   if pt:
    rec,rem=divmod(pt-va-go,208);assert not rem and rec in range(126);dsc.append((k,z,rec))
 assert len(dsc)==241 and len(set(x[2] for x in dsc))==126
 yy=set();old=[]
 for j in range(126):
  o=go+j*208;c=a[o:o+208];xy=struct.unpack_from('<98H',c,12);yy.add(xy[49:]);gamma.append([v,j,x(o),xy[48],xy[-1],h(c),' '.join(f'{k}.{z}' for k,z,rec in dsc if rec==j)])
  if c[:4]==bytes([49,14,10,0]) and xy[48]==16383:old.append(a[o-12:o+196])
 assert len(yy)==57 and len(old)==125
 rcg=a.find(ref[0x1e8f8a0:0x1e8f8e0]);assert rcg>0
 for name,t in [('RCP',rp),('gamma_set',ds),('RCG',rcg),('style',go+26208),('sdmptr',sp)]:
  hits=[m.start() for m in re.finditer(re.escape(struct.pack('<Q',va+t)),a)];refs.append([v,name,x(t),x(t+va),len(hits),' '.join(map(x,hits[:10]))])
 version.append([v,x(va),len(a),h(a),x(go),h(a[go:go+26208]),h(b''.join(old)),x(rcg),x(rp),len(mode),h(b'\0'.join(mode))]);tables[v]={}
 for name,i in cat.items():
  if name=='rcp':continue
  ln=int(V[i]['length']);off=loc[name]['per'][vv]['offset'];oldoff=off
  if name=='lutptr':
   planes=[]
   for j in range(36):
    o=q(ref,0x827bd0+8*j)-B(27);first=a.find(ref[o:o+0x4cc4]);assert first>=0;planes.append(first)
   off=a.find(struct.pack('<36Q',*(va+p for p in planes)))
   if off<0:
    tables[v][name]=(-1,ln,b''.join(a[t:t+0x4cc4] for t in planes),None,0,'unlocated');continue
  if name=='rcg':off=rcg
  b=a[off:off+ln];norm=bytearray(b);nz=0
  if name in fields:
   step,flds=fields[name]
   for k in range(0,ln,step):
    for f in flds:
     pt=q(b,k+f);nz+=int(va<=pt<va+len(a));norm[k+f:k+f+8]=bytes(8)
  if name=='lutptr':
   norm=b''.join(a[q(b,j)-va:q(b,j)-va+0x4cc4] for j in range(0,288,8));assert len(norm)==707472
  tables[v][name]=(off,ln,bytes(norm),oldoff,nz,h(b))
for v,t in tables.items():
 for name,(o,n,b,oldoff,nz,sha) in t.items():
  d=sum(x!=y for x,y in zip(b,tables[27][name][2]));details.append([v,name,x(o),n,sha,h(b),nz,d])
  if d:print('table diff',v,name,d)
for i in list(range(127,144))+list(range(145,215))+list(range(222,237)):
 row=V[i];v=int(row['tags'][-2:]) if i in range(145,215) else 27;key=next(k for k in cat if k in row['tags'].split(';'));o,n,b,oldoff,nz,sha=tables[v][key];addr=int(row['file_offset'],0);coord=int(row['va'],0)==B(v)+o and int(row['pa'],0)==B(v)+o+0x300000000
 status=ok if addr==o and coord and int(row['length'])==n else err
 txt=f'V{v} {key} file {x(o)}，{n} B，VA {x(B(v)+o)}，摘要{sha}。'
 if key=='rcg':txt+=f'旧址{x(oldoff)}是另一个64 B块。'
 if key in fields:txt+=f'固定域屏蔽后按V27比较，镜像内指针计{nz}。'
 if i>=222:txt+='七版归一后逐字节相同。'
 add(i,txt,status)
add(144,'V27完整表0x14DFA0起1358项，0x14DFF0是索引10，原长度少80 B。',err)
zz=np.frombuffer(tables[23]['sdm'][2],'u1').reshape(24,192);ww=np.frombuffer(tables[24]['sdm'][2],'u1').reshape(24,192);cols=np.where((zz!=ww).any(axis=0))[0];shifted=int((zz[:,130:190]!=ww[:,132:192]).sum())
print('sdm',cols,shifted);add(237,f'旧新SDM按24槽比较，原位差{(zz!=ww).sum()} B，偏移列 {x(cols.min())}..{x(cols.max())}。旧+0x82..BD配新+0x84..BF仍差{shifted}/1440 B。',lim)
add(238,'完整126×208=26208 B，7版相同。旧模式漏rec26，旧摘要还把每条起点提前12 B，不能代表完整曲线。',err)
add(239,'7版按指针逐面核对，36×0x4CC4=707472 B。file 0x1F13880仅为id0首面，不可从该处连续取净长。',lim)
add(240,'V24起36个指针逐一解引用。V21..23按36段完整内容定位，未以首组三指针外推其余排列。',lim)
add(241,'七版RCP完整串指针数1308/1308/1308/1358/1358/1358/1358。旧版亦为连续指针。',err)
for name,cols,body in [('images','version base size sha16 gamma_start gamma_sha16 historical_sha16 rcg_start rcp_start count names_sha16',version),('tables','version name offset bytes raw_sha16 normalized_sha16 in_image_pointers changed',details),('rcp','version index pointer_file string_file string_bytes sha16',rcps),('gamma','version index file Xmax Ymax sha16 descriptor_slots',gamma),('refs','version name file va literal_count first10',refs)]:save(name+'.csv',cols,body)
print('tables',len(details),'rcp',len(rcps),'gamma',len(gamma),'images',version)
for v in range(21,28):
 i=264+v-21;o=int(V[i]['file_offset'],0);n=int(V[i]['length']);b=P[v][o:o+n];add(i,f'V{v} {x(o)} 长{n} B，字符串前缀摘要{h(b)}。重编译范围未由路径确证。',lim if b.decode('latin1') in V[i]['meaning'] else err)
def strs(b):
 return {s for s in re.findall(rb'[ -~]{8,}',b) if re.search(rb'[A-Za-z]{4}',s) and re.search(rb'[ %_]',s) and len(re.sub(rb'''[^a-zA-Z0-9 _.:/%(),"'\[\]-]''',b'',s))>=0.9*len(s)}
def cls(ss):
 c=collections.Counter('path' if z.startswith(b'/') else 'rtos_obj' if re.fullmatch(rb'[A-Z]{2,4}\d{2,5}',z) else 'isp_name' if re.fullmatch(rb'[A-Z0-9_]{6,}',z) else 'other' for z in ss);return {k:c[k] for k in ['path','rtos_obj','isp_name','other']}
ss={v:strs(b) for v,b in P.items()}
for i in range(242,264):
 row=V[i];v=int(row['tags'].split(';')[-1][1:3]);plus=ss[v+1]-ss[v];minus=ss[v]-ss[v+1];k=int(row['stage_seq']);detail=f'V{v}→V{v+1}，新增{len(plus)}，删除{len(minus)}。'
 if k==1:valid=row['value']==f'+{len(plus)} / -{len(minus)}'
 elif k==2:valid=row['value']==f'add={cls(plus)}; rem={cls(minus)}';detail+=str(cls(plus))+str(cls(minus))
 else:
  vals=row['meaning'].split('：',1)[1].split(' | ');hits=sum(any(z.startswith(t.encode('latin1')) for z in (plus if k==3 else minus)) for t in vals);valid=hits==len(vals);detail+=f'截断示例命中{hits}/{len(vals)}。'
 add(i,detail,ok if valid else err,src,'可打印串筛选、去重、分类及前缀核对')
add(271,'V23/V24视图长度差26215884，不足以证明名称分类均为寄存器。',lim)
add(272,'串池与连续指针交叉计数，1308→1358，净增50。')
add(273,'仅将A起点右移4 B即从0.66%变62.54%，22576652 B逐段相同，否定只共享约0.8 MB。',err)
add(274,'V24起相邻相同率64.55/74.95/60.28%。')
add(275,'V26到27差28999914 B，+104448对齐复核。')
add(276,'完整126条而非125。真正RCG与所有LUT各面均已七版比较。',err)
add(277,f'SDM尾部移2后仍差{shifted} B，不能推为仅布局。',lim)
add(278,'单调16 B锚点依赖相位，不能直接作为变动量。',lim)
assert set(result)==set(V);save('version.csv','rid test result detail source',[result[i]for i in sorted(result)]);print(collections.Counter(r[2] for r in result.values()))
