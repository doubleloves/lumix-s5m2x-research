"""Run with python3 -B recheck.py. Only derived tables in this topic are written."""
from core import *
import modes, encoder, display, interfaces, resources, targets
for p in [PACK/'05_数据/master_rows.csv',modes.cross,ROOT/'work/hiddenfeat/rcp_table.tsv',ROOT/'analysis/443-data/08c-audio/evidence/crus_write_calls.csv']:get(p)
output()
def validate():
    sub=rows(OUT/'../rid.csv');ts=rows(OUT/'../targets.csv')
    assert list(sub[0])==['rid','test','result','detail','source'] and len({d['rid'] for d in sub})==len(sub)
    assert all(d['rid'] in master and all(d.values()) for d in sub+ts)
    assert all(d['result'] in {'吻合','限定','差异','未决'} for d in sub)
    assert all(d['module'] in ('app','pb1','pb3','rtos') and int(d['offset'],0)%4==0 for d in ts)
    assert len(ts)==257 and len({(d['module'],d['offset']) for d in ts})==177
    checks=[('模式516',516),('行表关联',96),('编码1358',1358),('预算门限',1358),('PB3虚表',289),('样片逐轨',14),('视频逐帧',1530),('显示帧面',960),('AVIO非零',40),('音频名称映射',147),('Codec145',145),('音频写调用',220),('写入203点比对',203),('AIF双分支',36)]
    for file,n in checks:
        rs=rows(OUT/(file+'.csv'));assert len(rs)==n and all(None not in x and None not in x.values() for x in rs)
    m=rows(OUT/'模式516.csv');assert sum(bool(x['rid'])for x in m)==355 and sum(x['fps']=='60'for x in m)==90
    assert len({(x['ct'],x['row']) for x in m})==516 and sum(int(x['f4'])>=12 for x in m)==422
    assert len({d['name'] for d in rows(OUT/'Codec145.csv')})==145
    wc=rows(OUT/'写入203点比对.csv');assert all(d['actual_reg']==d['old_reg'] and d['actual_value']==d['old_value'] for d in wc)
    assert sum(x['result']=='差异'for x in wc)==137
    asserts=[]
    for wf in ('WF09','WF10','WF11'):
        c=Counter(d['result'] for d in sub if master[d['rid']]['workflow']==wf);asserts.append((wf,sum(c.values()),*[c[k] for k in ('吻合','差异','限定','未决')]))
    save('自检.csv','workflow rid_count matched difference limited unresolved',asserts)
    for f in [OUT/'../rid.csv',OUT/'../targets.csv',*OUT.glob('*.csv')]:
        text=f.read_text(encoding='utf8');assert not re.search(r'[\x00-\x08\x0b\x0c\x0e-\x1f\ufffd]|[A-Fa-f0-9]{32}|(?:\d{1,3}\.){3}\d{1,3}|/Users/',text),f
    print('QA PASS',asserts)
validate()
