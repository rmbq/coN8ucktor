#!/usr/bin/env python3
"""Second carry-over pass: fill gaps between already matched functions.

Keil keeps object files (and functions inside them) in link order, so between
two anchor functions that were matched old->new, the unmatched functions on
both sides usually correspond one to one. For each gap whose old and new
sizes are equal (or differ by a small amount), pair the functions in order
and keep a pair only if its token similarity passes a low threshold.

Usage: gapfill_names.py OLD_DIR NEW_DIR OUT_TSV [min_sim]
NEW_DIR/functions.tsv must already contain the carried names.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from match_functions import GENERIC, load  # noqa: E402

import difflib


def sim(fo, fn):
    a, b = fo["tokens"], fn["tokens"]
    if not a or not b:
        return 0.0
    r = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
    ca, cb = fo["consts"], fn["consts"]
    if ca or cb:
        inter = sum((ca & cb).values())
        union = sum((ca | cb).values())
        r = 0.7 * r + 0.3 * (inter / union if union else 0)
    return r


def main(old_dir, new_dir, out_path, min_sim=0.35):
    old, new = load(old_dir), load(new_dir)
    old_by_name = {f["name"]: a for a, f in old.items() if not GENERIC.match(f["name"])}
    new_sorted = sorted(new)
    old_sorted = sorted(old)
    # anchors: new functions whose (carried) name exists in old
    anchors = [(old_by_name[new[n]["name"]], n) for n in new_sorted
               if new[n]["name"] in old_by_name]
    anchors.sort(key=lambda p: p[1])
    # keep anchors that are monotonic in both orders (longest increasing run, greedy)
    mono = []
    for o, n in anchors:
        if not mono or o > mono[-1][0]:
            mono.append((o, n))
    oidx = {a: i for i, a in enumerate(old_sorted)}
    nidx = {a: i for i, a in enumerate(new_sorted)}
    used_old = {old_by_name[new[n]["name"]] for n in new if new[n]["name"] in old_by_name}
    out = []
    for (o1, n1), (o2, n2) in zip(mono, mono[1:]):
        og = [a for a in old_sorted[oidx[o1] + 1:oidx[o2]]
              if a not in used_old and not GENERIC.match(old[a]["name"])]
        ng = [a for a in new_sorted[nidx[n1] + 1:nidx[n2]] if GENERIC.match(new[a]["name"])]
        if not og or not ng:
            continue
        if len(og) == len(ng):
            pairs = list(zip(og, ng))
        else:
            # unequal gap: align by best similarity in order (simple DP-free greedy)
            pairs, j = [], 0
            for a in og:
                best, bj = 0.0, None
                for k in range(j, min(len(ng), j + 1 + abs(len(ng) - len(og)))):
                    s = sim(old[a], new[ng[k]])
                    if s > best:
                        best, bj = s, k
                if bj is not None:
                    pairs.append((a, ng[bj]))
                    j = bj + 1
        for a, b in pairs:
            s = sim(old[a], new[b])
            if s >= min_sim:
                out.append((b, old[a]["name"], f"gapfill {s:.2f} from 0x{a}"))
                used_old.add(a)
    Path(out_path).write_text("# new_addr\tname\tcomment\n" +
                              "".join(f"{b}\t{n}\t{c}\n" for b, n, c in out), encoding="utf-8")
    print(f"anchors {len(mono)}, gap-filled {len(out)}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]) if len(sys.argv) > 4 else 0.35)
