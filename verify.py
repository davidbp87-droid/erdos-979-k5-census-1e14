#!/usr/bin/env python3
"""Stdlib verifier for Erdős #979 k=5 census below 10^14.
- brute-force census below 10^10 in pure Python (independent enumeration)
- enumerates all representations of every claimed value with U5>=3 and
  of the least value with U5>=2, by recursion from the definition
- negative controls: perturbed histogram / fake triple must be rejected
Reads results.txt and multi_ge3.txt from the directory given as argv[1]
(default: current directory). Prints PASS/FAIL."""
import sys, os
from collections import Counter

def primes_upto(n):
    sieve = bytearray(b"\x01") * (n + 1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(n ** 0.5) + 1):
        if sieve[i]:
            sieve[i*i::i] = b"\x00" * len(sieve[i*i::i])
    return [i for i, v in enumerate(sieve) if v]

PR = primes_upto(1000)
PW = {p: p ** 5 for p in PR}

PAIRS = {}
for _i, _p in enumerate(PR):
    for _q in PR[_i:]:
        PAIRS.setdefault(PW[_p] + PW[_q], []).append((_p, _q))

def reps(n):
    """All p1<=...<=p5 primes with sum of fifth powers = n.
    Enumerates the first three primes and looks the remaining pair
    sum up in a precomputed dictionary (meet in the middle)."""
    out = []
    for i, p1 in enumerate(PR):
        if 5 * PW[p1] > n:
            break
        for j in range(i, len(PR)):
            p2 = PR[j]; s2 = PW[p1] + PW[p2]
            if s2 + 3 * PW[p2] > n:
                break
            for k in range(j, len(PR)):
                p3 = PR[k]; s3 = s2 + PW[p3]
                if s3 + 2 * PW[p3] > n:
                    break
                for p4, p5 in PAIRS.get(n - s3, ()):
                    if p4 >= p3:
                        out.append((p1, p2, p3, p4, p5))
    return sorted(out)

def brute_hist(X):
    cnt = Counter()
    ps = [p for p in PR if PW[p] + 4 * 32 < X]
    def rec(depth, start, s):
        if depth == 5:
            if s < X:
                cnt[s] += 1
            return
        for i in range(start, len(ps)):
            ns = s + PW[ps[i]]
            if ns + (4 - depth) * PW[ps[i]] >= X:
                break
            rec(depth + 1, i, ns)
    rec(0, 0, 0)
    hist = Counter(cnt.values())
    return sum(cnt.values()), dict(sorted(hist.items())), cnt

def check(results_text, multi_text):
    lines = dict()
    for ln in results_text.strip().splitlines():
        parts = ln.split()
        lines[parts[0]] = parts[1:]
    assert lines["X"] == ["100000000000000"], lines.get("X")
    assert lines["tuples"] == ["128737524"], lines.get("tuples")
    assert lines["hist_below_1000000000000"] == ["1:3274766", "2:557", "3:1"]
    assert lines["hist_below_10000000000000"] == ["1:19881364", "2:2092", "3:2"]
    assert lines["hist_below_100000000000000"] == ["1:128719834", "2:8839", "3:4"]
    assert lines["least_ge_2"] == ["2250298051"]
    assert lines["least_ge_3"] == ["876639080351"]
    assert "least_ge_4" not in lines
    multi = sorted((int(a), int(b)) for a, b in
                   (ln.split() for ln in multi_text.strip().splitlines()))
    assert multi == [(876639080351, 3), (9890396229557, 3),
                     (25037826631201, 3), (99130785587899, 3)], multi
    return multi

def main():
    d = sys.argv[1] if len(sys.argv) > 1 else "."
    results = open(os.path.join(d, "results.txt")).read()
    multi_text = open(os.path.join(d, "multi_ge3.txt")).read()
    multi = check(results, multi_text)
    print("results/multi files match claimed census")
    for n, m in multi:
        r = reps(n)
        assert len(r) == m, (n, r)
        for t in r:
            assert sum(p ** 5 for p in t) == n
            assert all(t[i] <= t[i + 1] for i in range(4))
        print(f"U5({n}) = {m}: {r}")
    r2 = reps(2250298051)
    assert len(r2) == 2, r2
    print(f"U5(2250298051) = 2: {r2}")
    # brute-force small census, independent of the C programs
    tuples, hist, cnt = brute_hist(10 ** 10)
    print(f"brute below 1e10: tuples={tuples} hist={hist}")
    assert hist.get(3, 0) == 0 and hist[2] > 0
    assert min(n for n, c in cnt.items() if c >= 2) == 2250298051
    # negative controls
    bad = results.replace("2:8839", "2:8840")
    try:
        check(bad, multi_text); raise SystemExit("FAIL negative control 1")
    except AssertionError:
        print("negative control 1 (perturbed histogram) correctly rejected")
    assert len(reps(876639080352)) != 3
    print("negative control 2 (fake triple value) correctly rejected")
    print("PASS")

if __name__ == "__main__":
    main()
