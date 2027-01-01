"""Compare complete compiler products and failure tangs under three +nest variants."""

from pathlib import Path
import json
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "squash"))
from prepare import literal  # noqa: E402
from compare import evaluate  # noqa: E402


def compile_samples(binary, kernel):
    # Replace the exported +ride gate with a harness in its own subject.
    cases = [
        ("%foo %bar", "%bar %foo %qux"),
        ("%foo %bar", "%bar %qux"),
        ("%foo %bar %baz", "%qux %zap"),
        ("%a %b %c", "%d %e"),
    ]
    calls = []
    for source, goal in cases:
        test = f"!:\n|=  a=?({source})\n^-  ?({goal})\na\n".encode()
        for prefix in (b"", b"::\n"):
            calls.append(f"(run {literal(prefix + test)})")
    body = (
        """=/  run
  |=  txt=@
  (mule |.((~(mint ut %noun) %noun (rain /sample txt))))
:~  """
        + "\n    ".join(calls)
        + "\n=="
    )
    assert kernel.startswith(b"::") and b"=<  ride\n" in kernel
    text = kernel.replace(
        b"=<  ride\n", b"=<  " + body.replace("\n", "\n    ").encode() + b"\n", 1
    )
    jam = evaluate(binary, f"q:(slap [%noun 0] (ream {literal(text)}))\n")
    return bytes.fromhex(jam.decode().replace("\\x", ""))


def inspect(binary, baseline, candidate):
    # Compare nouns inside Vere, then render only the error messages for review.
    cmd = f"""=/  a=(list (each * tang))  ;;((list (each * tang)) (cue {literal(baseline)}))
=/  b=(list (each * tang))  ;;((list (each * tang)) (cue {literal(candidate)}))
?>  =(8 (lent a))
?>  =(8 (lent b))
|-  ^-  (list [same=? ok=? text=(list @t)])
?~  a  ~
?~  b  !!
=/  text=(list @t)
  ?:  ?=([%& *] i.b)  ~
  %+  turn  p.i.b
  |=(t=tank (crip ~(ram re t)))
[[=(i.a i.b) -.i.b text] $(a t.a, b t.b)]
"""
    return (
        evaluate(binary, cmd, jam=False)
        .decode()
        .replace("\x1b[38;5;244m", "")
        .replace("\x1b[0m", "")
        .replace("\r", "")
    )


if __name__ == "__main__":
    binary, kernel, out = [Path(x).resolve() for x in sys.argv[1:]]
    out.mkdir()
    results = {}
    for name in ["base", "nest", "guard"]:
        src = kernel.read_bytes()
        if name != "base":
            with tempfile.TemporaryDirectory() as scratch:
                temp = Path(scratch) / "hoon.hoon"
                temp.write_bytes(src)
                src = subprocess.check_output(
                    [
                        "patch",
                        "--fuzz=0",
                        "-s",
                        "-o",
                        "-",
                        temp,
                        HERE / (name + ".patch"),
                    ]
                )
        product = compile_samples(binary, src)
        if name == "base":
            baseline = product
        (out / (name + ".jam")).write_bytes(product)
        results[name] = inspect(binary, baseline, product)
        print(name, results[name], flush=True)
    assert (out / "guard.jam").read_bytes() == baseline
    assert (out / "nest.jam").read_bytes() != baseline
    assert results["nest"].count("same=%.n") == 2
    for text in results.values():
        assert text.count("ok=%.y") == 2 and text.count("ok=%.n") == 6
        for line in (4, 5):
            assert text.count(f"/sample::[{line} 1].[{line} 2]>") == 3
    (out / "reports.json").write_text(json.dumps(results, indent=2) + "\n")
