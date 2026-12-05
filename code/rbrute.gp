\\ independent: r(n) = #{(m1,m2) ordered, m1+m2=n, both powerful (1 included)} for n <= 20000
N = 20000; v = vector(N, n, sum(m = 1, n - 1, ispowerful(m) && ispowerful(n - m)));
best = 0; for (n = 1, N, if (v[n] > best, best = v[n]; print("RECORD n=", n, " r=", v[n])));
write("../data/r_gp_2e4.txt", v);
