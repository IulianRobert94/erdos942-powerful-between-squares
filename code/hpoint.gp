\\ Independent PARI computation of h0(n) at selected n (exact integers): for each squarefree b >= 2 with
\\ b^3 < (n+1)^2, the only candidate is a = floor(sqrt(((n+1)^2 - 1) / b^3)); test n^2 < a^2 b^3.
h0(n) = {
  my(c = 0, L = [], hi = (n+1)^2 - 1, b3, a);
  forsquarefree(bb = 2, sqrtnint(hi, 3), b = bb[1]; b3 = b^3; a = sqrtint(hi \ b3);
    if (a >= 1 && a^2 * b3 > n^2, c++; L = concat(L, [[a, b]])));
  [c, L];
}
{
foreach([78102676912, 2015400032, 96738374828, 180469424], n,
  v = h0(n);
  printf("n=%d h0=%d  powerful: %s\n", n, v[1], vector(#v[2], i, v[2][i][1]^2 * v[2][i][2]^3));
  for (i = 1, #v[2], m = v[2][i][1]^2 * v[2][i][2]^3; if (!ispowerful(m) || m <= n^2 || m >= (n+1)^2, error("bad"))));
}
