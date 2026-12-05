rr(n) = {
  my(c = 0, b3, m);
  forsquarefree(bb = 1, sqrtnint(n, 3), b3 = bb[1]^3;
    for (a = 1, sqrtint(n \ b3), m = a^2 * b3; if (m >= n, break); if (ispowerful(n - m), c++)));
  c;
}
{ s = 9699690; v = rr(s^2); printf("s=%d  n=s^2=%d  r(n)=%d  ratio to r(510510^2)=798: %.4f  heuristic 2+2/sqrt(19)=%.3f\n", s, s^2, v, v/798., 2+2/sqrt(19)); }
