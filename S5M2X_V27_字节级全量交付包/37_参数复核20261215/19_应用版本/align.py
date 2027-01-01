"""Reproduce historical 16-byte anchor metric, verify every matched byte, test old phase."""
from pathlib import Path
import sys,struct,csv,hashlib
import numpy as np,lz4.block
sys.dont_write_bytecode=True
out=Path(__file__).resolve().parent
hist=Path('analysis/444-data/10b-app/evidence')
sys.path.insert(0,str(hist.resolve()))
import delta_align as da

def source(v):return Path(f'work/upd_tools/out/v{v}_plain')/('05_program.bin' if v<24 else '06_compress_pr.bin')
def load(v):
 b=source(v).read_bytes()
 if v<24:
  n={21:121674,22:122059,23:121891}[v]*512
  return b[512+0x170b4:512+n]
 n,z=struct.unpack_from('<II',b);return lz4.block.decompress(b[2048:2048+z],uncompressed_size=n)
def compare(v,w,phase):
 a,b=load(v)[phase:],load(w);z=da.align(a,b);segs=z['segments'];total=z['same'];n=min(len(a),len(b));assert total+z['replaced']+z['inserted']==len(b) and total+z['replaced']+z['deleted']==len(a)
 assert all(a[s['a0']:s['a0']+s['length']]==b[s['b0']:s['b0']+s['length']] for s in segs)
 def window(lo,hi):return sum(max(0,min(hi,s['a0']+s['length'])-max(lo,s['a0'])) for s in segs)
 candidates=[]
 for delta,_ in z['delta_hist'][:8]:
  i=max(0,-delta);j=max(0,delta);ln=min(len(a)-i,len(b)-j);eq=int(np.count_nonzero(np.frombuffer(a,'u1',ln,i)==np.frombuffer(b,'u1',ln,j)));candidates.append((eq/ln,delta,eq,ln))
 best=max(candidates,key=lambda r:r[0]);print(v,w,phase,total,round(100*total/n,2),best[1],flush=True)
 return [v,w,phase,total,round(100*total/n,2),z['replaced'],z['inserted'],z['deleted'],len(segs),*best[1:],*(window(x<<20,y<<20) for x,y in [(0,18),(24,28),(29,33)])]
if __name__=='__main__':
 with (out/'anchors.csv').open('w',newline='') as f:
  writer=csv.writer(f,lineterminator='\n');writer.writerow('v w trimA same pct replaced ins deleted segments shift shift_equal shift_overlap code data tables'.split())
  for v,w,shift in [(v,v+1,0) for v in range(21,27)]+[(23,24,4)]+[(v,27,0) for v in range(21,26)]:writer.writerow(compare(v,w,shift));f.flush()
