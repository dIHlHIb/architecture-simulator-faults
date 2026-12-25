"""Run from the root of Ramulator 2."""
import sys
sys.path.insert(0, 'python')
from ramulator.dram import DDR3, DDR4

for standard, org, setting in [(DDR4, 'DDR4_8Gb_x8', 'DDR4_3200AA'),
                                (DDR3, 'DDR3_4Gb_x8', 'DDR3_2133M')]:
    cfg = standard(org_preset=org, timing_preset=setting, rank=2).to_config()
    t = dict(zip(standard.timing_params, cfg['timing']))
    rd, wr = map(standard.commands.index, ['RD', 'WR'])
    rules = [rule for rule in cfg['timing_constraints']
             if rd in rule[1] and wr in rule[2]]
    print(setting, 'RD to WR rules', rules)
    gap = max(r[3] for r in rules if len(r) == 6 and r[5])
    read = set(range(t['nCL'], t['nCL'] + t['nBL']))
    write = set(range(gap+t['nCWL'], gap+t['nCWL']+t['nBL']))
    print('gap', gap, 'read', sorted(read), 'write', sorted(write),
          'collision', sorted(read & write))
