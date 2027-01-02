// S100a 5 x 13. Both phases, all K choices, K-first deletion and 64-label exclusion.
#include <array>
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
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
const string S="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
int label[64],reqH[64],reqQ[64],reqO[64],gap[64],role[100];
constexpr int H=0,Q=1,O=2;
constexpr array<int,6> gaps={0,2,4,5,6,11};
void init(){
 assert(S.size()==100);
 int n=0,hh=0,totals[2][2]{},caps[2]{};
 for(int i=0;i<100;i++){
   assert(S[i]=='H'||S[i]=='P');
   role[i]=S[i]=='H'?H:(i>0&&i<99&&S[i-1]=='H'&&S[i+1]=='H'?Q:O);
   if(role[i]!=O){assert(n<64);label[n++]=i;totals[role[i]][i%2]++;}
   hh+=i>0&&S[i]=='H'&&S[i-1]=='H';
 }
 assert(n==64&&hh==39&&totals[H][0]==28&&totals[H][1]==27&&totals[Q][0]==4&&totals[Q][1]==5);
 for(int j=0;j<64;j++){
   int i=label[j],r[3]={};
   for(int t:{i-1,i+1})if(0<=t&&t<100)++r[role[t]];
   reqH[j]=r[H];reqQ[j]=r[Q];reqO[j]=r[O];
   assert(reqQ[j]<=1&&reqO[j]<=1);
   if(role[i]==H&&!r[Q]&&!r[O])caps[i%2]++;
   if(role[i]==Q)assert(reqH[j]==2);
   if(j){
      int k=label[j]-label[j-1]-1;
      auto it=find(gaps.begin(),gaps.end(),k);assert(it!=gaps.end());
      gap[j]=it-gaps.begin();
   }
 }
 assert(caps[0]==13&&caps[1]==14);
}
struct Shape{
  U parity[2]{},reach[6][64]{};
  // v contains all 64 distinct marked coordinates, translated arbitrarily.
  void build(const vector<Pt>& v,int phase){
    assert(v.size()==64);
    for(int i=0;i<64;i++){
       auto [x,y]=v[i];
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
  // Every marked site needs a unique owner among the 64 marked labels.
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
 // flags[h][q][o] supports H labels with these immediate chain requirements.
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
// Test actual walks without applying the score cutoff.
void positive(string moves,int target,int phase=-1,int hole=-1){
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
 assert(score==target);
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
      pos.push_back({x,y});
   }
   for(auto& [x,y]:pos){x-=x0;y-=y0;}
   int ph=(x0+y0+2000)&1;
   auto order=pos;
   sort(order.begin(),order.end(),[](Pt a,Pt b){return a.second==b.second?a.first<b.first:a.second<b.second;});
   int edges=0;
   for(int j=0;j<64;j++){
     int t=find(order.begin(),order.end(),pos[j])-order.begin();
     truth[j]=B(t);
     if(role[label[j]]==Q)q|=B(t);
     else{
       auto [x,y]=pos[j];
       edges|=(x==0)+2*(x==4)+4*(y==0)+8*(y==12);
     }
   }
   if(hole>=0&&sym==0){
     assert(ph==phase&&edges==15);
     vector<Pt> expected;
     for(int i=0;i<65;i++)if(i!=hole)expected.emplace_back(i%5,i/5);
     assert(order==expected);
   }
   Shape box;box.build(order,ph);
   assert(!check(box,q,&truth));
 }
 cout<<"PASS score "<<score;
 if(hole>=0)cout<<" phase "<<phase<<" hole "<<hole;
 cout<<" all 8 orientations, planted and unrestricted"<<endl;
}
void controls(){
 // mrcoven94 #472, 99f11b709a881924f045d99face4515d9c22c81a.
 positive("UUUUURURDDLDRRUUUURDDRRULUURRDRRURDDRDLLULLDRDRRDLLDDLULLURRULLLDDLDRRDDRRURRUURDDDRURULURRURULLDLU",48);
 // Four additional full walks with tight 5 x 13 H geometry.
 positive("RRRRRRUUULUUUURDDDRUUURDRRRDDDLDRDLLUUURULLDDLDRDLDRRDLLLDRRRRUURRUUUUUUULULDLULLLLURRURRURURDDLDLL",40,0,60);
 positive("RRRRRRDDDLDRRRULURULURRDDDDRRULURULUULLLLUUUUUURDDDDDRRRUULDLUURRRDRUURULLDLLLURRURULLDLUULLLDDRRUL",39,1,44);
 positive("LLLLLLDDDRDDDDLUUULDDDLULLLUUURULURRDDDLDRRUURULURUURULLLLDRRDLLLLDDDDDDDRDRURDRRRRDLLLLLDDRRRRULLL",43,0,0);
 positive("RRRRRRDDDLDDDDRUUURDDDRRRURUUULURULUUULDDDDDDRDLDLUUULURULURUUURRRUUULULLDRDRDLLULULDDRDLLLDDRURDRU",40,1,54);
}
using Record=array<unsigned char,27>;
static_assert(sizeof(Record)==27);
vector<Record> records;
struct Stats{
 U masks[2][21]{},boards[2][21][23]{};
 U reject[6]{},blank=0,total=0;
 void report(int phase){
   printf("phase %d connected pK masks | pH18 pH19 pH20 pH21 pH22\n",phase);
   for(int c:{0,1})for(int k=18;k<=20;k++){
     printf("%d %d %lu |",c,k,masks[c][k]);
     for(int h=18;h<=22;h++)printf(" %lu",boards[c][k][h]);
     puts("");
   }
   printf("open flank_overlap flank_count empty_domain propagation branching | total blank nodes\n");
   for(U z:reject)printf("%lu ",z);
   printf("| %lu %lu %lu\n",total,blank,nodes);
 }
};
struct Census{
 Stats& stats;
 int phase,hole,pk=128;
 Shape box;
 vector<Pt> sites;
 bool connected;
 Census(Stats& s,int ph,int omit):stats(s),phase(ph),hole(omit){
   for(int i=0;i<65;i++)if(i!=hole)sites.emplace_back(i%5,i/5);
   box.build(sites,phase);
   for(U z=box.parity[0];z;)pk-=popcount(box.reach[0][take(z)]);
   assert(pk>=18&&pk<=20);
   U seen=1;
   for(;;){
     U more=seen|box.expand(seen,0);
     if(more==seen)break;
     seen=more;
   }
   connected=seen==~U(0);
   ++stats.masks[connected][pk];
 }
 void leaf(U q,int p){
   U h=~q;
   int d4[2]{},twice=0;
   for(U t=q;t;)if(popcount(box.reach[0][take(t)]&h)<2)return;
   for(int c:{0,1})for(U t=h&box.parity[c];t;){
     int d=popcount(box.reach[0][take(t)]&h);
     twice+=d;d4[c]+=(d==4);
   }
   if(d4[0]>13||d4[1]>14)return;
   assert(twice==2*(110-p)&&popcount(q)==9&&popcount(q&box.parity[0])==4);
   Record r{};
   r[0]=phase;
   for(int i=0;i<64;i++){
     auto [x,y]=sites[i];
     r[1+y+((q&B(i))?13:0)]|=1<<x;
   }
   stats.blank+=find(r.begin()+1,r.begin()+14,0)!=r.begin()+14;
   ++stats.boards[connected][pk][p];
   ++stats.total;
   records.push_back(r);
   int reason=check(box,q);
   ++stats.reject[reason];
   if(!reason){
     fprintf(stderr,"OPEN phase %d hole %d q %lu\n",phase,hole,q);
     exit(2);
   }
 }
 // q is deleted from K, and p is the current semiperimeter of K minus q.
 void choose(int color,U available,int need,U q,int p){
   if(!need){
     if(!color)choose(1,box.parity[1],5,q,p);
     else leaf(q,p);
     return;
   }
   while(popcount(available)>=need){
     int j=take(available);
     int d=popcount(box.reach[0][j]&~q);
     if(d>=2&&p+d-2<=22)choose(color,available,need-1,q|B(j),p+d-2);
   }
 }
 void run(){choose(0,box.parity[0],4,0,pk);}
};
int main(int argc,char**argv){
 if(argc>2){fprintf(stderr,"Usage: ./five [sorted.bin]\n");return 1;}
 init();controls();
 for(int phase:{0,1}){
   Stats s{};
   nodes=0;
   for(int hole=0;hole<65;hole+=2)Census(s,phase,hole).run();
   s.report(phase);
 }
 sort(records.begin(),records.end());
 assert(!records.empty()&&adjacent_find(records.begin(),records.end())==records.end());
 if(argc==2){
   FILE* f=fopen(argv[1],"wb");
   if(!f||fwrite(records.data(),sizeof(Record),records.size(),f)!=records.size()||fclose(f)){
     perror("output");return 1;
   }
 }
 printf("PASS records %lu open 0\n",records.size());
 return 0;
}
