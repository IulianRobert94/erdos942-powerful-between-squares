# Combine the hcount outputs and compare the empirical distribution of h0(n), n < X, with Shiu's densities.
import sys, re
files = sys.argv[1:-1]; shiu = sys.argv[-1]
hist = {}; first = {}; lst = []; total = 0; ranges = []
for f in files:
    for line in open(f):
        m = re.match(r"HIST (\d+) (\d+) first (\d+)", line)
        if m:
            k, c, fi = map(int, m.groups()); hist[k] = hist.get(k, 0) + c
            first[k] = min(first.get(k, 10**30), fi)
        m = re.match(r"LIST (\d+) (\d+)", line)
        if m: lst.append(tuple(map(int, m.groups())))
        m = re.match(r"RANGE (\d+) (\d+)", line)
        if m: ranges.append(tuple(map(int, m.groups())))
X = sum(b - a for a, b in ranges)
dens = {}
for line in open(shiu):
    m = re.match(r"k=\s*(\d+) delta_k=(\S+)\s+delta_\{>=k\}=(\S+)", line)
    if m: dens[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))
print("n-range covered:", ranges, " total n:", X, " sum of hist:", sum(hist.values()))
print(" k   observed #{n: h0(n)=k}   expected X*delta_k   ratio    first n with h0=k   1/delta_{>=k}")
for k in sorted(hist):
    e = X * dens[k][0]
    print("%2d  %22d  %20.1f  %7.4f  %18d  %14.4g" % (k, hist[k], e, hist[k] / e, first[k], 1 / dens[k][1]))
for k in range(max(hist) + 1, max(hist) + 3):
    print("%2d  %22d  %20.3f   (expected count of n<X with h0>=k: %.3f)" % (k, 0, X * dens[k][0], X * dens[k][1]))
print("n with h0(n) >= 11:", sorted(lst))
