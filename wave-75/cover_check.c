/* Independent check: does every t-subset of {1..v} lie inside some block of size k?
   usage: cover_check FILE v k t  -> prints blocks, bad blocks, missing t-subsets, total t-subsets */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long long C[80][80];
static unsigned long long rank_sub(int *s, int t){ /* colex rank of sorted subset s (0-based values) */
  unsigned long long r=0; for(int i=0;i<t;i++) r+=C[s[i]][i+1]; return r; }
int main(int argc,char**argv){
  if(argc!=5){fprintf(stderr,"usage\n");return 2;}
  int v=atoi(argv[2]),k=atoi(argv[3]),t=atoi(argv[4]);
  for(int i=0;i<80;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
  unsigned long long total=C[v][t];
  unsigned char *seen=calloc(total,1);
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 2;}
  char line[100000]; long blocks=0,bad=0;
  while(fgets(line,sizeof line,f)){
    int b[200],n=0; char*p=line; char*e;
    while(1){ long x=strtol(p,&e,10); if(e==p)break; b[n++]=(int)x; p=e; }
    if(n==0) continue;
    blocks++;
    int ok=(n==k); for(int i=0;i<n;i++) if(b[i]<1||b[i]>v) ok=0;
    for(int i=1;i<n&&ok;i++) if(b[i]<=b[i-1]) ok=0; /* must be strictly increasing */
    if(!ok){bad++; continue;}
    for(int i=0;i<n;i++) b[i]--; /* 0-based */
    /* enumerate t-subsets of block via index array */
    int idx[32]; for(int i=0;i<t;i++) idx[i]=i;
    while(1){
      int s[32]; for(int i=0;i<t;i++) s[i]=b[idx[i]];
      seen[rank_sub(s,t)]=1;
      int i=t-1; while(i>=0 && idx[i]==n-t+i) i--;
      if(i<0) break; idx[i]++; for(int j=i+1;j<t;j++) idx[j]=idx[j-1]+1;
    }
  }
  unsigned long long missing=0; for(unsigned long long r=0;r<total;r++) if(!seen[r]) missing++;
  printf("v=%d k=%d t=%d blocks=%ld bad_blocks=%ld t_subsets=%llu missing=%llu\n",v,k,t,blocks,bad,total,missing);
  return (bad||missing)?1:0;
}
