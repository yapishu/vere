"""Install Groups on a fake zod and commit each one-line change independently."""
import json
from pathlib import Path
import shutil
import subprocess
import sys

from stage import apply_edit, arguments

args = arguments()
out = args.output
out.mkdir()
desk = args.work / 'bundle/groups'
driver = args.work / 'tests/squash/groups.py'
for rev, edit in enumerate(args.edits, 2):
    src = desk
    if edit:
        src = out / f'desk-{rev}'
        shutil.copytree(desk, src)
        apply_edit(src, edit)
    source = out / 'r2/zod' if rev > 2 else Path(args.seed)
    mode = 'update' if rev > 2 else 'install'
    raw = subprocess.check_output([sys.executable, '-B', driver, args.binary, source, src,
                                   out / f'r{rev}', args.cpu, mode, '--sand', '4'])
    row = dict(json.loads(raw), rev=rev)
    print(json.dumps(row), flush=True)
