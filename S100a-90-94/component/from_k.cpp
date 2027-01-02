// Footprint-first verifier. C++20 with unsigned 128-bit integers.
#include <iostream>
#include <cassert>
using namespace std;
using Grid=__uint128_t;
int pc(int m){return __builtin_popcount(m);}
int pc(Grid m){return __builtin_popcountll(m)+__builtin_popcountll(m>>64);}
Grid near4(Grid m){return (m<<1)|(m>>1)|(m<<10)|(m>>10);}
Grid interior(Grid m){return m&(m<<1)&(m>>1)&(m<<10)&(m>>10);}
int p(Grid m){return 2*pc(m)-pc(m&(m<<1))-pc(m&(m<<10));}
int W,H,P,N,F;
Grid parity;
long boards,valid,disjoint;

// All remaining Q are degree two in the original footprint.
void low(Grid Hs,Grid Q,Grid lo,int a,int b){
    if(pc(lo&parity)<a||pc(lo&~parity)<b)return;
    Grid I=interior(Hs)&~near4(lo);
    if(pc(I&parity)>13||pc(I&~parity)>14)return;
    if(a+b==0){
        Grid J=interior(Hs);
        assert(pc(Hs)==(N==60?52:53)&&pc(Hs)+pc(Q)==N&&!(Hs&Q));
        assert(pc(Q&parity)==4&&p(Hs)<=P);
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

// a,b are Q still required. d is the remaining p budget.
// Try ending the higher-degree list, then all ways to extend it.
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
    assert(pc(K)==N&&pc(K&parity)==N/2&&p(K)+d==P);
    Grid u=K<<10,v=K>>10,l=K<<1,r=K>>1;
    Grid lo=K&(((u&v)&~(l|r))|((l&r)&~(u|v))|((u^v)&(l^r)));
    Grid hi=K&(((u&v)&(l|r))|((l&r)&(u|v)));
    int b=N==62?5:4;
    for(int phase=0;phase<2;phase++){
        if(pc(lo&parity)>=4-d&&pc(lo&~parity)>=b-d)
            high(K,0,lo,hi,4,b,d);
        parity=~parity;
    }
}

// b is the last row. z counts all vacancies and a the even ones still
// required. rem counts the remaining allowed extra runs beyond W+H.
void grow(int y,int b,int used,int z,int a,int rem,Grid K){
    if(y==H){
        if(z==0&&a==0&&used==F)finish(K,rem);
        return;
    }
    if(a<0||a>z)return;
    int lost=used^b;
    for(int c=1;c<=F;c++)if((c&b)||!b){
        int cost=pc(c&~(c<<1))-1+pc(c&lost);
        if(cost>rem)continue;
        int t=pc(F^c);
        if(t>z)continue;
        if(z-t<(H-y-1)*(pc(used&~c)-(rem-cost)))continue;
        int aa=pc((F^c)&(y%2?0xaaa:0x555));
        grow(y+1,c,used|c,z-t,a-aa,rem-cost,K|(Grid(c)<<(10*y)));
    }
}

int main(){
    cout<<"N W H  K  caps  disjoint"<<endl;
    for(N=60;N<=62;N+=2){
        P=N==60?18:19;
        for(W=1;W<=(P-2)/2;W++)for(H=W;H+W<=P-2;H++)if(H*W>=N){
            assert(W<=8&&H<=11);
            F=(1<<W)-1;
            parity=0;
            for(int i=0;i<W;i++)for(int j=0;j<H;j++)
                if((i+j)%2==0)parity|=Grid(1)<<(10*j+i);
            boards=valid=disjoint=0;
            grow(0,0,0,W*H-N,(W*H+1)/2-N/2,P-W-H,0);
            cout<<N<<" "<<W<<" "<<H<<"  "<<boards<<"  "<<valid<<"  "<<disjoint<<endl;
            assert(!disjoint);
        }
    }
}
