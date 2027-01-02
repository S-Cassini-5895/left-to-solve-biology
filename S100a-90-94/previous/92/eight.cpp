// S100a, Round 92. Standalone 8 x 9 proof. Assertion-enabled C++20.
// No files, threads, prior computations or platform services required.
// An open retained assignment exits with code 2. Verify normal exit and PASS.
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
using Board=array<uint8_t,9>;
constexpr int N=77;
using Dom=array<M,N>;
constexpr M bit(int i){return M(1)<<i;}
// One unused column at x=10 prevents horizontal wrapping.
// Physical padded dimensions are 10 columns by 11 rows.
constexpr M valid(int p){
 M s=0;
 for(int y=0;y<11;y++)for(int x=0;x<10;x++)if((x+y)%2==p)s|=bit((11*y+x)/2);
 return s;
}
constexpr M all[]={valid(0),valid(1)};
inline M near(M s,int p){
 M l=s>>(1-p),r=s<<p;
 return (l|r|(s>>(6-p))|(s<<(5+p)))&all[1-p];
}
inline M multi(M s,int p){
 M l=s>>(1-p),r=s<<p;
 M u=s>>(6-p),d=s<<(5+p);
 return ((l&r)|(u&d)|((l|r)&(u|d)))&all[1-p];
}
struct Meta{int i,p,type,c,dist;};
enum{Hydro,Bridge,Exit};
string word;
Meta meta[N];int qnum[2],head;
A lut[9][256];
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
    meta[n]=Meta{i,i%2,role[i],nr[0]+3*nr[1]+6*nr[2],n?i-meta[n-1].i:0};
    if(n&&meta[n].dist>1)assert(role[i]==Exit&&meta[n-1].type==Exit);
    n++;
 }
 assert(n==N&&qnum[0]==4&&qnum[1]==5);
 head=meta[0].i;assert(head==5&&meta[N-1].i==99);
 for(int y=0;y<9;y++)for(int row=0;row<256;row++)for(int x=0;x<8;x++)if(row&(1<<x)){
   int i=(y+1)*11+(x+1);lut[y][row][i%2]|=bit(i/2);
 }
 for(int u=0;u<121;u++)if(u%11<10){
   M r=0;
   for(int v=0;v<121;v++)if(v%11<10&&abs(u%11-v%11)+abs(u/11-v/11)==1)r|=bit(v/2);
   assert(near(bit(u/2),u%2)==r);
 }
}
struct Counts{M total=0,pre=0,prop=0,nodes=0,leaves=0,open=0;};
Counts stats;
// For each color of Q, restrict its possible choices and the opposite H labels.
struct Side {
 M q=0,must=~M(0),perm[12]{};
 M sites[9],flanks[9],force[9];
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
    n=0;
    while(s){
       M z=s&-s;s-=z;
       assert(n<8+p);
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
    M nl=(l|vertical)>>(1-p);
    M nr=(r|vertical)<<p;
    M nu=(u|horizontal)>>(6-p);
    M nd=(d|horizontal)<<(5+p);
    l=nl&allowed;r=nr&allowed;u=nu&allowed;d=nd&allowed;
    return l|r|u|d;
 }
 M step(M allowed,int p){return p?step<1>(allowed):step<0>(allowed);}
};
struct Solver{
 Board rows;
 // Between two retained exits at axial distance exactly the available
 // number of steps, every intervening site on the segment must be free.
 bool collision(const Dom& d){
    int at[121]={},cell[N];
    for(int j=0;j<N;j++){
       assert(has_single_bit(d[j]));
       int t=2*countr_zero(d[j])+meta[j].p;
       assert(t>=0&&t<121&&t%11<10&&!at[t]);
       cell[j]=t;at[t]=meta[j].i+1;
    }
    for(int j=1;j<N;j++)if(meta[j].dist>1){
       int len=meta[j].dist,a=cell[j-1],b=cell[j];
       int dx=b%11-a%11,dy=b/11-a/11;
       if((dx&&dy)||abs(dx)+abs(dy)!=len)continue;
       for(int i=1;i<len;i++){
          int t=a+(b-a)/len*i;
          if(!at[t])continue;
          cout<<"collision";
          for(int r:rows)cout<<" "<<r;
          cout<<" forced "<<meta[j-1].i+1+i<<" occupied "<<at[t]
              <<" at "<<t%11-1<<" "<<t/11-1<<endl;
          return true;
       }
    }
    return false;
 }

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
   for(;;){
      bool changed=false;
      Direction path;path.reset(d[0]);
      for(int j=1;j<N;j++){
         M cur;
         if(meta[j].dist==1)cur=path.step(d[j],meta[j-1].p);
         else{cur=d[j]&spread(d[j-1],meta[j-1].p,meta[j].dist);path.reset(cur);}
         if(!cur)return 0;
         if(cur!=d[j])d[j]=cur,changed=true;
      }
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
          return !collision(d);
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
    for(int y=0;y<9;y++){
       for(int p=0;p<2;p++)h[p]|=lut[y][b[y]][p];
    }
    assert(popcount(h[0])==28&&popcount(h[1])==27);
    Side side[2];
    for(int p=0;p<2;p++){
       if(!side[p].build(p,h))return 0;
       air[p]=all[p]^h[p];must[p]=side[p].must;
    }
    A exitmask{};
    for(int p=0;p<2;p++)exitmask[p]=air[p]&~must[p]&near(h[1-p],1-p);
    for(int j=0;j<N;j++){
       auto m=meta[j];int p=m.p;
       d[j]=m.type==Hydro?side[1-p].perm[m.c]:m.type==Bridge?side[p].q:exitmask[p];
       if(!d[j])return false;
    }
    ++stats.pre;
    return dfs(d,0);
 }
};
ostream& operator<<(ostream&o,Counts c){
 return o<<"total "<<c.total<<" pre "<<c.pre<<" branch "<<c.prop<<" nodes "<<c.nodes<<" leaves "<<c.leaves<<" open "<<c.open;
}
namespace box {
// S100a 8 x 9 audit. H rows first, fixed checkerboard phase zero.
// C++20, no external tables. Intended to be run with assertions enabled.
#ifdef NDEBUG
#error Assertions must be enabled.
#endif
using namespace std;
using U = uint64_t;
constexpr int W=8, T=9, M=1<<W, ALL=M-1, need_edges=88;
constexpr int bad=-1000;
inline int pop(int b) { return __builtin_popcount(unsigned(b)); }
inline int first(int b) { assert(b); return __builtin_ctz(unsigned(b)); }
inline int black(int y) { return y%2 ? 170 : 85; }  // x+y even
inline int runs(int a){return pop(a & ~(a<<1));}
inline int added(int a,int b){return pop(a&b)+pop(b&(b>>1));}
struct Choice {int bound, extra, row, left0, left1;};
struct Node {
    int upper=bad;
    vector<Choice> list;
};
Node dp[T+1][M][9][10];
// dp[y][a][i][j] = maximum additional H edges after y rows have been set,
// with a the last row and i,j remaining vacancies of the respective colors.
// Include the edge across the join from a to the next row. No lower bound
// on vacancy degrees nor upper bound on H interior counts enters this DP.
void prepare_edges() {
    for(int a=0;a<M;a++)dp[T][a][0][0].upper=0;
    for(int y=T-1;y>=0;y--)for(int a=0;a<M;a++)
      for(int i=0;i<=8;i++)for(int j=0;j<=9;j++){
        auto &d=dp[y][a][i][j];
        for(int b=0;b<M;b++){
            if((y==0||y==T-1)&&!b)continue; // tight top and bottom
            int i2=i-pop((~b)&black(y)), j2=j-pop((~b)&(ALL^black(y)));
            if(i2<0||j2<0)continue;
            int after=dp[y+1][b][i2][j2].upper;
            if(after==bad)continue;
            int more=added(a,b), ub=more+after;
            d.upper=max(d.upper,ub);
            d.list.push_back({ub,more,b,i2,j2});
        }
        sort(d.list.begin(),d.list.end(),[](auto a,auto b){
            return a.bound==b.bound?a.row<b.row:a.bound>b.bound;
        });
      }
}
// Generate both orientations from the same store. Each end has four rows plus
// the shared middle row, which has even index in both directions.
struct Item{uint32_t rows; unsigned data; int cost;};
struct Group{unsigned key; int start,len,cost;};
struct Bucket{
 vector<Item> items;
 vector<Group> groups;
 void seal(){
   sort(items.begin(),items.end(),[](Item a,Item b){return a.cost==b.cost ? a.data<b.data : a.cost>b.cost;});
   for(int i=0,j;i<int(items.size());i=j){
      j=i+1;
      while(j<int(items.size())&&items[j].data==items[i].data&&items[j].cost==items[i].cost)++j;
      groups.push_back({items[i].data,i,j-i,items[i].cost});
   }
 }
};
Bucket storeMid[256][9][10];
inline unsigned features(int a,int b,int c,int y){
 int u=(b<<1)&255,v=b>>1;
 int low=255&~(b|(a&c)|(u&v)|((a|c)&(u|v)));
 int in=a&b&c&u&v;
 int k=black(y);
 return pop(low&k)+(pop(low&~k)<<4)+(pop(in&k)<<8)+(pop(in&~k)<<13);
}
inline bool valid4(unsigned d){
 return (d&15)<=4&&((d>>4)&15)<=4&&((d>>8)&31)<=13&&((d>>13)&31)<=14;
}
void build(int y,int prev,int i,int j,int e,unsigned packed,unsigned data){
 for(auto t:dp[y][prev][i][j].list){
    if(e+t.bound<88)break;
    int r=t.row;
    unsigned more=data;
    if(y){
       int prior=y>1? (packed>>((y-2)*8))&255:0;
       more+=features(prior,prev,r,y-1);
       if(!valid4(more))continue;
    }
    if(y==4){
       int cost=e+pop(prev&r);
       unsigned touch=(packed|(packed>>8)|(packed>>16)|(packed>>24))&129;
       // bits 0..7 inner row, 8..25 counters, 26..27 left/right hits
       unsigned key=prev|(more<<8)|((touch&1)<<26)|((touch>>7)<<27);
       storeMid[r][i][j].items.push_back({packed,key,cost});
    }else build(y+1,r,t.left0,t.left1,e+t.extra,packed|(unsigned(r)<<(y*8)),more);
 }
}
U total=0,fixes=0,blanks=0,canonical=0;
U hist[23][9][10]{};
void emit(uint32_t x,uint32_t y,int m,int p,unsigned d){
 Board b;
 for(int j=0;j<4;j++){
   b[j]=uint8_t(x>>(8*j));
   b[8-j]=uint8_t(y>>(8*j));
 }
 b[4]=m;
 for(int k=0;k<4;k++)if(b[k]!=b[8-k]){
    if(b[k]>b[8-k])reverse(b.begin(),b.end());
    break;
 }
 U weight=1+(x!=y);
 total+=weight;fixes+=(x==y);blanks+=weight*(find(b.begin(),b.end(),0)!=b.end());
 hist[p][8-(d&15)][9-((d>>4)&15)]+=weight;
 ++canonical;
#ifndef CENSUS_ONLY
 Solver solver; Dom domains;
 ++stats.total;
 if(solver.solve(b,domains)){
   cerr<<"OPEN";for(int r:b)cerr<<" "<<r;cerr<<endl;exit(2);
 }
#endif
}
void combine(){
 for(int m=0;m<256;m++)for(int i=0;i<9;i++)for(int j=0;j<10;j++){
   auto& s=storeMid[m][i][j];
   if(!s.items.empty())s.seal();
 }
 for(int m=0;m<256;m++){
   int edge=pop(m&(m>>1));
   for(int i=0;i<9;i++)for(int j=0;j<10;j++){
      int u=8+pop((255^m)&85)-i,v=9+pop((255^m)&170)-j;
      if(u>8||v>9||u<i||(u==i&&v<j))continue;
      auto &s=storeMid[m][i][j],&t=storeMid[m][u][v];
      for(auto &a:s.groups)for(auto &b:t.groups){
         int e=a.cost+b.cost+edge;
         if(e<88)break;
         if(&s==&t && a.start>b.start)continue;
         if(((a.key|b.key)>>26|(m&1)|((m>>7)<<1))!=3)continue;
         unsigned d=((a.key>>8)&262143)+((b.key>>8)&262143);
         if(!valid4(d))continue;
         d+=features(a.key&255,m,b.key&255,4);
         if(!valid4(d))continue;
         assert(e<=110);
         for(int l=a.start;l<a.start+a.len;l++){
            int first=(&a==&b?l:b.start);
            for(int k=first;k<b.start+b.len;k++)
               emit(s.items[l].rows,t.items[k].rows,m,110-e,d);
         }
      }
   }
   if(m%32==31)cerr<<m<<" of 255, boards "<<canonical<<", CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
 }
}
}
int main(){
 word="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
 init();
 const Board positives[]={{{239,155,15,190,191,251,127,237,175}},{{126,255,127,245,247,235,98,230,239}},{{239,255,127,174,239,127,90,127,13}},{{206,255,167,205,197,191,255,251,126}},{{223,119,249,72,249,255,255,189,215}},{{255,118,245,191,255,111,107,123,30}},{{255,118,245,191,255,111,107,126,27}},{{246,255,249,159,254,127,245,239,3}},{{245,255,250,159,254,127,245,131,219}},{{221,127,127,95,103,127,91,123,222}},{{127,247,157,127,223,222,7,159,239}},{{96,222,223,189,255,250,239,254,187}},{{255,245,126,111,79,62,55,126,255}},{{126,255,246,223,251,160,249,253,221}},{{6,181,255,234,239,127,254,251,223}},{{227,194,237,251,110,223,255,191,247}}};
 static_assert(size(positives)==16);
 for(auto b:positives){Solver s;Dom d;assert(s.solve(b,d));}
 stats={};
 cout<<"PASS 16 positive controls"<<endl;
 using namespace box;
 prepare_edges();
 build(0,0,8,9,0,0,0);
 combine();
 for(int p=0;p<=22;p++)for(int a=4;a<=8;a++)for(int b=5;b<=9;b++){
   if(hist[p][a][b])cout<<"bin "<<p<<" "<<a<<" "<<b<<" "<<hist[p][a][b]<<endl;
 }
 cout<<"boards "<<total<<" fixed "<<fixes<<" blank "<<blanks<<" representatives "<<canonical<<endl;
 assert(total==880166516&&fixes==1112&&blanks==7492&&canonical==440083814);
#ifdef CENSUS_ONLY
 cout<<"Only geometry checked"<<endl;
#else
 cout<<stats<<endl;
 assert(stats.total==canonical&&stats.leaves==6);
 cout<<"PASS S100a 8x9 exclusion"<<endl;
#endif
}
