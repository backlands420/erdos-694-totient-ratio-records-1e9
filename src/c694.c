// Erdos #694: f_min, f_max (smallest/largest m with phi(m)=n) for all totient values n<=X
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef uint32_t u32;
#define SEG (1u<<18)
static u64*fmn,*fmx;
int main(int argc,char**argv){
  u64 X=strtoull(argv[1],0,10), M=strtoull(argv[2],0,10);
  fmn=malloc(8*(X/2+1)); fmx=calloc(X/2+1,8); if(!fmn||!fmx){puts("mem");return 1;}
  for(u64 i=0;i<=X/2;i++) fmn[i]=UINT64_MAX;
  u32 L=(u32)sqrt((double)M)+10; char*comp=calloc(L+1,1); u32*pr=malloc(4*(L/5+1000)); int np=0;
  for(u32 i=2;i<=L;i++) if(!comp[i]){pr[np++]=i; for(u64 j=(u64)i*i;j<=L;j+=i) comp[j]=1;}
  #pragma omp parallel
  { u64*rem=malloc(8*SEG),*phi=malloc(8*SEG);
    #pragma omp for schedule(dynamic,4)
    for(u64 s=3;s<=M;s+=SEG){
      u32 len=M-s+1<SEG?M-s+1:SEG;
      for(u32 i=0;i<len;i++){rem[i]=s+i;phi[i]=s+i;}
      for(int j=0;j<np;j++){u64 p=pr[j]; if(p*p>s+len) break;
        for(u64 m=(s+p-1)/p*p;m<s+len;m+=p){u32 i=m-s; u64 r=rem[i]; do r/=p; while(r%p==0); rem[i]=r; phi[i]=phi[i]/p*(p-1);}}
      for(u32 i=0;i<len;i++){ u64 m=s+i,f=phi[i]; if(rem[i]>1) f=f/rem[i]*(rem[i]-1);
        if(f<=X){u64 k=f>>1; u64 o=__atomic_load_n(&fmn[k],__ATOMIC_RELAXED);
          while(m<o && !__atomic_compare_exchange_n(&fmn[k],&o,m,1,__ATOMIC_RELAXED,__ATOMIC_RELAXED));
          o=__atomic_load_n(&fmx[k],__ATOMIC_RELAXED);
          while(m>o && !__atomic_compare_exchange_n(&fmx[k],&o,m,1,__ATOMIC_RELAXED,__ATOMIC_RELAXED));}
      }
    }
  }
  // n=1: phi(1)=phi(2)=1
  printf("record n=1 fmin=1 fmax=2 ratio=2.000000000\n");
  double best=2.0; u64 bmin=1,bmax=2, cnt=1, d=10, maxm=2; u64 ndec=0;
  for(u64 n=2;n<=X;n+=2){
    u64 k=n>>1; 
    while(n>d){ printf("upto %llu: totient_values=%llu best_fmin=%llu best_fmax=%llu best=%.9f max_fmax=%llu\n",(unsigned long long)d,(unsigned long long)cnt,(unsigned long long)bmin,(unsigned long long)bmax,best,(unsigned long long)maxm); d*=10; }
    if(!fmx[k]) continue; cnt++; u64 a=fmn[k],b=fmx[k]; if(b>maxm)maxm=b;
    // exact comparison b/a > bmax/bmin
    if((unsigned __int128)b*bmin > (unsigned __int128)bmax*a){bmin=a;bmax=b;best=(double)b/a; printf("record n=%llu fmin=%llu fmax=%llu ratio=%.9f\n",(unsigned long long)n,(unsigned long long)a,(unsigned long long)b,best);}
  }
  printf("upto %llu: totient_values=%llu best_fmin=%llu best_fmax=%llu best=%.9f max_fmax=%llu\n",(unsigned long long)X,(unsigned long long)cnt,(unsigned long long)bmin,(unsigned long long)bmax,best,(unsigned long long)maxm);
}
