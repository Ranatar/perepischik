# Машина ленты 26427 (tmfull2e9.txt: s c side ns nc) -> симулятор Лигоцки с доказывателем правил (ext/busy-beaver).
# запуск: ../../ext/bbvenv/bin/python bbsim.py TABLE [опции Quick_Sim ...]
import sys, runpy, os
BB = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../ext/busy-beaver/Code')
sys.path.insert(0, BB)
from Macro import Turing_Machine as TMm
import IO
table = sys.argv[1]
rows = [tuple(map(int, l.split())) for l in open(table)]
states = [150] + sorted({r[0] for r in rows} - {150})          # старт: состояние 150
syms = [0] + sorted(({r[1] for r in rows} | {r[4] for r in rows}) - {0})  # пустой символ 0
quints = [(s, c, nc, TMm.RIGHT if side else TMm.LEFT, ns) for s, c, side, ns, nc in rows]
M = TMm.tm_from_quintuples(quints, states, syms)
print('состояний', len(states), 'символов', len(syms), 'переходов', len(rows), file=sys.stderr)
with open(table + '.names', 'w') as f:
    for i, s in enumerate(states): f.write('state %s %d\n' % (TMm.state_to_str(i), s))
    for i, c in enumerate(syms): f.write('sym %d %d\n' % (i, c))
IO.get_tm = lambda _: M
TMm.machine_ttable_to_str = lambda m: '(таблица 26427 опущена)'
sys.argv = ['Quick_Sim.py'] + sys.argv[2:] + ['dummy']
runpy.run_path(os.path.join(BB, 'Quick_Sim.py'), run_name='__main__')
