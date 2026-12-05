\\ structure of the representations of n = 30030^2 = 901800900 as m1 + m2 (ordered, powerful)
{
n = 901800900;
L = List();
for (b = 1, sqrtnint(n, 3), if (!issquarefree(b), next); b3 = b^3;
  for (a = 1, sqrtint(n \ b3), m = a^2*b3; if (m >= n, break); if (ispowerful(n - m), listput(L, m))));
print("r(n) = ", #L);
G = vector(#L, i, gcd(L[i], n - L[i]));
S = Set(G); print("distinct gcds: ", #S);
C = vector(#S, k, #select(g -> g == S[k], G));
ord = vecsort(C, , 4); print("most common gcds [gcd, count, factor]: ", vector(min(10, #S), k, [S[ord[k]], C[ord[k]], factor(S[ord[k]])]));
P = select(i -> G[i] == 1, [1..#L]); print("primitive reps: ", #P);
for (j = 1, min(8, #P), print("  ", L[P[j]], " = ", factor(L[P[j]]), "   +   ", n - L[P[j]], " = ", factor(n - L[P[j]])));
}
