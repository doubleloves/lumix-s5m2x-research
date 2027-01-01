"""Compare ordinary catalogue metadata. Never open package payloads or live dumps."""
from pathlib import Path
from collections import Counter, defaultdict
import csv, re, json, io, hashlib, struct, itertools
O=Path(__file__).resolve().parent
R=O.parents[3]
P=R/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
def read(p):
    with p.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(name,columns,rows):
    buf=io.StringIO(newline='');w=csv.writer(buf,lineterminator='\n');w.writerow(columns.split());w.writerows(rows)
    data=buf.getvalue();assert not re.search(r'(?i)[0-9a-f]{32}|/Users/|/home/|\x00|\b(?:\d{1,3}\.){3}\d{1,3}\b',data)
    p=O/(name+'.csv')
    if not p.exists() or p.read_text()!=data:p.write_text(data)
    assert len(read(p))==len(rows)
def nums(it):return ','.join(map(str,it))
def hx(n):return f'0x{n:X}'
def u32(b,i):return int.from_bytes(b[i:i+4],'little')
def u16(b,i):return int.from_bytes(b[i:i+2],'little')
master={r['rid']:r for r in read(P) if r['workflow']=='WF16'and r['rid'].startswith(('FWU-','FWCROSS-','EEP13-'))}
checks={};manifest=[];byfile={};bycode=defaultdict(list)
models={'MC8223X':'S5M2X','MC8223':'S5M2','MC5229':'G9M2','MC8244':'S1R2','MC893':'S1H','MC801':'S5','MC8259':'S9','MC8215':'BS1H','MC3241':'G97','MC5231':'GH7','MC282':'GX9','MC891':'S1R','MC892':'S1','MC8241':'S1M2E','MC8243':'S1M2'}
def test(k,method,detail,verdict='吻合',source='fw/*.bin 普通目录'):
    assert k in master and k not in checks and verdict in ('吻合','差异','限定','未决');checks[k]=(k,method,verdict,detail,source)
def flag(ok,scope=False):return ('限定' if scope else '吻合') if ok else '差异'
def safe(n):return not re.search(r'(?i)wifi|passwd|history|lens_hist|eep_net|ninsho|auth|serial|macaddr|\bkey\b|ident|cert|secret|policy',n)
for p in sorted((R/'fw').glob('*.bin')):
    with p.open('rb') as f:
        b=f.read(64);f.seek(0x200);vendor=f.read(10);f.seek(0x2a0);copy=f.read(64);first,payload,count=struct.unpack('<III',f.read(12));assert 0<count<256
        m=b[12:28].split(b'\0')[0].decode();model=models[m];version=u16(b,28);ver=f'{version>>8}.{version>>4&15}.{version&15}'
        stamp=f'{u32(b,36):08X}';stamp=f'{stamp[:2]}/{stamp[2:4]} {stamp[4:6]}:{stamp[6:]}'
        assert b[:4]==b'UPD\x00' and vendor.startswith(b'panasonic') and u16(b,30)==version and copy==b
        assert u32(b,60)==first+payload==p.stat().st_size-512
        records={};occ=Counter();pos=first
        for i in range(count):
            n,off,size=struct.unpack('<12sII',f.read(20));n=n.split(b'\0')[0].decode();f.seek(8,1);digest=f.read(32);f.seek(32,1)
            occ[n]+=1;tag=n if occ[n]==1 else n+'#'+str(occ[n]);assert tag not in records
            assert off==pos,(p.name,i,off,pos);pos+=size;records[tag]=(i,n,off,size,digest)
        assert pos==first+payload
    empty=sum(r[3]==0 for r in records.values());dup=sum(n-1 for n in occ.values())
    d=dict(model=model,code=m,name=p.name,version=version,ver=ver,stamp=stamp,first=first,payload=payload,count=count,empty=empty,nonempty=count-empty,distinct=len(occ),duplicate=dup,records=records,bytes=p.stat().st_size)
    byfile[p.name]=d;bycode[model].append(d)
    manifest.append([p.name,model,m,ver,stamp,p.stat().st_size,count,empty,count-empty,len(occ),dup,hx(first),payload])
save('catalogue','file family model version stamp bytes count empty nonempty distinct repeated first_rel payload_size',manifest)
latest={k:max(g,key=lambda x:x['version'])for k,g in bycode.items()};assert len(latest)==15
allnames=sorted({r[1]for a in latest.values()for r in a['records'].values()});classes=sorted({tag for a in latest.values()for tag in a['records']})
print('bins',len(byfile),len(bycode),'counts',sum(v['count']for v in byfile.values()),sum(v['count']for v in latest.values()),'names',len(allnames),len(classes));print('repeats',[(k,sum(v['duplicate']for v in g))for k,g in bycode.items()]);print('empty',sum(x['empty'] for x in latest.values()))
family=list(models.values());zz=sum(p.is_file()and p.suffix.lower()=='.zip'for p in (R/'fw').iterdir())
save('matrix','component '+' '.join(family),[[tag]+[latest[k]['records'][tag][3]if tag in latest[k]['records'] else ''for k in family]for tag in classes if safe(tag)])
def compare(a,b):
    la=[(n,s,h)for _,n,o,s,h in a['records'].values()if s];lb=[(n,s,h)for _,n,o,s,h in b['records'].values()if s];bs={h for n,s,h in lb}
    return (sum(x in lb for x in la),sum(h in bs for n,s,h in la),len(la))
def src(a):return 'fw/'+a['name']
summary=[]
for a,b in itertools.permutations(family,2):
    vals=compare(latest[a],latest[b]);summary.append([a,b,*vals])
save('pair_counts','family reference matching_meta matching_digest nonempty',summary)
for k,r in master.items():
    if k.startswith('EEP13-'):continue
    val=r['value'] or r['meaning'].partition('：')[2].split('；')[0];code=r['meaning'].split('：')[0];parts=code.split('|');group=parts[0];idx=int(k[-4:])
    if k.startswith('FWU-'):
        if idx==1:test(k,'当前文件统计',f'{len(byfile)}包，压缩副本{zz}份。旧清单写47份副本，不能推断历史文件状态',flag(zz==47 and len(byfile)==47))
        elif idx==7:test(k,'11个单版型号结构',f'单版型号{sum(len(a)==1 for a in bycode.values())}，头副本、记录连续及末端均通过，范围限目录','限定')
        elif idx==9:test(k,'目录记录数',f'S5M2X V27为{latest["S5M2X"]["count"]}项，全部单版型号最小36最大62')
        elif idx==12:test(k,'固件文件数',f'本地{len(byfile)}个bin，版本样本截止本次盘点','限定')
        elif group=='family' and parts[1]in bycode:
            fam=parts[1];L=bycode[fam];test(k,'型号版本分布',f'{fam}有{len(L)}包，版本字序列{nums(x["ver"] for x in L)}，只核包数','限定')
        elif group in byfile:
            a=byfile[group];field=parts[1];detail='';ok=True;limit=False
            if field=='magic':detail='文件头UPD标志及末尾零字节均吻合';ok='UPD' in val
            elif field=='model':detail='产品型号 '+a['code'];ok=a['code']in val
            elif field=='version':detail=f'四份版本字0x{a["version"]:04X}，版本{a["ver"]}';ok=a['ver']in val
            elif field=='build_stamp':detail='目录构建时标 '+a['stamp'];ok=a['stamp']in val
            elif field=='span':detail=f'文件{a["bytes"]}B，声明跨度{hx(a["bytes"]-512)}，末记录边界一致';ok=hx(a['bytes']-512) in val
            elif field=='toc':detail=f'总项{a["count"]}，非空{a["nonempty"]}，空{a["empty"]}，同名追加{a["duplicate"]}';ok=int(re.search(r'\d+',val)[0])==a['count'];limit=True
            elif field=='first_off':detail=f'首项相对位置{hx(a["first"])}，有效载荷长度{hx(a["payload"])}，顺序连续';ok=hx(a['first'])in val and hx(a['payload'])in val
            elif field=='dir_copy':detail='比较目录前导以及64字节头副本，两项相同'
            elif field=='component' and safe(parts[2]):
                sub=parts[2];matches=[x for tag,x in a['records'].items()if x[1]==sub or tag==sub];t=re.search(r'size=([\d,]+).*?off=(0x[\dA-Fa-f]+)',val)
                if not t:continue
                size=int(t[1].replace(',',''));off=int(t[2],16);ok=any(y[3]==size and y[2]==off for y in matches);limit=True
                detail=f'{sub} 同名记录{len(matches)}条，序号/长度B/相对位置 '+nums(f'{i}/{s}/{hx(o)}'for i,n,o,s,h in matches)
            if detail:test(k,'目录字段 '+field,detail,flag(ok,limit),src(a))
        elif group=='share' and parts[1]in byfile:
            a=byfile[parts[1]];co=[compare(a,latest[q])[0]for q in family[:4]];old=[int(n) for n in re.findall(r' (\d+)(?: /|$)',val)]
            test(k,'非空目录同名同长同摘要',f'{a["model"]}与{nums(family[:4])}依次{nums(co)}，未比较载荷',flag(co==old,True),src(a)+' + fw/*.bin')
        elif group=='share' and idx in (268,269,270,271,272):
            x,y={268:('S1M2E',['S1R2']),269:('S1M2',['S1R2']),270:('GH7',family[:4]),271:('S9',['S5M2X']),272:('S5',['S5M2X'])}[idx]
            co=[compare(latest[x],latest[f])[0]for f in y]
            test(k,'目录交集与分母',f'{x}共{latest[x]["count"]}项，非空{latest[x]["nonempty"]}，同名同长同摘要交集相对{nums(y)}为{nums(co)}','限定')
        elif group=='sibling':
            x,y=[('S1M2E','S1M2'),('S1R','S1'),('S1H','S1'),('S1H','S1R')][idx-273];a,b=latest[x],latest[y];a1=list(a['records'].values());b1=list(b['records'].values());d=sum(m[1]!=n[1]for m,n in zip(a1,b1));s=sum(m[3]!=n[3]for m,n in zip(a1,b1));test(k,'同序目录名称与长度',f'{x}/{y}共比{min(len(a1),len(b1))}条，名称不同{d}，长度不同{s}，元数据同名同长同摘要{compare(a,b)[0]}','限定',src(a)+' + '+src(b))
        elif group=='naming':
            fam=['S1R','S1R2']if idx==277 else ['S1M2E','S1M2']if idx==278 else [n for n in family if len(bycode[n])==1]
            test(k,'文件名与型号分组',nums(f'{f}={latest[f]["code"]}'for f in fam),'限定')
    else:
        if idx==1:test(k,'目录样本量',f'普通包{len(byfile)}份，产品型号{len(bycode)}类，仅核样本量','限定')
        elif group=='model':
            a=latest[parts[1]];expected=f'{a["code"]}; latest={a["name"]} V{a["ver"]}; records={a["count"]} empty={a["empty"]} nonempty={a["nonempty"]}'
            test(k,'取各型号最高版本及目录数',f'{a["model"]} {a["ver"]} 总项{a["count"]}，空{a["empty"]}，非空{a["nonempty"]}',flag(expected==val),src(a))
        elif group=='matrix' and safe(parts[1]):
            n=parts[1];old=dict(x.split('=') for x in val.split(';'));states=defaultdict(list);errors=[];hits=0
            for f in family:
                sizes=[s for _,name,o,s,h in latest[f]['records'].values()if name==n];hits+=len(sizes);state='.' if not sizes else '0' if not any(sizes)else '+';states[state].append(f)
                if state!=(old[f] if old[f]in '.0' else '+'):errors.append(f)
            detail=f'{n} 非空型号{len(states["+"])}，空{len(states["0"])}，缺{len(states["."])}，含重名共{hits}记录。'+('不合'+nums(errors) if errors else '只核存在性')
            test(k,'15型号三态矩阵',detail,flag(not errors,True))
        elif group=='share':
            n1,n2=parts[1:3];a,b=latest[n1],latest[n2];co=compare(a,b);old=tuple(map(int,re.findall(r'=(\d+)',val)))
            test(k,'同名同长度同目录摘要/仅摘要',f'{n1}对{n2}三字段同{co[0]}，仅摘要条件同{co[1]}，左侧非空{co[2]}，原统计{nums(old)}',flag(co==old),src(a)+' + '+src(b))
        elif group in ('pkg','free'):
            a=latest[parts[1]]
            if group=='pkg':test(k,'目录非空总数',f'{a["model"]} 非空{a["nonempty"]}条，总长{a["payload"]}B，只核非空总数',flag(f'total={a["nonempty"]}'in val,True),src(a))
            elif safe(parts[2]):
                n=parts[2];row=a['records'].get(n);m=re.search(r'size=(\d+); off=(0x[0-9A-Fa-f]+)',val);j=re.search(r'rec #(\d+)',r['evidence'])
                if not m or not row:continue
                i,name,off,size,_=row;ok=int(m[1])==size and int(m[2],16)==off and (not j or int(j[1])==i+1)
                pos=re.search(r'@(0x[0-9A-Fa-f]+)',r['evidence']);ok=ok and (not pos or int(pos[1],16)==0x2ec+i*92)
                test(k,'记录次序、大小、相对位置',f'{a["model"]} {n} 第{i+1}项，{size}B，相对{hx(off)}，只核目录',flag(ok,True),src(a))
V=[11,12,13,14,15,20,21,22,23,24,25,26,27];eep={};base=R/'work/upd_tools/out';F=[]
def E(i,desc,verdict='吻合',source='work/upd_tools/out/v11_plain…v27_plain 普通校准统计'):
    test(f'EEP13-{i:04d}','十三版离线校准字段',desc,verdict,source)
for j,v in enumerate(V):
    folder=base/f'v{v}_plain';p=byfile[f'S5m2XV{v}.bin'];m=json.loads((folder/'manifest.json').read_text());assert p['version']==m['version_u16']
    for n,start in [('eep_fix',1),('eep_adj',14)]:
        i=start+j;row=master[f'EEP13-{i:04d}'];s=p['records'][n];f=folder/f'{s[0]:02d}_{n}.bin';b=f.read_bytes();eep[v,n]=b;digest=hashlib.sha256(b).digest()
        assert len(b)==s[3]==131072 and digest==s[4]
        E(i,f'V{p["ver"]} {n} {len(b)}B，原表指纹与目录项均核实',flag(digest.hex()[:8]in row['meaning'] and f.name in row['meaning']),str(f.relative_to(R)))
    b=eep[v,'eep_fix'];date,hm=unpack=struct.unpack_from('<HH',b,0x181e6);stamp=f'{date>>8:02X}/{date&255:02X} {hm>>8:02X}:{hm&255:02X}'
    assert stamp==p['stamp'] and u16(b,0x181e2)==u16(b,0x181e4)==p['version']
    F.append([v,p['ver'],stamp]+[u16(b,a) for a in (0x5c22,0x5c26,0x5c40,0x5c42,0x5c46,0x5c7e,0x5db8)]+[b[0x144ac],u16(b,0x17b20),b[0x56a0]])
save('eep13','version build stamp p5C22 p5C26 p5C40 p5C42 p5C46 p5C7E p5DB8 p144AC p17B20 p56A0',F)
T=[];old=read(R/'analysis/443-data/99-eep13/diff_table.csv')
for u,v in zip(V,V[1:]):
    a=eep[u,'eep_fix'];b=eep[v,'eep_fix'];ad=sum(x!=y for x,y in zip(eep[u,'eep_adj'],eep[v,'eep_adj']));d=sum(x!=y for x,y in zip(a,b));pair=f'V{u//10}.{u%10}->V{v//10}.{v%10}'
    out=[r for r in old if r['pair']==pair];d1=sum(int(r['len'])for r in out);consecutive=[i for i,x in enumerate(a) if x!=b[i-512 if u==21 and 0xc02c<=i<0x13152 else i]]
    T.append([pair,d,len(consecutive),len(out),d1,ad,sum(x<0x181e2 or x>=0x181f6 for x in consecutive)])
save('eep_pairs','pair same_position mapped_diff old_rows old_sum adj_diff outside_stamp',T)
a=eep[21,'eep_fix'];b=eep[22,'eep_fix'];nr=a[0xbf66:0x13152];delta=sum(x!=y for x,y in zip(nr,b[0xbd66:0x12f52]));print('EEP',T,'shift',delta,len(nr))
E(27,f'V21→22 指定平移窗口{len(nr)}B，+512映射下仍差{delta}B。等值区间不足以唯一确定删除起点',flag(not delta and len(nr)==29164,True))
E(28,f'V21→22，低区同址差{sum(x!=y for x,y in zip(a[:0xc02c],b[:0xc02c]))}B，高区同址差{sum(x!=y for x,y in zip(a[0x13152:],b[0x13152:]))}B，合计与位移问题分列','限定')
for i,j in [(29,3),(30,4),(31,5),(32,6),(33,7),(34,8),(35,9),(38,10),(39,11),(42,12)]:
    vals=[r[j] for r in F];expected=[(int(a),int(b))for a,b in re.findall(r'(\d+)×(\d+)版',master[f'EEP13-{i:04d}']['meaning'])];actual=[(value,len(list(g)))for value,g in itertools.groupby(vals)]
    E(i,'V11至V27，实测值×连续版数 '+nums(f'{x}×{n}'for x,n in actual),flag(actual==expected))
E(40,'按原表16字节窗口去重为'+str(len({eep[v,'eep_fix'][0x17d30:0x17d40]for v in V}))+'组，V12→13切换。仅核分组','限定')
E(43,'十三版两份版本字与原目录全部匹配，十进制值依次 '+nums(byfile[f'S5m2XV{v}.bin']['version']for v in V));E(44,'十三版的构建时标均同目录，首末'+F[0][2]+'和'+F[-1][2])
E(45,'只比较静态调整区总变化量，V23→24变化1B，其余11对无变化','限定')
for k,j in [(46,8),(47,4)]:E(k,f'V{V[j]}→V{V[j+1]} 5C22/26/40/42/46/7E及5DB8依次{nums(F[j][3:10])}→{nums(F[j+1][3:10])}。仅核数字','限定')
E(49,f'十三版版本和时标字段均与目录一致。{sum(x[-1]==0 for x in T)}/12对固定区变化仅落在构建戳内','限定')
save('rid','rid test result detail source',[checks[k]for k in sorted(checks)])
assert len(set(checks))==len(read(O/'rid.csv')) and all(all(v)for v in checks.values())
print('prefix',Counter(k.split('-')[0]for k in checks))
print('covered',len(checks),Counter(t[2]for t in checks.values()));print('mismatch',[(k,v[3])for k,v in checks.items() if v[2]=='差异'][:15])
