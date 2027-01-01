"""Independent checks of the saved CSVs, plus address conversion on setter evidence."""
from pathlib import Path
import csv, re, struct, hashlib, io
from collections import Counter
O=Path(__file__).resolve().parent
ROOT=O.parents[3]
P=ROOT/'analysis/443-S5M2X_V27_交付包'
def table(file):
    with file.open(newline='',encoding='utf-8-sig') as f:
        rows=list(csv.DictReader(f))
    assert all(None not in r and None not in r.values() for r in rows)
    return rows
def local(name):return table(O/(name+'.csv'))
def write_if_changed(p,data):
    if not p.exists() or p.read_bytes()!=data:p.write_bytes(data)
master={r['rid'] for r in table(P/'05_数据/master_rows.csv')}
rr=local('rid');targets=local('targets')
assert list(rr[0])==['rid','test','result','detail','source']
assert list(targets[0])==['rid','module','offset','topic']
assert len(rr)==3258 and len({r['rid']for r in rr})==3257
assert len(targets)==2026 and len({r['offset']for r in targets})==396
assert all(r['rid'] in master and all(r.values()) for r in rr+targets)
assert Counter(r['result'] for r in rr)=={'吻合':2662,'差异':281,'限定':315}
app=(ROOT/'work/compress_pr_app.bin').read_bytes();base=0x11ca36000
def u64(addr):return struct.unpack_from('<Q',app,int(addr,16))[0]
calls=local('calls');pairs=set();adjusted=[]
for row in calls:
    a=u64(row['pa_slot']);sp=u64(row['name_slot'])-base
    if int(row['pa'],16)!=a:
        pc=int(row['print_file'],16);assert a==0x16000000
        # Five STAT group heads use a common literal plus ADD X2,X2,#N,LSL#12.
        add=[(w>>10&4095)<<12 for w, in struct.iter_unpack('<I',app[pc-40:pc]) if w&0xffc003ff==0x91400042]
        assert len(add)==1;a+=add[0];adjusted.append(a)
    assert int(row['pa'],16)==a and app[sp:sp+160].split(b'\0')[0].decode()==row['name']
    pairs.add((row['name'],a))
assert adjusted==[0x16020000,0x16022000,0x16024000,0x16026000,0x16027000]
assert len(calls)==13549 and len(pairs)==13499
old={(r['name'],int(r['addr'],16))for r in table(P/'23_ISP寄存器字典/registers_clean.csv')}
assert len(old)==13318 and len(pairs&old)==13233 and len(pairs-old)==266
pages=local('pages');sets={'17':{},'11+':{}}
for row in pages:
    raw=(ROOT/row['source']).read_bytes();assert hashlib.sha256(raw).hexdigest()[:12]==row['sha12']
    A=int(row['pa'],16)
    for i in range(0,1024,4):sets[row['batch']][A+i]=int.from_bytes(raw[i:i+4],'little')
assert len(local('words'))==7936
for r in local('words'):
    a=int(r['pa'],16)
    for batch,k in [('17','base17'),('11+','service_dec7')]:
        assert sets[batch].get(a)==(int(r[k],16) if r[k] else None)
assert sum(r['changed']=='1' for r in local('words'))==24
for row in local('masks'):
    assert int(row['old_mask'],16)==sum(2**k for k in range(int(row['lsb']),int(row['lsb'])+int(row['width'])))
assert len(local('masks'))==294 and len(local('b2b'))==966
assert [sum(int(r[k])for r in local('writes'))for k in ('v1_n','v2_n')]==[4255,4951]
assert sum(bool(int(r['static_local_mask'],16)|int(r['v2_local_mask'],16))for r in local('b2b'))==386
assert sum(bool(r['static_store_files']) or bool(int(r['v2_n']))for r in local('b2b'))==594
setters=table(P/'36_全面深挖20261213/04_ISP拍照/evidence/isp_setters.csv')
out=io.StringIO(newline='');w=csv.writer(out,lineterminator='\n');w.writerow(['subject','file','old_va','base_plus_file','delta_old_minus_calc','equal'])
n=0
for r in setters:
    pc=int(r['writer_file'],16);given=int(r['writer_va'],16);computed=base+pc
    n+=given!=computed
    w.writerow([r['subject'],hex(pc),hex(given),hex(computed),hex(given-computed),int(given==computed)])
write_if_changed(O/'setter_va.csv',out.getvalue().encode())
print('Setter VA mismatch',n,'/',len(setters))
for f in O.glob('*.csv'):
    table(f)
    assert not re.search(r'[0-9a-fA-F]{32}|\b(?:\d{1,3}\.){3}\d{1,3}\b|/Users/|/home/|[A-Za-z]:\\',f.read_text())
print('PASS: master IDs, schemas, literal slots, PA/name set, page bytes, masks, trace counts, checks on CSVs')
