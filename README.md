# Erdős problem #979, exponent k = 5 — exact census below 10^14

**Finite partial result only.** This does not solve Erdős Problem #979
(is the number of representations of n as a sum of k k-th powers of
primes unbounded, for every k ≥ 2?), is not a complete solution, not
an emerald/diamond, and not prize-eligible (no prize for #979 was
located in the sources checked).

## Claim (finite, exact)

Let U5(n) be the number of unordered representations
n = p1^5 + p2^5 + p3^5 + p4^5 + p5^5 with primes p1 ≤ … ≤ p5.
Exhaustive enumeration of all 128,737,524 tuples with sum < 10^14 gives:

- exactly 128,719,834 integers n < 10^14 with U5(n) = 1,
  8,839 with U5(n) = 2, 4 with U5(n) = 3, and none with U5(n) ≥ 4;
- hence the least n with U5(n) ≥ 4, if it exists, is ≥ 10^14
  (extending the previous frontier 10^13 by a factor 10);
- the four integers with U5(n) = 3 below 10^14 are
  - 876,639,080,351 = 23^5+107^5+131^5+181^5+229^5
                     = 41^5+71^5+163^5+167^5+229^5
                     = 53^5+59^5+151^5+181^5+227^5,
  - 9,890,396,229,557 = 97^5+167^5+239^5+281^5+373^5
                      = 107^5+149^5+257^5+271^5+373^5
                      = 131^5+149^5+191^5+337^5+349^5,
  - 25,037,826,631,201 = 97^5+271^5+293^5+337^5+443^5
                       = 107^5+257^5+271^5+373^5+433^5
                       = 131^5+191^5+337^5+349^5+433^5   (new),
  - 99,130,785,587,899 = 47^5+193^5+283^5+457^5+599^5
                       = 79^5+193^5+229^5+491^5+587^5
                       = 151^5+157^5+179^5+523^5+569^5   (new);
- least n with U5(n) ≥ 2 is 2,250,298,051
  (= 13^5+37^5+43^5+47^5+71^5 = 23^5+29^5+31^5+61^5+67^5),
  least with U5(n) ≥ 3 is 876,639,080,351 (both as before).

Controls reproduced exactly by the fresh code: below 10^12,
histogram {1: 3,274,766, 2: 557, 3: 1}; below 10^13,
{1: 19,881,364, 2: 2,092, 3: 2} (the EPAD-VERIFIED frontier,
submission gzt4i6, reviewed 2026-12-27).

## Prior work / novelty (checked 2026-12-29, before computing and
## again before publishing; a negative search is not a priority proof)

- Erdős Problem a Day: the k=5 census below 10^13 above (gzt4i6,
  VERIFIED 2026-12-27, "Not checked: nothing above 10^13"); k=4
  censuses/witnesses are a different exponent. No k=5 census at or
  beyond 10^14 and no occurrence of the two new triple values or of
  128,719,834 was found.
- OEIS: A385316/A401035 concern three prime cubes (per EPAD); no OEIS
  sequence for this k=5 census was located by term/value search.
  Gap: the OEIS pages/b-files/Links were reached only through search
  results and EPAD's description, not read directly in full.
- Zenodo/DataCite: December 2026 records on #979 found via search
  concern k=4; no k=5 census ≥ 10^14 was located. Gap: search-index
  based, not an exhaustive DataCite API dump.
- teorth/erdosproblems: community database consulted via search;
  gap: the #979 row was not extracted directly. Problem open for
  k ≥ 4 in the sources read; k=2 is Erdős 1937, k=3 claimed proved
  (2026), k=4 has a census to 10^17 and a 5-way witness (Dec 2026).

## Method and verification

- `census.c` (fresh code): enumerates every unordered prime 5-tuple
  with sum < X (largest prime outermost), buckets sums by high bits
  into files with a checkpoint after each largest-prime index
  (bucket sizes recorded; resume truncates partial data — a
  kill-and-resume test at X=10^14 reproduced the identical result),
  radix-sorts each bucket and counts runs. Run with `nice -n 10`.
  Pilot at 10^12 and control at 10^13 matched the known histograms
  exactly before the main run.
- `verify2.c` (independent second implementation): smallest prime
  outermost recursion, partition by sum mod 127, qsort. Full
  agreement at X=10^14 on tuples, all three histograms, least
  values and the U5≥3 list (`logs/verify2.log`).
- `verify.py` (stdlib only): checks the claimed files, enumerates
  all representations of the four triple values and of the least
  double value by meet-in-the-middle from the definition, brute-force
  census below 10^10 ({1: 97,164, 2: 1}, least double
  2,250,298,051), and two negative controls (perturbed histogram and
  a fake triple value, both correctly rejected). Prints PASS
  (`logs/verify.log`).
- Data: `results.txt`, `multi_ge3.txt`, `data/` (pilot/control/main
  results). FNV-1a64 over distinct (value, multiplicity) pairs in
  increasing order: 911c82b9a8fae18b.

## Reproduce

```
gcc -O2 -o census census.c
nice -n 10 ./census 100000000000000 work-main     # main census
gcc -O2 -o verify2 verify2.c
nice -n 10 ./verify2 100000000000000 work-verify  # second implementation
nice -n 10 python3 verify.py .                    # prints PASS
```
or `sh run.sh` (pilot + verify.py only, fast).

## Disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Prepared with AI assistance (Muse (Meta) Spark 1.3) under David
Balsa's authorisation; David did not personally check the
mathematics. Not peer reviewed.
