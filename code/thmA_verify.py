# Third, independent implementation (pure Python integers) of the Theorem A mechanism, plus verification
# of its conclusion: for every good d, the l numbers a_j^2 b_j^3 are distinct powerful numbers in
# ((d-1)^2, d^2) U (d^2, (d+1)^2), hence h0(d-1) + h0(d) >= l, checked against an independently computed h0.
import sys
from math import isqrt
def squarefree(x):
    p = 2
    while p * p <= x:
        if x % (p * p) == 0: return False
        p += 1
    return True
def powerful(m):
    p = 2
    while p * p <= m:
        if m % p == 0:
            e = 0
            while m % p == 0: m //= p; e += 1
            if e < 2: return False
        p += 1
    return m == 1
def h0(n):   # direct: for each squarefree b>=2 with b^3 < (n+1)^2, the unique candidate a
    c = 0; b = 2
    while b ** 3 < (n + 1) ** 2:
        if squarefree(b):
            a = isqrt(((n + 1) ** 2 - 1) // b ** 3)      # largest a with a^2 b^3 < (n+1)^2
            if a >= 1 and a * a * b ** 3 > n * n: c += 1
        b += 1
    return c
def run(l, N, maxcheck):
    B = []; x = 2
    while len(B) < l:
        if squarefree(x): B.append(x)
        x += 1
    Mj = [isqrt(b ** 3) + 1 for b in B]
    M = 1
    for t in Mj: M *= t
    good = []
    for d in range(1, N):
        A = []
        for b, m in zip(B, Mj):
            b3 = b ** 3; ok = None
            a0 = isqrt(d * d // b3)                       # approx d / b^{3/2}
            for a in range(max(0, a0 - 1), a0 + 3):
                L, R = a * m - 1, a * m + 1
                dm2 = (d * m) ** 2
                if (L < 0 or L * L * b3 < dm2) and dm2 < R * R * b3: ok = a; break
            if ok is None: break
            A.append(ok)
        else:
            good.append((d, A))
    fails = 0
    for d, A in good[:maxcheck]:
        ms = [a * a * b ** 3 for a, b in zip(A, B)]
        assert len(set(ms)) == l
        for m in ms:
            assert powerful(m) and (d - 1) ** 2 < m < (d + 1) ** 2 and m != d * d
        if h0(d - 1) + h0(d) < l: fails += 1
    print("l=%d B=%s M=%d N=%d good=%d bound=%.3f verified(first %d): fails=%d" %
          (l, B, M, N, len(good), (N / M - 1) / 2, min(maxcheck, len(good)), fails))
    return good
run(2, 1000, 10**9)
run(4, 100000, 10**9)
g = run(6, 3000000, 10**9)
print("l=6 good d's:", [d for d, _ in g])
