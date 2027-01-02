// Include the production sources. Only the prefix source is replaced.
#include "labels.hpp"
#include <set>
static_assert(w==8&&ht==10&&ph==0);
set<Board> received;
void visit8(const Board& b){assert(received.insert(b).second);}
namespace eight{
#include "grow.hpp"
using Half=array<int,5>;
set<Half> halves;
template<class Put>void sample(Put& put);
#define SOLVE
#define build sample
#include "box8.hpp"
#undef build

int pix(int m,int x){return x>=0&&x<8&&((m>>x)&1);}
int reverseRow(int b){int m=0;for(int x=0;x<8;x++)m+=pix(b,x)<<(7-x);return m;}
template<class Put>void sample(Put& put){
 for(auto r:halves){
   int v[2]={12,13},edge=0,used=0;unsigned d=0; U packed=0;
   for(int y=0;y<5;y++){
      for(int x=0;x<8;x++)v[(x+y)%2]-=!pix(r[y],x);
      edge+=gain(y?r[y-1]:0,r[y]);
      if(y)d+=data3(y>=2?r[y-2]:0,r[y-1],r[y],y-1);
      used|=r[y];packed=256*packed+r[y];
   }
   if(v[0]>=0&&v[1]>=0&&ok(d))put(r[3],r[4],v[0],v[1],edge,used,d,packed,false);
 }
}
void admit(Half a){if(a[0])halves.insert(a);}
void add(Board b){
 for(int half=0;half<2;half++){
    Half a;
    for(int y=0;y<5;y++)a[y]=half?reverseRow(b[9-y]):b[y];
    admit(a);
    for(int i=0;i<40;i++){
       auto q=a;q[i/8]^=1<<(i%8);admit(q);
       if(!pix(a[i/8],i%8))continue;
       for(int j=0;j<40;j++)if(!pix(a[j/8],j%8)&&(i%8+i/8+j%8+j/8)%2==0){
          auto t=q;t[j/8]^=1<<(j%8);admit(t);
       }
    }
 }
}
void seam(){
 add({16,112,126,254,230,254,252,252,255,126});
 add({12,126,126,118,115,255,255,254,126,48});
 add({30,63,255,127,127,63,51,62,62,50});
 init8();
 Tally test,ref;
 for(auto j:tasks())run8(j,test);
 set<Board> want;
 long pairs=0;
 for(auto a:halves)for(auto b:halves)if(a<b){
    pairs++;
    Board r;
    for(int y=0;y<5;y++){r[y]=a[y];r[9-y]=reverseRow(b[y]);}
    int n[2]{},xq[2]{},in[2]{},used=0,deg=0;
    for(int y=0;y<10;y++){
       used|=r[y];
       for(int x=0;x<8;x++){
          int p=(x+y)%2;
          int d=pix(r[y],x-1)+pix(r[y],x+1)+(y&&pix(r[y-1],x))+(y<9&&pix(r[y+1],x));
          if(pix(r[y],x)){deg+=d;n[p]++;in[p]+=(d==4);}
          else xq[p]+=(d>=2);
       }
    }
    assert(deg%2==0);
    if(n[0]!=28||n[1]!=27||deg<176||(used&129)!=129||xq[0]<4||xq[1]<5||in[0]>13||in[1]>14)continue;
    ref.hist[110-deg/2][xq[0]][xq[1]]+=2;
    assert(want.insert(r).second);
 }
 assert(!want.empty()&&want==received&&test.rep==want.size());
 for(int k=0;k<23;k++)for(int i=0;i<13;i++)for(int j=0;j<14;j++)assert(test.hist[k][i][j]==ref.hist[k][i][j]);
 cout<<"PASS half payloads "<<halves.size()<<" unordered pairs "<<pairs<<" eligible representatives "<<want.size()<<endl;
}
void triples(){
 for(int a=0;a<256;a++){
    assert(rev[a]==reverseRow(a));
    for(int b=0;b<256;b++){
       int g=0;
       for(int x=0;x<8;x++)g+=pix(b,x)*(pix(b,x+1)+pix(a,x));
       assert(gain(a,b)==g);
       for(int c=0;c<256;c++){
          unsigned d=0;
          for(int x=0;x<8;x++){
             int k=pix(a,x)+pix(c,x)+pix(b,x-1)+pix(b,x+1);
             if(pix(b,x)?k==4:k<2)d+=1u<<(5*(2*pix(b,x)+x%2));
          }
          assert(data3(a,b,c,0)==d);
          assert(data3(a,b,c,1)==(((d&0x7c1f)<<5)|((d>>5)&0x7c1f)));
       }
    }
 }
 cout<<"PASS 65536 edge transitions, 33554432 counter transitions"<<endl;
}
}
M rng=8289;
M draw(){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return rng;}
M shiftRef(M m,int p,int k){
 M v=0;
 for(int i=0;i<120;i++)if((i%10+i/10)%2==p&&(m&bit(i/2))){
    int x=i%10+(k==1)-(k==0),y=i/10+(k==3)-(k==2);
    if(x>=0&&x<10&&y>=0&&y<12)v|=bit((10*y+x)/2);
 }
 return v;
}
void testMask(M m,int p){
 M v=0,d=0;
 M dirs[]={west(m,p),east(m,p),north(m,p),south(m,p)};
 for(int i=0;i<4;i++){
    M q=shiftRef(m,p,i);
    assert(q==(dirs[i]&all[1-p]));d|=q&v;v|=q;
 }
 assert(v==near(m,p)&&d==multi(m,p));
}
void shifts(){
 for(int p=0;p<2;p++){
    testMask(0,p);testMask(all[p],p);
    for(int i=0;i<60;i++)for(int j=i;j<60;j++)testMask(bit(i)|bit(j),p);
    for(int t=0;t<10000;t++)testMask(draw()&all[p],p);
 }
 cout<<"PASS 23664 masks against padded coordinates"<<endl;
}
// Recompute supports with scalar adjacency and a scan of all vacancy subsets.
long checks[4]{},subsets=0,good=0;
void side(const Board& b,int p){
 A h{};
 M nb[2][60]{};
 for(int i=0;i<120;i++){
    int x=i%10,y=i/10,c=(x+y)%2;
    if(x&&x<=8&&y&&y<=10&&eight::pix(b[y-1],x-1))h[c]|=bit(i/2);
    for(int j=0;j<120;j++)if(abs(j%10-x)+abs(j/10-y)==1)nb[c][i/2]|=bit(j/2);
 }
 assert(popcount(h[0])==28&&popcount(h[1])==27);
 M available=all[p]&~h[p],hydro=h[1-p],X=0,interior=0;
 M hh1=0,hh2=0;
 for(int i=0;i<60;i++){
    if((available&bit(i))&&popcount(nb[p][i]&hydro)>=2)X|=bit(i);
    if(!(hydro&bit(i)))continue;
    int d=popcount(nb[1-p][i]&h[p]);
    if(d>=1)hh1|=bit(i);
    if(d>=2)hh2|=bit(i);
    if(d==4)interior|=bit(i);
 }
 int n=4+p;
 checks[clamp(popcount(X)-n+1,0,3)]++;
 M ans[12]{},q=0,must=~M(0);
 for(M s=X;s;s=(s-1)&X)if(popcount(s)==n){
    subsets++;
    M forced=0,can=0,out=0;bool clash=false;
    for(M r=s;r;r&=r-1){
       M hit=nb[p][countr_zero(r)]&hydro;
       can|=hit;
       if(popcount(hit)==2){
          if(forced&hit)clash=true;
          forced|=hit;
       }
    }
    if(clash||popcount(can)<2*n)continue;
    if(popcount(can)==2*n)forced=can;
    for(M r=hydro;r;r&=r-1)if(nb[1-p][countr_zero(r)]&available&~s)out|=r&-r;
    M supports[12]{};
    supports[1]=hh1&~forced;supports[2]=hh2&~forced;
    supports[4]=can&hh1;supports[7]=out&hh1&~forced;supports[9]=out&can;
    bool ok=true;
    for(int role:{7,9}){
       int quota=role==7?5:1+p;
       if(popcount(supports[role])<quota)ok=false;
       if(popcount(supports[role])==quota)
          for(int other:{1,2,4,7,9})if(other!=role)supports[other]&=~supports[role];
    }
    if(!ok)continue;
    if(popcount(interior)==14-p)for(int role:{1,2})supports[role]&=interior;
    for(int role:{1,2,4,7,9})ans[role]|=supports[role];
    q|=s;must&=s;
 }
 Side impl;
 assert(impl.build(p,h)==bool(q));
 assert(impl.q==q&&impl.must==must);
 for(int role:{1,2,4,7,9})assert(impl.perm[role]==ans[role]);
 good+=q!=0;
}
void roles(){
 for(int p=0;p<2;p++)side({125,127,127,127,127,127,127,127,0,0},p);
 for(auto& b:received)for(int p=0;p<2;p++)side(b,p);
 for(int t=0;t<256;t++){
    Board b{};
    for(int p=0;p<2;p++)for(int left=28-p;left;){
       int y=draw()%10,x=(draw()%4)*2+((y+p)%2);
       if(!eight::pix(b[y],x)){b[y]|=1<<x;left--;}
    }
    for(int p=0;p<2;p++)side(b,p);
 }
 cout<<"PASS role tests by omissions (<0,0,1,2+)";
 for(long n:checks){assert(n);cout<<" "<<n;}
 cout<<" subsets "<<subsets<<" successful sides "<<good<<endl;
}
int main(int argc,char** argv){
 assert(argc==2);ifstream f(argv[1]);f>>word;assert(f);init();
 eight::seam();eight::triples();shifts();roles();
}
