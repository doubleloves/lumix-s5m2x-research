"""仅取本地解包产物、历史快照与索引，输出限定在本专题。"""
from pathlib import Path
import csv, re, struct, hashlib, capstone
from collections import Counter, defaultdict
OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[4]
PACK=ROOT/'analysis/443-S5M2X_V27_交付包'
SVC=PACK/'11_真机服务模式'
PLAIN=ROOT/'work/upd_tools/out/v27_plain'
APP='work/compress_pr_app.bin'
PB='work/upd_tools/out/v27_plain/09_postboot3_r.bin'
RT='work/upd_tools/out/v27_plain/05_program.bin[0x200:0x1a5c00]'
BASE=0x11ca36000
def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as f: return list(csv.DictReader(f))
master={d['rid']:d for d in rows(PACK/'05_数据/master_rows.csv') if d['workflow'] in ('WF09','WF10','WF11')}
assert len(master)==2738
seen={}
def get(p):
    b=p.read_bytes();seen[str(p.relative_to(ROOT))]=(len(b),hashlib.sha256(b).hexdigest()[:16]);return b
A=get(ROOT/APP);P=get(ROOT/PB);R=get(PLAIN/'05_program.bin')[512:512+0x1a5a00]
assert seen[APP][1]=='75a4946f2b762f0b' and seen[PB][1]=='e34626eecd271ae4'
assert hashlib.sha256(R).hexdigest().startswith('d5560d157761dd32')
def u(b,i,n=4):return int.from_bytes(b[i:i+n],'little')
def unpack(b,i,fmt):return struct.unpack_from('<'+fmt,b,i)
def cstr(b,i):return b[i:b.index(0,i)].decode('ascii',errors='replace')
def title(i):return cstr(A,u(A,i,8)-BASE)
def page(name):return get(SVC/('page_'+name+'.bin'))
def dump(name):return bytes.fromhex(get(SVC/(name+'.txt')).decode('utf16'))
def save(name,columns,records):
    with (OUT/name).open('w',encoding='utf8',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(columns.split());w.writerows(records)
def rel(p):return str(p.relative_to(ROOT))
MD=capstone.Cs(capstone.CS_ARCH_ARM64,capstone.CS_MODE_ARM)
def dis(b,i,n):return list(MD.disasm_lite(b[i:i+n],i))
def code(b,i,n):return ' '.join(m+' '+v for _,_,m,v in dis(b,i,n))
def name(prefix,n):return f'{prefix}-{n:04}'
tests=[]
def add(rid,method,result,detail,src):
    assert rid in master and result in ('吻合','差异','未决','限定'),rid
    tests.append((rid,method,result,detail,src))
def group(ids,method,result,detail,src):
    for rid in ids.split():add(rid,method,result,detail,src)
def output():
    assert len(set(t[0] for t in tests))==len(tests)
    save('../rid.csv','rid test result detail source',sorted(tests))
    save('输入.csv','path bytes sha256_16',[(k,*v) for k,v in sorted(seen.items())])
    print('RID',len(tests),Counter(x[2] for x in tests))
    for k in ('WF09','WF10','WF11'):
        print(k,Counter(x[2] for x in tests if master[x[0]]['workflow']==k))
