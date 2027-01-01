"""Read-only checks on saved evidence. Requires only Python's standard library."""
import collections, csv, hashlib, re, struct, zlib
from pathlib import Path

here=Path(__file__).resolve().parent
root=here.parents[3]
def rows(name):
    with (here/name).open(encoding='utf-8-sig') as f:
        return list(csv.DictReader(f))

def sha(data):return hashlib.sha256(data).hexdigest()[:16]
for x in rows('sources.csv'):
    data=(root/x['path']).read_bytes()
    assert len(data)==int(x['bytes']) and sha(data)==x['sha256_prefix'],x['path']
for path in here.glob('*.csv'):
    with path.open(encoding='utf-8-sig') as f:
        parts=csv.reader(f)
        n=len(next(parts))
        assert all(len(x)==n for x in parts),path.name
with (root/'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv').open(encoding='utf-8-sig') as f:
    valid={r['rid'] for r in csv.DictReader(f) if r['workflow']=='WF06'}
candidates={x['candidate'] for x in rows('candidates.csv')}
assert len(candidates)==24 and not candidates&valid
checks=rows('rid.csv')
assert list(checks[0])==['rid','test','result','detail','source']
assert all(all(r.values()) and r['rid'] in valid for r in checks)
assert collections.Counter(r['result'] for r in checks)=={'吻合':695,'差异':33,'限定':240,'未决':2}
assert len({x['rid'] for x in checks})==969
anchors=rows('targets.csv')
assert all(x['rid'] in valid|candidates and x['module'] in ('pb1','app') and int(x['offset'],0)%4==0 for x in anchors)
population=collections.Counter(sum(bool(x['p'+str(i)]) for i in range(8)) for x in rows('gamma_sets.csv'))
assert population=={4:39,2:29,1:27}
assert sum(int(r['changed_bytes']) for r in rows('trial_diff.csv'))==35820
assert [int(r['maxY']) for r in rows('trace.csv')]==[1023,782,1023,782,1023]
assert len(rows('GM.csv'))==750 and len(rows('dnr.csv'))==210 and len(rows('cnr.csv'))==140

def rgb135(label):
    # These two saved files are non-interlaced 8-bit RGB, filters Sub/Up/Paeth.
    b=(root/f'work/emus5m2x/shots/s5m2x_preview_{label}_t135_20261215.png').read_bytes()
    assert struct.unpack_from('>IIBBBBB',b,16)==(960,640,8,2,0,0,0)
    i=8
    ids=[]
    while i<len(b):
        n=int.from_bytes(b[i:i+4],'big')
        if b[i+4:i+8]==b'IDAT': ids.append(b[i+8:i+8+n])
        i+=n+12
    raw=zlib.decompress(b''.join(ids))
    assert len(raw)==2881*640
    prev=bytes(2880)
    rgb=[]
    for pos in range(0,len(raw),2881):
        f=raw[pos]
        assert f in [1,2,4]
        row=bytearray(raw[pos+1:pos+2881])
        for j in range(2880):
            a=row[j-3] if j>=3 else 0
            b=prev[j]
            c=prev[j-3] if j>=3 else 0
            if f==4:
                p=a+b-c
                pa,pb,pc=abs(p-a),abs(p-b),abs(p-c)
                predict=a if pa<=pb and pa<=pc else b if pb<=pc else c
            else:predict=a if f==1 else b
            row[j]=(row[j]+predict)&255
        rgb.append(row)
        prev=row
    return b''.join(rgb[100:520])

assert rgb135('std')==rgb135('arri')
for path in here.iterdir():
    if path.is_file():
        assert not re.search(r'[0-9a-fA-F]{32}|\b(?:\d{1,3}\.){3}\d{1,3}\b',path.read_text()),path
print('PASS: inputs, schemas, 970 checks / 969 RIDs, 24 candidates,',len(anchors),'anchors, t135 crop 403200 pixels equal')
