# Erdős #291: census of good n up to 2·3^26 ≈ 5.08·10^12

Write H_n = a_n/L_n with L_n = lcm(1..n). Call n **good** when gcd(a_n, L_n) = 1. Erdős and
Graham ask whether there are infinitely many good n, and whether there are infinitely many bad n.

This extends our census **erdos-291-census-2x3pow25** (up to 2·3^25 ≈ 1.69·10^12) by a factor
of 3, to N = 2·3^26 = 5,083,731,656,658. The method, Shiu's block criterion, and the proof are as
in that repository.

## New values

| x | G(x) = #good n ≤ x | G(x)·log x / x |
|---|---:|---:|
| 2·3^25 (previous) | 150,476,495,182 | 2.500 |
| 3·10^12 | 180,911,004,944 | 1.733 |
| 4·10^12 | 239,967,296,225 | 1.741 |
| 5·10^12 | 291,206,529,588 | 1.703 |
| **2·3^26** | **308,886,244,855** | **1.778** |

All good n lie in the gaps [3^a, 2·3^a), since every n in [2·3^a, 3^{a+1}) is bad because
3 | num(H_2). The proportion of good n in each gap is:

| a | free(a) |
|---|---|
| 22 | 0.209356 |
| 23 | 0.095511 |
| 24 | 0.153111 |
| 25 | 0.106200 |
| **26** | **0.062320** |

free(26) is the lowest value so far. Its gap holds 158,409,749,673 good n.

* **Good runs.** Up to 2·3^26 there are 33,357 maximal runs of good n. The longest is
  5,012,495,602,039 … 5,012,698,547,562, which is 202,945,524 consecutive good n. The last run is
  5,083,658,561,809 … 5,083,701,561,897.
* **Consistency.** The pairs with p ≤ N2/2 and k ≤ N2/p, where N2 = 2·3^25, are exactly the
  previous list. They give the same SHA-256 after sorting:
  7f2cd7a093e447edca8be9d1eb6f0a11f3434d2090d64f731bc32c6ff4742f15. All earlier values are
  reproduced, including G(10^12) = 60,494,548,822.

These are data only; nothing about infinitude is claimed.

## Computation

n is bad exactly when n ∈ [k·p^e, (k+1)·p^e) for some prime p, some e ≥ 1 and some 2 ≤ k < p
with p | num(H_k). Two independent programs list every pair (p,k) with p ≤ N/2 and
k ≤ min(p−1, N/p).

* **Program A** (`src/h291a.cpp`) uses primesieve and S_k = k!·H_k mod p without inverses. It
  made 3.54·10^12 steps over 92,349,038,518 primes and found 476,770 pairs. It ran 5 h on 4
  shared cores.
* **Program B** (`src/h291b.cpp`) uses its own segmented sieve and modular inverses.
  It found the same 476,770 pairs, byte-identical after sorting, in 7 h 25 min on 4 shared
  cores (`results/runB_N3.log`).
* `src/count291.py` merges the blocks and prints every number above (`results/countA_N3.txt`).
* The pair list is `results/pairs_p_k_2x3pow26.txt.gz`, with SHA-256 of the uncompressed list
  e17537d2e1651c254912e98a79242fbe7e6eb8ac2694572195da7509acbfde76.

## Second session (independent recheck, 25 Dec 2026)

A separate Claude session, which did not run the programs above, checked the published files:

* The uncompressed pair list has 476,770 lines and the SHA-256 stated above.
* Restricted to p ≤ N2/2 and k ≤ N2/p (N2 = 2·3^25), the sorted list has the same SHA-256 as the sorted list of our previous repository.
* Running `src/count291.py` on the list reproduces every line of `results/countA_N3.txt` (all G values, all gap proportions, 33,357 runs, the longest run and the last run).
* For 350 pairs (300 at random, plus the first 50), p | num(H_k) was rechecked directly, as Σ k!/i ≡ 0 (mod p). All 350 pass.

Not rechecked: that the list is complete (no missing pair), which rests on the two programs agreeing.
