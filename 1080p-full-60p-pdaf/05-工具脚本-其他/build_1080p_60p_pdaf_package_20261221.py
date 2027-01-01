#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""把 1080p 60p PDAF 相关资料汇总到 github repo 的 1080p-full-60p-pdaf/ 目录。"""
import hashlib, os, shutil, re
from pathlib import Path

ROOT = Path('<workdir>')
R11 = ROOT / 'work/round11'
REPO = ROOT / 'github_repo/lumix-s5m2x-research'
PKG = REPO / '1080p-full-60p-pdaf'

GUIDE = 'FULL_1080P60_TRUE_PDAF_GUIDE_20261221.md'
SUCCESS = '01-成功路径与工具-20261221'
OFFLINE = '02-离线分析-offline-20261219-21'
REPORTS = '03-阶段报告与总纲-20261219-21'
DATA = '04-实验数据与日志-20261219-21'
TOOLS = '05-工具脚本-其他'
HIST = '06-历史文档-60pPDAF-20261209-15'
DUP = '07-af-research-重复文件'

SAN = [
    ('<workdir>', '<workdir>'),
    ('<user>', '<user>'),
    ('<build-user>', '<build-user>'),
    ('外部同机型研究', '外部同机型研究'),
    ('外部同机型研究', '外部同机型研究'),
]

SUCCESS_FILES = [
    'SUCCESS_PATH_V2_1_20261221.md', 'HANDOVER_20261221_0007.md',
    'sdm10a_full60p_20261221.py', 'v2_1_fixed_apply_20261221.py',
    'v2_apply_20261221.py', 'emu_s5m2x_drive.py',
    'offline_emulator_s5m2x_notes_20261221.md',
]


def sanitize_text(p: Path):
    try:
        t = p.read_text(encoding='utf-8')
    except Exception:
        return
    o = t
    for a, b in SAN:
        t = t.replace(a, b)
    if t != o:
        p.write_text(t, encoding='utf-8')


def main():
    if PKG.exists():
        shutil.rmtree(PKG)
    for d in (PKG, PKG / SUCCESS, PKG / OFFLINE, PKG / REPORTS, PKG / DATA,
              PKG / TOOLS, PKG / HIST, PKG / DUP):
        d.mkdir(parents=True, exist_ok=True)

    # ---------- 0. 置顶指南（修掉本地 file:// 链接）----------
    g = (R11 / GUIDE).read_text(encoding='utf-8')
    g = g.replace('file://<workdir>/work/round11/' + 'sdm10a_full60p_20261221.py',
                  SUCCESS + '/sdm10a_full60p_20261221.py')
    g = g.replace('work/round11/sdm10a_full60p_20261221.py',
                  SUCCESS + '/sdm10a_full60p_20261221.py')
    (PKG / GUIDE).write_text(g, encoding='utf-8')

    # ---------- 1. 成功路径与工具 ----------
    for f in SUCCESS_FILES:
        shutil.copy2(R11 / f, PKG / SUCCESS / f)

    # ---------- 2/3/4/5. round11 其余（按类型）----------
    all_round11 = [p for p in sorted(R11.iterdir()) if p.is_file()]
    for p in all_round11:
        n = p.name
        if n == GUIDE or n in SUCCESS_FILES or n.startswith('.'):
            continue
        if n.startswith('offline_') and n.endswith('.md'):
            shutil.copy2(p, PKG / OFFLINE / n)
        elif n.endswith('.md'):
            shutil.copy2(p, PKG / REPORTS / n)
        elif n.endswith(('.txt', '.json', '.log', '.raw')):
            shutil.copy2(p, PKG / DATA / n)
        elif n.endswith('.py'):
            shutil.copy2(p, PKG / TOOLS / n)
        else:
            shutil.copy2(p, PKG / DATA / n)
    # 两个小目录
    for sd in ('v95nx_corrected', 'zero_holes'):
        if (R11 / sd).is_dir():
            shutil.copytree(R11 / sd, PKG / DATA / sd)

    # ---------- 6. 旧 60pPDAF docs（历史批次）----------
    docs = REPO / 'docs'
    hist = sorted([p for p in docs.iterdir() if p.is_file() and
                   re.search(r'60p|1080', p.name, re.I)])
    for p in hist:
        shutil.copy2(p, PKG / HIST / p.name)

    # ---------- 7. af-research 重复文件 ----------
    af = REPO / 'af-research'
    allfiles = []
    for r, _, fs in os.walk(REPO):
        if '/.git' in r:
            continue
        for f in fs:
            allfiles.append(Path(r) / f)

    def md5(p):
        try:
            return hashlib.md5(p.read_bytes()).hexdigest()
        except Exception:
            return None

    by = {}
    for p in allfiles:
        if p == PKG or str(p).startswith(str(PKG) + os.sep):
            continue
        h = md5(p)
        if h:
            by.setdefault(h, []).append(p)

    dupgroups = []
    for h, ps in by.items():
        aps = [q for q in ps if str(q).startswith(str(af) + os.sep)]
        if aps and len(ps) > 1:
            dupgroups.append((h, sorted(str(q.relative_to(REPO)) for q in ps)))
    dupgroups.sort(key=lambda x: x[1][0])

    manifest = ['# af-research 重复文件（单独抽出）', '',
                '> 自动对全仓库按 MD5 找出的、**与 `af-research/` 有内容重复**的文件组。',
                '> 这些文件未在 `1080p-full-60p-pdaf/` 其它目录中重复收录，这里各自放一份代表 + 全位置清单。', '',
                f'共 **{len(dupgroups)} 组**；代表文件已复制到本目录。', '',
                '| # | MD5 | 文件大小 | 各位置（仓库相对路径）|', '|---:|---|---:|---|']
    for i, (h, ps) in enumerate(dupgroups, 1):
        rep = Path(ps[0])
        sz = (REPO / rep).stat().st_size if (REPO / rep).exists() else 0
        dst = PKG / DUP / f'{i:02d}_{rep.name}'
        shutil.copy2(REPO / rep, dst)
        manifest.append('| %d | `%s` | %d | %s |' % (i, h[:16], sz, '<br>'.join('`%s`' % x for x in ps)))
    manifest += ['', '说明：', '- 上表「各位置」含 `af-research/` 内部重复与跨目录（docs/、visual/）重复两种。',
                 '- 想看原文请回各自原路径；本目录只是“重复文件单独抽出来”的存档。', '']
    (PKG / DUP / 'MANIFEST.md').write_text('\n'.join(manifest) + '\n', encoding='utf-8')

    # ---------- 8. 脱敏 ----------
    for p in PKG.rglob('*'):
        if p.is_file() and p.suffix.lower() in ('.md', '.py', '.json', '.txt', '.log'):
            sanitize_text(p)

    # ---------- 9. 统计 ----------
    total = 0
    nmd = 0
    for p in PKG.rglob('*'):
        if p.is_file():
            total += p.stat().st_size
            if p.suffix == '.md':
                nmd += 1
    print('files', sum(1 for p in PKG.rglob('*') if p.is_file()), 'md', nmd, 'size MB %.1f' % (total / 1e6))
    for d in sorted([x for x in PKG.iterdir() if x.is_dir()]):
        n = sum(1 for p in d.rglob('*') if p.is_file())
        print('  %-40s %5d files' % (d.name, n))
    print('hist docs', len(hist), 'dup groups', len(dupgroups))


if __name__ == '__main__':
    main()
