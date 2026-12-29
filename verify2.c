/* Independent second implementation for Erdős #979 k=5 census.
   Different enumeration order (smallest prime outermost, recursion),
   different partition (sum mod 127), qsort instead of radix sort.
   Usage: verify2 X workdir ; writes results2.txt + multi_ge3_2.txt */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/stat.h>
#define NB 127
static uint64_t Xg; static int primes[2000],np; static uint64_t pw[2000];
static FILE*bf[NB]; static char dir[512];
static int cmp(const void*a,const void*b){ uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b; return (x>y)-(x<y); }
static void rec(int depth,int start,uint64_t sum){
  if(depth==5){ if(sum<Xg){ int b=sum%NB; fwrite(&sum,8,1,bf[b]); } return; }
  for(int i=start;i<np;i++){
    uint64_t s=sum+pw[i];
    /* remaining (4-depth) terms are each >= pw[i] */
    if(s+(4-depth)*pw[i]>=Xg) break;
    rec(depth+1,i,s);
  }
}
int main(int argc,char**argv){
  if(argc<3) return 2; Xg=strtoull(argv[1],0,10); snprintf(dir,512,"%s",argv[2]); mkdir(dir,0777);
  static char comp[10001];
  for(int i=2;i<=10000;i++) if(!comp[i]){ primes[np]=i; uint64_t q=i; pw[np]=q*q*q*q*q; np++; if((long long)i*i<=10000) for(int j=i*i;j<=10000;j+=i) comp[j]=1; }
  while(np>0 && pw[np-1]+128>=Xg) np--;
  for(int b=0;b<NB;b++){ char p[640]; snprintf(p,640,"%s/vbucket-%03d.bin",dir,b); bf[b]=fopen(p,"wb"); setvbuf(bf[b],0,_IOFBF,1<<20); }
  rec(0,0,0);
  for(int b=0;b<NB;b++) fclose(bf[b]);
  static const uint64_t TH[3]={1000000000000ULL,10000000000000ULL,100000000000000ULL};
  uint64_t hist[3][64]={0}, least[8]; for(int i=0;i<8;i++) least[i]=UINT64_MAX;
  /* collect (value,mult) for fnv in global sorted order: store multi + use
     per-bucket sorted runs merged via temporary file of pairs sorted by qsort
     on 128-bit key in memory is too big; instead fnv over buckets in mod
     order is NOT comparable. We therefore only output hist/least/multi and
     a bucket-order hash labelled as such. */
  uint64_t total=0; char mp[640]; snprintf(mp,640,"%s/multi_ge3_2.txt",dir); FILE*mf=fopen(mp,"w");
  for(int b=0;b<NB;b++){
    char p[640]; snprintf(p,640,"%s/vbucket-%03d.bin",dir,b);
    struct stat st; if(stat(p,&st)) continue; size_t n=st.st_size/8; if(!n) continue;
    uint64_t*a=malloc(n*8); FILE*f=fopen(p,"rb"); if(fread(a,8,n,f)!=n) return 1; fclose(f);
    qsort(a,n,8,cmp);
    size_t i=0; while(i<n){ size_t j=i+1; while(j<n&&a[j]==a[i])j++; uint64_t v=a[i],m=j-i; total+=m;
      for(int t=0;t<3;t++) if(v<TH[t]&&m<64) hist[t][m]++;
      for(int r=2;r<8;r++) if(m>=(uint64_t)r&&v<least[r]) least[r]=v;
      if(m>=3) fprintf(mf,"%llu %llu\n",(unsigned long long)v,(unsigned long long)m);
      i=j; }
    free(a);
  }
  fclose(mf);
  char rp[640]; snprintf(rp,640,"%s/results2.txt",dir); FILE*rf=fopen(rp,"w");
  fprintf(rf,"X %llu\ntuples %llu\n",(unsigned long long)Xg,(unsigned long long)total);
  for(int t=0;t<3;t++){ fprintf(rf,"hist_below_%llu",(unsigned long long)TH[t]);
    for(int m=1;m<64;m++) if(hist[t][m]) fprintf(rf," %d:%llu",m,(unsigned long long)hist[t][m]);
    fprintf(rf,"\n"); }
  for(int r=2;r<8;r++) if(least[r]!=UINT64_MAX) fprintf(rf,"least_ge_%d %llu\n",r,(unsigned long long)least[r]);
  fclose(rf);
  FILE*ef=fopen(rp,"r"); int ch; while((ch=fgetc(ef))!=EOF) putchar(ch); fclose(ef);
  return 0;
}
