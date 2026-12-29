"""只改变内存中的解析结果，重放原判据，不改输入文件。"""
import ast
import contextlib
import csv
import io
from pathlib import Path
import runpy

here = Path(__file__).resolve().parent
script = here / 'recalc.py'
log = io.StringIO()
with contextlib.redirect_stdout(log):
    env = runpy.run_path(str(script))
tree = ast.parse(script.read_text(encoding='utf-8'))
predicates = {node.args[0].value: node.args[1] for node in ast.walk(tree)
              if isinstance(node, ast.Call) and isinstance(node.func, ast.Name)
              and node.func.id == 'ck' and isinstance(node.args[0], ast.Constant)}

def require(condition, description):
    if not condition:
        raise SystemExit('FAIL '+description)
    print('PASS '+description)

def negative(name, **changes):
    code = compile(ast.Expression(predicates[name]), str(script), 'eval')
    require(eval(code, env) and not eval(code, dict(env, **changes)), name+' rejects counterexample')

negative('rtos_irq_pool', pool=env['pool'][:7]+tuple(reversed(env['pool'][7:])))
negative('intid_151_entry', e151=env['e151'][:6]+(0,))
negative('mf4_report', assignments=env['assignments'][:2]+[('15','MP4','◇')])
negative('vcl_av_vtable_27', vt=env['vt'][:16]+(0,)+env['vt'][17:])
family = env['family'].copy()
family[-1] = family[-1][:26]+(env['PB3_BASE']+env['six'][5],)
negative('vcl_no_slot64_for_six', family=family)
negative('loader1_pcm_descriptor', descriptor=env['descriptor'][:21]+[('missing','high bits')]+env['descriptor'][22:])
negative('app_irq_installer_skip', skip_ops=env['skip_ops'][:-1])
negative('worklist_snapshot', frozen=env['frozen'].replace('MF4-0043','MF4-0044'))

with (here/'corrections.csv').open(encoding='utf-8-sig',newline='') as f:
    reader = csv.DictReader(f)
    data = list(reader)
    require(reader.fieldnames == ['rid','test','result','detail','source'], 'corrections header')
    require(len(data)==len({r['rid'] for r in data})==15 and all(
        len(r)==5 and all(v and v.strip() for v in r.values()) and r['rid'] in env['rids']
        and r['result'] in {'吻合','限定','差异','未决'} for r in data), 'corrections records')

# Check the expected installation location without writing the formal package.
replay = io.StringIO()
with contextlib.redirect_stdout(replay):
    exec(compile(tree,str(script),'exec'),{'__file__':str(env['TOPIC']/'recalc.py')})
require(log.getvalue()==replay.getvalue(), 'identical output for topic path and staging path')
