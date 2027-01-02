// S100a Round 93. Compile twice with g++ -std=c++20 -O3 -march=native
// and either -DPHASE=0 or -DPHASE=1. Each binary runs serially.
// No external input or precomputed tables. Check exit code and final PASS.
#include <bits/stdc++.h>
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
#ifndef PHASE
#error Compile once with -DPHASE=0 and once with -DPHASE=1
#endif
constexpr int w=7,ht=11,ph=PHASE;
static_assert(ph==0||ph==1);
using Board=array<uint8_t,ht>;
constexpr int N=77;
using Dom=array<M,N>;
constexpr M bit(int i){return M(1)<<i;}
// The offset of (x,y) is 9*(y+1)+x+1. Color = offset parity XOR ph.
// Prevent wrap-around explicitly, including when the padded width equals 9.
constexpr M valid(int p,int excl=-1){
 M s=0;
 for(int y=0;y<ht+2;y++)for(int x=0;x<w+2;x++)if(x!=excl&&(x+y+ph)%2==p)s|=bit((9*y+x)/2);
 return s;
}
constexpr M all[]={valid(0),valid(1)}, canL[]={valid(0,0),valid(1,0)}, canR[]={valid(0,w+1),valid(1,w+1)};
inline M west(M s,int p){return (s&canL[p])>>(1-(p^ph));}
inline M east(M s,int p){return (s&canR[p])<<(p^ph);}
inline M north(M s,int p){return s>>(5-(p^ph));}
inline M south(M s,int p){return s<<(4+(p^ph));}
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
   int i=(y+1)*9+(x+1);lut[y][row][(i%2)^ph]|=bit(i/2);
 }
 for(int u=0;u<(9*(ht+2));u++)if(u%9<w+2){
   M r=0;
   for(int v=0;v<(9*(ht+2));v++)if(v%9<w+2&&abs(u%9-v%9)+abs(u/9-v/9)==1)r|=bit(v/2);
   assert(near(bit(u/2),(u%2)^ph)==r);
 }
}
struct Counts{M total=0,pre=0,prop=0,nodes=0,leaves=0;};
Counts stats;
// For each color of Q, restrict its possible choices and the opposite H labels.
struct Side {
 M q=0,must=~M(0),perm[12]{};
 M sites[12],flanks[12],force[12];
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
       assert(n<12);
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
 // The true location of P75 must be a free neighbor of P76 within
 // Manhattan radius 9 of P66. These are unprojected retained sites.
 bool impossible75(const Dom& d){
   bool used[117]{};int a=-1,b=-1;
   for(int j=0;j<N;j++){
      assert(has_single_bit(d[j]));
      int t=2*countr_zero(d[j])+(meta[j].p^ph);
      assert(t>=0&&t<117&&!used[t]);used[t]=true;
      if(meta[j].i==65)a=t;
      if(meta[j].i==75)b=t;
   }
   assert(a>=0&&b>=0);
   for(auto step:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
      int x=b%9+step.first,y=b/9+step.second;
      if(abs(x-a%9)+abs(y-a/9)>9)continue;
      if(x<0||x>=9||y<0||y>=13||!used[9*y+x])return false;
   }
   return true;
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
          if(!impossible75(d))return true;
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

#define HOOK
namespace geo {
void visit(const ::Board& b,FILE*);


// S100a 7 x 11 audit. H rows first, both phases.
// C++20, no external tables. Intended to be run with assertions enabled.
#ifdef NDEBUG
#error Assertions must be enabled.
#endif
using namespace std;
using U = uint64_t;
constexpr int W=7, T=11, M=1<<W, ALL=M-1, need_edges=88;
constexpr int bad=-1000;
inline int pop(int b) { return __builtin_popcount(unsigned(b)); }
inline int first(int b) { assert(b); return __builtin_ctz(unsigned(b)); }
int phase,V0,V1;
inline int black(int y) { return (y+phase)%2 ? 42 : 85; }
inline int runs(int a){return pop(a & ~(a<<1));}
inline int added(int a,int b){return pop(a&b)+pop(b&(b>>1));}
struct Choice {int bound, extra, row, left0, left1;};
struct Node {
    int upper=bad;
    vector<Choice> list;
};
Node dp[T+1][M][12][13];
// dp[y][a][i][j] = maximum additional H edges after y rows have been set,
// with a the last row and i,j remaining vacancies of the respective colors.
// Include the edge across the join from a to the next row. No lower bound
// on vacancy degrees nor upper bound on H interior counts enters this DP.
void prepare_edges() {
    for(int a=0;a<M;a++)dp[T][a][0][0].upper=0;
    for(int y=T-1;y>=0;y--)for(int a=0;a<M;a++)
      for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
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
inline unsigned features(int a,int b,int c,int y){
 int u=b<<1,v=b>>1;
 int low=127&~(b|(a&c)|(u&v)|((a|c)&(u|v)));
 int in=a&b&c&u&v;
 int k=black(y);
 return pop(low&k)+(pop(low&~k)<<4)+(pop(in&k)<<8)+(pop(in&~k)<<13);
}
inline bool valid4(unsigned d){
 return (d&15)<=unsigned(V0-4)&&((d>>4)&15)<=unsigned(V1-5)&&((d>>8)&31)<=13&&((d>>13)&31)<=14;
}
template<class Put> void build(Put& put,int y,int prev,int i,int j,int e,U packed,unsigned data,unsigned used,unsigned blank){
 for(auto t:dp[y][prev][i][j].list){
    if(e+t.bound<88)break;
    int r=t.row;
    unsigned more=data;
    if(y){
       int prior=y>1? (packed>>((y-2)*7))&127:0;
       more+=features(prior,prev,r,y-1);
       if(!valid4(more))continue;
    }
    if(y==5){
       int cost=e+pop(prev&r);
       put(r,i,j,packed,prev,more,used,blank,cost);
    }else build(put,y+1,r,t.left0,t.left1,e+t.extra,packed|(U(r)<<(y*7)),more,used|r,blank+(!r));
 }
}
void prepare(int ph){
 phase=ph;V0=11-phase;V1=11+phase;
 prepare_edges();
}

using Board=array<uint8_t,11>;
struct Item {U key,rows;};
struct Group {U key; int pos,n;};
struct Bucket{
 vector<Item> items;
 vector<Group> g;
 void seal(){
   sort(items.begin(),items.end(),[](const auto& a,const auto& b){
      return a.key==b.key?a.rows<b.rows:a.key<b.key;
   });
   for(int i=0,j;i<int(items.size());i=j){
      j=i+1;
      while(j<int(items.size())&&items[j].key==items[i].key)++j;
      g.push_back({items[i].key,i,j-i});
   }
 }
};
Bucket storeMid[128][12][13];
int reflected[128];
U prefixes[128];
U choose[13][13];
void collect(int m,int i,int j,U packed,int prev,unsigned data,unsigned used,unsigned blank,int cost){
 ++prefixes[m];
 if(m>reflected[m])return;
 assert(prev<128&&data<262144&&used<128&&blank<=5&&cost<=70);
 // Last half-row, packed counters, occupied columns, number of empty rows, decreasing score.
 U key=U(prev)|(U(data)<<7)|(U(used)<<25)|(U(blank)<<32)|(U(70-cost)<<35);
 storeMid[m][i][j].items.push_back({key,packed});
}
void init(int p){
 prepare(p);
 for(int m=0;m<128;m++)for(int z=0;z<7;z++)reflected[m]=(reflected[m]<<1)|((m>>z)&1);
 choose[0][0]=1;
 for(int n=1;n<=12;n++){
    choose[n][0]=1;
    for(int k=1;k<=n;k++)choose[n][k]=choose[n-1][k]+choose[n-1][k-1];
 }
 build(collect,0,0,V0,V1,0,0,0,0,0);
}
using Count=array<U,2>;
struct Stat {
 U pref=0,groups=0,canonical=0,allfixed=0;
 Count fixed[4]{},rmiss[6]{},cmiss[4]{},both{},center{};
 U hist[23][12][13]{};
 void save(U n,U count,int flags,int br,int bc,bool central,int p,int x,int y){
   U q=n*count;
   for(int i=0;i<4;i++)if(flags>>i&1){fixed[i][0]+=n;fixed[i][1]+=q;}
   if(flags==15)allfixed+=n;
   rmiss[br][0]+=n;rmiss[br][1]+=q;
   cmiss[bc][0]+=n;cmiss[bc][1]+=q;
   if(br&&bc){both[0]+=n;both[1]+=q;}
   if(central){center[0]+=n;center[1]+=q;}
   hist[p][x][y]+=n;
 }
 void add(const Stat& s){
   pref+=s.pref;groups+=s.groups;canonical+=s.canonical;allfixed+=s.allfixed;
   for(int i=0;i<2;i++){
      both[i]+=s.both[i];center[i]+=s.center[i];
      for(int j=0;j<4;j++){fixed[j][i]+=s.fixed[j][i];cmiss[j][i]+=s.cmiss[j][i];}
      for(int j=0;j<6;j++)rmiss[j][i]+=s.rmiss[j][i];
   }
   for(int p=0;p<=22;p++)for(int x=4;x<=V0;x++)for(int y=5;y<=V1;y++)
      hist[p][x][y]+=s.hist[p][x][y];
 }
 void print(){
    cout<<"phase "<<phase<<" prefixes "<<pref<<" groups_kept "<<groups<<" representatives "<<canonical<<" fourfold_fixed_H "<<allfixed<<'\n';
    auto pair=[](string name,Count n){cout<<name<<" "<<n[0]<<" "<<n[1]<<'\n';};
    cout<<"condition H HQ\n";
    pair("identity",fixed[0]);pair("reverse_y",fixed[1]);pair("reverse_x",fixed[2]);pair("half_turn",fixed[3]);
    pair("empty_center",center);pair("blank_both_axes",both);
    for(int i=0;i<6;i++)if(rmiss[i][0])pair("blank_rows_"+to_string(i),rmiss[i]);
    for(int i=0;i<4;i++)if(cmiss[i][0])pair("blank_columns_"+to_string(i),cmiss[i]);
    U all=0,f=0,q=0;
    for(int p=0;p<=22;p++){
       Count cost{};
       for(int x=4;x<=V0;x++)for(int y=5;y<=V1;y++)if(hist[p][x][y]){
          U n=hist[p][x][y],h=n*choose[x][4]*choose[y][5];
          cout<<"bin "<<p<<" "<<x<<" "<<y<<" "<<n<<" "<<h<<'\n';
          cost[0]+=n;cost[1]+=h;
       }
       if(cost[0])pair("cost_"+to_string(p),cost);
       all+=cost[0];q+=cost[1];
    }
    for(auto n:fixed)f+=n[0];
    assert(f==canonical*4&&all==fixed[0][0]&&q==fixed[0][1]);
    cout<<"PASS geometry phase "<<phase<<" H "<<all<<" HQ "<<q<<" representatives "<<canonical<<endl;
 }
};
Stat tables[128];
inline U flipX(U a){
 U b=0;
 for(int i=0;i<5;i++)b|=U(reflected[(a>>(7*i))&127])<<(7*i);
 return b;
}
inline U reverse5(U a){
 U b=0;for(int i=0;i<5;i++)b=(b<<7)|((a>>(i*7))&127);
 return b;
}
inline Board makeBoard(U a,U b,int m){
 Board v{};
 for(int i=0;i<5;i++){v[i]=(a>>(7*i))&127;v[10-i]=(b>>(7*i))&127;}
 v[5]=m;return v;
}
string out;
#ifndef HOOK
inline void visit(const Board& b,FILE* stream){
    assert(fwrite(b.data(),1,11,stream)==11);
}
#endif
void run(int m){
 int r=reflected[m];
 Stat& z=tables[m];z.pref=prefixes[m];
 if(m>r)return;
 double start=(double(clock())/CLOCKS_PER_SEC);FILE* f=nullptr;
 #ifdef HOOK
 f=stderr;
 #else
 if(!out.empty()){f=fopen((out+"/"+to_string(m)+".bin").c_str(),"wb");assert(f);}
 #endif
 for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
    auto& s=storeMid[m][i][j];
    s.seal();z.groups+=s.g.size();
 }
 int edge=pop(m&(m>>1));
 for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
   int u=V0+pop((127^m)&black(5))-i,v=V1+pop((127^m)&~black(5))-j;
   if(u>V0||v>V1||u<i||(u==i&&v<j))continue;
   auto& s=storeMid[m][i][j];auto& t=storeMid[m][u][v];
   for(const auto &a:s.g)for(const auto &b:t.g){
      int e=140+edge-int(a.key>>35)-int(b.key>>35);
      if(e<88)break;
      if(&s==&t&&a.pos>b.pos)continue;
      int used=(((a.key|b.key)>>25)&127)|m;
      if((used&65)!=65)continue;
      unsigned d=((a.key>>7)&262143)+((b.key>>7)&262143);
      if(!valid4(d))continue;
      d+=features(a.key&127,m,b.key&127,5);
      if(!valid4(d))continue;
      int br=((a.key>>32)&7)+((b.key>>32)&7)+(!m),bc=7-pop(used);
      int p=110-e,x=V0-(d&15),y=V1-((d>>4)&15);
      assert(br<=3&&bc<=2&&p>=15&&p<=22);
      U count=choose[x][4]*choose[y][5];
      if(m<r&&!f){
         // Every ordered pair has a distinct omitted horizontal reflection.
         U n=U(a.n)*b.n, diag=(&a==&b?a.n:0);
         z.canonical+=diag?((n+diag)/2):n;
         if(diag)z.save(2*diag,count,3,br,bc,!m,p,x,y);
         z.save(diag?2*(n-diag):4*n,count,1,br,bc,!m,p,x,y);
         continue;
      }
      for(int l=a.pos;l<a.pos+a.n;l++){
        for(int k=(&a==&b?l:b.pos);k<b.pos+b.n;k++){
          U top=s.items[l].rows,bot=t.items[k].rows;
          int weight=(top==bot?1:2)*(m==r?1:2);
          if(reverse5(top)>reverse5(bot))swap(top,bot);
          U A=flipX(top),B=flipX(bot);
          bool fixedX=m==r&&top==A&&bot==B;
          bool turn=m==r&&top==B;
          int flags=1+2*(top==bot)+4*fixedX+8*turn;
          z.save(weight,count,flags,br,bc,!m,p,x,y);
          if(reverse5(A)>reverse5(B))swap(A,B);
          bool lower=tuple{reverse5(A),r,B}<tuple{reverse5(top),m,bot};
          if(m==r&&lower)continue;
          ++z.canonical;
          if(f)visit(lower?makeBoard(A,B,r):makeBoard(top,bot,m),f);
        }
      }
   }
 }
 #ifndef HOOK
 if(f)assert(!fclose(f));
 #endif
 fprintf(stderr,"mask %d prefixes %lu groups %lu boards %lu reps %lu seconds %.3f\n",m,z.pref,z.groups,z.fixed[0][0],z.canonical,(double(clock())/CLOCKS_PER_SEC)-start);
}

}
void geo::visit(const ::Board& b,FILE*){
 ++stats.total;Solver s;Dom d;
 if(s.solve(b,d)){
   cerr<<"OPEN phase "<<ph;
   for(int r:b)cerr<<" "<<r;
   cerr<<endl;exit(2);
 }
}
int main(){
 word="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
 init();
 const Board controls[2][16]={
{{{125,63,95,119,127,81,96,35,109,116,127}},{{6,3,27,61,127,127,125,127,91,90,63}},{{90,7,71,101,127,127,125,127,27,70,119}},{{90,7,103,37,119,119,125,111,111,90,63}},{{51,99,64,71,55,95,127,95,95,127,117}},{{94,125,71,79,65,69,111,63,123,59,127}},{{71,99,111,79,57,47,63,31,61,118,63}},{{111,111,126,111,111,63,90,67,125,80,113}},{{126,47,123,111,127,71,114,51,112,87,117}},{{63,70,99,127,93,127,7,98,103,87,127}},{{103,95,95,31,127,120,7,103,69,95,59}},{{103,95,95,31,127,120,7,103,101,71,123}},{{111,125,94,99,113,51,127,125,112,121,109}},{{127,66,99,115,67,118,127,110,127,77,123}},{{127,53,119,127,31,16,19,47,109,127,47}},{{94,127,121,103,126,127,125,111,27,96,96}}},
{{{37,31,119,119,13,31,62,31,63,47,111}},{{9,7,29,91,127,127,127,121,110,15,123}},{{53,71,71,99,119,119,111,125,6,127,123}},{{127,91,125,118,57,125,108,125,92,116,92}},{{104,56,48,126,127,125,127,95,119,15,122}},{{35,98,67,77,91,63,127,63,111,127,122}},{{99,18,67,77,91,63,127,63,111,127,122}},{{109,103,33,119,125,95,127,124,115,19,115}},{{125,105,126,76,56,92,124,94,127,111,123}},{{122,111,109,126,63,121,7,7,102,95,95}},{{95,122,122,125,116,127,62,119,7,7,109}},{{93,71,67,70,123,111,63,117,127,114,63}},{{123,127,119,93,63,127,1,66,63,45,115}},{{119,123,123,94,127,119,127,68,65,97,110}},{{127,124,63,127,61,69,70,65,125,90,127}},{{53,71,7,3,111,119,55,125,127,63,126}}},
 };
 for(Board b:controls[ph]){Solver s;Dom d;assert(s.solve(b,d));}
 stats={};
 cout<<"PASS 16 controls phase "<<ph<<endl;
 geo::init(ph);
 for(int m=0;m<128;m++)geo::run(m);
 geo::Stat z;
 for(auto &v:geo::tables)z.add(v);
 z.print();
 cout<<stats<<endl;
 assert(z.canonical==stats.total&&stats.total==(ph?630777904:635005607));
 assert(stats.leaves==(ph?16:0));
 cout<<"PASS S100a 7x11 exclusion phase "<<ph<<endl;
}
