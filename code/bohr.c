/* bohr.c -- Theorem A check.  b_1..b_l = first l squarefree integers > 1, lambda_j = b_j^{3/2},
   M_j = floor(lambda_j) + 1, M = prod M_j.  Counts d in [1,N) with ||d/lambda_j|| < 1/M_j for all j
   (exact test in __int128:  exists a >= 0 with (a M_j - 1)^2 b^3 < d^2 M_j^2 < (a M_j + 1)^2 b^3,
   the left inequality read as 'true' when a M_j - 1 < 0), compares with the lemma bound (N/M - 1)/2,
   and prints the first good d's with the powerful numbers a_j^2 b_j^3 they produce.
   Usage: bohr l N [nprint] */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef unsigned __int128 u128; typedef __int128 i128; typedef uint64_t u64;
static u64 isqrt128(u128 m){ long double s=sqrtl((long double)m); u64 r=(u64)s; while((u128)r*r>m) r--; while((u128)(r+1)*(r+1)<=m) r++; return r; }
static int issf(u64 x){ for(u64 p=2;p*p<=x;p++) if(x%(p*p)==0) return 0; return 1; }
int main(int argc,char**argv){
  int l=atoi(argv[1]); u64 N=strtoull(argv[2],0,10); int np=argc>3?atoi(argv[3]):5;
  u64 b[64],Mj[64]; long double lam[64]; long double M=1; int k=0;
  for(u64 x=2;k<l;x++) if(issf(x)){ b[k]=x; Mj[k]=isqrt128((u128)x*x*x)+1; lam[k]=sqrtl((long double)x*x*x); M*=Mj[k]; k++; }
  printf("l=%d  b =",l); for(int j=0;j<l;j++) printf(" %llu",(unsigned long long)b[j]);
  printf("\nM_j ="); for(int j=0;j<l;j++) printf(" %llu",(unsigned long long)Mj[j]); printf("\nM = %.0Lf\n",M);
  u64 good=0; int printed=0;
  for(u64 d=1; d<N; d++){
    int ok=1; u64 a[64];
    for(int j=0;j<l && ok;j++){
      u128 b3=(u128)b[j]*b[j]*b[j];
      u64 a0=(u64)floorl((long double)d/lam[j]); int found=0;
      for(u64 aa=(a0>0?a0-1:0); aa<=a0+2 && !found; aa++){
        u128 dm2=(u128)d*Mj[j]; dm2*=dm2;
        i128 L=(i128)aa*Mj[j]-1; u128 R=(u128)aa*Mj[j]+1;
        int left = (L<0) ? 1 : ((u128)L*(u128)L*b3 < dm2);
        int right = dm2 < R*R*b3;
        if(left&&right){ found=1; a[j]=aa; }
      }
      ok=found;
    }
    if(ok){ good++;
      if(printed<np){ printed++;
        printf("good d=%llu :",(unsigned long long)d);
        for(int j=0;j<l;j++){ u128 m=(u128)a[j]*a[j]*b[j]*b[j]*b[j]; u64 n=isqrt128(m);
          printf(" [b=%llu a=%llu window n=%llu]",(unsigned long long)b[j],(unsigned long long)a[j],(unsigned long long)n); }
        printf("\n"); }
    }
  }
  long double bound=((long double)N/M-1)/2;
  printf("N=%llu  good d in [1,N): %llu   lemma lower bound (N/M-1)/2 = %.3Lf   ratio good/(N/M) = %.4Lf\n",
     (unsigned long long)N,(unsigned long long)good,bound,(long double)good/((long double)N/M));
  return 0; }
