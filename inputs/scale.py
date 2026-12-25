"""Run at the SCALE-Sim checkout root."""
import sys
import tempfile
import types
from pathlib import Path

sys.path.insert(0, '.')
try:
    import tqdm
except ImportError:
    class Quiet:
        def __init__(self, items=(), **kwargs): self.items = items
        def __iter__(self): return iter(self.items)
        def update(self, *args): pass
        def close(self): pass
    sys.modules['tqdm'] = types.SimpleNamespace(tqdm=Quiet)
from scalesim.scale_sim import scalesim

def run(batch, rows=1, bypass=False, sparse=False):
    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        config = 'configs/tpuv4.cfg'
        column = 'batch'
        if sparse:
            column = 'Sparsity'
            config = d/'sparse.cfg'
            text = Path('configs/sparsity.cfg').read_text()
            assert 'OptimizedMapping : true' in text
            config.write_text(text.replace('OptimizedMapping : true', 'OptimizedMapping : false'))
        lines = [f'test{i},512,128,256,{batch},' for i in range(rows)]
        (d/'layer.csv').write_text(f'Layer,M,N,K,{column},\n' + '\n'.join(lines) + '\n')
        sim = scalesim(save_disk_space=True, verbose=False, config=str(config),
                      topology=str(d/'layer.csv'), input_type_gemm=True, bypass_compute=bypass)
        sim.run_scale(top_path=td)
        print(column, batch, 'rows', rows, 'bypass', bypass)
        for path in sorted(d.glob('*/*REPORT.csv')):
            if path.name in ('COMPUTE_REPORT.csv', 'TIME_REPORT.csv'):
                print(path.read_text().strip())
        if not bypass:
            print('total cycles', sim.get_total_cycles())

run(1)
run(4)
run(1, rows=4)
run(4, bypass=True)
run('1:4', sparse=True)
