"""Make independent single-line edits on an inactive fake Groups desk."""
import argparse
from pathlib import Path
import subprocess
import sys

# Each revision differs from revision 2 in just the named file.
EDITS = [
    None,
    ('lib/search.hoon', 'u.pos 64))', 'u.pos 63))'),
    ('app/groups.hoon', 'channel preview request failed', 'channel preview request denied'),
    ('lib/search.hoon', '::  search: tokenizer', '::\n::  search: tokenizer'),
    ('desk.docket-0', 'version+[12 7 0]', 'version+[12 7 1]'),
    ('sur/groups.hoon', '++  okay  `epic:e`4', '++  okay  `epic:e`5'),
]


# Keep every other file pinned and replay the role fix in its forward direction.
ROLE_FIX = [('app/groups.hoon', '[role-id (~(gut by roles.group) role-id *role:g)]',
             '[role-id *role:g]'), None]


def arguments():
    cli = argparse.ArgumentParser()
    cli.add_argument('binary')
    cli.add_argument('seed')
    cli.add_argument('work', type=Path)
    cli.add_argument('output', type=Path)
    cli.add_argument('cpu')
    cli.add_argument('--role', action='store_true', help='replay the Groups role fix')
    args = cli.parse_args()
    args.work = args.work.resolve()
    args.output = args.output.resolve()
    args.edits = ROLE_FIX if args.role else EDITS
    return args


def apply_edit(desk, edit):
    if edit:
        path, src, dst = edit
        file = desk / path
        original = file.read_text()
        if original.count(src) != 1:
            raise ValueError(f'expected a unique edit in {path}')
        file.write_text(original.replace(src, dst))


def stage(mount, click, query):
    for n, edit in enumerate(args.edits, start=2):
        subprocess.run(['rsync', '-a', '--checksum', '--delete',
                        str(desk) + '/', mount], check=True)
        apply_edit(mount, edit)
        if click(groups.COMMIT) != '[0 %avow 0 %noun %desk-committed]':
            raise ValueError('commit')
        actual = query('ud:.^(cass:clay %cw /(scot %p our.bowl)/groups/(scot %da now.bowl))')
        if actual != f'[0 %avow 0 %noun {n}]':
            raise ValueError(f'unexpected revision {actual}')
        print(n, edit[0] if edit else 'base', flush=True)
    return dict(revisions=len(args.edits))


if __name__ == '__main__':
    args = arguments()
    sys.path.insert(0, str(args.work / 'tests/squash'))
    import groups

    desk = args.work / 'bundle/groups'
    sys.argv[1:] = [args.binary, args.seed, str(desk), str(args.output), args.cpu,
                    'stage', '--sand', '4']
    groups.main(stage)
