"""Read-only media verification. Write only rid.csv alongside this file."""
import csv, hashlib, io, re, struct, sys
from pathlib import Path
from collections import Counter, defaultdict
import capstone

if not __debug__:
    raise RuntimeError('Assertions must be enabled')
OUT = Path(__file__).resolve().parent
ROOT = Path.cwd()
PACK = Path('analysis/443-S5M2X_V27_交付包')
OLD = PACK/'37_参数复核20261215/05_媒体/rid.csv'
MASTER = PACK/'05_数据/master_rows.csv'
SUP = PACK/'36_全面深挖20261213/05_视频显示音频/evidence/rows_516.csv'
SNAP = PACK/'11_真机服务模式'
APP = Path('work/compress_pr_app.bin')
REG = Path('work/regtable/REGS.csv')
STORES = Path('work/dispfunc/disp_stores.csv')
MOVIE = Path('work/machinemap/movie_60p_rows.csv')
T1, T2 = '24 B 行、参数指针、增补逐列及边界', '基址与偏移反查快照'
BASE = 0x11ca36000

def data(p, expected):
    b = (ROOT/p).read_bytes()
    assert hashlib.sha256(b).hexdigest()[:16] == expected, p
    return b

def records(path, prefix):
    return list(csv.DictReader(io.StringIO(data(path, prefix).decode('utf-8-sig'))))

def get(b, off, fmt='I'):
    return struct.unpack_from('<'+fmt, b, off)[0]

def num(s):
    return int(s, 0)

old = [x for x in records(OLD,'1464a34123580ccd') if x['test'] in (T1,T2) and x['result']=='限定']
assert Counter(x['test'] for x in old) == {T1:355,T2:294}
target = {x['rid']:x['test'] for x in old}
master = {x['rid']:x for x in records(MASTER,'a5e33b294ffb93b3') if x['rid'] in target}
assert master.keys()==target.keys() and len(target)==649
out = {}

def add(rid, grade, text, source):
    assert rid not in out and grade in {'吻合','差异','限定','未决'}
    out[rid]=(rid,target[rid],grade,text,source)

A=data(APP,'75a4946f2b762f0b')
cs=capstone.Cs(capstone.CS_ARCH_ARM64,capstone.CS_MODE_ARM)

def ins(pc):
    _, _, op, args = next(cs.disasm_lite(A[pc:pc+4],pc))
    return (op+' '+args).strip()

def seq(pc, instructions):
    for n, text in enumerate(instructions.split('|')):
        at=pc+n*4
        assert ins(at)==text, (hex(at),ins(at),text)

# The count is in the header. The four field getters and key search are distinct.
assert get(A,0x83bd20,'Q')-BASE==0x209ebb8
seq(0x83bcc8,'ubfiz x1, x1, #4, #0x20|add x2, x3, x1|ldr w2, [x2, #8]')
seq(0x83bce8,'add x1, x1, #0x18|sub w2, w2, #1|mov w3, #0x18|umaddl x2, w2, w3, x1')
seq(0x83bcfc,'ldr w3, [x1], #0x18|cmp w3, w0')
for pc, op in [(0x83b314,'ldr w0, [x19, #4]'),(0x83b2c4,'ldr w0, [x19, #8]'),
               (0x83b260,'ldr w0, [x1, #0xc]'),(0x83b35c,'ldr x0, [x19, #0x10]')]:
    seq(pc,op)
hist=data('work/machinemap_tables.py','9b053e1309030bc4').decode('utf-8-sig')
assert "struct.unpack_from('<QI',D,o+16)" in hist and 'r[4] in (60,59,50,48,30,25,24)' in hist
supp={(int(x['container']),int(x['idx'])):x for x in records(SUP,'6ee9ddec2aa9bc9b')}
export={(int(x['list_idx']),int(x['row'])):x for x in records(MOVIE,'2c1bd4c37de9e008') if x['model']=='S5'}
physical,table={},{}
for c in range(18):
    ptr,n,pad=struct.unpack_from('<QII',A,0x209ebb8+c*16)
    assert not pad
    for j in range(n):
        pos=ptr-BASE+24*j
        key,f,e,t,va=struct.unpack_from('<4IQ',A,pos)
        q=va-BASE
        index,rem=divmod(q-0x209d718,40)
        assert not rem and 0<=index<70 and set(A[q:q+40])<={0,1}
        s=supp[c,j]
        assert [num(s[k]) for k in 'file_off key f4 esm fps param_ptr'.split()]==[pos,key,f,e,t,va]
        assert not s['t0_sdm']
        physical[pos]=(c,j)
        table[c,j]=(pos,n,key,f,e,t,q)
assert sorted(physical)==list(range(0x209ecd8,0x20a1d38,24)) and len(supp)==len(table)==516
assert set(export)=={ij for ij,v in table.items() if v[5] in (60,59,50,48,30,25,24)}
seen=set()
freq=Counter()
cross=[]
for rid,d in master.items():
    if target[rid]!=T1: continue
    c,j,k,f,e,t,q,cnt=map(int,re.fullmatch(r'列表 #(\d+) 行 (\d+)：key=(\d+) f4=(\d+) eSM=(\d+) fps=(\d+) param_file=(\d+) cnt=(\d+)',d['meaning']).groups())
    seen.add((c,j))
    pos,n,*values=table[c,j]
    assert values==[k,f,e,t,q] and d['value']==f'esm={e} fps={t}'
    assert d['stage']=='RecMode 60p 行' and d['tags']=='video;60p' and d['evidence']==str(MOVIE)
    assert [num(d[x]) for x in ('file_offset','va','pa')]==[q,q+BASE,q+BASE+0x300000000]
    assert [int(export[c,j][x]) for x in 'key f4 esm fps param_file cnt'.split()]==values+[cnt]
    nc,nj=physical[pos+24]
    assert get(A,pos+24)==cnt==table[nc,nj][2] and (nc!=c)==(j+1==n)
    if c!=nc: cross.append((c,nc))
    freq[t]+=1
    why='60p仅对应表内60。' if t==60 else f'60p分组与表内{t}冲突。'
    text=(f'CT{c}[{j}] 行首{pos:#x}，key={k} f4={f} eSM={e} fps={t}。+16指向40 B参数块{q:#x}，主表file_offset/VA/PA均定位参数块，增补同。'
          f'原cnt={cnt}在行外+24，系{"跨容器" if nc!=c else "同容器"}CT{nc}[{nj}]的key。条数{n}在容器头+8。{why}')
    add(rid,'差异',text,f'{APP} @{pos:#x},0x83bcc0,{0x209ebb8+c*16:#x} + {SUP} CT{c}[{j}] + work/machinemap_tables.py:54,67')
assert seen==set(export) and len(cross)==12 and freq=={24:65,25:43,30:70,48:54,50:33,60:90}
print('fps',freq,'cross',cross)

# DISP pages are separate samples. Do not merge the times or fill omitted words.
pages=[data(SNAP/f'page_{0x16480000+ch*0x4000:X}.bin',sha) for ch,sha in enumerate(
    ['141541384574ef5c','e0e347077741bde3','141541384574ef5c'])]
layer=bytes.fromhex(data(SNAP/'disp_layer.txt','f5b223d64faef28b').decode('utf16'))
assert all(len(p)==1024 for p in pages) and len(layer)==128
assert [off for off in range(0x200,0x280,4) if get(pages[1],off)!=get(layer,off-512)]==[0x210,0x230]
assert all(get(p,0x20c)==0x03020100 for p in pages)
assert get(pages[1],0x208)==get(pages[1],0x2c0)==(640<<16|960)
assert get(pages[1],0x250)==get(pages[1],0x254)==1536 and get(pages[1],0x270)==1024
windows=[0x114a130,0x1149da0]
def title(slot):
    start=get(A,slot,'Q')-BASE
    return A[start:A.index(b'\0',start)].decode('ascii')
for ch,slot in enumerate(windows):
    lo,hi=struct.unpack_from('<QQ',A,slot+8)
    assert title(slot)==f'DISP{ch}-MAIN' and lo==0x16480000+0x4000*ch and hi==lo+0xb00
    assert all(struct.pack('<I',lo+off) not in A for off in range(0x200,0x300,4))
assert b'dump_DISP' not in A
for addr in (0x105cbf8,0x105d240,0x105d2e0,0x1067400,0x1067580,0x1067648,0x10676b8,0x1067748):
    assert get(A,addr,'Q')==0x16480000
for a,name in [(0x105cbf0,'LIDT'),(0x105d1c0,'FHSIZE0'),(0x105d1c8,'full_h_size'),(0x105d1d0,'LISIZE'),
               (0x105d1e0,'y_global_size'),(0x105d1f0,'c_global_size'),(0x105d1f8,'HSP0'),(0x105d200,'tliming_size'),
               (0x105d210,'h_area_size'),(0x105d220,'v_area_size'),(0x105d230,'h_area_sta')]:
    assert name in title(a)

# Cross-check the historical store index against app instructions, accounting for u64 coverage.
writers=defaultdict(list)
for x in records(STORES,'4efea29c484912dc'):
    m=re.fullmatch(r'0x16480000 \+ 0x4000\*ch \+ (0x2[0-9A-Fa-f]{2})',x['addr_formula'])
    if not m: continue
    off,pc,width=num(m[1]),num(x['insn_file']),int(x['width'])
    assert ins(pc)==x['asm'] and width==(8 if ins(pc).startswith('str x') else 4)
    for delta in range(0,width,4): writers[off+delta].append(pc)
    if off in (0x210,0x230):
        for delta in (8,12): writers[off+delta].append(pc)
assert len(writers)==30 and len(set(sum(writers.values(),[])))==23
seq(0x105cb1c,'ubfiz x20, x20, #0xe, #0x20')
seq(0x105cb2c,'ldr w1, [x19]|str w1, [x20, #0x200]|ldr w0, [x19, #4]|str w0, [x20, #0x204]')
seq(0x101e3b8,'add x1, sp, #0x68|mov w0, w21|bl #0x1067410|add x1, sp, #0x60|mov w0, w21|bl #0x105cb00')
seq(0x105d25c,'ubfiz x0, x0, #0xb, #0x20|add x1, x0, w1, uxtw|add x0, x1, #0x42|add x1, x1, #0x46|ldr x4, [x2]|str x4, [x3, x0, lsl #3]|ldr x0, [x2, #8]|str x0, [x3, x1, lsl #3]')
seq(0x102ca08,'mov w1, #0|mov w0, w25|bl #0x105d250|cbnz w0, #0x102ca4c|cbz x20, #0x102ca2c|add x1, x26, #0x10|mov w0, w25|bl #0x1067590')
seq(0x1067590,'cmp x1, #0|ccmp w0, #2, #2, ne|b.hi #0x1067630|ldr x2, [x1]|tst x2, #0x1f|b.ne #0x1067630|ldr x2, [x1, #8]|tst x2, #0x1f|b.ne #0x1067630|stp x19, x20, [sp, #-0x30]!')
for pc in (0x10675e8,0x1067604): seq(pc,'bfxil x0, x1, #0, #0x24')
seq(0x102c790,'stp w3, w2, [sp, #0xcc]')
seq(0x102c76c,'ldr w3, [x19, #0x20]|ldr x1, [x19, #0x10]')
seq(0x102c778,'ldr w0, [x19, #0x4c]|mul w2, w0, w3|add x1, x1, x2|ldr w2, [x19, #0x24]|mul w0, w0, w2')
seq(0x102c79c,'ldr x1, [x19, #0x18]|add x0, x1, x0')
seq(0x102c7ac,'ldr w0, [x19, #0x40]|add w0, w0, #0x7f|and w0, w0, #0xffffff80|str w0, [sp, #0xc0]')
seq(0x102ca2c,'add x1, sp, #0xc0|mov w0, w25|bl #0x105cc00')
seq(0x105cc1c,'tst x0, #0x1f')
seq(0x105d0d0,'ldr w2, [x19, #4]|bfxil w1, w2, #0, #0x10|ldr w2, [x19, #8]|bfi w1, w2, #0x10, #0xe')
seq(0x105d0e4,'ldr w1, [x19, #0xc]|str w1, [x0, #0x250]|ldr w1, [x19, #0x10]|str w1, [x0, #0x254]')
for pc in (0x105d0b8,0x105d0fc,0x105d10c,0x105d124,0x1067394,0x10673b4,0x10673dc,0x10673ec):
    assert ins(pc).startswith('bfxil ') and ins(pc).endswith('#0, #0x10')
for pc in (0x105d114,0x105d12c,0x10673bc,0x10673f0): assert ins(pc).endswith('#0x10, #0xe')
seq(0x105d13c,'bl #0x1067370')
seq(0x1067374,'add x2, x1, #0x28|ldr w3, [x2, #4]|cbnz w3, #0x106738c|ldr w3, [x2, #8]|cbnz w3, #0x106738c|ret')
seq(0x10673c4,'ldr w1, [x2, #0xc]|str w1, [x0, #0x2a0]|ldr w1, [x2, #0x10]|str w1, [x0, #0x2a4]')
seq(0x10673e8,'ldp w3, w2, [x2, #0x20]')
seq(0x10674ac,'bfxil w0, w1, #0, #5|ldrb w1, [x20, #1]|bfi w0, w1, #8, #2|ubfx x1, x1, #4, #2|bfi w0, w1, #0xc, #2')
seq(0x10674d0,'mov w0, #0x220')
assert [ins(a).split(', #',1)[1] for a in (0x10674dc,0x10674e4,0x10674ec,0x10674f4,0x10674fc)]==['4, #4','8, #3','0xc, #2','0xe, #2','0x10, #4']
seq(0x1067688,'ldr w0, [x19, #0x2a8]|bfxil w0, w22, #0, #8|str w0, [x19, #0x2a8]')
seq(0x1067700,'ldr w0, [x19, #0x2a8]|bfi w0, w21, #0x10, #1|str w0, [x19, #0x2a8]')

# Separate the three original claims attached to the same register.
regrows={'HW-'+r['id'][1:]:r for r in records(REG,'ccdeace5ad2dd1d3')
         if r['kind']=='MMIO' and r['block']=='DISP' and r['ch'] in ('0','1') and 0x200<=num(r['offset'])<0x300}
assert len(regrows)==128
for prefix,src,sha in [('DS','analysis/443-data/120-disp-slots/ds.csv','c823561110132c76'),
                      ('SLOT','analysis/443-data/90-hw-slots/slots.csv','7b870cb067843299')]:
    z=records(src,sha)
    assert len(z)==(72 if prefix=='DS' else 94)
    for i,x in enumerate(z,1):
        d=master[f'{prefix}-{i:04}']
        assert d['meaning']==x['item']+'：'+x['address_or_value']+'；'+x['notes'] and d['evidence']==x['evidence']

aux={0x280:'0x101e3c0先传sp+0x68，0x101e3cc再传sp+0x60。前者按字节0低5位和字节1的两对位拼到[4:0]/[9:8]/[13:12]。',
     0x284:'从0x220起将字节4..6写入[7:4]/[10:8]/[13:12]/[15:14]/[19:16]。0x220本身不能证明输入为零。',
     0x288:'cfg+0x2c/30 取低16/14位拼接，双零直接返回。',
     0x2a0:'cfg+0x34原样写u32。',0x2a4:'cfg+0x38原样写u32。',
     0x2a8:'[7:0]和bit16两次独立读改写。位操作在0x106768c/0x1067704，0x1067690/0x1067708均为str。',
     0x2ac:'cfg+0x28取低16位写u32。',0x2b0:'cfg+0x3c取低16位写u32。',
     0x2c8:'cfg+0x40/44取低16/14位拼接。'}
for off in [0x290,0x294,0x298,0x29c]:
    aux[off]=(f'0x102ca24条件调用0x1067590，校验通道、指针及32字节对齐后进入0x10675b4。'
              f'参数{(off-0x290)//8}低36位写+{off&~7:#x}的u64，此字属{"高" if off&4 else "低"}半。')

for rid,d in master.items():
    if target[rid]!=T2: continue
    kind=rid.split('-')[0]
    addr=num(d['register'])
    ch,off=divmod(addr-0x16480000,0x4000)
    base=addr-off
    assert ch in (0,1) and 0x200<=off<0x300 and not off%4
    v=get(pages[ch],off)
    m=d['meaning']
    prefix=f'ch{ch} {base:#x}+{off:#x}={addr:#x}，页面u32={v:#010x}。'
    source=f'{SNAP}/page_{base:X}.bin + {APP} @{windows[ch]:#x}'
    if ch==1 and off<0x280:
        prefix+=f'层文本={get(layer,off-512):#010x}。'
        source+=f' + {SNAP}/disp_layer.txt'
    if off in writers:
        pcs='/'.join(hex(pc) for pc in writers[off])
        prefix+=f'写点{pcs}。'
        source+=f' + app @{pcs}'
    else:
        source+=f' + {REG} + {STORES}'
    if off in (0x290,0x294,0x298,0x29c): source+=' + app @0x102ca24,0x1067590'
    if off==0x20c: source+=f' + {SNAP}/page_16488000.bin'
    if not ch and off in (0x208,0x250,0x254,0x270,0x2c0): source+=f' + {SNAP}/page_16484000.bin'
    grade='限定'
    if kind=='DS':
        assert m.startswith(f'DISP{ch}-MAIN+{off:#X}：{addr:#X} / live='.replace('0X','0x'))
        assert f'ch{ch} 绝对地址 0x{addr:X}' in m
        assert [num(n) for n in re.findall(r'(?:live=|服务模式实读 )(0x[0-9a-fA-F]+)',m)]==[v,v]
        if off in (0x294,0x29c):
            grade='吻合'
            why=aux[off]+'高半位置正确，主表两处读值均与本页吻合。'
        elif off==0x20c:
            why='三通道采样同值，不能据此定为只读ID或恒值。'
        else:
            assert '分类=未知' in m and off not in writers and v==0
            candidate=m.split('候选=')[1].split('；')[0]
            why=f'两处采样登记同值。{candidate}仅有相邻位置依据，写点清单未覆盖，零值不证明用途。'
    elif kind=='SLOT':
        link=m.split('：')[0]
        assert master[link]['register']==d['register'] and m.startswith(link+'：'+d['register']+'；')
        assert f'DISP{ch}-MAIN（0x{base:X}..0x{base+0xb00:X}）' in m
        for word in re.findall(r'服务模式实读 (0x[0-9a-fA-F]+)',m): assert num(word)==v
        if off in (0x294,0x29c):
            grade='差异'
            why=link+'关联正确，原称无代码证据有误。'+aux[off]
        elif off in aux:
            assert '候选' in m and '代码写者' in d['evidence']
            grade='差异' if off in (0x290,0x2a8) else '吻合'
            why=link+'窗口及写入字段已核。'+aux[off]+'候选名未作官方命名。'
            if off==0x290: why+='原把函数体当helper入口。'
            if off==0x280: source+=' + app @0x101e3c0'
        else:
            assert off not in writers and '无名表/无代码证据' in m
            why=link+'窗口、未登记关系成立。'+('三通道同值。' if off==0x20c else '')+'现有写点清单未覆盖，无法证明保留或未用。'
    else:
        reg=regrows[rid]
        assert num(reg['offset'])==off and int(reg['ch'])==ch and d['bits']==reg['bitfield']
        assert reg['mmio_pa']==reg['mmio_va']==d['va']==d['pa']==d['register'] and d['length']=='4'
        assert reg['file_off']==d['file_offset'] and m.startswith(reg['name'])
        if not d['file_offset']:
            assert '无代码/无名表证据' in m
            source+=f' + {REG} {reg["id"]}' if off in writers else ''
            if off in aux:
                grade='差异'
                why='旧表未登记属实，但无代码证据之说已被写指令推翻。'+aux[off]
            else:
                assert off not in writers
                why='旧表确无名称或写点。现有清单未覆盖，app无该绝对地址字面量，仍不能排除间接访问。'
        else:
            assert num(d['file_offset']) in writers[off]
            grade='吻合'
            if off in (0x200,0x204):
                why=f'LIDT配对字，原样写arg[{(off-512)//4}]。调用方构造sp+0x60位域，精确枚举仍未定。'
                source+=' + app @0x101e298,0x101e3cc,0x105cbf0'
            elif off==0x208:
                grade='差异'
                why='原“各14 bit”错误。0x105d0d4取H低16位，0x105d0dc取V低14位左移16。ch1页面为960×640，无法单凭本页判540及采样时机。'
            elif 0x210<=off<=0x23c:
                bank=(off>>3)&1
                plane='Y' if off<0x230 else 'C'
                why=f'{plane}基偏移{off&~15:#x}+8×bank，bank={bank}的u64{"高" if off&4 else "低"}半。'
                source+=' + app @0x105d250,0x102ca08'
                if bank:
                    grade='限定'
                    why+='本调用点传0，索引1可算，备份用途和实际消费未证。'
                elif not off&4:
                    grade='限定'
                    historical=num(re.search(r'0x0[CD]_[0-9A-F]+',m)[0])
                    why+=f'原{historical:#x}见416的另次ch1记录，本页为{get(pages[ch],off,"Q"):#x}，不跨通道或采样归值。'
                    source+=' + analysis/416-预览缓冲地址空间不可达.md:15-23'
            elif off in (0x250,0x254):
                source+=' + app @0x102c76c,0x102c790,0x102ca2c'
                why=f'描述符+{off-0x230:#x}参与行偏移乘加并传cfg+{off-0x244:#x}。ch1两行距均1536，1024×12/8数值相符，不据此定打包。'
                if off==0x254: why+='原同值候选已有该槽独立字值，未推定单独采集动作。'
            elif off==0x270:
                source+=' + app @0x105cc1c,0x102c7ac'
                why='FHSIZE0取cfg首字低16位，入口验32对齐，该调用方按128向上对齐。'
                if ch==0:
                    grade='限定'
                    why+='原live=1024可在ch1复得，ch0本页为0，原未注明采样通道。'
                else: why+='1024与有效宽960差64，不能推定填充内容。'
            elif off==0x274:
                why='HSP0及tliming_size见指针槽0x105d1f8/200，cfg+0x14低16位写入。'
            elif off==0x2c0:
                why='cfg+0x18/1c按H16和V14拼接。原另引ch1实测960×640与ch1页面一致。'
            else:
                assert off==0x2c4
                grade='限定'
                why='cfg+0x20/24取低16和14位。h_area_sta有字串，第二字段v_area_sta仅为推名。'
    add(rid,grade,prefix+why,source)

assert out.keys()==target.keys()
assert Counter(r[2] for r in out.values())=={'吻合':39,'限定':219,'差异':391}
buf=io.StringIO(newline='')
w=csv.writer(buf,lineterminator='\n')
w.writerow('rid test result detail source'.split())
w.writerows(out[rid] for rid in sorted(out))
raw=buf.getvalue().encode('utf-8')
assert not re.search(rb'[\x00-\x09\x0b-\x1f\x7f]',raw)
rows=list(csv.reader(io.StringIO(raw.decode())))
assert len(rows)==650 and all(len(row)==5 and all(row) for row in rows)
for kind in ('MED2','HW','SLOT','DS'):
    print(kind,Counter(r[2] for r in out.values() if r[0].startswith(kind+'-')))
print('all',Counter(r[2] for r in out.values()),hashlib.sha256(raw).hexdigest()[:16])
dest=OUT/'rid.csv'
if sys.argv[1:]==['--check']:
    assert dest.read_bytes()==raw
else:
    assert len(sys.argv)==1
    dest.write_bytes(raw)
