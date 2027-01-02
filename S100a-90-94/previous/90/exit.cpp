// Conditional closure of a stream of 6 x 11 marked geometries.
// C++20, 64-bit little-endian. No strip assumptions or input from another solver.
#include <array>
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>
#ifdef NDEBUG
#error Assertions are required
#endif
using namespace std;
using U=uint64_t;
using Pt=pair<int,int>;
using Domain=array<U,64>;
U B(int j){assert(j>=0&&j<64);return U(1)<<j;}
int dist(Pt a,Pt b){return abs(a.first-b.first)+abs(a.second-b.second);}
int take(U& s){int j=countr_zero(s);s&=s-1;return j;}
string S;
int label[64],reqH[64],reqQ[64],reqO[64],gap[64],role[100];
constexpr int H=0,Q=1,O=2;
constexpr array<int,6> gaps={0,2,4,5,6,11};
void init(){
 assert(S.size()==100);
 int n=0;
 for(int i=0;i<100;i++){
   assert(S[i]=='H'||S[i]=='P');
   role[i]=S[i]=='H'?H:(i>0&&i<99&&S[i-1]=='H'&&S[i+1]=='H'?Q:O);
   if(role[i]!=O){assert(n<64);label[n++]=i;}
 }
 assert(n==64);
 for(int j=0;j<64;j++){
   int i=label[j],r[3]={};
   for(int t:{i-1,i+1})if(0<=t&&t<100)++r[role[t]];
   reqH[j]=r[H];reqQ[j]=r[Q];reqO[j]=r[O];
   assert(reqQ[j]<=1);
   if(role[i]==Q)assert(reqH[j]==2);
   if(j){
      int k=label[j]-label[j-1]-1;
      auto it=find(gaps.begin(),gaps.end(),k);assert(it!=gaps.end());
      gap[j]=it-gaps.begin();
   }
 }
}
struct Shape{
  U parity[2]{},reach[6][64]{};
  array<int,66> at{};
  // v contains all 64 distinct marked coordinates, translated arbitrarily.
  void build(const vector<Pt>& v,int phase){
    assert(v.size()==64);
    int width=0,height=0;
    for(int i=0;i<64;i++){
       auto [x,y]=v[i];width=max(width,1+x);height=max(height,1+y);
       assert(x>=0&&y>=0);
       parity[(x+y+phase)&1]|=B(i);
       for(int j=0;j<64;j++)if(dist(v[i],v[j])==1)reach[0][i]|=B(j);
    }
    assert(popcount(parity[0])==32&&popcount(parity[1])==32);
    // For every ordinary gap, choose only its first and last O sites.
    // The remaining middle must be long enough to connect the two exits.
    array<vector<Pt>,64> exits;
    for(int j=0;j<64;j++){
       auto [x,y]=v[j];
       for(Pt a:vector<Pt>{{x-1,y},{x+1,y},{x,y-1},{x,y+1}})
         if(find(v.begin(),v.end(),a)==v.end())exits[j].push_back(a);
    }
    for(int i=0;i<64;i++)for(int j=0;j<64;j++)
      for(Pt a:exits[i])for(Pt b:exits[j])if(a!=b)
        for(int g=1;g<6;g++)if(dist(a,b)<=gaps[g]-1)reach[g][i]|=B(j);
    for(int i=0;i<6;i++)for(int j=0;j<64;j++){
       U m=reach[i][j];
       while(m)assert(reach[i][take(m)]&B(j));
    }
  }
  U expand(U s,int g)const{
     U v=0;while(s)v|=reach[g][take(s)];return v;
  }
  bool reduce(Domain& d)const{
     for(;;){
       Domain base=d;
       for(int i=1;i<64;i++)if(!(d[i]&=expand(d[i-1],gap[i])))return false;
       for(int i=63;i>0;i--)if(!(d[i-1]&=expand(d[i],gap[i])))return false;
       U used=0,once=0,many=0;
       for(U t:d){
         many|=once&t;once|=t;
         if(has_single_bit(t)){
           if(used&t)return false;
           used|=t;
         }
       }
       if(once!=~U(0))return false;
       for(U& t:d)if(!has_single_bit(t)){
          U single=t&~many;
          if(single&&!has_single_bit(single))return false;
          t=single?single:t&~used;
          if(!t)return false;
       }
       if(d==base)return true;
     }
  }
};
U nodes=0;
bool solve(const Shape& box,Domain d){
 ++nodes;
 if(!box.reduce(d))return false;
 int pick=-1,n=65;
 for(int i=0;i<64;i++){
    int k=popcount(d[i]);if(k>1&&k<n){n=k;pick=i;}
 }
 if(pick<0)return true;
 U t=d[pick];
 while(t){d[pick]=B(take(t));if(solve(box,d))return true;}
 return false;
}
int check(const Shape& box,U q,const Domain* planted=nullptr){
 assert(popcount(q)==9&&popcount(q&box.parity[0])==4);
 U forced=0,can=0;
 for(U s=q;s;){
   U f=box.reach[0][take(s)]&~q;int degree=popcount(f);
   assert(degree>=2);
   if(degree==2){
      if(f&forced)return 1;
      forced|=f;
   }
   can|=f;
 }
 if(popcount(can&box.parity[0])<10||popcount(can&box.parity[1])<8)return 2;
 U flags[3][2][2]{};
 for(U s=~q;s;){
   int j=take(s);
   U t=box.reach[0][j];
   int dh=min(popcount(t&~q),2),dq=int(bool(t&q)),outside=int(popcount(t)<4);
   if(!(forced&B(j)))for(int h=0;h<=dh;++h)for(int o=0;o<=outside;++o)flags[h][0][o]|=B(j);
   if(dq)for(int h=0;h<=dh;++h)for(int o=0;o<=outside;++o)flags[h][1][o]|=B(j);
 }
 Domain d;
 for(int j=0;j<64;j++){
    int i=label[j];
    assert(reqO[j]<=1);
    d[j]=box.parity[i&1]&(role[i]==Q?q:flags[reqH[j]][reqQ[j]][reqO[j]]);
    if(!d[j])return 3;
 }
 if(planted){
   assert(box.reduce(d));
   for(int j=0;j<64;j++)assert(d[j]&(*planted)[j]);
   assert(solve(box,*planted));
 }
 if(!box.reduce(d))return 4;
 if(!solve(box,d))return 5;
 return 0;
}
// mrcoven94 #472, 99f11b709a881924f045d99face4515d9c22c81a.
void positive(){
 string moves="UUUUURURDDLDRRUUUURDDRRULUURRDRRURDDRDLLULLDRDRRDLLDDLULLURRULLLDDLDRRDDRRURRUURDDDRURULURRURULLDLU";
 vector<Pt> v{{0,0}};
 for(char c:moves){
   auto [x,y]=v.back();
   v.push_back({x+(c=='R')-(c=='L'),y+(c=='U')-(c=='D')});
 }
 assert(v.size()==100);
 int score=0;
 for(int i=0;i<100;i++)for(int j=0;j<i;j++){
    int d=dist(v[i],v[j]);assert(d>0);
    if(i==j+1)assert(d==1);
    else if(d==1&&role[i]==H&&role[j]==H)++score;
 }
 assert(score==48);
 for(int sym=0;sym<8;sym++){
   vector<Pt> pos;
   U q=0;Domain truth;
   int x0=1000,y0=1000;
   for(int j=0;j<64;j++){
      int i=label[j];auto [x,y]=v[i];
      if(sym&1)swap(x,y);
      if(sym&2)x=-x;
      if(sym&4)y=-y;
      x0=min(x0,x);y0=min(y0,y);
      if(role[i]==Q)q|=B(j);
      truth[j]=B(j);
      pos.push_back({x,y});
   }
   for(auto& [x,y]:pos){x-=x0;y-=y0;}
   Shape box;box.build(pos,(x0+y0+2000)&1);
   assert(!check(box,q,&truth));
 }
 cout<<"PASS WALK48 all 8 orientations, planted and unrestricted"<<endl;
}
U choose[67][12];
map<pair<int,int>,Shape> memo;
int examine(U record){
 int code=record%64;U r=record/64;
 assert(code<55&&r<choose[66][11]);
 int hi=1;
 while(hi*(hi+1)/2<=code)++hi;
 int lo=code-hi*(hi-1)/2;
 assert(0<=lo&&lo<hi&&hi<11);
 int t=65,v[11];
 for(int i=11;i>=1;--i){
    while(t>=0&&choose[t][i]>r)--t;
    assert(t>=i-1);v[i-1]=t;r-=choose[t][i];--t;
 }
 assert(!r);int a=v[lo],b=v[hi];
 auto [it,fresh]=memo.try_emplace({a,b});
 Shape& board=it->second;
 if(fresh){
   vector<Pt> pts;
   for(int i=0;i<66;i++)if(i!=a&&i!=b){board.at[i]=pts.size();pts.emplace_back(i%6,i/6);}
   board.build(pts,0);
 }
 U q=0;
 for(int z:v)if(z!=a&&z!=b)q|=B(board.at[z]);
 return check(board,q);
}
int main(int argc,char**argv){
 static_assert(std::endian::native==std::endian::little);
 assert(argc==3);ifstream word(argv[1]);word>>S;assert(word);
 init();positive();nodes=0;
 for(int n=0;n<=66;n++){
  choose[n][0]=1;
  for(int k=1;k<=min(n,11);k++)choose[n][k]=choose[n-1][k]+choose[n-1][k-1];
 }
 FILE* f=fopen(argv[2],"rb");assert(f);
 U hist[6]={},n=0,key;
 while(size_t k=fread(&key,1,8,f)){
   assert(k==8);int code=examine(key);
   ++hist[code];++n;
   if(!code){cout<<"OPEN "<<key<<" index "<<n-1<<endl;return 3;}
   if(!(n%1000000))cerr<<"checked "<<n<<" opened "<<hist[0]<<" nodes "<<nodes<<" CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
 }
 assert(feof(f)&&!ferror(f)&&n>0);fclose(f);
 cout<<"stream "<<n<<" DFS nodes "<<nodes<<" CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
 cout<<"open forced_overlap insufficient_flanks empty_domain root_propagation branching";
 for(U c:hist)cout<<" "<<c;
 cout<<endl;
 return hist[0]!=0;
}
