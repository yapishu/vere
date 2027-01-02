"""Run an offline Groups compile plan on a disposable fake ship copy."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('binary', type=Path)
p.add_argument('pier', type=Path)
p.add_argument('desk', type=Path)
p.add_argument('output', type=Path)
p.add_argument('cpu', type=int)
p.add_argument('revisions', type=int, nargs='+')
p.add_argument('--agents', nargs='+')
p.add_argument('--jam', action='store_true')
p.add_argument('--memos', action='store_true', help='record long temporary memo misses')
p.add_argument('--retain', action='store_true', help='retain current-road temporary memo entries')
args = p.parse_args()
os.umask(0o077)
out = args.output.resolve()
out.mkdir()
agents = args.agents or re.findall(r'%([a-z0-9-]+)', (args.desk / 'desk.bill').read_text()) + ['notes']
assert len(agents) == len(set(agents))
if not args.agents:
    assert len(agents) == 25
shutil.copytree(args.pier, out / 'zod')
with (out / 'plan').open('x') as f:
    for rev in args.revisions:
        for agent in agents:
            print(rev, agent, file=f)
env = dict(os.environ, U3_FORD_DESK='groups', U3_FORD_SAND='4')
env.pop('READS_TEST', None)
env.pop('READS_MEMOS', None)
if args.memos:
    env['READS_MEMOS'] = '1'
env.pop('READS_RETAIN', None)
env.pop('READS_JAM', None)
if args.retain:
    env['READS_RETAIN'] = '1'
if args.jam:
    env['READS_JAM'] = '1'
with (out / 'log').open('xb') as log:
    subprocess.run(['/usr/bin/time', '-v', '-o', 'time', 'taskset', '-c', str(args.cpu),
                    args.binary.resolve(), 'grab', '--loom', '33', '--no-demand', out / 'zod'],
                   cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
lines = [line.split()[1:3] for line in (out / 'log').read_text(errors='replace').splitlines()
         if line.startswith('READS ')]
assert lines == [line.split() for line in (out / 'plan').read_text().splitlines()]
