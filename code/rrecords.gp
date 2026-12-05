\\ Independent re-check of r(n) at the record values found by rcount.c, and split into
\\ (both summands squares) vs (at least one non-square powerful summand).
rr(n) = {
  my(c = 0, cs = 0, b3, m);
  forsquarefree(bb = 1, sqrtnint(n, 3), b = bb[1]; b3 = b^3;
    for (a = 1, sqrtint(n \ b3), m = a^2 * b3; if (m >= n, break);
      if (ispowerful(n - m), c++; if (b == 1 && issquare(n - m), cs++))));
  [c, cs];
}
{
recs = readvec("../data/r_records.txt"); bad = 0;
for (i = 1, #recs, n = recs[i][1]; v = rr(n); if (v[1] != recs[i][2], bad++);
  printf("n=%d  r(n)=%d  [C: %d]  both squares: %d  other: %d  n=%s\n", n, v[1], recs[i][2], v[2], v[1]-v[2], factor(n)));
print("mismatches: ", bad);
}
