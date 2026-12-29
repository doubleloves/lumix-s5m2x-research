"""Re-index exact module+PC pairs without mutating the historical decompiler export."""
from pathlib import Path
import csv,collections,sys
here=Path(__file__).resolve().parent
O=here.parents[1] if (here.parent.parent/'10_反编译').is_dir() else here/'stage/37_参数复核20261215'
out=here if here.name=='指令' else O/'56_逐项复算/指令'
def rows(p):
    with (O/p).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def save(n,h,d):
    if '--check' in sys.argv:
        with (out/n).open(encoding='utf-8-sig',newline='') as f:assert list(csv.reader(f))==[h]+[list(map(str,r)) for r in d],n
    else:
        with (out/n).open('w',encoding='utf-8-sig',newline='') as f:
            wr=csv.writer(f);wr.writerow(h);wr.writerows(d)
old=rows('10_反编译/函数清单.csv');links=rows('10_反编译/代码定位.csv');mis=rows('37_代码未定位/代码定位分类.csv');extra=rows('37_代码未定位/新增或复核函数.csv');flag=rows('37_代码未定位/待复核函数相关性排序.csv');rest=rows('46_待复核函数余项/函数复核.csv')
def key(r):return (r['module'],int(r.get('entry',r.get('entry_file_offset')),0))
allwarn={key(r) for r in old if r['需复核标记']=='有'};s1={key(r) for r in flag if r['是否抽核']=='是'};s2={key(r) for r in rest}
assert len(allwarn)==len(flag)==250 and len(s1)==69 and len(s2)==len(rest)==181 and not s1&s2 and allwarn==s1|s2=={key(r) for r in flag}
assert {key(r) for r in extra if r['类别'].startswith('待复核抽核')}==s1
def ident(x):return (x.get('rid',x.get('原RID')),x['topic'],x['module'],int(x.get('offset',x.get('目标文件偏移')),0))
orig={ident(v):v for v in mis};assert len(orig)==len(mis)==582 and set(orig)=={ident(x) for x in links if x['覆盖状态']=='未定位'}
needed=set(); matches=collections.defaultdict(list);pall=collections.defaultdict(set);audit=[];index=[];fn={};count=collections.Counter()
for x in links:
    k=ident(x);r=orig.get(k)
    if r and r['地址性质']!='代码':continue
    off=int(r['纠偏文件偏移'],0) if r else k[-1];needed.add((k[2],off))
def push(m,f,origin,r=None):
    c=f.with_suffix('.c');b=f.with_suffix('.blocks');assert c.stat().st_size and b.stat().st_size
    pcs={int(v,16) for v in f.read_text().split()};entry=int(f.stem,16);assert pcs and all(v%4==0 for v in pcs)
    if r is not None:assert len(pcs)==int(r['指令数']) and len(b.read_text().splitlines())==int(r['基本块数'])
    if origin=='追加入口':assert entry==0xdc9f00 and {entry,0xdca490,0xddf8f0}<=pcs and len(pcs)==29286 and len(b.read_text().splitlines())==10206
    pid=str(c.relative_to(O));assert pid not in fn;fn[pid]=pcs;pall[m].update(pcs)
    for pc in pcs:
        if (m,pc) in needed:matches[m,pc].append((origin,pid))
    text=c.read_text(); status='保留警告' if 'unaff_' in text or 'WARNING:' in text else '有输出'
    msg=''
    if r and r['状态'].startswith('部分'):
        msg='独立复算输出一致。原批次错误在另一函数。' if entry!=0xa2e630 else '跨组件尾调用按边界处理。仅验证本组件内路径。'
    if (m,entry) in s1:msg+='专题 37 抽核。'
    if (m,entry) in s2:msg+='专题 46 分类。'
    index.append([m,hex(entry),origin,len(pcs),len(b.read_text().splitlines()),status,msg,pid])
for r in old:push(r['module'],O/'10_反编译/伪代码'/r['module']/Path(r['伪代码文件']).with_suffix('.pc'),'基础索引',r)
supp=O/'37_代码未定位/反编译补充'
for f in sorted(supp.rglob('*.pc')):push(f.relative_to(supp).parts[0],f,'补充片段' if 'fragment' in f.parent.name else '补充入口')
push('app',out/'0xDC9F00.pc','追加入口')
assert len(index)==1421 and sum(v[3] for v in index[:1414])==375694
for i,r in enumerate(links,2):
    k=ident(r);m=k[2];c=orig.get(k);oldoff=k[-1];off=oldoff;pf='';extra_name='';note=''
    if c and c['地址性质']!='代码':
        label=c['分类'];note=c['复核后状态'];extra_name='13_postboot3_r_2.bin' if label=='跨组件目标' else ''
    else:
        if c:off=int(c['纠偏文件偏移'],0)
        if oldoff!=off:assert oldoff-0x1ca36000==off
        hits=matches[m,off];assert hits,(k,off)
        if not c:
            for filename in r['函数伪代码文件'].split(','):
                pid='10_反编译/伪代码/'+m+'/'+filename
                assert off in fn[pid],(m,filename,off)
            pid='10_反编译/伪代码/'+m+'/'+r['函数伪代码文件'].split(',')[0]
            label='原指令命中'
        else:
            orig_tag,pid=hits[0];label='坐标纠正' if oldoff!=off else orig_tag
        count[pid]+=1;pf=pid;note='仅证明 PC 位于已解析集合。'
    audit.append([i,k[0],m,r['目标文件偏移'],hex(off),label,pf or extra_name,note])
for row in index:row.append(count[row[7]])
c=collections.Counter(x[5] for x in audit)
assert c['原指令命中']==4709 and c['坐标纠正']==141 and c['追加入口']==3 and sum(count.values())==4862
assert len(audit)==5291 and len({ident(x) for x in links})==5291
save('定位复验.csv',['原记录号','RID或专题','模块','原坐标','复验坐标','证据类型','首选文件','说明'],audit)
save('函数复验.csv',['模块','文件入口','来源','PC数','基本块数','解析标记','复核备注','伪代码文件','首选命中数'],index)
print('PASS',len(index),sum(len(v) for v in pall.values()),'distinct module/pc',dict(c))
