#include <cstdlib>
#include <cstring>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cassert>
#include <ctime>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using M=uint64_t;
using A=array<M,2>;
#ifndef WIDTH
#define WIDTH 8
#endif
#ifndef PHASE
#define PHASE 0
#endif
constexpr int w=WIDTH, ht=18-w, ph=PHASE, stride=w+2;
static_assert((w==8||w==9)&&(ph==0||ph==1));
using Board=array<uint16_t,ht>;
constexpr int N=77;
using Dom=array<M,N>;
constexpr M bit(int i){return M(1)<<i;}
// The padded grid starts at (0,0). Even stride needs the row to recover x parity.
constexpr int xy(int k,int p){
 if constexpr(w==9)return 2*k+(p^ph);
 return 2*k+((k/5+p+ph)%2);
}
constexpr M valid(int p,int excl=-1,int parity=-1){
 M s=0;
 for(int y=0;y<ht+2;y++)for(int x=0;x<stride;x++)if(x!=excl&&(x+y+ph)%2==p&&(parity<0||x%2==parity))s|=bit((stride*y+x)/2);
 return s;
}
constexpr M all[]={valid(0),valid(1)}, canL[]={valid(0,0),valid(1,0)}, canR[]={valid(0,w+1),valid(1,w+1)};
constexpr M oddX[]={valid(0,-1,1),valid(1,-1,1)};
inline M west(M s,int p){
 if constexpr(w==9)return (s&canL[p])>>(1-(p^ph));
 return (s&oddX[p])|((s&~oddX[p]&canL[p])>>1);
}
inline M east(M s,int p){
 if constexpr(w==9)return (s&canR[p])<<(p^ph);
 return (s&~oddX[p])|((s&oddX[p]&canR[p])<<1);
}
inline M north(M s,int p){return s>>(w==8?5:6-(p^ph));}
inline M south(M s,int p){return s<<(w==8?5:5+(p^ph));}
inline M near(M s,int p){
 return (west(s,p)|east(s,p)|north(s,p)|south(s,p))&all[1-p];
}
inline M multi(M s,int p){
 M l=west(s,p),r=east(s,p),u=north(s,p),d=south(s,p);
 return ((l&r)|(u&d)|((l|r)&(u|d)))&all[1-p];
}
struct Meta{int i,p,type,c,dist;};
enum{Hydro,Bridge,Exit};
string word;
Meta meta[N];int qnum[2],head;
A lut[ht][1<<w];
void init(){
 assert(word=="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH");
 int role[100];
 for(int i=0;i<100;i++){
   bool u=i>0&&word[i-1]=='H',v=i<99&&word[i+1]=='H';
   role[i]=word[i]=='H'?Hydro:u&&v?Bridge:u||v?Exit:-1;
 }
 int n=0;
 for(int i=0;i<100;i++)if(role[i]>=0){
    int nr[3]{};
    for(int j:{i-1,i+1})if(j>=0&&j<100&&role[j]>=0)nr[role[j]]++;
    if(role[i]==Bridge)qnum[i%2]++;
    if(role[i]==Hydro)assert(nr[1]<=1&&nr[2]<=1);
    assert(n<N);meta[n]=Meta{i,i%2,role[i],nr[0]+3*nr[1]+6*nr[2],n?i-meta[n-1].i:0};
    if(n&&meta[n].dist>1)assert(role[i]==Exit&&meta[n-1].type==Exit);
    n++;
 }
 assert(n==N&&qnum[0]==4&&qnum[1]==5);
 head=meta[0].i;assert(head==5&&meta[N-1].i==99);
 for(int y=0;y<ht;y++)for(int row=0;row<(1<<w);row++)for(int x=0;x<w;x++)if(row&(1<<x)){
   int i=(y+1)*stride+(x+1);lut[y][row][(x+y+ph)%2]|=bit(i/2);
 }
 for(int u=0;u<(stride*(ht+2));u++)if(u%stride<w+2){
   M r=0;
   for(int v=0;v<(stride*(ht+2));v++)if(v%stride<w+2&&abs(u%stride-v%stride)+abs(u/stride-v/stride)==1)r|=bit(v/2);
   int p=(u/stride+u%stride+ph)%2;assert(xy(u/2,p)==u&&near(bit(u/2),p)==r);
 }
}
struct Counts{M total=0,pre=0,prop=0,nodes=0,leaves=0;};
thread_local Counts stats;
// For each color of Q, restrict its possible choices and the opposite H labels.
struct Side {
 M q=0,must=~M(0),perm[12]{};
 M sites[14],flanks[14],force[14];
 M hh[3],hydro,possible,interior;
 int p,n;
 void visit(int a,int rem,M marked,M can,M req){
    if(!rem){
       if(popcount(can)<2*qnum[p])return;
       M out=near(possible&~marked,p);
       if(popcount(can)==2*qnum[p])req=can;
       M ok=hydro&~req;
       M T=out&ok&hh[1],mixed=out&can;
       if(popcount(T)<5||popcount(mixed)<1+p)return;
       M plain=ok,flank=can;
       if(popcount(T)==5){plain&=~T;flank&=~T;mixed&=~T;}
       if(popcount(mixed)<1+p)return;
       if(popcount(mixed)==1+p){plain&=~mixed;flank&=~mixed;T&=~mixed;}
       if(popcount(interior)==14-p)plain&=interior;
       q|=marked;must&=marked;
       perm[2]|=plain&hh[2];
       perm[1]|=plain&hh[1];
       perm[4]|=flank&hh[1];
       perm[7]|=T;
       perm[9]|=mixed;
       return;
    }
    for(int k=a;k<=n-rem;k++)if(!(req&force[k]))
       visit(k+1,rem-1,marked|sites[k],can|flanks[k],req|force[k]);
 }
 bool build(int parity,const A& h){
    p=parity;
    hydro=h[1-p];possible=all[p]^h[p];
    interior=hydro&~near(possible,p);
    hh[0]=all[1-p];hh[1]=near(h[p],p);hh[2]=multi(h[p],p);
    M s=multi(hydro,1-p)&possible;
    {
      M l=west(hydro,1-p),r=east(hydro,1-p);
      M u=north(hydro,1-p),d=south(hydro,1-p);
      M extra=(l&r&(u|d))|(u&d&(l|r));
      M doubles=s&~extra;
      M collisions=hydro&multi(doubles,p);
      int omit=popcount(s)-qnum[p];if(omit<0)return false;
      if(popcount(collisions)>2*omit)return false;
      if(!omit){
         visit(0,0,s,hydro&near(s,p),hydro&near(doubles,p));
         return q;
      }
      if(omit==1){
         for(M z=s;z;z&=z-1){
           M one=z&-z;
           if(collisions&&(!(one&doubles)||(collisions&~near(one,p))||(hydro&multi(doubles&~one,p))))continue;
           M qq=s^one;
           visit(0,0,qq,hydro&near(qq,p),hydro&near(doubles&~one,p));
         }
         return q;
      }
    }
    n=0;
    while(s){
       M z=s&-s;s-=z;
       assert(n<14);
       sites[n]=z;flanks[n]=near(z,p)&hydro;
       force[n]=popcount(flanks[n])==2?flanks[n]:0;
       n++;
    }
    visit(0,qnum[p],0,0,0);
    return q;
 }
};
// Four possible directions of arrival at a retained sequence label.
struct Direction {
 M l,r,u,d;
 void reset(M domain){l=r=u=d=domain;}
 template<int p>M step(M allowed){
    M horizontal=l|r,vertical=u|d;
    M nl=west(l|vertical,p);
    M nr=east(r|vertical,p);
    M nu=north(u|horizontal,p);
    M nd=south(d|horizontal,p);
    l=nl&allowed;r=nr&allowed;u=nu&allowed;d=nd&allowed;
    return l|r|u|d;
 }
 M step(M allowed,int p){return p?step<1>(allowed):step<0>(allowed);}
};
struct Solver{
 Board rows;
 A h,air,must;
 M spread(M d,int p,int steps)const{
   d=near(d,p);
   for(int k=1;k<steps;k++){
      p^=1;
      d=near(d&air[p],p);
   }
   return d;
 }
 bool dfs(Dom &d,int depth){
   ++stats.nodes;
   bool first=depth==0;
   for(;;){
      bool changed=false;
      Direction path;path.reset(d[0]);
      if(!first)
      for(int j=1;j<N;j++){
         M cur;
         if(meta[j].dist==1)cur=path.step(d[j],meta[j-1].p);
         else{cur=d[j]&spread(d[j-1],meta[j-1].p,meta[j].dist);path.reset(cur);}
         if(!cur)return 0;
         if(cur!=d[j])d[j]=cur,changed=true;
      }
      first=false;
      A seen{},twice{},used{},q{};
      path.reset(d[N-1]);
      for(int j=N-1;j>=0;j--){
         int p=meta[j].p;
         M cur=d[j];
         if(j+1<N){
            if(meta[j+1].dist==1)cur=path.step(cur,meta[j+1].p);
         else{cur&=spread(d[j+1],meta[j+1].p,meta[j+1].dist);path.reset(cur);}
            if(!cur)return 0;
            if(cur!=d[j])d[j]=cur,changed=true;
         }
         if(meta[j].type==Bridge)q[p]|=cur;
         if(has_single_bit(cur)){
           if(cur&used[p])return 0;
           used[p]|=cur;
         }
         twice[p]|=seen[p]&cur;seen[p]|=cur;
      }
      A unique{},restrictQ{};
      for(int k=0;k<2;k++){
         if((must[k]&~q[k])||(h[k]&~seen[k]))return 0;
         int count=popcount(q[k]);
         if(count<qnum[k])return 0;
         restrictQ[k]=count==qnum[k]?q[k]:must[k];
         unique[k]=(h[k]|restrictQ[k])&~twice[k];
      }
      int pick=-1,best=100;
      for(int j=0;j<N;j++)if(!has_single_bit(d[j])){
         int p=meta[j].p;
         M required=unique[p]&d[j];
         if(required&&!has_single_bit(required))return 0;
         M cur=required?required:d[j]&~used[p];
         if(meta[j].type==Exit)cur&=~restrictQ[p];
         if(!cur)return 0;
         if(cur!=d[j])d[j]=cur,changed=true;
         int amount=popcount(cur);
         if(amount>1&&amount<best)best=amount,pick=j;
      }
      if(changed)continue;
      if(pick<0){
          ++stats.leaves;
          #pragma omp critical(leaf_report)
          {
            cout<<"leaf";
            for(int r:rows)cout<<" "<<r;
            cout<<" |";
            for(int k=0;k<N;k++)cout<<" "<<xy(countr_zero(d[k]),meta[k].p);
            cout<<endl;
          }
          return false;
      }
      if(depth==0)++stats.prop;
      for(M s=d[pick];s;s&=s-1){
         Dom child=d;child[pick]=s&-s;
         if(dfs(child,depth+1)){d=child;return 1;}
      }
      return 0;
   }
 }
 bool solve(const Board& b,Dom &d){
    rows=b;h={0,0};
    for(int y=0;y<ht;y++){
       for(int p=0;p<2;p++)h[p]|=lut[y][b[y]][p];
    }
    assert(popcount(h[0])==28&&popcount(h[1])==27);
    Side side[2];
    for(int p=0;p<2;p++){
       if(!side[p].build(p,h))return 0;
       air[p]=all[p]^h[p];must[p]=side[p].must;
    }
    Direction path;A exitmask{};
    for(int p=0;p<2;p++)exitmask[p]=air[p]&~must[p]&near(h[1-p],1-p);
    {
       // A17 and A89 each need different T and F neighbors. The F
       // then belongs to Q19 and Q87 respectively.
       M T=side[0].perm[7],F=side[0].perm[4],A0=side[1].perm[2];
       M pair=A0&near(T,1)&near(F,1)&multi(T|F,1);
       if(popcount(pair)<2)return 0;
       M nextF=F&near(pair,0);
       if(popcount(nextF)<2||popcount(T&near(pair,0))<2||popcount(side[0].q&near(nextF,1))<2)return 0;
    }
    {
       // Q87 and labels 82–90.
       M m=side[0].perm[9];
       M R=side[1].perm[7]&near(side[0].perm[2],1);
       R=near(R,0)&exitmask[1];
       R=near(R,1)&exitmask[0];
       m&=near(R,0);
       M t=side[0].perm[7],f=side[0].perm[4];
       M a=side[1].perm[2]&near(t,1)&near(f,1)&multi(t|f,1);
       f&=near(a,0);
       if(!(side[0].q&near(m,1)&near(f,1)&multi(m|f,1)))return false;
    }
    for(int j=0;j<N;j++){
       auto m=meta[j];int p=m.p;
       d[j]=m.type==Hydro?side[1-p].perm[m.c]:m.type==Bridge?side[p].q:exitmask[p];
       if(!j)path.reset(d[0]);
       else if(m.dist==1)d[j]=path.step(d[j],1-p);
       else{
         d[j]&=spread(d[j-1],meta[j-1].p,m.dist);
         path.reset(d[j]);
       }
       if(!d[j])return false;
    }
    ++stats.pre;
    return dfs(d,0);
 }
};
ostream& operator<<(ostream&o,Counts c){
 return o<<"total "<<c.total<<" pre "<<c.pre<<" branch "<<c.prop<<" nodes "<<c.nodes<<" leaves "<<c.leaves;
}
