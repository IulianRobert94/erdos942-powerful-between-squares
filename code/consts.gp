\\ constants used in the write-up
default(realprecision, 30);
I1 = intnum(u = 0, [oo, -3/2], log(1 + u^(-3/2)));
print("int_0^oo log(1+u^(-3/2)) du = ", I1, "   2*Pi/sqrt(3) = ", 2*Pi/sqrt(3));
P2 = sum(k = 1, 60, moebius(k)/k * log(zeta(2*k)));
print("prime zeta P(2) = sum_p p^-2 = ", P2);
\\ b_j <= 2j+4 for the j-th squarefree integer > 1, checked directly for j <= 10^6
j = 0; bad = 0; forsquarefree(x = 2, 2*10^6 + 10, j++; if (x[1] > 2*j + 4, bad++); if (j >= 10^6, break)); print("b_j <= 2j+4 violations for j<=10^6: ", bad);
c2 = 3/2*(1 - log(3*sqrt(3)/(4*Pi))); print("c2 = ", c2, "   c1 = 3/2*log(6) = ", 3/2*log(6));
