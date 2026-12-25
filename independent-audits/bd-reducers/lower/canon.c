#include "nauty.h"
#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){
 int n=atoi(argv[1]);
 assert(n>=6 && n<=11);
 DEFAULTOPTIONS_GRAPH(opt);
 opt.getcanon=TRUE;
 nauty_check(WORDSIZE,1,n,NAUTYVERSIONID);
 graph g[11],cg[11];
 int lab[11],ptn[11],orbits[11];
 statsblk stats;
 uint16_t r[11];
 while(fread(r,sizeof(*r)*n,1,stdin)==1){
   unsigned sign=r[0]>>15;r[0]&=32767;
   for(int i=0;i<n;i++){
      g[i]=0;
      for(int j=0;j<n;j++)if(r[i]>>j&1)ADDELEMENT(g+i,j);
   }
   densenauty(g,lab,ptn,orbits,&opt,&stats,1,n,cg);
   assert(!stats.errstatus);
   uint64_t code=0;
   for(int i=1;i<n;i++)for(int j=0;j<i;j++)code=(code<<1)+(ISELEMENT(cg+i,j)?1:0);
   code=2*code+sign;
   if(fwrite(&code,8,1,stdout)!=1)abort();
 }
 assert(feof(stdin));return 0;
}
