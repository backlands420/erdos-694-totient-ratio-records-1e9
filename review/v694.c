// Independent check of #694: no phi sieve. Depth-first generation of every m with phi(m)<=X from its prime powers.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef uint32_t u32;
static u64 X,*mn,*mx; static u32*pr; static long np;
static inline void rec(u64 m,u64 f){ if(f&1) { if(f!=1) return; } u64 k=f>>1; if(m<mn[k])mn[k]=m; if(m>mx[k])mx[k]=m; }
static void dfs(u64 m,u64 f,long start){
  for(long i=start;i<np;i++){ u64 p=pr[i]; u64 g=f*(p-1); if(g>X) break;
    u64 mm=m*p; while(g<=X){ rec(mm,g); dfs(mm,g,i+1); g*=p; mm*=p; } }
}
int main(int argc,char**argv){
  X=strtoull(argv[1],0,10); u64 L=X+1;
  unsigned char*c=calloc(L/16+2,1);
  for(u64 i=3;i*i<=L;i+=2) if(!(c[i>>4]>>((i>>1)&7)&1)) for(u64 j=i*i;j<=L;j+=2*i) c[j>>4]|=1<<((j>>1)&7);
  pr=malloc(4*(size_t)(1.3*L/log((double)L)+100)); np=0; pr[np++]=2; for(u64 i=3;i<=L;i+=2) if(!(c[i>>4]>>((i>>1)&7)&1)) pr[np++]=i; free(c);
  mn=malloc(8*(X/2+1)); mx=calloc(X/2+1,8); for(u64 i=0;i<=X/2;i++)mn[i]=UINT64_MAX;
  mn[0]=1; mx[0]=2; // n=1: m=1,2
  // f==1 only for m=1,2 (handled); all other phi values are even
  dfs(1,1,0);
  u64 a0=1,b0=2,cnt=1,d=10; printf("record n=1 fmin=1 fmax=2\n");
  for(u64 n=2;n<=X;n+=2){ u64 k=n>>1; while(n>d){printf("upto %llu totient_values=%llu\n",(unsigned long long)d,(unsigned long long)cnt); d*=10;}
    if(!mx[k])continue; cnt++; if((unsigned __int128)mx[k]*a0>(unsigned __int128)b0*mn[k]){a0=mn[k];b0=mx[k];printf("record n=%llu fmin=%llu fmax=%llu\n",(unsigned long long)n,(unsigned long long)a0,(unsigned long long)b0);} }
  printf("upto %llu totient_values=%llu\n",(unsigned long long)X,(unsigned long long)cnt);
}
