/* Greedy redundancy pruning for covering designs.
   usage: prune IN OUT v k t  -> drops every block whose t-subsets are all covered >=2 times by the blocks kept so far.
   prints: in_blocks kept_blocks dropped. Output file is then checked with cover_check. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long long C[80][80];
static unsigned long long rank_sub(const int *s,int t){unsigned long long r=0;for(int i=0;i<t;i++)r+=C[s[i]][i+1];return r;}
int main(int argc,char**argv){
  if(argc!=6){fprintf(stderr,"usage: prune IN OUT v k t\n");return 2;}
  int v=atoi(argv[3]),k=atoi(argv[4]),t=atoi(argv[5]);
  for(int i=0;i<80;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
  unsigned long long total=C[v][t];
  unsigned int *cnt=calloc(total,sizeof(unsigned int));
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 2;}
  int cap=1<<20; int *blk=malloc((size_t)cap*k*sizeof(int)); long nb=0, in=0;
  char line[100000];
  while(fgets(line,sizeof line,f)){
    int b[200],n=0; char*p=line,*e;
    while(1){long x=strtol(p,&e,10); if(e==p)break; b[n++]=(int)x; p=e;}
    if(n!=k) continue;
    in++;
    if(nb==cap){cap*=2; blk=realloc(blk,(size_t)cap*k*sizeof(int));}
    for(int i=0;i<k;i++) blk[nb*k+i]=b[i]-1;
    nb++;
  }
  fclose(f);
  char *keep=malloc(nb); memset(keep,1,nb);
  /* count coverage of all blocks */
  for(long j=0;j<nb;j++){
    int idx[32]; for(int i=0;i<t;i++) idx[i]=i;
    while(1){int s[32]; for(int i=0;i<t;i++) s[i]=blk[j*k+idx[i]];
      cnt[rank_sub(s,t)]++;
      int i=t-1; while(i>=0 && idx[i]==k-t+i) i--; if(i<0) break; idx[i]++; for(int q=i+1;q<t;q++) idx[q]=idx[q-1]+1;}
  }
  long dropped=0;
  for(long j=0;j<nb;j++){
    int idx[32]; for(int i=0;i<t;i++) idx[i]=i; int removable=1;
    while(1){int s[32]; for(int i=0;i<t;i++) s[i]=blk[j*k+idx[i]];
      if(cnt[rank_sub(s,t)]<2){removable=0;break;}
      int i=t-1; while(i>=0 && idx[i]==k-t+i) i--; if(i<0) break; idx[i]++; for(int q=i+1;q<t;q++) idx[q]=idx[q-1]+1;}
    if(removable){
      keep[j]=0; dropped++;
      int idx2[32]; for(int i=0;i<t;i++) idx2[i]=i;
      while(1){int s[32]; for(int i=0;i<t;i++) s[i]=blk[j*k+idx2[i]]; cnt[rank_sub(s,t)]--;
        int i=t-1; while(i>=0 && idx2[i]==k-t+i) i--; if(i<0) break; idx2[i]++; for(int q=i+1;q<t;q++) idx2[q]=idx2[q-1]+1;}
    }
  }
  FILE*o=fopen(argv[2],"w"); if(!o){perror("out");return 2;}
  for(long j=0;j<nb;j++) if(keep[j]){ for(int i=0;i<k;i++) fprintf(o,"%d ",blk[j*k+i]+1); fprintf(o,"\n"); }
  fclose(o);
  printf("in_blocks=%ld kept=%ld dropped=%ld\n",in,nb-dropped,dropped);
  return 0;
}
