#!/usr/bin/env python3
"""Carry function names from an analysed (named) Ghidra dump to a new build.

Inputs are two DumpAll.java output folders (all.c + functions.tsv). The old
folder holds hand-assigned names; the new folder holds FUN_xxxxxxxx names.
Matching passes, in order:
  1. identical normalised pseudocode (unique on both sides)
  2. identical non-empty set of referenced strings (unique on both sides)
  3. call-graph propagation: callees of matched pairs, aligned by call order
  4. fuzzy similarity of normalised tokens + constants (mutual best, threshold)
Output: TSV "new_addr<TAB>name<TAB>comment" with the pass and score, for
review before applying with ApplyFixups.java.
"""
import difflib
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

GENERIC = re.compile(r"^(FUN_|thunk_FUN_|LAB_|IRQ\d+_Handler$)")
VAR = re.compile(r"\b(?:[iu]?[A-Za-z]*Var\d+|param_\d+|local_[0-9a-f]+|[a-z]*Stack_[0-9a-f]+|"
                 r"unaff_\w+|in_\w+|extraout_\w+|ppu\w+|pp\w+Var\d+|abStack_\w+|auStack_\w+|"
                 r"aiStack_\w+|apuStack_\w+|acStack_\w+|asStack_\w+)\b")
ADDRLIKE = re.compile(r"\b(?:DAT|PTR|_DAT|UNK|LAB|s)_[0-9A-Za-z_]+\b")
NUM = re.compile(r"\b0x[0-9a-f]+\b|\b\d+\b")


def load(folder):
    folder = Path(folder)
    text = (folder / "all.c").read_text(encoding="utf-8", errors="replace")
    funcs = {}
    for part in re.split(r"(?m)^// ===== ", text)[1:]:
        head = part.split(None, 2)
        addr, name = head[0].lower(), head[1]
        body = part[part.find("{"):] if "{" in part else ""
        funcs[addr] = {"name": name, "body": body}
    names = {f["name"]: a for a, f in funcs.items()}
    for a, f in funcs.items():
        body = f["body"]
        f["strings"] = frozenset(re.findall(r"\bs_([A-Za-z0-9_]+?)_[0-9a-f]{8}\b", body))
        calls = [c for c in re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\(", body) if c in names]
        f["calls"] = [names[c] for c in calls]
        norm = body
        for c in set(re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\(", body)):
            if c in names:
                norm = re.sub(r"\b%s\(" % re.escape(c), "CALL(", norm)
        norm = ADDRLIKE.sub("G", norm)
        norm = VAR.sub("V", norm)
        norm = re.sub(r"/\*.*?\*/", "", norm, flags=re.S)
        norm = re.sub(r"\s+", " ", norm)
        f["norm"] = norm
        consts = [n for n in NUM.findall(body) if n not in ("0", "1", "2", "3", "4", "8")]
        f["consts"] = Counter(consts)
        f["tokens"] = re.findall(r"\w+|[^\w\s]", norm)
    return funcs


def main(old_dir, new_dir, out_path, threshold=0.80):
    old, new = load(old_dir), load(new_dir)
    named_old = {a: f for a, f in old.items() if not GENERIC.match(f["name"])}
    match = {}          # new_addr -> (old_addr, pass, score)
    used_old = set()

    def add(n, o, why, score=1.0):
        if n in match or o in used_old:
            return False
        match[n] = (o, why, score)
        used_old.add(o)
        return True

    # pass 1: identical normalised body
    by_norm_old = defaultdict(list)
    for a, f in named_old.items():
        by_norm_old[f["norm"]].append(a)
    by_norm_new = defaultdict(list)
    for a, f in new.items():
        by_norm_new[f["norm"]].append(a)
    for norm, olds in by_norm_old.items():
        news = by_norm_new.get(norm, [])
        if len(olds) == 1 and len(news) == 1 and len(norm) > 40:
            add(news[0], olds[0], "exact")

    # pass 2: identical string sets
    by_s_old = defaultdict(list)
    for a, f in named_old.items():
        if f["strings"]:
            by_s_old[f["strings"]].append(a)
    by_s_new = defaultdict(list)
    for a, f in new.items():
        if f["strings"]:
            by_s_new[f["strings"]].append(a)
    for s, olds in by_s_old.items():
        news = by_s_new.get(s, [])
        if len(olds) == 1 and len(news) == 1:
            add(news[0], olds[0], "strings")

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

    # pass 3: call-graph propagation (repeat until stable)
    changed = True
    while changed:
        changed = False
        for n, (o, _, _) in list(match.items()):
            oc, nc = old[o]["calls"], new[n]["calls"]
            if len(oc) != len(nc):
                continue
            for co, cn in zip(oc, nc):
                if cn in match or co in used_old or co not in named_old:
                    continue
                s = sim(old[co], new[cn])
                if s >= 0.55 and add(cn, co, "callgraph", s):
                    changed = True

    # pass 4: fuzzy mutual best on the remainder (bucketed by size)
    rem_old = [a for a in named_old if a not in used_old and len(old[a]["tokens"]) >= 12]
    rem_new = [a for a in new if a not in match and len(new[a]["tokens"]) >= 12]
    best_new = {}
    for n in rem_new:
        ln = len(new[n]["tokens"])
        cands = [o for o in rem_old if 0.6 * ln <= len(old[o]["tokens"]) <= 1.6 * ln]
        scored = sorted(((sim(old[o], new[n]), o) for o in cands), reverse=True)[:2]
        if scored and scored[0][0] >= threshold and (len(scored) == 1 or scored[0][0] - scored[1][0] > 0.03):
            best_new[n] = scored[0]
    best_old = {}
    for n, (s, o) in best_new.items():
        if o not in best_old or s > best_old[o][0]:
            best_old[o] = (s, n)
    for o, (s, n) in best_old.items():
        add(n, o, "fuzzy", s)

    lines = ["# new_addr\tname\tcomment (carried over: pass, score, old address)"]
    for n in sorted(match):
        o, why, s = match[n]
        lines.append(f"{n}\t{old[o]['name']}\t{why} {s:.2f} from 0x{o}")
    Path(out_path).write_text("\n".join(lines) + "\n", encoding="utf-8")
    stats = Counter(w for _, w, _ in match.values())
    print(f"new functions {len(new)}, named old {len(named_old)}, matched {len(match)}: {dict(stats)}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]) if len(sys.argv) > 4 else 0.80)
