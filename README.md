# Erdős #694 — totient-preimage ratio records, extended from n ≤ 10^7 to n ≤ 10^9

Finite computational partial result for Erdős problem #694. For a totient value n let f_min(n), f_max(n) be the smallest and largest m with φ(m)=n. This **does not** solve anything (the asymptotic max ratio (e^γ+o(1)) log log x is prior work) and claims no prize. It extends by two decades David Balsa's census to 10^7 (erdos-694-totient-preimage-ratio-1e7).

## Results (exact)

| x | totient values ≤ x | max f_max/f_min | n | f_min | f_max |
|---|---|---|---|---|---|
| 10 | 6 | 2.571428571 | 6 | 7 | 18 |
| 100 | 38 | 4.329896907 | 96 | 97 | 420 |
| 1,000 | 291 | 4.731369151 | 576 | 577 | 2,730 |
| 10,000 | 2,374 | 5.112615545 | 7,680 | 7,681 | 39,270 |
| 100,000 | 20,254 | 5.213459384 | 63,360 | 63,361 | 330,330 |
| 1,000,000 | 180,184 | 5.539382010 | 921,600 | 921,601 | 5,105,100 |
| 10,000,000 | 1,634,372 | 5.847130919 | 6,635,520 | 6,635,521 | 38,798,760 |
| 100,000,000 | 15,037,909 | 6.112910434 | 72,990,720 | 72,990,721 | 446,185,740 |
| 1,000,000,000 | 139,847,905 | 6.112910512 | 985,374,720 | 985,374,721 | 6,023,507,490 |

All 42 ratio records with n ≤ 10^9 are in `data/records694_1e9.txt`. The values up to 10^7 agree with Balsa's table. The counts of totient values are OEIS A221283 (not new). New, as far as searched (26/12/2026, OEIS search for the record arguments): the records above 10^7, ending at n = 985,374,720 with f_min = 985,374,721, f_max = 6,023,507,490, ratio 6.112910512.

## Completeness

If φ(m) = n ≤ 10^9 and m has distinct primes p_1<…<p_k, then n ≥ ∏(q_i − 1) over the first k primes. For k = 10 that product is 1,021,870,080 > 10^9, so k ≤ 9 and m/n ≤ ∏_{p≤23} p/(p−1) = 223092870/36495360 ≈ 6.11291052, i.e. m ≤ 6,112,910,517. `src/c694.c` sieves φ up to 6,112,900,000. The gap (6,112,900,000, 6,112,910,517] holds no preimage: there m/n > 6.1129, which needs exactly the nine primes 2..23 (with eight primes m/n ≤ 5.848, and replacing any of 2..23 by a larger prime gives at most 6.057), so m would be a multiple of 223,092,870 = 2·3·…·23; but 27·223,092,870 = 6,023,507,490 and 28·223,092,870 = 6,246,600,360 lie outside the gap.

## Verification

`review/v694.c` is a second program that does not sieve φ: it generates every m with φ(m) ≤ 10^9 depth-first from its prime powers. It gives the same 42 records (n, f_min, f_max) and the same totient-value counts at every power of ten (output in `review/ver694.txt`). Both programs were written by Claude; this is not an external review.

## Run

`gcc -O3 -march=native -fopenmp c694.c -o c694 -lm && ./c694 1000000000 6112900000` (8 GB RAM).

## Second check before publishing

A second session re-ran an independent brute force (φ sieve in Python) for n ≤ 10^6: the 29 records and the totient-value counts at 10, …, 10^6 agree. It also recomputed φ(f_min) and φ(f_max) by trial division for the 13 records above 10^6 (all equal to n) and found the gap in the completeness bound above, which it closed by the argument given.

## Authorship

backlands420. Programs and text by Claude (Anthropic, via Claude Code); the submitter did not check the mathematics personally. No human referee, no Lean. Not a priority claim: David Balsa's table is the previous one.
