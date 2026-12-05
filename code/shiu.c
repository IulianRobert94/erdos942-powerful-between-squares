/* shiu.c -- densities delta_k of {n : h0(n) = k} from Shiu's product formula
   sum_k delta_k z^k = prod_{b squarefree > 1} (1 + (z-1) b^{-3/2})
   (independent Bernoulli(b^{-3/2}) model).  Product over b <= B exactly (degree <= K), tail b > B
   folded in as a Poisson factor exp((z-1) * T), T = sum_{b>B sqfree} b^{-3/2} ~ (6/pi^2) * 2/sqrt(B). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define K 40
int main(int argc,char**argv){
  long B = argc>1 ? atol(argv[1]) : 10000000;
  char *sf = malloc(B+1); memset(sf,1,B+1);
  for(long p=2;p*p<=B;p++) for(long q=p*p;q<=B;q+=p*p) sf[q]=0;
  long double P[K+1]={0}; P[0]=1;              /* distribution of number of successes */
  for(long b=2;b<=B;b++){ if(!sf[b]) continue;
    long double p = 1.0L/(b*sqrtl((long double)b));
    for(int k=K;k>=1;k--) P[k] = P[k]*(1-p) + P[k-1]*p;
    P[0] *= (1-p); }
  long double T = (6.0L/(M_PI*M_PI))*2.0L/sqrtl((long double)B);   /* tail mass */
  long double Q[K+1]={0}, pois[K+1]; pois[0]=expl(-T); for(int k=1;k<=K;k++) pois[k]=pois[k-1]*T/k;
  for(int i=0;i<=K;i++) for(int j=0;i+j<=K;j++) Q[i+j]+=P[i]*pois[j];
  long double mean=0, TL[K+2]; TL[K+1]=0;
  for(int k=K;k>=0;k--) TL[k]=TL[k+1]+Q[k];
  for(int k=0;k<=K;k++) mean+=k*Q[k];
  printf("# B=%ld  tail mass T=%.3Le  mean=%.10Lf (zeta(3/2)/zeta(3)-1 = 1.1732544...)\n",B,T,mean);
  long double ge;
  for(int k=0;k<=24;k++){ ge=TL[k];
    long double V=k, rm = (k>=2)? expl(-1.5L*V*logl(V)) : 1;
    printf("k=%2d delta_k=%.6Le  delta_{>=k}=%.6Le  1/delta_{>=k}=%.4Le  log(delta_{>=k})/(k log k)=%.4Lf\n",
           k,Q[k],ge,1/ge,(k>=2)? logl(ge)/(V*logl(V)) : 0.0L);
    }
  return 0; }
