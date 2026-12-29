/* Erdős #979, k=5: exact census of U5(n) for n < X.
   U5(n) = #{p1<=p2<=p3<=p4<=p5 primes : sum p_i^5 = n}.
   Fresh implementation (av4, 2026-12-29). Enumerates every unordered
   prime 5-tuple with sum < X, buckets sums by high bits into files
   (checkpoint after each largest-prime index, with bucket file sizes,
   so a killed run resumes by truncating partial bucket data), then
   radix-sorts each bucket and counts runs.
   Usage: census X workdir          (enumerate + finalise)
          census X workdir finalise (finalise only) */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/stat.h>

#define NB 128
#define BUFSZ 8192
static uint64_t Xglob;
static int primes[2000], np;
static uint64_t pw[2000];
static FILE *bf[NB];
static uint64_t buf[NB][BUFSZ];
static int bufn[NB];
static uint64_t tuples;
static char dir[512];

static void flushb(int b){ if(bufn[b]){ fwrite(buf[b],8,bufn[b],bf[b]); bufn[b]=0; } }
static void emit(uint64_t s){
  int b=(int)(s>>40); if(b>=NB) b=NB-1;
  buf[b][bufn[b]++]=s; tuples++;
  if(bufn[b]==BUFSZ) flushb(b);
}
static void path(char*out,const char*name){ snprintf(out,640,"%s/%s",dir,name); }

static void checkpoint(int next_i5){
  char p[640],tmp[640]; path(p,"checkpoint.txt"); path(tmp,"checkpoint.tmp");
  for(int b=0;b<NB;b++){ flushb(b); fflush(bf[b]); }
  FILE*f=fopen(tmp,"w");
  fprintf(f,"X %llu\nnext_i5 %d\ntuples %llu\nsizes",(unsigned long long)Xglob,next_i5,(unsigned long long)tuples);
  for(int b=0;b<NB;b++){ struct stat st; char bp[640]; char nm[64]; snprintf(nm,64,"bucket-%03d.bin",b); path(bp,nm); stat(bp,&st); fprintf(f," %lld",(long long)st.st_size); }
  fprintf(f,"\n"); fclose(f); rename(tmp,p);
}

int main(int argc,char**argv){
  if(argc<3){ fprintf(stderr,"usage: census X workdir [finalise]\n"); return 2; }
  Xglob=strtoull(argv[1],0,10); snprintf(dir,512,"%s",argv[2]);
  int finalise_only = argc>3 && !strcmp(argv[3],"finalise");
  mkdir(dir,0777);
  /* primes by simple sieve */
  static char comp[10001];
  for(int i=2;i<=10000;i++) if(!comp[i]){ primes[np]=i; uint64_t q=i; pw[np]=q*q*q*q*q; np++; if((long long)i*i<=10000) for(int j=i*i;j<=10000;j+=i) comp[j]=1; }
  while(np>0 && pw[np-1]+4*32>=Xglob) np--; /* largest prime that can appear */
  printf("X=%llu primes_usable=%d largest=%d\n",(unsigned long long)Xglob,np,primes[np-1]); fflush(stdout);

  if(!finalise_only){
    int start_i5=0; tuples=0;
    char cp[640]; path(cp,"checkpoint.txt");
    FILE*cf=fopen(cp,"r");
    long long sizes[NB]; int have=0;
    if(cf){
      unsigned long long cx; int ni; unsigned long long ct;
      if(fscanf(cf,"X %llu\nnext_i5 %d\ntuples %llu\nsizes",&cx,&ni,&ct)==3 && cx==Xglob){
        have=1; start_i5=ni; tuples=ct;
        for(int b=0;b<NB;b++) if(fscanf(cf," %lld",&sizes[b])!=1) have=0;
      }
      fclose(cf);
    }
    for(int b=0;b<NB;b++){
      char bp[640],nm[64]; snprintf(nm,64,"bucket-%03d.bin",b); path(bp,nm);
      if(have){ if(truncate(bp,(off_t)sizes[b])!=0){ /* may not exist if size 0 */ } bf[b]=fopen(bp,"ab"); }
      else bf[b]=fopen(bp,"wb");
      if(!bf[b]){ perror(bp); return 1; }
      bufn[b]=0;
    }
    if(have) printf("resuming at i5=%d tuples=%llu\n",start_i5,(unsigned long long)tuples);
    for(int i5=start_i5;i5<np;i5++){
      uint64_t s5=pw[i5]; if(s5+4*32>=Xglob) break;
      for(int i4=0;i4<=i5;i4++){
        uint64_t s54=s5+pw[i4]; if(s54+3*32>=Xglob) break;
        for(int i3=0;i3<=i4;i3++){
          uint64_t s543=s54+pw[i3]; if(s543+2*32>=Xglob) break;
          for(int i2=0;i2<=i3;i2++){
            uint64_t s5432=s543+pw[i2]; if(s5432+32>=Xglob) break;
            int lim=i2;
            while(lim+1<=i2 && s5432+pw[lim+1]<Xglob) lim++;
            /* i1 ranges 0..min(i2, max with sum<X): pw increasing */
            int hi=i2; while(hi>=0 && s5432+pw[hi]>=Xglob) hi--;
            for(int i1=0;i1<=hi;i1++) emit(s5432+pw[i1]);
          }
        }
      }
      checkpoint(i5+1);
      printf("i5=%d p=%d tuples=%llu\n",i5,primes[i5],(unsigned long long)tuples); fflush(stdout);
    }
    for(int b=0;b<NB;b++){ flushb(b); fclose(bf[b]); }
  }

  /* finalise: radix sort each bucket, count runs */
  static const uint64_t TH[3]={1000000000000ULL,10000000000000ULL,100000000000000ULL};
  uint64_t hist[3][64]; memset(hist,0,sizeof hist);
  uint64_t least[8]; for(int i=0;i<8;i++) least[i]=UINT64_MAX;
  uint64_t fnv=1469598103934665603ULL;
  char mp[640]; path(mp,"multi_ge3.txt"); FILE*mf=fopen(mp,"w");
  uint64_t total=0;
  for(int b=0;b<NB;b++){
    char bp[640],nm[64]; snprintf(nm,64,"bucket-%03d.bin",b); path(bp,nm);
    struct stat st; if(stat(bp,&st)!=0) continue;
    size_t n=st.st_size/8; if(!n) continue;
    uint64_t *a=malloc(n*8), *c=malloc(n*8);
    FILE*f=fopen(bp,"rb"); if(fread(a,8,n,f)!=n){ fprintf(stderr,"short read %s\n",bp); return 1; } fclose(f);
    for(int pass=0;pass<4;pass++){
      static size_t cnt[65536]; memset(cnt,0,sizeof cnt);
      for(size_t i=0;i<n;i++) cnt[(a[i]>>(16*pass))&65535]++;
      size_t sum=0; for(int i=0;i<65536;i++){ size_t t=cnt[i]; cnt[i]=sum; sum+=t; }
      for(size_t i=0;i<n;i++){ uint64_t v=a[i]; c[cnt[(v>>(16*pass))&65535]++]=v; }
      uint64_t *tmp=a; a=c; c=tmp;
    }
    size_t i=0;
    while(i<n){
      size_t j=i+1; while(j<n && a[j]==a[i]) j++;
      uint64_t v=a[i], m=j-i; total+=m;
      for(int t=0;t<3;t++) if(v<TH[t] && m<64) hist[t][m]++;
      for(int r=2;r<8;r++) if(m>=(uint64_t)r && v<least[r]) least[r]=v;
      if(m>=3) fprintf(mf,"%llu %llu\n",(unsigned long long)v,(unsigned long long)m);
      fnv^=v; fnv*=1099511628211ULL; fnv^=m; fnv*=1099511628211ULL;
      i=j;
    }
    free(a); free(c);
  }
  fclose(mf);
  char rp[640]; path(rp,"results.txt"); FILE*rf=fopen(rp,"w");
  fprintf(rf,"X %llu\ntuples %llu\nfnv_distinct %016llx\n",(unsigned long long)Xglob,(unsigned long long)total,(unsigned long long)fnv);
  for(int t=0;t<3;t++){
    fprintf(rf,"hist_below_%llu",(unsigned long long)TH[t]);
    for(int m=1;m<64;m++) if(hist[t][m]) fprintf(rf," %d:%llu",m,(unsigned long long)hist[t][m]);
    fprintf(rf,"\n");
  }
  for(int r=2;r<8;r++) if(least[r]!=UINT64_MAX) fprintf(rf,"least_ge_%d %llu\n",r,(unsigned long long)least[r]);
  fclose(rf);
  /* echo */
  FILE*ef=fopen(rp,"r"); int ch; while((ch=fgetc(ef))!=EOF) putchar(ch); fclose(ef);
  return 0;
}
