#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* usage: cov v k t file ; checks every t-subset of 1..v lies in some block */
static unsigned long long C[80][80];
int v,k,t;
unsigned long long rank_(int *c){ /* colex rank of sorted t-subset c[0]<...<c[t-1], values 1..v */
  unsigned long long r=0; for(int i=0;i<t;i++) r+=C[c[i]-1][i+1]; return r; }
int main(int argc,char**argv){
  v=atoi(argv[1]);k=atoi(argv[2]);t=atoi(argv[3]);
  for(int n=0;n<80;n++){C[n][0]=1;for(int r=1;r<80;r++)C[n][r]= n==0?0: C[n-1][r-1]+C[n-1][r];}
  unsigned long long N=C[v][t];
  unsigned char *bits=calloc(N/8+1,1);
  FILE*f=fopen(argv[4],"r"); if(!f){perror("open");return 1;}
  static char line[4096]; long nb=0,bad=0;
  while(fgets(line,sizeof line,f)){
    int b[64],m=0; char*p=line; char*e;
    while(1){ long x=strtol(p,&e,10); if(e==p)break; if(m<64)b[m]=(int)x; m++; p=e; }
    if(m==0) continue;
    if(m!=k){bad++;continue;}
    /* sort, check distinct, range */
    int ok=1; for(int i=0;i<k&&ok;i++){ if(b[i]<1||b[i]>v) ok=0; }
    for(int i=1;i<k&&ok;i++) for(int j=0;j<i;j++) if(b[i]==b[j]) ok=0;
    if(!ok){bad++;continue;}
    /* sort ascending */
    for(int i=1;i<k;i++){int x=b[i],j=i-1; while(j>=0&&b[j]>x){b[j+1]=b[j];j--;} b[j+1]=x;}
    nb++;
    /* enumerate t-subsets of block */
    int idx[16]; for(int i=0;i<t;i++) idx[i]=i;
    while(1){
      int c[16]; for(int i=0;i<t;i++) c[i]=b[idx[i]];
      unsigned long long r=rank_(c); bits[r>>3]|=(1u<<(r&7));
      int i=t-1; while(i>=0 && idx[i]==k-t+i) i--; if(i<0)break;
      idx[i]++; for(int j=i+1;j<t;j++) idx[j]=idx[j-1]+1;
    }
  }
  /* count missing */
  unsigned long long miss=0; int c[16]; for(int i=0;i<t;i++) c[i]=i+1;
  while(1){
    unsigned long long r=rank_(c); if(!(bits[r>>3]&(1u<<(r&7)))) miss++;
    int i=t-1; while(i>=0 && c[i]==v-t+i+1) i--; if(i<0)break;
    c[i]++; for(int j=i+1;j<t;j++) c[j]=c[j-1]+1;
  }
  printf("%s v=%d k=%d t=%d blocks=%ld bad_lines=%ld subsets=%llu missing=%llu\n",argv[4],v,k,t,nb,bad,N,miss);
  return 0;
}
