\\ Independent check of the Bohr-set counts of bohr.c (Theorem A), using 60-digit reals.
default(realprecision, 60);
bohrcount(l, N) = {
  my(B = List(), x = 2, lam, Mj, M, good = 0, ok, t);
  while (#B < l, if (issquarefree(x), listput(B, x)); x++);
  lam = vector(l, j, B[j]^(3/2)); Mj = vector(l, j, sqrtint(B[j]^3) + 1); M = prod(j = 1, l, Mj[j]);
  for (d = 1, N - 1,
    ok = 1;
    for (j = 1, l, t = d / lam[j]; if (abs(t - round(t)) >= 1 / Mj[j], ok = 0; break));
    if (ok, good++));
  print("l=", l, " B=", Vec(B), " M=", M, " N=", N, " good=", good, " bound=", (N/M - 1)/2.);
}
bohrcount(2, 1000);
bohrcount(4, 100000);
bohrcount(6, 3000000);
