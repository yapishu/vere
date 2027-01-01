"""Stage four source revisions and three controls on an inactive Groups desk."""

from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root / "tests/squash"))
import groups  # noqa: E402

bin, pier, repo, deps, out = (Path(a).resolve() for a in sys.argv[1:])
out.mkdir()
revs = [
    "72ebb51068d6^1",
    "72ebb51068d6",
    "a170c018e8b7",
    "0c5ac2c640d8",
    "50b6230d8b32",
]
for rev in revs:
    dest = out / rev
    dest.mkdir()
    subprocess.run(["rsync", "-aL", str(deps) + "/", dest], check=True)
    with subprocess.Popen(
        ["git", "-C", repo, "archive", rev, "desk"], stdout=subprocess.PIPE
    ) as ar:
        subprocess.run(
            ["tar", "-x", "--strip-components=1", "-C", dest],
            stdin=ar.stdout,
            check=True,
        )
        if ar.wait():
            raise RuntimeError(rev)


def history(mount, click, query):
    for n, rev in enumerate(revs + ["shift", "body", "docket"], start=2):
        target = mount / "lib/search.hoon"
        if rev == "shift":
            target.write_bytes(b"::\n" + target.read_bytes())
        elif rev == "body":
            src = target.read_bytes()
            assert src.count(b"u.pos 64))") == 1
            target.write_bytes(src.replace(b"u.pos 64))", b"u.pos 63))"))
        elif rev == "docket":
            data = subprocess.check_output(
                ["git", "-C", repo, "show", "808ab970f9c1:desk/desk.docket-0"]
            )
            assert data != (mount / "desk.docket-0").read_bytes()
            (mount / "desk.docket-0").write_bytes(data)
        else:
            subprocess.run(
                ["rsync", "-a", "--delete", "--checksum", str(out / rev) + "/", mount],
                check=True,
            )
        if click(groups.COMMIT) != "[0 %avow 0 %noun %desk-committed]":
            raise ValueError("commit")
        num = query(
            "ud:.^(cass:clay %cw /(scot %p our.bowl)/groups/(scot %da now.bowl))"
        )
        print(rev, num, flush=True)
        if num != f"[0 %avow 0 %noun {n}]":
            raise ValueError("unexpected Clay revision")
    return dict(staged=True)


sys.argv[1:] = [
    str(bin),
    str(pier),
    str(out / revs[0]),
    str(out / "history"),
    "4",
    "stage",
]
groups.main(history)
