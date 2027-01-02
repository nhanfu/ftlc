#!/usr/bin/env python3
"""Differential test of each rux/ccfn-* and rux/ccir-* pass against FTLC's pass (irpass-ref).
usage: pd.py --rux RUX_DIR --ref IRPASS_REF --ruxc RUXC --out OUT_DIR [--jobs N] [--only mod,mod] FILE.c..."""
import argparse, glob, hashlib, json, os, re, subprocess, sys, collections
from concurrent.futures import ProcessPoolExecutor

PREPS = ["",
         "local_value_numbering,simplify,simplify_cfg",
         "local_value_numbering,simplify,simplify_cfg,form_switches,local_value_numbering,simplify,hoist_loop_invariants,eliminate_dead_code,simplify_cfg",
         "canonicalize_constants"]
CCIR = {"branches": "branches", "constants": "constants", "extend": "extend", "jumpthread": "jumpthread",
        "mem2reg": "mem2reg", "switch": "switch", "tailrec": "tailrec"}

def modules(rux):
    out = {}
    for d in sorted(glob.glob(rux + "/ccfn-*")):
        out[os.path.basename(d)] = os.path.basename(d)[5:]
    for k, v in CCIR.items():
        out["ccir-" + k] = v
    return out

def run(cmd, data=None, full=False, prep="", timeout=20):
    env = dict(os.environ, FTLC_NOCACHE="1")
    env.pop("IRREF_FULL", None); env.pop("IRREF_PREP", None)
    if full: env["IRREF_FULL"] = "1"
    if prep: env["IRREF_PREP"] = prep
    try:
        p = subprocess.run(cmd, input=data, capture_output=True, env=env, timeout=timeout)
        return p.returncode, p.stdout
    except subprocess.TimeoutExpired:
        return 124, b""

VECTOR_OP = re.compile(rb"= (Splat|VLane|VPack|VToInt|VConst) ")
LANE_NOTE = re.compile(rb"  ; mem=\S+$")

def norm(t):
    out, ids = [], {}
    for line in t.split(b"\n"):
        if line.startswith(b"func "): ids = {}
        # rux/irlib notes the lane type of these on purpose (the code generator needs it); FTLC's printer does not
        if VECTOR_OP.search(line): line = LANE_NOTE.sub(b"", line)
        out.append(re.sub(rb"%(\d+)", lambda m: b"%%v%d" % ids.setdefault(m.group(1), len(ids)), line))
    return b"\n".join(out)

def eq(x, y):
    return x == y or norm(x) == norm(y)

def one(job):
    a, mod, pas, binary, src = job
    seen, results = set(), []
    for prep in PREPS:
        rc, both = run([a.ref, pas, src], prep=prep)
        if rc: continue
        m = re.search(rb"^===== AFTER [^\n]*\n", both, re.M)
        if not m: continue
        after = both[m.end():]
        before = both[both.index(b"\n") + 1:m.start()]
        rc, full = run([a.ref, pas, src, "--before"], full=True, prep=prep)
        if rc: continue
        h = hashlib.sha1(full).digest()
        if h in seen: continue
        seen.add(h)
        changed = after != before
        rcf, outf = run([binary], full, timeout=15)
        if rcf == 0 and eq(outf, after):
            results.append(("same", changed, prep, "full", rcf)); continue
        rcp, outp = run([binary], before, timeout=15)
        if rcp == 0 and eq(outp, after):
            # right on plain input; a different answer on full input is still worth a look
            results.append(("same" if rcf in (0, 3) else "crash", changed, prep, "plain", rcf)); continue
        if rcf == 0: kind, mode, code = "diff", "full", rcf
        elif rcf != 3: kind, mode, code = ("arena" if rcf == 4 else "crash"), "full", rcf
        elif rcp == 0: kind, mode, code = "plaindiff", "plain", rcp
        elif rcp not in (3,): kind, mode, code = ("arena" if rcp == 4 else "crash"), "plain", rcp
        else: kind, mode, code = "refused", "full", 3
        results.append((kind, changed, prep, mode, code))
    return mod, src, results

def main():
    ap = argparse.ArgumentParser()
    for n in ("rux", "ref", "ruxc", "out"): ap.add_argument("--" + n, required=True)
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    ap.add_argument("--only")
    ap.add_argument("files", nargs="+")
    a = ap.parse_args()
    bindir = os.path.join(a.out, "bin"); os.makedirs(bindir, exist_ok=True)
    mods = modules(a.rux)
    if a.only: mods = {k: v for k, v in mods.items() if k in a.only.split(",")}
    bins = {}
    for mod in mods:
        srcs = glob.glob(f"{a.rux}/{mod}/*.rux")
        if len(srcs) != 1: print("skip (no single source)", mod); continue
        out = os.path.join(bindir, mod)
        if not os.path.exists(out):
            p = subprocess.run([a.ruxc, f"--lib={a.rux}", srcs[0], out], capture_output=True)
            if p.returncode: print("BUILD FAIL", mod, p.stdout[-500:], p.stderr[-500:]); continue
        bins[mod] = out
    print(len(bins), "pass programs built,", len(a.files), "inputs", flush=True)
    jobs = [(a, m, mods[m], b, f) for f in a.files for m, b in bins.items()]
    stats = collections.defaultdict(collections.Counter)
    bad = []
    with ProcessPoolExecutor(a.jobs) as ex:
        for i, (mod, src, results) in enumerate(ex.map(one, jobs, chunksize=8)):
            for kind, changed, prep, mode, code in results:
                stats[mod][kind] += 1
                if kind == "same" and changed: stats[mod]["same_changed"] += 1
                if kind in ("diff", "plaindiff", "crash", "arena"):
                    bad.append(dict(mod=mod, kind=kind, src=src, prep=prep, mode=mode, code=code,
                                    size=os.path.getsize(src)))
            if i % 2000 == 1999:
                print(f"{i+1}/{len(jobs)} jobs, {len(bad)} mismatches", flush=True)
                json.dump(bad, open(a.out + "/bad.json", "w"))
    json.dump(bad, open(a.out + "/bad.json", "w"))
    json.dump(stats, open(a.out + "/stats.json", "w"), indent=1, sort_keys=True)
    for mod in sorted(stats):
        print(mod, dict(stats[mod]))

main()
