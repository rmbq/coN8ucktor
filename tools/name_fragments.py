#!/usr/bin/env python3
"""Name the small compiler-outlined fragments left after manual naming.

Keil's code-size optimisation splits functions into many tiny shared tails.
They have no source-level name, so they are named by kind and by caller:
  nop_<addr>              body is only "return;"
  <file>_assert[_<addr>]  only calls the assert handler (file from the string)
  lit_<addr>              only returns a literal-pool constant
  <Caller>_frag_<addr>    every named caller is the same function
  <Prefix>_frag_<addr>    named callers share a module prefix (GUI_, Ui_, ...)
  frag_<addr>             anything else
Usage: name_fragments.py DUMP_DIR ASSERT_FUNC_NAME OUT_TSV
"""
import re
import sys
from collections import Counter
from pathlib import Path

GENERIC = re.compile(r"^(FUN_|thunk_FUN_)")


def main(dump, assert_name, out):
    dump = Path(dump)
    text = (dump / "all.c").read_text(encoding="utf-8", errors="replace")
    rows = [l.split("\t") for l in (dump / "functions.tsv").read_text().splitlines()[1:]]
    name_of = {r[0]: r[1] for r in rows}
    callers = {r[0]: [c for c in r[3].split(",") if c] for r in rows}
    bodies = {}
    for part in re.split(r"(?m)^// ===== ", text)[1:]:
        a, n = part.split()[0], part.split()[1]
        bodies[a] = part[part.find("{"):] if "{" in part else ""
    used = set(name_of.values())
    out_rows = []
    for a, n in sorted(name_of.items()):
        if not GENERIC.match(n):
            continue
        body = bodies.get(a, "")
        stm = [l.strip() for l in body.splitlines()
               if l.strip() and l.strip() not in ("{", "}")
               and not re.match(r"^(undefined\d?|int|uint|char|byte|bool|short|ushort|code|"
                                r"longlong|ulonglong|float|double)\s[^=(]*;$", l.strip())
               and not l.strip().startswith("/*")]
        s = " ".join(stm)
        cn = [name_of.get(c.lower().zfill(8), "") for c in callers.get(a, [])]
        named = [c for c in cn if c and not GENERIC.match(c)]
        if s in ("return;", ""):
            new = f"nop_{a}"
        elif re.fullmatch(rf"{assert_name}\([^;]*\); return;", s) or re.fullmatch(r"assert_failed\([^;]*\); return;", s):
            m = re.search(r"s_\w*?([a-z0-9]+_[a-z0-9_]+?)_c_[0-9a-f]{8}", s)
            new = f"{m.group(1)}_assert_{a}" if m else f"assert_{a}"
        elif re.fullmatch(r"return _?DAT_[0-9a-f]+;", s):
            new = f"lit_{a}"
        elif named and len(set(named)) == 1:
            new = f"{named[0]}_frag_{a}"
        elif named:
            pref = Counter((re.match(r"_*[A-Za-z]+_?", c) or re.match(r".", c)).group(0) for c in named).most_common(1)[0][0]
            new = f"{pref.rstrip('_')}_frag_{a}"
        else:
            new = f"frag_{a}"
        if new in used:
            new = f"{new}_{a}"
        used.add(new)
        out_rows.append(f"{a}\t{new}\tcompiler fragment; callers: {','.join(sorted(set(named)))[:120]}")
    Path(out).write_text("# auto-named compiler fragments\n" + "\n".join(out_rows) + "\n", encoding="utf-8")
    kinds = Counter(r.split("\t")[1].split("_")[0] if r.split("\t")[1].startswith(("nop", "lit", "frag", "assert"))
                    else "caller" for r in out_rows)
    print(len(out_rows), dict(kinds))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3])
