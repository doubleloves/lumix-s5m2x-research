"""Offline AVIO evidence checks. No archive extraction to disk."""
import csv, gzip, io, re, sys, tarfile
from pathlib import Path

out = Path(__file__).resolve().parent / 'rid.csv'
emu = Path('work/emu-unified')
linux = Path('work/oss/panasonic/linux-4.19.124/drivers')
report = next(Path('analysis').glob('524-模拟器音频与麦克风*.md'))
text = report.read_text()
targets = set(range(0x1014, 0x8000, 0x1000))
trace = re.compile(rb'S5M2-AUDIO (RD|WR) off=0x([\da-f]+) size=(\d+) val=0x([\da-f]+)', re.I)
def check(data):
    for op, off, size, value in trace.findall(data):
        start = int(off, 16)
        assert not any(start < x+4 and start+int(size) > x for x in targets), (op, off, value)
    assert not re.search(rb's5m2-audio: reg 0x0*[1-7]014\b|\b(?:0x)?0*e20[1-7]014\b', data, re.I)

roots = [Path('logs'), Path('work/s5m2xval'), Path('work/qemu_sd_source_logs'),
         *[p for p in Path('work').glob('emu*') if p.is_dir() and p.name!='emu-s1m2e']]
n = 0
for root in roots:
    for p in root.rglob('*'):
        if p.is_symlink() or not p.is_file() or p.suffix not in {'.log','.txt','.err','.out','.uart','.trace','.jsonl','.gz'}:
            continue
        data = p.read_bytes()
        check(gzip.decompress(data) if p.suffix=='.gz' else data)
        n += 1
blocks = []
for archive in ('inventory.tgz','inventory-src.tgz','unified-src.tgz'):
    with tarfile.open(emu/archive) as t:
        for item in t:
            if not item.isfile(): continue
            assert not item.name.endswith(('avio-boot-trace-aud5.log','avio-fw-boot-writes.txt'))
            if not item.name.endswith(('.log','.txt','.trace','audio-s5m2.c','arm/s5m2.c','.diff','.patch')): continue
            data = t.extractfile(item).read()
            check(data)
            if item.name.endswith(('audio-s5m2.c','arm/s5m2.c')):
                blocks.append(data[data.index(b'static uint64_t s5m2_audio_read'):data.index(b'static void s5m2_create_audio')])
assert len(blocks)==2 and blocks[0]==blocks[1] and len(blocks[0])==3310
for s in (b'memcpy(&v, a->data + off, size)', b'memcpy(a->data + off, &value, size)', b'memset(a->data, 0', b'a->summaries < 12', b'if (v)'):
    assert s in blocks[0]
tr = trace.findall(text.encode())
assert len(tr)==16 and sum(a==b'RD' for a,*_ in tr)==9
check(text.encode())
assert '0x010/0x014/0x018' in text and '+180 写 / +327 读' in text
lines = [s for s in text.split('## 12.3 ')[1].split('**结论')[0].splitlines() if s.startswith('| `0x')]
assert len(lines)==13
counts = []
for line in lines:
    _, addr, count, *_ = line.split('|')
    offsets = [int(x,16) for x in re.findall('0x[0-9a-fA-F]+',addr)]
    assert not targets.intersection(offsets)
    if '读' not in addr:
        counts.append(len(offsets)*max(map(int,re.findall('[0-9]+',count))))
assert sum(counts)==138
clk = (linux/'clk/clk-milbeaut.c').read_text()
rates = set(map(int,re.findall(r'\d+',clk.split('m20v_pll7rate[] = {')[1].split('}')[0])))
assert 'M20V_PLL07DIV4, M20V_PLL07, -1, 4, 1' in clk
matches = {(hz,k,m,o) for hz in rates for k in (1,4) for m in [0,*range(1,32,2)] for o in (0,1) if hz==9216000*k*(m+1)*(1+o)}
assert matches=={(147456000,1,15,0),(147456000,1,7,1),(147456000,4,3,0),(147456000,4,1,1)}
cs = (linux/'mfd/cs47l90-tables.c').read_text()
assert 'case MADERA_CLOCK_32K_1:' in cs.split('cs47l90_16bit_readable_register')[1].split('cs47l90_16bit_volatile_register')[0]
assert 'MADERA_CLOCK_32K_1' not in cs.split('cs47l90_16bit_volatile_register')[1]
assert cs.count('.reg_defaults = cs47l90_reg_default')==2 and 'REGCACHE_RBTREE' in cs
reg = (linux/'base/regmap/regmap.c').read_text().split('static int _regmap_read(')[1]
assert reg.index('regcache_read(map, reg, val)') < reg.index('return 0;') < reg.index('map->reg_read(context, reg, val)')
rows = [
('CODEC-0216','32k 读值能否独立识别物理源','未决','CS47L90 的 16 位映射将 0x100 列为可读且非 volatile，两套映射均带默认表和 RBTREE 缓存。常规 regmap 读取命中缓存会在总线读取前返回，不能据此为源码 2 命名。','work/oss/panasonic/linux-4.19.124/drivers/mfd/cs47l90-tables.c:1507,2521–2568,2617–2639 + drivers/base/regmap/regmap.c:2441–2453'),
('CPLL-0025','模型读回是否能识别 MCLK1 的来源','未决','两份归档的读写、复位及摘要代码 3310 字节一致。七路 AUCC 均在 FIFO 窗外，复位值为零，读回来自模型保存的写请求，无引脚来源观测。','work/emu-unified/inventory-src.tgz!inventory/src-tree/audio-s5m2.c:3192–3295 + unified-src.tgz!./hw/arm/s5m2.c:3676–3780'),
('CPLL-0027','PLL7 直供与四分频两种假设的码对','未决','假定目标 9.216 MHz，PLL7 四档仅 147.456 MHz 同时容许两种路径。直供时 DIVMCK/DIVMCKO 原码为 15/0 或 7/1，经 PLL7÷4 时为 3/0 或 1/1。未证 netauclk 接入 AVIO 或活动档。','work/oss/panasonic/linux-4.19.124/drivers/clk/clk-milbeaut.c:544–546,587,777–778 + work/close443_1216/audio/README.md §专题 50 更正'),
('CPLL-0030','启动与录制摘要是否包含可归属的 AUCC 值','未决',f'启动汇总列通道 +0x014 写，未逐地址配值。录制摘要无七路 AUCC 行，所列写次数上限 {sum(counts)}/180，至少 {180-sum(counts)} 次未列明。16 条完整自测记录均未覆盖 AUCC，不能判零或排除重写。',f'{report}:219–241,418,679,684–700 + work/emu-unified/inventory.tgz')]
buf = io.StringIO()
w = csv.writer(buf,lineterminator='\n')
w.writerow(['rid','test','result','detail','source'])
w.writerows(rows)
if sys.argv[1:]==['--write']: out.write_bytes(buf.getvalue().encode())
assert out.read_bytes()==buf.getvalue().encode()
print('PASS',len(rows),'RID',n,'local files, 3 archives, WR ceiling',sum(counts))
