/* hcount.c -- exact count of h0(n) = #{powerful m : n^2 < m < (n+1)^2} for nstart <= n < nend.
   Every powerful m is uniquely a^2 b^3 with b squarefree; m non-square <=> b >= 2.
   For each squarefree b >= 2 and each a with a^2 b^3 in (n0^2, n1^2) we put m in its window n = isqrt(m).
   All membership tests are exact in unsigned __int128.
   Usage: hcount nstart nend [listthreshold]
   Output: histogram of h0, first n for each value, and all n with h0 >= listthreshold. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;

static u64 isqrt128(u128 m) {           /* floor(sqrt(m)), exact */
    long double s = sqrtl((long double)m);
    u64 r = (u64)s;
    while ((u128)r * r > m) r--;
    while ((u128)(r + 1) * (r + 1) <= m) r++;
    return r;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: hcount nstart nend [thr]\n"); return 1; }
    u64 nstart = strtoull(argv[1], 0, 10), nend = strtoull(argv[2], 0, 10);
    int thr = argc > 3 ? atoi(argv[3]) : 100;
    if (nstart < 1) nstart = 1;
    /* squarefree sieve up to bmax with bmax^3 < nend^2 */
    u64 bmax = (u64)cbrtl((long double)nend * (long double)nend) + 2;
    while ((u128)bmax * bmax * bmax >= (u128)nend * nend) bmax--;
    unsigned char *sf = malloc(bmax + 1);
    memset(sf, 1, bmax + 1);
    for (u64 p = 2; p * p <= bmax; p++) for (u64 q = p * p; q <= bmax; q += p * p) sf[q] = 0;
    const u64 S = 1ull << 27;
    unsigned char *cnt = malloc(S);
    u64 hist[64] = {0}, first[64] = {0};
    for (u64 n0 = nstart; n0 < nend; n0 += S) {
        u64 n1 = n0 + S < nend ? n0 + S : nend;           /* block [n0,n1) : m in (n0^2, n1^2) */
        memset(cnt, 0, n1 - n0);
        u128 lo = (u128)n0 * n0, hi = (u128)n1 * n1;
        for (u64 b = 2; b <= bmax; b++) {
            if (!sf[b]) continue;
            u128 b3 = (u128)b * b * b;
            if (b3 >= hi) break;
            long double lam = sqrtl((long double)b3);
            /* smallest a>=1 with a^2 b3 > lo */
            u64 a = (u64)((long double)n0 / lam);
            if (a < 1) a = 1;
            while (a > 1 && (u128)(a - 1) * (a - 1) * b3 > lo) a--;
            while ((u128)a * a * b3 <= lo) a++;
            for (;; a++) {
                u128 m = (u128)a * a * b3;
                if (m >= hi) break;
                u64 n = (u64)((long double)a * lam);
                if (!((u128)n * n < m && m < (u128)(n + 1) * (n + 1))) n = isqrt128(m);
                cnt[n - n0]++;
            }
        }
        for (u64 i = 0; i < n1 - n0; i++) {
            int k = cnt[i];
            hist[k]++;
            if (!first[k]) first[k] = n0 + i;
            if (k >= thr) printf("LIST %llu %d\n", (unsigned long long)(n0 + i), k);
        }
    }
    for (int k = 0; k < 64; k++) if (hist[k]) printf("HIST %d %llu first %llu\n", k, (unsigned long long)hist[k], (unsigned long long)first[k]);
    printf("RANGE %llu %llu bmax %llu\n", (unsigned long long)nstart, (unsigned long long)nend, (unsigned long long)bmax);
    return 0;
}
