# Submission — Erdős Problem #979 (k = 5), exact census below 10^14

Claim type: PARTIAL — finite exact computation. Not a complete
solution, not emerald/diamond, not prize-eligible.

Let U5(n) count unordered representations n = p1^5+…+p5^5 with
primes p1 ≤ … ≤ p5. Exhaustive enumeration of all 128,737,524
tuples with sum < 10^14 gives exactly 128,719,834 integers with
U5(n)=1, 8,839 with U5(n)=2, 4 with U5(n)=3 and none with U5(n)≥4;
so the least n with U5(n)≥4, if any, is ≥ 10^14, extending the
EPAD-VERIFIED 10^13 frontier (gzt4i6) by a factor 10. The four
triple values are 876,639,080,351; 9,890,396,229,557;
25,037,826,631,201 (new); 99,130,785,587,899 (new), with all
representations listed in README.md and re-derived by verify.py.

Verification: fresh census.c (checkpointed bucket enumeration,
radix sort; pilot 10^12 and control 10^13 reproduce the known
histograms {1:3274766,2:557,3:1} and {1:19881364,2:2092,3:2}
exactly; kill-and-resume test identical); independent verify2.c
(different enumeration order/partition/sort) in full agreement at
10^14; stdlib verify.py (representations, brute census below
10^10, negative controls) PASS.

Novelty checked 2026-12-29 before computing and before publishing:
EPAD (only the 10^13 k=5 census; k=4 work is a different exponent),
OEIS term/value search (A385316/A401035 are three prime cubes; no
k=5 census sequence located — gap: OEIS pages/b-files/Links not
read directly in full), Zenodo/DataCite December 2026 search (no
k=5 census ≥10^14 located — gap: search-index based), teorth
community database via search (gap: #979 row not extracted
directly), exact-value searches for the new triples/histogram
(negative). A negative search is not a priority proof.

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: prepared with Muse (Meta) Spark 1.3; David Balsa
authorised the work and did not personally check the mathematics.
No peer review.
