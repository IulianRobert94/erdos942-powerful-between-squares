# Independent check of h0(n) = #{powerful m : n^2 < m < (n+1)^2} for 1 <= n < N.
# Different parametrisation from hcount.c: powerful m = u * r^2 with u squarefree and u | r
# (u = product of primes with odd exponent).  We enumerate r and squarefree divisors u of r.
import sys
from math import isqrt
N = int(sys.argv[1])
X = N * N                      # need m < N^2  (windows n < N)
R = isqrt(X) + 1
# smallest-prime-factor sieve up to R
spf = list(range(R + 1))
for p in range(2, isqrt(R) + 1):
    if spf[p] == p:
        for q in range(p * p, R + 1, p):
            if spf[q] == q: spf[q] = p
h = [0] * N
for r in range(1, R + 1):
    # squarefree divisors u of r with u > 1 and u*r^2 < X
    lim = (X - 1) // (r * r)
    if lim < 2: continue
    primes = []
    t = r
    while t > 1:
        p = spf[t]; primes.append(p)
        while t % p == 0: t //= p
    divs = [1]
    for p in primes:
        divs += [d * p for d in divs if d * p <= lim]
    for u in divs:
        if u == 1 or u > lim: continue
        m = u * r * r
        n = isqrt(m)
        if n * n == m: raise SystemExit("unexpected square")
        if 1 <= n < N: h[n] += 1
out = open(sys.argv[2], "w")
for n in range(1, N): out.write("%d %d\n" % (n, h[n]))
out.close()
from collections import Counter
c = Counter(h[1:])
print(sorted(c.items()))
