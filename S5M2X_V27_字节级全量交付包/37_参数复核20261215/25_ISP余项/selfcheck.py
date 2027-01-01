"""独立自检：25_ISP余项 交付物与主表/未覆盖清单一致性。只读本地文件。"""
from pathlib import Path
import csv, re, sys
from collections import Counter, defaultdict

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
MASTER = ROOT / 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
ALLOWED = {'吻合', '差异', '限定', '未决'}

def rd(p):
    with open(p, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f)), (f.seek(0) or next(csv.reader(f)))

master_rows, mh = rd(MASTER)
master = {r['rid']: r for r in master_rows if r.get('workflow') == 'WF06'}
covered = set()
for p in sorted(OUT.parent.glob('*/rid.csv')):
    if p.parent == OUT:
        continue
    rows, _ = rd(p)
    covered.update(r['rid'].strip() for r in rows if r.get('rid'))
fresh = [r for r in master if r not in covered]
frozen_rows, fh = rd(OUT / 'uncovered_wf06.csv')
frozen = [r['rid'] for r in frozen_rows]
rid_rows, rh = rd(OUT / 'rid.csv')
tgt_rows, th = rd(OUT / 'targets.csv')

fail = []
def check(name, cond, detail=''):
    print(('PASS' if cond else 'FAIL'), name, detail)
    if not cond:
        fail.append(name)

check('uncovered_wf06.csv 字段', fh == ['rid', 'source_topic', 'stage', 'file_offset', 'register', 'meaning', 'confidence'], str(fh))
check('冻结清单 981 条且全部是 WF06 主表 RID', len(frozen) == 981 and set(frozen) <= set(master), f'n={len(frozen)}')
check('冻结清单与当前其它目录未覆盖集合一致', set(frozen) == set(fresh), f'fresh={len(fresh)} frozen={len(frozen)}')
check('冻结清单无重复', len(frozen) == len(set(frozen)))
check('rid.csv 五列', rh == ['rid', 'test', 'result', 'detail', 'source'], str(rh))
check('rid.csv 覆盖全部冻结 RID', [r['rid'] for r in rid_rows] == frozen, f'rows={len(rid_rows)}')
check('rid.csv RID 唯一', len({r['rid'] for r in rid_rows}) == len(rid_rows))
check('rid.csv 无空字段', all(all((r[k] or '').strip() for k in ('rid', 'test', 'result', 'detail', 'source')) for r in rid_rows))
check('result 取值合法', all(r['result'] in ALLOWED for r in rid_rows), str(Counter(r['result'] for r in rid_rows)))
check('detail 长度与编码', all(20 <= len(r['detail']) <= 700 for r in rid_rows))
check('targets.csv 四列', th == ['rid', 'module', 'offset', 'topic'], str(th))
byrid = {r['rid']: r for r in rid_rows}
check('targets 全部指向本目录 RID', all(t['rid'] in byrid for t in tgt_rows), f'targets={len(tgt_rows)}')
check('targets 覆盖全部 RID', set(frozen) <= {t['rid'] for t in tgt_rows}, f'covered={len({t["rid"] for t in tgt_rows})}')
check('targets 偏移为十六进制', all(re.fullmatch(r'0x[0-9A-Fa-f]+', t['offset']) for t in tgt_rows))
check('targets 模块名受控', {t['module'] for t in tgt_rows} <= {'app', 'rtos', 'eep', 'realread', 'postboot', 'misc'}, str(sorted({t['module'] for t in tgt_rows})))

# source 中给出的仓库路径应存在（按 | 分片，剥 @... 与范围）
missing = []
for r in rid_rows:
    for seg in re.split(r'\s*\|\s*', r['source']):
        seg = seg.split('@')[0].strip()
        if not seg or ' ' in seg or '+' in seg or not re.match(r'^(analysis|work)/', seg):
            continue
        # 省略写法（cb_00..39.bin 等）只做前缀目录检查
        p = ROOT / seg
        if not p.exists():
            base = ROOT / Path(seg).parent
            if not base.exists():
                missing.append((r['rid'], seg))
check('source 引用路径存在（或父目录存在）', not missing, f'missing={len(missing)} {missing[:5]}')

# 安全扫描：无密钥/公网 IP/凭据/私有仓名（仅本目录输出）
pat = re.compile(r'(KEY_|BEGIN [A-Z ]*PRIVATE KEY|(?:[0-9a-fA-F]{2}:){15,}|(?<!\d)(?:\d{1,3}\.){3}\d{1,3}(?!\d)|\b(?:ghp_|sk-|token=|password=))')
leaks = []
for name in ('rid.csv', 'targets.csv', 'uncovered_wf06.csv', 'README.md'):
    p = OUT / name
    if p.exists():
        txt = p.read_text(encoding='utf-8', errors='ignore')
        for m in pat.finditer(txt):
            s = m.group(0)
            if re.fullmatch(r'(?:\d{1,3}\.){3}\d{1,3}', s):
                a, b, c, d = map(int, s.split('.'))
                if a in (10, 127) or (a == 192 and b == 168) or (a == 172 and 16 <= b <= 31) or a == 0:
                    continue
            leaks.append((name, s))
check('本目录输出无密钥/公网IP/凭据样式', not leaks, str(leaks[:5]))

# 关键差异与更正必须落盘
text = '\n'.join(','.join(r.values()) for r in rid_rows)
for rid, word in [('GM-0057', '0x80000'), ('WGT-0018', 'CCYC'), ('NC2-0019', '0x17D40'),
                  ('NC2-0025', 'mode2'), ('NCONV-0031', '0x804CD0'), ('B2RTOS-0008', '1692C000')]:
    check(f'关键更正存在 {rid}', byrid.get(rid, {}).get('result') in ('差异', '限定') and word in text)
check('差异行计数', sum(1 for r in rid_rows if r['result'] == '差异') == 5,
      str([r['rid'] for r in rid_rows if r['result'] == '差异']))
print('\nSUMMARY:', len(rid_rows), 'RID;', Counter(r['result'] for r in rid_rows), ';', len(tgt_rows), 'targets')
print('SELF-CHECK', 'PASS' if not fail else 'FAIL: ' + ','.join(fail))
sys.exit(0 if not fail else 1)
