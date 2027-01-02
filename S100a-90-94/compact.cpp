// S100a. See FIFTY.md for the separate large-box argument.
#ifdef NDEBUG
#error Assertions required
#endif
// Retained assignment test given H and Q.
// One bit per padded site, no checkerboard packing and no flank/role quotas.
#include <bits/stdc++.h>
using namespace std;
namespace labels {
using Mask=__uint128_t;
int cnt(Mask t){return __builtin_popcountll(t)+__builtin_popcountll(t>>64);}
Mask bit(int i){return Mask(1)<<i;}
int val(Mask v){return uint64_t(v)?__builtin_ctzll(v):64+__builtin_ctzll(v>>64);}
int w,h,s,ph;
string word;
vector<int> R;
Mask H,colors[2],can[4];
using Sites=array<Mask,77>;
Mask moves(Mask a,int k){
    a&=can[k];
    if(k==0)return a<<1;
    if(k==1)return a>>1;
    if(k==2)return a<<s;
    return a>>s;
}
Mask touch(Mask x){return moves(x,0)|moves(x,1)|moves(x,2)|moves(x,3);}
bool sweep(Sites &d,int start,int step){
    Mask dirs[4];fill_n(dirs,4,d[start]);
    for(int j=start+step;j>=0&&j<77;j+=step){
        int span=abs(R[j]-R[j-step]);
        Mask u=0;
        if(span==1){
            Mask next[4];
            for(int k=0;k<4;k++){
                Mask prev=0;
                for(int t=0;t<4;t++)if((k^t)!=1)prev|=dirs[t];
                next[k]=moves(prev,k)&d[j];
                u|=next[k];
            }
            copy_n(next,4,dirs);
        }else{
            u=d[j-step];
            for(int t=0;t<span;t++)u=touch(u)&~H;
            u&=d[j];fill_n(dirs,4,u);
        }
        if(!u)return false;
        d[j]=u;
    }
    return true;
}
long nodes;
void visit(Sites d){
    nodes++;
    int j=-1;
    for(;;){
        auto old=d;
        if(!sweep(d,0,1)||!sweep(d,76,-1))return;
        Mask reserved=0,once=0,twice=0;
        for(auto x:d){
            if(!(x&(x-1))){
                if(x&reserved)return;
                reserved|=x;
            }
            twice|=once&x;once|=x;
        }
        if(H&~once)return;
        Mask only=H&~twice;
        int n=130;
        for(int k=0;k<77;k++){
            Mask& x=d[k];
            if(x&(x-1))x&=~reserved;
            if(x&only){x&=only;if(cnt(x)!=1)return;}
            if(!x)return;
            int c=cnt(x);
            if(c>1&&c<n)j=k,n=c;
        }
        if(d!=old)continue;
        if(n==130)break;
        Mask choices=d[j];
        for(;choices;choices&=choices-1){
            d[j]=choices&-choices;visit(d);
        }
        return;
    }
    cerr<<"UNRESOLVED retained assignment"<<endl;
    exit(2);
}
void setup(int W,int Ht,int phase){
    w=W;h=Ht;s=w+2;ph=phase;
    assert((h+2)*s<=128);
    R.clear();colors[0]=colors[1]=0;fill_n(can,4,0);
    word="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
    for(int i=0;i<100;i++)if(word.substr(max(0,i-1),i?3:2).find('H')!=string::npos)R.push_back(i);
    assert(R.size()==77);

    for(int y=0;y<h+2;y++)for(int x=0;x<s;x++){
        auto t=bit(y*s+x);
        colors[(x+y+ph)%2]|=t;
        if(x+1<s)can[0]|=t;
        if(x)can[1]|=t;
        if(y+1<h+2)can[2]|=t;
        if(y)can[3]|=t;
    }
}
void test(Mask occupied,Mask q){
    H=occupied;Sites d;
    assert(cnt(H)==55&&cnt(q)==9&&!(q&H));
    for(int k=0;k<77;k++){
        int t=R[k];
        Mask m=word[t]=='H'?H:word[t-1]=='H'&&word[t+1]=='H'?q:~(H|q);
        d[k]=colors[t%2]&m;
    }
    visit(d);
}
}
#include <vector>
#include <algorithm>
std::vector<int> choices[5][10];
#include <iostream>
#include <cassert>
using namespace std;
using Grid=__uint128_t;
int pc(int m){return __builtin_popcount(m);}
int pc(Grid m){return __builtin_popcountll(m)+__builtin_popcountll(m>>64);}
Grid near4(Grid m){return (m<<1)|(m>>1)|(m<<10)|(m>>10);}
Grid interior(Grid m){return m&(m<<1)&(m>>1)&(m<<10)&(m>>10);}
int W,H,P,N,F;
Grid parity;
long boards,valid,disjoint;
void low(Grid Hs,Grid Q,Grid lo,int a,int b){
  if(pc(lo&parity)<a||pc(lo&~parity)<b)return;
  Grid I=interior(Hs)&~near4(lo);
  if(pc(I&parity)>13||pc(I&~parity)>14)return;
  if(a+b==0){
    Grid J=interior(Hs);
    assert(pc(Hs)==55&&pc(Hs)+pc(Q)==N&&!(Hs&Q));
    if(pc(J&parity)>13||pc(J&~parity)>14)return;
    for(Grid q=Q;q;q&=q-1)if(pc(Hs&near4(q&-q))<2)return;
    valid++;
    Grid forced=0;
    for(Grid q=Q;q;q&=q-1){
       Grid adj=Hs&near4(q&-q);
       if(pc(adj)==2){
          if(adj&forced)return;
          forced|=adj;
       }
    }
    disjoint++;
    // Map the selected H and Q to the larger one-cell-padded lattice.
    labels::setup(W,H,!(parity&1));
    Grid hs=0,qs=0;
    for(int y=0;y<H;y++){
       hs|=((Hs>>(10*y))&F)<<((y+1)*(W+2)+1);
       qs|=((Q>>(10*y))&F)<<((y+1)*(W+2)+1);
    }
    labels::test(hs,qs);
    return;
  }
  if(!a)lo&=~parity;
  if(!b)lo&=parity;
  for(Grid c=lo;c;c&=c-1){
    if(pc(c)<a+b)break;
    Grid q=c&-c,z=near4(q);
    low(Hs^q,Q|q,(c^q)&~z,a-bool(q&parity),b-bool(q&~parity));
  }
}
void high(Grid Hs,Grid Q,Grid lo,Grid hi,int a,int b,int d){
  low(Hs,Q,lo,a,b);
  if(!a)hi&=~parity;
  if(!b)hi&=parity;
  if(!d)hi&=near4(Q);
  for(Grid c=hi;c;c&=c-1){
    Grid q=c&-c,z=near4(q);
    int k=pc(z&Hs)-2;
    if(k<0||k>d)continue;
    high(Hs^q,Q|q,lo&~z,c^q,a-bool(q&parity),b-bool(q&~parity),d-k);
  }
}
void finish(Grid K,int d){
  boards++;
  Grid u=K<<10,v=K>>10,l=K<<1,r=K>>1;
  Grid lo=K&(((u&v)&~(l|r))|((l&r)&~(u|v))|((u^v)&(l^r)));
  Grid hi=K&(((u&v)&(l|r))|((l&r)&(u|v)));
  for(int i=0;i<2;i++){
    if(pc(lo&parity)>=4-d&&pc(lo&~parity)>=(5)-d)
      high(K,0,lo,hi,4,5,d);
    parity=~parity;
  }
}
void grow(int y,int b,int used,int z,int a,int rem,Grid K){
 if(y==H){
   if(z==0&&a==0&&used==F)finish(K,rem);
   return;
 }
 if(a<0||a>z)return;
 int lost=used^b;
 // Charge each extra horizontal run and every vertical restart.
 for(int c:choices[rem][min(z,W)])if((c&b)||!b){
    int cost=pc(c&~(c<<1))-1+pc(c&lost);
    if(cost>rem)continue;
    int t=pc(F^c);
    if(t>z)continue;
    if(z-t<(H-y-1)*(pc(used&~c)-(rem-cost)))continue;
    int aa=pc((F^c)&(y%2?0xaaa:0x555));
    grow(y+1,c,used|c,z-t,a-aa,rem-cost,K|(Grid(c)<<(10*y)));
 }
}
// The 48-contact walk from mrcoven94, PR 472, as preserved in Round 90.
void lower(){
    string moves="UUUUURURDDLDRRUUUURDDRRULUURRDRRURDDRDLLULLDRDRRDLLDDLULLURRULLLDDLDRRDDRRURRUURDDDRURULURRURULLDLU";
    labels::setup(8,8,0);
    auto &word=labels::word;
    vector<pair<int,int>> points{{0,0}};
    for(char c:moves){
        auto [x,y]=points.back();
        points.emplace_back(x+(c=='R')-(c=='L'),y+(c=='U')-(c=='D'));
    }
    int score=0;assert(points.size()==100);
    for(int i=0;i<100;i++)for(int j=0;j<i;j++){
        auto [x,y]=points[i];auto [a,b]=points[j];
        int d=abs(x-a)+abs(y-b);
        assert(d>0&&(i!=j+1||d==1));
        if(i>j+1&&d==1&&word[i]=='H'&&word[j]=='H')score++;
    }
    assert(score==48);
    cout<<"PASS existing 48-contact witness"<<endl;
}
int main(){
 lower();
 cout<<"N W H  K  caps  disjoint"<<endl;
 N=64;P=20;
 for(W=1;W<=(P-2)/2;W++)for(H=W;H+W<=P-2;H++)if(H*W>=N){
 F=(1<<W)-1;parity=0; for(int i=0;i<W;i++)for(int j=0;j<H;j++)if((i+j)%2==0)parity|=Grid(1)<<(10*j+i);
 for(int r=0;r<=4;r++)for(int u=0;u<=W;u++){
    choices[r][u].clear();
    for(int c=1;c<=F;c++)if(pc(F^c)<=u&&pc(c&~(c<<1))<=r+1)choices[r][u].push_back(c);
 }
 boards=valid=disjoint=0;
 grow(0,0,0,W*H-N,(W*H+1)/2-N/2,P-W-H,0);
 cout<<N<<" "<<W<<" "<<H<<"  "<<boards<<"  "<<valid<<"  "<<disjoint<<endl;
}
 cout<<"PASS no 51+ retained assignment through dimension sum 18, nodes "<<labels::nodes<<endl;
}
