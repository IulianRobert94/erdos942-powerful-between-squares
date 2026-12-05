\\ r(s^2) for s = primorials (independent enumeration: m1 = a^2 b^3 <= n, test n - m1 powerful by factorisation)
rr(n) = {
  my(c = 0, b3, m);
  forsquarefree(bb = 1, sqrtnint(n, 3), b3 = bb[1]^3;
    for (a = 1, sqrtint(n \ b3), m = a^2 * b3; if (m >= n, break); if (ispowerful(n - m), c++)));
  c;
}
{
my(s = 1, prev = 0);
forprime(p = 2, 17, s *= p; v = rr(s^2);
  printf("s=%d  n=s^2=%d  r(n)=%d  ratio=%s  heuristic 2+2/sqrt(p)=%.3f\n", s, s^2, v, if (prev, v/prev*1., "-"), 2 + 2/sqrt(p));
  prev = v);
}
