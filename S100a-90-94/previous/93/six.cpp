// S100a Round 93. Standalone 6 x 12 check. Exit 2 for a survivor.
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
constexpr int w=6, ht=12, ph=0;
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
          return true;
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
    h={0,0};
    for(int y=0;y<ht;y++){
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
 return o<<"total "<<c.total<<" pre "<<c.pre<<" branch "<<c.prop<<" nodes "<<c.nodes<<" leaves "<<c.leaves;
}
namespace box6 {
// S100a 6 x 12 audit. H rows first, fixed checkerboard phase zero.
// C++17, no external tables. Intended to be run with assertions enabled.
#ifdef NDEBUG
#error Assertions must be enabled.
#endif
using namespace std;
using U = uint64_t;
constexpr int W=6, T=12, M=1<<W, ALL=M-1, need_edges=88;
constexpr int bad=-1000;
inline int pop(int b) { return __builtin_popcount(unsigned(b)); }
inline int first(int b) { assert(b); return __builtin_ctz(unsigned(b)); }
inline int black(int y) { return y%2 ? 42 : 21; }  // x+y even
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
// Supplies vacancy and interior statistics for the three consecutive masks
// (previous, current, next). Invisible neighbors beyond the grid are absent.
struct Local {uint8_t low,inside;};
Local data3[M][M][M];
void prepare_sites() {
    for(int a=0;a<M;a++)for(int b=0;b<M;b++)for(int c=0;c<M;c++){
        auto &v=data3[a][b][c];
        for(int x=0;x<W;x++){
            int d=((a>>x)&1)+((c>>x)&1);
            if(x>0)d+=((b>>(x-1))&1);
            if(x+1<W)d+=((b>>(x+1))&1);
            if((b>>x)&1){if(d==4)v.inside|=1<<x;}
            else if(d<2)v.low|=1<<x;
        }
    }
}
// One store of six-row prefixes. Rotating a lower prefix through 180 degrees
// preserves the checkerboard and makes it another prefix of the same kind.
struct Item {U key,packed;};
struct Group {int e,a,b,start,end,used;unsigned d;};
struct Bucket {
 vector<Item> v;
 vector<Group> g;
 void seal(){
    sort(v.begin(),v.end(),[](const Item& a,const Item& b){
       return a.key==b.key?a.packed<b.packed:a.key<b.key;
    });
    for(int i=0,j;i<int(v.size());i=j){
       U k=v[i].key;
       for(j=i+1;j<int(v.size())&&v[j].key==k;j++){}
       g.push_back({60-int(k>>32),int((k>>26)&63),int(k>>20&63),i,j,int(k>>18&3),unsigned(k&262143)});
    }
 }
};
Bucket grid[9][10];
int rev[64];
inline unsigned feature(int a,int b,int c,int y){
 auto z=data3[a][b][c];int k=black(y);
 return pop(z.low&k)+(pop(z.low&~k)<<4)+(pop(z.inside&k)<<8)+(pop(z.inside&~k)<<13);
}
bool ok(unsigned d){
 return (d&15)<=4&&((d>>4)&15)<=4&&((d>>8)&31)<=13&&((d>>13)&31)<=14;
}
U prefixes=0,groups=0;
void build(int y,int a,int b,int i,int j,int e,int used,unsigned d,U packed){
 if(y==6){
    ++prefixes;
    assert(e<=60);
    U side=(used&1)|((used>>4)&2);
    U key=(U(60-e)<<32)|(U(a)<<26)|(U(b)<<20)|(side<<18)|d;
    grid[i][j].v.push_back({key,packed});return;
 }
 for(auto t:dp[y][b][i][j].list){
    if(e+t.bound<88)break;
    unsigned data=d+(y?feature(a,b,t.row,y-1):0);
    if(!ok(data))continue;
    build(y+1,b,t.row,t.left0,t.left1,e+t.extra,used|t.row,data,(packed<<6)|t.row);
 }
}
U counts[23][9][10]{},blank=0,reps=0;
void pairUp(){
 for(int i=0;i<=8;i++)for(int j=0;j<=9;j++){
    auto &s=grid[i][j];s.seal();groups+=s.g.size();
 }
 for(int i=0;i<=4;i++)for(int j=0;j<=9;j++){
    int u=8-i,v=9-j;
    if(i==u&&j>v)continue;
    auto &s=grid[i][j],&t=grid[u][v];
    for(const auto &a:s.g)for(const auto &b:t.g){
       if(a.e+b.e+6<88)break;
       int e=a.e+b.e+pop(a.b&rev[b.b]);
       if(e<88)continue;
       if((a.used|((b.used&1)<<1)|(b.used>>1))!=3)continue;
       unsigned d=a.d+b.d;
       if(!ok(d))continue;
       d+=feature(a.a,a.b,rev[b.b],5)+feature(b.a,b.b,rev[a.b],5);
       if(!ok(d))continue;
       assert(e<=110);
       counts[110-e][8-(d&15)][9-((d>>4)&15)]+=2*U(a.end-a.start)*(b.end-b.start);
       for(int r=a.start;r<a.end;r++)for(int k=b.start;k<b.end;k++){
           U upper=s.v[r].packed,lower=t.v[k].packed;
           assert(upper!=lower);
           if(upper>lower)swap(upper,lower);
           Board rows{};
           for(int z=0;z<6;z++){
             rows[5-z]=(upper>>(6*z))&63;
             rows[6+z]=rev[(lower>>(6*z))&63];
           }
           ++reps;blank+=2*(find(rows.begin(),rows.end(),0)!=rows.end());
#ifdef EMIT_GEOMETRY
           assert(fwrite(rows.data(),1,12,stdout)==12);
#else
           Solver solver;Dom d0;++stats.total;
           if(solver.solve(rows,d0)){
             cerr<<"OPEN";for(int x:rows)cerr<<" "<<x;cerr<<endl;exit(2);
           }
#endif
       }
    }
 }
}
}
int main(){
 word="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";init();
 const Board controls[]={{{62,63,61,55,31,62,31,59,62,53,33,50}},{{31,59,63,63,26,55,50,50,57,15,63,62}},{{17,54,50,23,47,63,61,47,62,63,29,63}},{{27,63,51,25,49,30,63,47,59,55,53,63}},{{55,62,61,63,63,45,63,31,42,51,54,40}},{{29,63,55,63,61,63,47,29,54,23,33,43}},{{55,62,61,63,63,45,63,31,42,51,52,35}},{{31,62,63,61,45,62,6,55,54,35,63,55}},{{29,59,63,55,55,61,63,61,62,19,49,56}},{{61,47,55,61,63,27,15,15,30,7,61,31}},{{45,54,30,53,63,63,31,63,55,38,37,55}},{{45,63,56,56,29,62,31,61,62,39,63,61}},{{53,31,50,57,41,61,63,46,31,61,55,63}},{{55,61,55,63,32,57,45,59,62,63,27,62}},{{55,61,55,63,32,57,45,59,62,63,25,63}},{{55,61,55,63,32,57,45,59,62,62,27,63}}};
 static_assert(size(controls)==16);
 for(Board b:controls){Solver s;Dom d;assert(s.solve(b,d));}
 stats={};
 using namespace box6;
 for(int i=0;i<64;i++)for(int j=0;j<6;j++)rev[i]=rev[i]*2+((i>>j)&1);
 prepare_edges();prepare_sites();
 build(0,0,0,8,9,0,0,0,0);pairUp();
 assert(reps==111697172);
#ifdef EMIT_GEOMETRY
 assert(!fflush(stdout));
#else
 cout<<"PASS 16 positive controls\n";
 U allH=0,allQ=0;
 auto choose=[](int n,int k){int t=1;for(int j=1;j<=k;j++)t=t*(n+1-j)/j;return t;};
 for(int p=0;p<=22;p++)for(int x=4;x<=8;x++)for(int y=5;y<=9;y++){
    U z=counts[p][x][y];if(!z)continue;
    U hq=z*choose(x,4)*choose(y,5);allH+=z;allQ+=hq;
    cout<<"bin "<<p<<" "<<x<<" "<<y<<" "<<z<<" "<<hq<<"\n";
 }
 cout<<"prefixes "<<prefixes<<" groups "<<groups<<" boards "<<allH<<" blank "<<blank<<" HQ "<<allQ<<endl;
 cout<<stats<<endl;
 assert(stats.total==reps&&allH==2*reps&&allQ==836070984&&stats.leaves==0);
 cout<<"PASS S100a 6x12 exclusion"<<endl;
#endif
}
