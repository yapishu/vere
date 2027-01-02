"""Run the supplied packer and compare every retained state. Trusted data only."""
import argparse
import csv
import os
from pathlib import Path
import re
import struct
import subprocess
import time


def timed(cmd, dest):
    stats = dest / (cmd[4] + '.time')
    start = time.monotonic()
    result = subprocess.check_output(['/usr/bin/time', '-f', '%U %S %M', '-o', stats,
                                      *cmd], text=True)
    wall = time.monotonic() - start
    user, system, rss = stats.read_text().split()
    stats.unlink()
    print(result.strip(), flush=True)
    return result, wall, float(user) + float(system), int(rss)


def verify_table(data, index, expected):
    entries = index.read_bytes()
    if len(entries) != 8 * expected:
        raise ValueError('wrong root count')
    last = 0
    for root, top in struct.iter_unpack('<II', entries):
        if not last <= top <= 2**31 or (root >= 2**31 and root - 2**31 >= top):
            raise ValueError('invalid root or version boundary')
        last = top
    if last * 4 != data.stat().st_size:
        raise ValueError('wrong data extent')
    return 4 * last


def run():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('binary', type=Path)
    p.add_argument('data', type=Path)
    p.add_argument('index', type=Path)
    p.add_argument('out', type=Path)
    p.add_argument('--cpu', type=int, required=True)
    p.add_argument('--events', type=int, default=260118)
    args = p.parse_args()
    os.umask(0o077)
    args.out.mkdir()
    total = verify_table(args.data, args.index, args.events + 1)
    with (args.out / 'runs.csv').open('x') as stream:
        report = csv.writer(stream, lineterminator='\n')
        report.writerow(['round', 'keep', 'input_bytes', 'output_bytes', 'records',
                         'wall_s', 'cpu_s', 'peak_kib', 'checker_kib'])
        for trial in range(1, 4):
            for keep in ([18000, 1] if trial % 2 else [1, 18000]):
                dest = args.out / f'{trial}-{keep}'
                dest.mkdir()
                data = dest / 'nouns'
                index = dest / 'roots'
                for f in (args.data, args.index):
                    with f.open('rb') as src:
                        os.fsync(src.fileno())
                        os.posix_fadvise(src.fileno(), 0, 0, os.POSIX_FADV_DONTNEED)
                cmd = ['taskset', '-c', str(args.cpu), args.binary.resolve(), 'pack',
                       args.data, args.index, str(keep), data, index]
                _, wall, cpu, peak = timed(cmd, dest)
                size = verify_table(data, index, keep)
                cmd[4] = 'check'
                checked, _, _, checker = timed(cmd, dest)
                m = re.search(r'checked: (\d+) versions, (\d+) records identical', checked)
                if not m or int(m[1]) != keep:
                    raise ValueError('missing verification')
                report.writerow([trial, keep, total, size, int(m[2]), f'{wall:.6f}',
                                 f'{cpu:.2f}', peak, checker])
                stream.flush()
                data.unlink()
                index.unlink()
                dest.rmdir()


if __name__ == '__main__':
    run()
