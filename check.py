"""Print observations from trusted local source trees. No downloads or source edits."""
import argparse
import os
from pathlib import Path
import platform
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

INPUTS = Path(__file__).resolve().parent / 'inputs'
TESTS = {
    '01 02': ('MQSim', 'flash.cc'),
    '03 04': ('DRAMPower', 'hbm.cc'),
    '05': ('ramulator2', 'ranks.py'),
    '06': ('ChampSim', 'swap.cc'),
    '07': ('gem5', 'bwhist.cc'),
    '08': ('zsim', 'tree.cc'),
    '09': ('scarab', 'ways.c'),
    '10': ('llm-analysis', 'experts.py'),
    '11': ('GenZ-LLM-Analyzer', 'genz.py'),
    '12': ('LLM-Viewer', 'viewer.py'),
    '13 14': ('SCALE-Sim', 'scale.py'),
}


def expand(template, root):
    """Replace each marker with a complete definition from the user's checkout."""
    for line in template.read_text().splitlines(keepends=True):
        if not line.startswith('// @'):
            yield line
            continue
        filename, start, stop = line[4:].strip().split('|')
        data = (root / filename).read_text()
        matches = list(re.finditer(start, data, re.M))
        if len(matches) != 1:
            raise ValueError(f'Expected one definition in {filename} matching {start}')
        match = matches[0]
        end = re.search(stop, data[match.end():], re.M)
        if end is None:
            raise ValueError('Missing end marker for ' + start)
        yield data[match.start():match.end() + end.end()] + '\n'


def build(src, exe, include):
    c = src.suffix == '.c'
    flags = ['-std=c11' if c else '-std=c++17', *['-I' + str(p) for p in include]]
    if sys.platform == 'darwin':
        # Use the Apple toolchain in two separate stages.
        obj = src.with_suffix('.o')
        compiler = 'clang' if c else 'clang++'
        subprocess.run([compiler, '-fintegrated-cc1', *flags, '-c', src, '-o', obj], check=True)
        sdk = subprocess.check_output(['xcrun', '--show-sdk-path'], text=True).strip()
        subprocess.run(['ld', '-arch', platform.machine(), '-syslibroot', sdk,
                        '-o', exe, obj, '-lc++', '-lSystem'], check=True)
    else:
        subprocess.run(['cc' if c else 'c++', *flags, src, '-o', exe], check=True)


def run(root, filename):
    if not root.is_dir():
        raise FileNotFoundError(root)
    template = INPUTS / filename
    if template.suffix == '.py':
        subprocess.run([sys.executable, '-B', template], cwd=root, check=True)
        return
    with TemporaryDirectory() as tmp:
        src, exe = Path(tmp) / filename, Path(tmp) / 'probe'
        src.write_text(''.join(expand(template, root)))
        include = []
        if filename == 'flash.cc':
            include = [root / 'src']
        if filename == 'hbm.cc':
            parent = root.parent
            include = [root / 'src/DRAMPower', parent / 'DRAMUtils/include',
                       parent / 'json/single_include', parent / 'json/include', parent / 'json']
        build(src, exe, include)
        subprocess.run([exe], cwd=root if filename == 'hbm.cc' else tmp, check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('test', choices=['all', *' '.join(TESTS).split()])
    parser.add_argument('path', type=Path, help='checkout, or parent of checkouts for all')
    args = parser.parse_args()
    for variable in ('OMP_NUM_THREADS', 'OPENBLAS_NUM_THREADS', 'VECLIB_MAXIMUM_THREADS', 'NUMEXPR_NUM_THREADS'):
        os.environ[variable] = '1'
    for ids, (project, name) in TESTS.items():
        if args.test == 'all' or args.test in ids.split():
            print(f'\n{ids}  {project}', flush=True)
            run(args.path.absolute() / project if args.test == 'all' else args.path.absolute(), name)
