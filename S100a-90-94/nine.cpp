#include <bits/stdc++.h>
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
using U=uint64_t;
inline int pop(int x){return __builtin_popcount(x);}
int phase,V0,V1;
inline int black(int y){return (y+phase)%2?170:341;}
struct Arc{short mask; unsigned char i,j,cost,ub;};
vector<Arc> arcs[5][512][14][15];
int best[10][512][14][15];
void prepare(int ph){
 assert(ph==0||ph==1);phase=ph;V0=13-ph;V1=13+ph;
 for(int a=0;a<512;a++)for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++)best[9][a][i][j]=(i||j)?-1000:0;
 for(int y=8;y>=0;y--){
   for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
      int val[512];
      for(int b=0;b<512;b++){
         int u=i-pop((511^b)&black(y)),v=j-pop((511^b)&~black(y));
         val[b]=(u<0||v<0||(!b&&(y==0||y==8)))?-1000:best[y+1][b][u][v]+pop(b&(b>>1));
      }
      // Max over next rows b of val[b]+pop(a&b), one input bit at a time.
      for(int d=1;d<512;d*=2)for(int k=0;k<512;k+=2*d)for(int t=0;t<d;t++){
         int l=val[k+t],r=val[k+t+d];
         val[k+t]=max(l,r);val[k+t+d]=max(l,r+1);
      }
      for(int a=0;a<512;a++)best[y][a][i][j]=val[a];
   }
 }
}
inline unsigned features(int a,int b,int c,int y){
 int u=b<<1,v=b>>1;
 int low=511&~(b|(a&c)|(u&v)|((a|c)&(u|v)));
 int in=a&b&c&u&v;
 int k=black(y);
 return pop(low&k)+(pop(low&~k)<<5)+(pop(in&k)<<10)+(pop(in&~k)<<15);
}
inline bool valid4(unsigned d){
 return (d&31)<=unsigned(V0-4)&&((d>>5)&31)<=unsigned(V1-5)&&((d>>10)&31)<=13&&((d>>15)&31)<=14;
}
template<class Put> void build(Put& put,int y,int prev,int i,int j,int e,U packed,unsigned data,unsigned used,unsigned blank){
 auto &v=arcs[y][prev][i][j];
 if(v.empty()){
   for(int b=0;b<512;b++){
      if(!y&&!b)continue;
      int x=i-pop((511^b)&black(y)),z=j-pop((511^b)&~black(y));
      if(x<0||z<0)continue;
      int c=pop(b&prev)+pop(b&(b>>1));
      int ub=best[y+1][b][x][z]+c;
      if(ub<0)continue;
      v.push_back({short(b),(unsigned char)x,(unsigned char)z,(unsigned char)c,(unsigned char)ub});
   }
   sort(v.begin(),v.end(),[](Arc a,Arc b){return a.ub==b.ub?a.mask<b.mask:a.ub>b.ub;});
 }
 for(auto t:v){
   if(e+t.ub<88)break;
   int r=t.mask;
   unsigned more=data;
   if(y){
      int prior=y>1?(packed>>((y-2)*9))&511:0;
      more+=features(prior,prev,r,y-1);
      if(!valid4(more))continue;
   }
   if(y==4){
      int cost=e+pop(prev&r);
      put(r,i,j,packed,prev,more,used,blank,cost);
   }else build(put,y+1,r,t.i,t.j,e+t.cost,packed|(U(r)<<(y*9)),more,used|r,blank+(!r));
 }
}
#include <omp.h>
using Board=array<uint16_t,9>;
constexpr U rowMask=(1ULL<<36)-1;
constexpr unsigned fieldMask=(1U<<20)-1;
int reflected[512];
bool permit[512][16];
U choose9[15][15];
struct Item{U key,rows;};
struct Group {U key; int pos,n;};
struct Bucket{
 vector<U> items;
 vector<Group> g;
 void seal(){
   if(items.empty())return;
   vector<Item> tmp;
   tmp.reserve(items.size());
   for(U a:items){
      U rows=a&rowMask;
      unsigned used=0,blank=0;
      for(int i=0;i<4;i++){int r=(rows>>(9*i))&511;used|=r;blank+=(!r);}
      U key=(rows>>27)|(((a>>36)&fieldMask)<<9)|(U(used)<<29)|(U(blank)<<38)|((a>>56)<<41);
      tmp.push_back({key,rows});
   }
   sort(tmp.begin(),tmp.end(),[](const Item& a,const Item& b){
      return a.key==b.key?a.rows<b.rows:a.key<b.key;
   });
   for(int i=0,j;i<int(items.size());i=j){
      j=i+1;
      while(j<int(items.size())&&tmp[j].key==tmp[i].key)++j;
      g.push_back({tmp[i].key,i,j-i});
   }
   for(size_t i=0;i<items.size();i++)items[i]=tmp[i].rows;
 }
};
Bucket storeMid[512][14][15];
U prefixes[512];
inline int middle(U a){return ((a>>4)&1)|((a>>12)&2)|((a>>20)&4)|((a>>28)&8);}
void collect(int m,int i,int j,U packed,int prev,unsigned data,unsigned used,unsigned blank,int cost){
 ++prefixes[m];
 if(!permit[m][middle(packed)])return;
 assert((packed>>27)==U(prev)&&data<=fieldMask&&used<512&&blank<=4&&cost<=68);
 storeMid[m][i][j].items.push_back(packed|(U(data)<<36)|(U(68-cost)<<56));
}
void init(int p){
 prepare(p);
 for(int m=0;m<512;m++)for(int z=0;z<9;z++)reflected[m]=(reflected[m]<<1)|((m>>z)&1);
 for(int m=0;m<512;m++)for(int x=0;x<16;x++){
    int c=x|(m&16)|480;
    permit[m][x]=m<=reflected[m]&&m<=c&&m<=reflected[c];
 }
 choose9[0][0]=1;
 for(int n=1;n<=14;n++){
    choose9[n][0]=1;
    for(int k=1;k<=n;k++)choose9[n][k]=choose9[n-1][k]+choose9[n-1][k-1];
 }
 build(collect,0,0,V0,V1,0,0,0,0,0);
}
using Count=array<U,2>;
struct Stat {
 U pref=0,groups=0,canonical=0,kept=0;
 Count fixed[8]{},miss[4]{},both{},center{};
 U hist[23][14][15]{},size[9]{};
 void save(int flags,int br,int bc,int p,int x,int y,int m,int c){
   int order=pop(flags);assert(order==1||order==2||order==4||order==8);
   int n=8/order;
   auto inc=[&](Count& a,int v){a[0]+=v;a[1]+=v*choose9[x][4]*choose9[y][5];};
   inc(fixed[0],n);
   if(order>1){
      auto bit=[flags](int i){return (flags>>i)&1;};
      inc(fixed[1],n*(bit(1)+bit(2))/2);
      inc(fixed[2],n*(bit(1)+bit(2))/2);
      inc(fixed[3],n*bit(3));
      inc(fixed[4],n*(bit(4)+bit(7))/2);
      inc(fixed[7],n*(bit(4)+bit(7))/2);
      inc(fixed[5],n*bit(5));inc(fixed[6],n*bit(6));
   }
   if(br==bc)inc(miss[br],n);
   else{assert(n%2==0);inc(miss[br],n/2);inc(miss[bc],n/2);}
   if(br&&bc)inc(both,n);
   inc(center,n*((!m)+(!c))/2);
   hist[p][x][y]+=n;
   ++size[n];++canonical;
 }
 void add(const Stat& s){
   pref+=s.pref;groups+=s.groups;canonical+=s.canonical;kept+=s.kept;
   for(int i=0;i<2;i++){
      both[i]+=s.both[i];center[i]+=s.center[i];
      for(int j=0;j<8;j++)fixed[j][i]+=s.fixed[j][i];
      for(int j=0;j<4;j++)miss[j][i]+=s.miss[j][i];
   }
   for(int i=1;i<=8;i++)size[i]+=s.size[i];
   for(int p=0;p<=22;p++)for(int x=4;x<=V0;x++)for(int y=5;y<=V1;y++)
      hist[p][x][y]+=s.hist[p][x][y];
 }
 void print(){
    cout<<"phase "<<phase<<" prefixes "<<pref<<" kept "<<kept<<" groups "<<groups<<" representatives "<<canonical<<"\n";
    for(int i:{1,2,4,8})cout<<"orbits "<<i<<" "<<size[i]<<"\n";
    auto pair=[](string name,Count n){cout<<name<<" "<<n[0]<<" "<<n[1]<<'\n';};
    cout<<"condition H HQ\n";
    pair("identity",fixed[0]);pair("reverse_y",fixed[1]);pair("reverse_x",fixed[2]);pair("half_turn",fixed[3]);
    pair("diagonal",fixed[4]);pair("other_diagonal",fixed[7]);pair("clockwise",fixed[6]);pair("counterclockwise",fixed[5]);
    pair("empty_center",center);pair("blank_both_axes",both);
    for(int i=0;i<4;i++)if(miss[i][0]){pair("blank_rows_"+to_string(i),miss[i]);pair("blank_columns_"+to_string(i),miss[i]);}
    U all=0,f=0,q=0;
    for(int p=0;p<=22;p++){
       Count cost{};
       for(int x=4;x<=V0;x++)for(int y=5;y<=V1;y++)if(hist[p][x][y]){
          U n=hist[p][x][y],h=n*choose9[x][4]*choose9[y][5];
          cout<<"bin "<<p<<" "<<x<<" "<<y<<" "<<n<<" "<<h<<'\n';
          cost[0]+=n;cost[1]+=h;
       }
       if(cost[0])pair("cost_"+to_string(p),cost);
       all+=cost[0];q+=cost[1];
    }
    for(auto n:fixed)f+=n[0];
    assert(f==canonical*8&&all==fixed[0][0]&&q==fixed[0][1]);
    assert(miss[0][0]+miss[1][0]+miss[2][0]+miss[3][0]==all);
    cout<<"PASS geometry phase "<<phase<<" H "<<all<<" HQ "<<q<<" representatives "<<canonical<<endl;
 }
};
Stat tables[512];
inline U flipX(U a){
 U b=0;
 for(int i=0;i<4;i++)b|=U(reflected[(a>>(9*i))&511])<<(9*i);
 return b;
}
inline Board makeBoard(U a,U b,int m){
 Board v{};
 for(int i=0;i<4;i++){v[i]=(a>>(9*i))&511;v[8-i]=(b>>(9*i))&511;}
 v[4]=m;return v;
}
inline int col(U a,U b,int m,int j){
 return middle(j>4?a>>(j-4):a<<(4-j))|(((m>>j)&1)<<4)|reflected[middle(j>4?b>>(j-4):b<<(4-j))];
}
inline int flags9(U a,U b,int m,int c){
 int flags=1+2*(a==b);
 auto cmp=[&](U v,U w,int k){
    if(min(v,w)<a||(min(v,w)==a&&max(v,w)<b))return false;
    if(v==a&&w==b)flags|=1<<k;
    if(v==b&&w==a)flags|=1<<(k+1);
    return true;
 };
 if(m==reflected[m]&&!cmp(flipX(a),flipX(b),2))return 0;
 if(m==c||m==reflected[c]){
    U v=0,w=0;
    for(int j=0;j<4;j++){
       v|=U(col(a,b,m,j))<<(9*j);
       w|=U(col(a,b,m,8-j))<<(9*j);
    }
    if(m==c&&!cmp(v,w,4))return 0;
    if(m==reflected[c]&&!cmp(flipX(v),flipX(w),6))return 0;
 }
 return flags;
}
#ifndef HOOK
inline void visit(const Board&,FILE*){}
#endif
void run(int m){
 auto& z=tables[m];z.pref=prefixes[m];
 if(m>reflected[m])return;
 double start=omp_get_wtime();
 for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
    auto& b=storeMid[m][i][j];b.seal();z.kept+=b.items.size();z.groups+=b.g.size();
 }
 int edge=pop(m&(m>>1));
 for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++){
   int u=V0+pop((511^m)&black(4))-i,v=V1+pop((511^m)&~black(4))-j;
   if(u>V0||v>V1||u<i||(u==i&&v<j))continue;
   auto& s=storeMid[m][i][j];auto& t=storeMid[m][u][v];
   for(const auto &a:s.g)for(const auto &b:t.g){
      int e=136+edge-int(a.key>>41)-int(b.key>>41);
      if(e<88)break;
      if(&s==&t&&a.pos>b.pos)continue;
      int used=(((a.key|b.key)>>29)&511)|m;
      if((used&257)!=257)continue;
      unsigned d=((a.key>>9)&fieldMask)+((b.key>>9)&fieldMask);
      if(!valid4(d))continue;
      d+=features(a.key&511,m,b.key&511,4);
      if(!valid4(d))continue;
      int br=((a.key>>38)&7)+((b.key>>38)&7)+(!m),bc=9-pop(used);
      int p=110-e,x=V0-(d&31),y=V1-((d>>5)&31);
      assert(br<=2&&bc<=2&&p>=15&&p<=22);
      for(int l=a.pos;l<a.pos+a.n;l++){
        U hi=s.items[l];
        int partial=middle(hi)|(m&16);
        for(int k=(&a==&b?l:b.pos);k<b.pos+b.n;k++){
          U lo=t.items[k];
          int c=partial|reflected[middle(lo)];
          if(c<m||reflected[c]<m)continue;
          U A=min(hi,lo),B=max(hi,lo);
          int flags=flags9(A,B,m,hi<=lo?c:reflected[c]);
          if(!flags)continue;
          z.save(flags,br,bc,p,x,y,m,c);
          visit(makeBoard(A,B,m),stderr);
        }
      }
   }
 }
 for(int i=0;i<=V0;i++)for(int j=0;j<=V1;j++)storeMid[m][i][j]=Bucket{};
 fprintf(stderr,"mask %d prefixes %lu groups %lu reps %lu seconds %.3f\n",m,z.pref,z.groups,z.canonical,omp_get_wtime()-start);
}
#ifndef HOOK
int main(int argc,char**argv){
 assert(argc==2&&string(argv[1]).find_first_not_of("01")==string::npos&&strlen(argv[1])==1);
 init(argv[1][0]-'0');
 vector<int> order;
 for(int i=0;i<512;i++)order.push_back(i);
 sort(order.begin(),order.end(),[](int i,int j){return prefixes[i]>prefixes[j];});
 #pragma omp parallel for schedule(dynamic)
 for(int i=0;i<512;i++)run(order[i]);
 Stat total;
 for(auto &s:tables)total.add(s);
 total.print();
}
#endif
