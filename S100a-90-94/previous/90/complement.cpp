// 6 x 11 geometry census from K and independent choices by color.
// C++20. A bit b=3*y+floor(x/2) addresses one square in a given color.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <string>
#ifdef NDEBUG
#error Run with assertions enabled.
#endif
using U = uint64_t;
using std::popcount;
constexpr int W=6, T=11, N=33;
constexpr U bit(int k) {return U(1)<<k;}
constexpr U all=bit(N)-1;
int col(int i) {return i%6%2 ^ (i/6%2);}
int slot(int i) {return i/2;}
int id(int color,int b) {return 2*b+(color^(b/3%2));}
U nbr[2][N];
void setup(){
  for(int i=0;i<W*T;++i){
    assert(i==id(col(i),slot(i)));
    for(int j=0;j<W*T;++j)
      if(abs(i%W-j%W)+abs(i/W-j/W)==1){
        assert(col(i)!=col(j));
        nbr[col(i)][slot(i)] |= bit(slot(j));
      }
  }
}
U one(U &s){U low=s&-s;s^=low;return low;}
U adj(int c,U singleton){return nbr[c][std::countr_zero(singleton)];}
bool connected(U a,U b){
  U v=a&-a,w=0;
  for(;;){
    U nv=v,nw=w;
    for(U r=v;r;)nw |= adj(0,one(r))&b;
    for(U r=w;r;)nv |= adj(1,one(r))&a;
    if(nv==v&&nw==w)return a==v&&b==w;
    v=nv;w=nw;
  }
}
static_assert(std::endian::native==std::endian::little);
static_assert(sizeof(U)==8);
U binom[67][12]{};
FILE* output=nullptr;
void pascal(){
 for(int n=0;n<=66;++n){
   binom[n][0]=1;
   for(int k=1;k<=std::min(n,11);++k)binom[n][k]=binom[n-1][k-1]+binom[n-1][k];
 }
 assert(binom[66][11]<=std::numeric_limits<U>::max()/64);
}
void emit(U outside0,U outside1,U q0,U q1){
 if(!output)return;
 int v[11],idx[2],n=0;
 for(int color=0;color<2;++color){
    U t=(color?outside1|q1:outside0|q0);
    while(t)v[n++]=id(color,std::countr_zero(one(t)));
 }
 assert(n==11);
 std::sort(v,v+n);
 int a=id(0,std::countr_zero(outside0)),b=id(1,std::countr_zero(outside1));
 U r=0;int m=0;
 for(int i=0;i<n;++i){
    if(v[i]==a||v[i]==b)idx[m++]=i;
    r+=binom[v[i]][i+1];
 }
 assert(m==2&&r<binom[66][11]);
 U j=binom[idx[1]][2]+idx[0];
 U key=r*64+j;
 if(fwrite(&key,sizeof key,1,output)!=1){perror("write");exit(1);}
}
struct Stats {
 U masks=0,connected=0,forK[23]{},forP[23]{},pairs[23][23]{};
 U first=0,withOdd=0,tryOdd=0;
} S;
struct Search {
 U K0,K1,Q0,evenCap[3];
 int pK;
 U odd[3];
 U initialI0;
 U dKeven[3];
 void found(U Q1,int p,U interior0,int in1){
   assert(popcount(Q0)==4&&popcount(Q1)==5);
   assert(popcount(interior0)<=13&&in1<=14&&in1>=0);
   ++S.pairs[pK][p];++S.forP[p];
   emit(all^K0,all^K1,Q0,Q1);
 }
 void last(U candidates,U Q1,int remain,int budget,U interior0,int in1,U zero,U unit,U two){
    if(in1-14>budget/2 || popcount(candidates)<remain || popcount(interior0)>13+2*remain+budget)return;
    if(remain==0){
      if(popcount(interior0)<=13&&in1<=14)found(Q1,22-budget,interior0,in1);
      return;
    }
    int mincost=std::max(0,remain-popcount(candidates&odd[0]))+
                std::max(0,remain-popcount(candidates&(odd[0]|odd[1])));
    if(mincost>budget)return;
    while(candidates){
      U next=one(candidates);
      int cost=(odd[1]&next)?1:((odd[2]&next)?2:0);
      if(cost>budget)continue;
      U neighbors=adj(1,next);
      if(neighbors&zero)continue;
      ++S.tryOdd;
      last(candidates,Q1|next,remain-1,budget-cost,interior0&~neighbors,in1-int(cost==2),
        zero|(neighbors&unit),(unit&~neighbors)|(neighbors&two),two&~neighbors);
    }
 }
 void second(U q,int p){
    ++S.first;
    int budget=22-p;
    U h0=K0^q;
    initialI0=dKeven[2]&h0;
    if(popcount(initialI0)>13+10+budget)return;
    Q0=q;
    for(int d=0;d<=2;++d){odd[d]=0;evenCap[d]=dKeven[d]&q;}
    for(U t=K1;t;){
      U b=one(t);
      int d=popcount(adj(1,b)&h0);
      if(d>=2)odd[d-2]|=b;
    }
    int in1=popcount(odd[2]);
    if(in1>14+budget/2)return;
    ++S.withOdd;
    U candidates=odd[0];
    if(budget>=1)candidates|=odd[1];
    if(budget>=2)candidates|=odd[2];
    last(candidates,0,5,budget,initialI0,in1,evenCap[0],evenCap[1],evenCap[2]);
 }
 void first(U available,U selected,int remain,int p){
    if(!remain){second(selected,p);return;}
    while(available){
       U b=one(available);
       int z=p+popcount(adj(0,b)&K1)-2;
       if(z<=22)first(available,selected|b,remain-1,z);
    }
 }
 void start(int a,int b){
   ++S.masks;K0=all^bit(a);K1=all^bit(b);
   if(!connected(K0,K1))return;
   ++S.connected;
   pK=128;
   for(U& v:dKeven)v=0;
   for(U s=K0;s;){
     U z=one(s);
     int d=popcount(adj(0,z)&K1);
     pK-=d;
     if(d>=2)dKeven[d-2]|=z;
   }
   assert(pK>=17&&pK<=21);
   ++S.forK[pK];
   first(dKeven[0]|dKeven[1]|dKeven[2],0,4,pK);
 }
};
int main(int argc,char** argv){
 if(argc>2){fprintf(stderr,"Usage: %s [records.bin]\n",argv[0]);return 2;}
 if(argc==2){
   output=fopen(argv[1],"wb");
   if(!output){perror("open");return 1;}
 }
 pascal();setup();Search t{};
 for(int a=0;a<N;++a)for(int b=0;b<N;++b)t.start(a,b);
 printf("ordered omitted K pairs %lu connected %lu even sets %lu workable %lu steps %lu\n",S.masks,S.connected,S.first,S.withOdd,S.tryOdd);
 if(output&&fclose(output)){perror("close");return 1;}
 U z=0;
 for(int k=17;k<=21;k++){
    printf("K %d masks %lu |",k,S.forK[k]);
    for(int p=17;p<=22;p++)printf(" %lu",S.pairs[k][p]);
    puts("");
 }
 for(int p=17;p<=22;p++){printf("p %d -> %lu\n",p,S.forP[p]);z+=S.forP[p];}
 printf("ALL %lu CPU %.4f\n",z,double(clock())/CLOCKS_PER_SEC);
}
