\\ brute force: h0(n) = #{m powerful : n^2 < m < (n+1)^2}, n = 1..3000, via ispowerful (factorisation)
N = 3000; bad = 0;
v = readvec("../data/h_c_1e6_vals.txt");
for (n = 1, N, c = sum(m = n^2 + 1, (n+1)^2 - 1, ispowerful(m)); if (c != v[n], bad++; print("MISMATCH ", n, " ", c, " ", v[n])));
print("checked n<=", N, " mismatches=", bad);
