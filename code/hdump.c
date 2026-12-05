/* hdump: same algorithm as hcount.c but prints h0(n) for every n in [1,N) (for cross-checks) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 isqrt128(u128 m){ long double s=sqrtl((long double)m); u64 r=(u64)s; while((u128)r*r>m) r--; while((u128)(r+1)*(r+1)<=m) r++; return r; }
int main(int argc,char**argv){ u64 N=strtoull(argv[1],0,10); unsigned char*c=calloc(N,1);
 u64 bmax=(u64)cbrtl((long double)N*N)+2; while((u128)bmax*bmax*bmax>=(u128)N*N) bmax--;
 unsigned char*sf=malloc(bmax+1); memset(sf,1,bmax+1);
 for(u64 p=2;p*p<=bmax;p++) for(u64 q=p*p;q<=bmax;q+=p*p) sf[q]=0;
 for(u64 b=2;b<=bmax;b++){ if(!sf[b]) continue; u128 b3=(u128)b*b*b;
   for(u64 a=1;;a++){ u128 m=(u128)a*a*b3; if(m>=(u128)N*N) break; u64 n=isqrt128(m); if(n>=1&&n<N) c[n]++; } }
 for(u64 n=1;n<N;n++) printf("%llu %d\n",(unsigned long long)n,c[n]); return 0; }
