/* rcount.c -- r(n) = 1_A*1_A(n) = #{(m1,m2) : m1+m2 = n, m1,m2 >= 1 powerful} (ordered pairs; 1 is powerful)
   for 1 <= n <= X.  Also r_sq(n) = pairs with both m1, m2 perfect squares.
   Usage: rcount X thr  -> histogram of r, records (first n with new maximum), list of n with r >= thr. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64;
static int cmpu(const void*a,const void*b){ u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y; }
int main(int argc,char**argv){
  u64 X=strtoull(argv[1],0,10); int thr=atoi(argv[2]);
  /* powerful numbers <= X as a^2 b^3, b squarefree */
  u64 cap=4*(u64)sqrt((double)X)+100, np=0; u64 *P=malloc(cap*sizeof(u64));
  u64 bmax=(u64)cbrt((double)X)+2; char*sf=malloc(bmax+1); memset(sf,1,bmax+1);
  for(u64 p=2;p*p<=bmax;p++) for(u64 q=p*p;q<=bmax;q+=p*p) sf[q]=0;
  for(u64 b=1;b<=bmax;b++){ if(!sf[b]) continue; u64 b3=b*b*b; if(b3>X) break;
     for(u64 a=1; a*a*b3<=X; a++) P[np++]=a*a*b3; }
  qsort(P,np,sizeof(u64),cmpu);
  for(u64 i=1;i<np;i++) if(P[i]==P[i-1]){ fprintf(stderr,"dup\n"); return 1; }
  uint16_t *r=calloc(X+1,sizeof(uint16_t));
  for(u64 i=0;i<np;i++) for(u64 j=0;j<np && P[i]+P[j]<=X;j++) r[P[i]+P[j]]++;
  u64 hist[4096]={0}; int best=0;
  for(u64 n=1;n<=X;n++){ int v=r[n]; if(v<4096) hist[v]++;
     if(v>best){ best=v; printf("RECORD n=%llu r=%d\n",(unsigned long long)n,v); }
     if(thr>=0 && v>=thr) printf("LIST n=%llu r=%d\n",(unsigned long long)n,v); if(thr<0) printf("V %d\n",v); }
  for(int k=0;k<4096;k++) if(hist[k]) printf("HIST %d %llu\n",k,(unsigned long long)hist[k]);
  printf("X=%llu  #powerful<=X: %llu  max r = %d\n",(unsigned long long)X,(unsigned long long)np,best);
  return 0; }
