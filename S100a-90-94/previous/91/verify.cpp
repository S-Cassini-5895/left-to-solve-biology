// S100a • Round 91. Standalone 7 x 10 exclusion. All input constants included.
// Compile with g++ -std=c++20 -O3 -march=native verify.cpp -o verify
// Use assertions. Exit 2 means an open board requiring further examination.
#include <cstring>
#include <cstdlib>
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
using Board=array<uint8_t,10>;
constexpr int N=77;
using Dom=array<M,N>;
constexpr M bit(int i){return M(1)<<i;}
constexpr M all=bit(54)-1;
constexpr M column(int x,int p){
 M s=0;
 for(int y=0;y<12;y++)if((x+y)%2==p)s|=bit((9*y+x)/2);
 return s;
}
constexpr M leftcol[]={column(0,0),column(0,1)},rightcol[]={column(8,0),column(8,1)};
inline M near(M s,int p){
 M l=(s&~leftcol[p])>>(1-p),r=(s&~rightcol[p])<<p;
 return (l|r|(s>>(5-p))|(s<<(4+p)))&all;
}
inline M multi(M s,int p){
 M l=(s&~leftcol[p])>>(1-p),r=(s&~rightcol[p])<<p;
 M u=s>>(5-p),d=s<<(4+p);
 return ((l&r)|(u&d)|((l|r)&(u|d)))&all;
}
struct Meta{int i,p,type,c,dist;};
enum{Hydro,Bridge,Exit};
string word;
Meta meta[N];int qnum[2],head;
A lut[10][128];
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
    assert(n<N);
    meta[n]=Meta{i,i%2,role[i],nr[0]+3*nr[1]+6*nr[2],n?i-meta[n-1].i:0};
    if(role[i]==Hydro){
       int c=meta[n].c;assert(c==1||c==2||c==4||c==7||c==9);
    }
    if(n&&meta[n].dist>1)assert(role[i]==Exit&&meta[n-1].type==Exit);
    n++;
 }
 assert(n==N&&qnum[0]==4&&qnum[1]==5);
 head=meta[0].i;assert(head==5&&meta[N-1].i==99);
 for(int y=0;y<10;y++)for(int row=0;row<128;row++)for(int x=0;x<7;x++)if(row&(1<<x)){
   int i=(y+1)*9+(x+1);lut[y][row][i%2]|=bit(i/2);
 }
 for(int u=0;u<108;u++){
   M r=0;
   for(int v=0;v<108;v++)if(abs(u%9-v%9)+abs(u/9-v/9)==1)r|=bit(v/2);
   assert(near(bit(u/2),u%2)==r);
 }
}
struct Counts{M total=0,pre=0,prop=0,nodes=0,leaves=0,open=0;};
Counts stats;
// For each color of Q, restrict its possible choices and the opposite H labels.
struct Side {
 M q=0,must=all,perm[12]{};
 M sites[8],flanks[8],force[8];
 M hh[3],hydro,possible;
 int p,n;
 void visit(int a,int rem,M marked,M can,M req){
    if(!rem){
       if(popcount(can)<2*qnum[p])return;
       M out=near(possible&~marked,p);
       M ok=hydro&~req;
       q|=marked;must&=marked;
       perm[2]|=ok&hh[2];
       perm[1]|=ok&hh[1];
       perm[4]|=can&hh[1];
       perm[7]|=out&ok&hh[1];
       perm[9]|=out&can;
       return;
    }
    for(int k=a;k<=n-rem;k++)if(!(req&force[k]))
       visit(k+1,rem-1,marked|sites[k],can|flanks[k],req|force[k]);
 }
 bool build(int parity,const A& h){
    p=parity;
    hydro=h[1-p];possible=all^h[p];
    hh[0]=all;hh[1]=near(h[p],p);hh[2]=multi(h[p],p);
    M s=multi(hydro,1-p)&possible;
    n=0;
    while(s){
       M z=s&-s;s-=z;
       assert(n<8);
       sites[n]=z;flanks[n]=near(z,p)&hydro;
       force[n]=popcount(flanks[n])==2?flanks[n]:0;
       n++;
    }
    visit(0,qnum[p],0,0,0);
    return q;
 }
};
struct Solver{
 // Two unit steps in a simple path cannot return to the starting site.
 // Retain overlaps only if a middle neighbor has two possible sources.
 static M support(M src,M mid,M dst,int p){
    return !(src&dst)?dst:dst&(~src|near(mid&multi(src,p),1-p));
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
      for(int j=1;j<N;j++){
         M cur=d[j]&spread(d[j-1],meta[j-1].p,meta[j].dist);
         if(j>=2&&meta[j].dist==1&&meta[j-1].dist==1)
            cur=support(d[j-2],d[j-1],cur,meta[j].p);
         if(!cur)return 0;
         if(cur!=d[j])d[j]=cur,changed=true;
      }
      A seen{},twice{},used{},q{};
      for(int j=N-1;j>=0;j--){
         int p=meta[j].p;
         M cur=d[j];
         if(j+1<N){
            cur&=spread(d[j+1],meta[j+1].p,meta[j+1].dist);
            if(j+2<N&&meta[j+1].dist==1&&meta[j+2].dist==1)
               cur=support(d[j+2],d[j+1],cur,p);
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
    for(int y=0;y<10;y++){
       assert(b[y]<128);
       for(int p=0;p<2;p++)h[p]|=lut[y][b[y]][p];
    }
    assert(popcount(h[0])==28&&popcount(h[1])==27);
    Side side[2];
    for(int p=0;p<2;p++){
       if(!side[p].build(p,h))return 0;
       air[p]=all^h[p];must[p]=side[p].must;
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
namespace grid {
// S100a 7 x 10 audit. H rows first, fixed checkerboard phase zero.
// C++20, no external tables. Intended to be run with assertions enabled.
#ifdef NDEBUG
#error Assertions must be enabled.
#endif
using namespace std;
using U = uint64_t;
constexpr int W=7, T=10, M=1<<W, ALL=M-1, need_edges=88;
constexpr int bad=-1000;
inline int pop(int b) { return __builtin_popcount(unsigned(b)); }
inline int first(int b) { assert(b); return __builtin_ctz(unsigned(b)); }
inline int black(int y) { return y%2 ? 42 : 85; }  // x+y even
inline int runs(int a){return pop(a & ~(a<<1));}
inline int added(int a,int b){return pop(a&b)+pop(b&(b>>1));}
struct Choice {int bound, extra, row, left0, left1;};
struct Node {
    int upper=bad;
    vector<Choice> list;
};
Node dp[T+1][M][8][9];
// dp[y][a][i][j] = maximum additional H edges after y rows have been set,
// with a the last row and i,j remaining vacancies of the respective colors.
// Include the edge across the join from a to the next row. No lower bound
// on vacancy degrees nor upper bound on H interior counts enters this DP.
void prepare_edges() {
    for(int a=0;a<M;a++)dp[T][a][0][0].upper=0;
    for(int y=T-1;y>=0;y--)for(int a=0;a<M;a++)
      for(int i=0;i<=7;i++)for(int j=0;j<=8;j++){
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

struct Stat{U count=0,sum=0,sq=0;};
struct Work{
uint8_t rows[10];
Stat totals[23][8][9]{};
U hist[11]{},count=0,blanks=0,pals=0,mirror=0;
int head=0;

inline bool finalize(int y,int a,int b,int c,int &i0, int &i1,int &lo0,int &lo1){
 auto st=data3[a][b][c];int mask=black(y);
 i0+=pop(st.inside&mask);i1+=pop(st.inside&~mask);
 lo0+=pop(st.low&mask);lo1+=pop(st.low&~mask);
 return i0<=13&&i1<=14&&lo0<=3&&lo1<=3;
}
inline void finish(int p,int x0,int x1){
 U hash=14695981039346656037ULL;bool blank=false;
 int orient=0;
 for(int c:rows){
   hash=(hash^c)*1099511628211ULL;
   blank|=c==0;
   if(!orient){int r=0;for(int j=0;j<7;j++)r=2*r+((c>>j)&1);orient=c-r;}
 }
 ++count;blanks+=blank;pals+=orient==0;mirror+=orient>0;
 auto &v=totals[p][x0][x1];++v.count;v.sum+=hash;v.sq+=hash*hash;
 if(orient<=0){
    Board b;copy_n(rows,10,b.begin());Dom d;Solver s;
    ++stats.total;
    if(s.solve(b,d)){
       cerr<<"OPEN H";for(int r:b)cerr<<" "<<r;cerr<<endl;
       exit(2);
    }
 }

}
void visit(int y,int a,int i,int j,int e,int used,int i0,int i1,int l0,int l1){
 ++hist[y];
 if(y==T){
    assert(!i&&!j&&e>=88);
    if(!(used&1)||!(used&64))return;
    if(finalize(T-1,rows[8],a,0,i0,i1,l0,l1))finish(110-e,7-l0,8-l1);
    return;
 }
 for(const auto &t:dp[y][a][i][j].list){
    if(e+t.bound<88)break;
    if(!y&&t.row!=head)continue;
    int ii=i0,jj=i1,L=l0,R=l1;
    if(y&&!finalize(y-1,y>1?rows[y-2]:0,a,t.row,ii,jj,L,R))continue;
    rows[y]=t.row;
    visit(y+1,t.row,t.left0,t.left1,e+t.extra,used|t.row,ii,jj,L,R);
 }
}
};
}

int main(){
  word="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
  init();
  const Board positive[]={
 {{107,63,59,123,125,63,112,63,121,127}},
 {{95,117,61,111,127,54,127,127,112,91}},
 {{111,31,121,63,127,127,125,96,123,94}},
 {{111,31,121,63,127,127,125,97,121,94}},
 {{119,127,118,127,57,119,94,127,101,39}},
 {{126,115,123,62,127,47,111,125,113,118}},
 {{123,118,123,62,127,47,111,125,113,118}},
 {{126,99,127,63,126,79,76,95,119,111}},
 {{95,126,23,119,35,119,125,123,61,127}},
 {{95,125,109,124,88,63,127,124,119,119}},
 {{118,95,121,103,127,110,95,127,97,95}},
 {{59,127,83,63,119,115,115,124,119,119}},
 {{127,60,127,103,94,127,111,38,99,127}},
 {{53,95,127,91,127,105,127,31,30,111}},
 {{86,125,127,111,78,95,95,79,55,123}},
 {{118,95,123,110,123,111,127,38,99,127}}
  };
  for(Board b:positive){Dom d;Solver s;assert(s.solve(b,d));}
  stats={};
  cout<<"PASS 16 positive boards"<<endl;
  grid::prepare_edges();
  grid::prepare_sites();
  grid::Work w;
  for(int i=1;i<128;i++){
    w.head=i;w.visit(0,0,7,8,0,0,0,0,0,0);
    if(i%16==0)cerr<<i<<" of 127 heads, CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
  }
  for(int p=0;p<=22;p++)for(int a=4;a<=7;a++)for(int b=5;b<=8;b++){
    auto z=w.totals[p][a][b];
    if(z.count)cout<<p<<" "<<a<<" "<<b<<" "<<z.count<<" "<<z.sum<<" "<<z.sq<<"\n";
  }
  cout<<"layouts "<<w.count<<" blank "<<w.blanks<<" fixed "<<w.pals<<"\n"<<stats<<endl;
  assert(w.count==256368175&&w.blanks==7134&&w.pals==265);
  assert(stats.total==128184220 && stats.total*2==w.count+w.pals);
  assert(stats.open==0 && stats.leaves==0);
  cout<<"PASS S100a 7x10 exclusion"<<endl;
}
