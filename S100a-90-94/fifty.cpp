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
// Independent H-first verifier. C++20. Counts both checkerboard phases.
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdio>
using namespace std;

int W,H,P,N,phase,F;
int rows[14],vac[14][512],charge[512][512];
int suffix[15][512][27];
int count(int x){return popcount(unsigned(x));}
long complete,valid,disjoint;

int grid(int x,int y){
    return x>=0&&y>=0&&x<W&&y<H&&((rows[y]>>x)&1);
}

struct Site{int x,y,d;};
int n[2],q[2];
Site cand[2][27],chosen[10];

// Enumerate combinations by color, then check degree-two conflicts.
void choose(int col,int start,int need){
    if(!need){
        if(!col){choose(1,0,q[1]);return;}
        valid++;
        bool used[14][14]{};
        for(int i=0;i<q[0]+q[1];i++){
            auto [x,y,d]=chosen[i];
            if(d>2)continue;
            for(int k=0;k<4;k++){
                int xx=x+(k==0)-(k==1), yy=y+(k==2)-(k==3);
                if(!grid(xx,yy))continue;
                if(used[xx][yy])return;
                used[xx][yy]=true;
            }
        }
        disjoint++;
        labels::Mask hs=0,qs=0;
        for(int j=0;j<H;j++)hs|=labels::Mask(rows[j])<<((W+2)*(j+1)+1);
        // indices 0 through 8 are the chosen Q
        for(int j=0;j<9;j++)qs|=labels::bit((chosen[j].y+1)*(W+2)+chosen[j].x+1);
        labels::test(hs,qs);
        return;
    }
    for(int i=start;i<=n[col]-need;i++){
        chosen[(col?q[0]:0)+need-1]=cand[col][i];
        choose(col,i+1,need-1);
    }
}

void finish(){
    n[0]=n[1]=0;
    int degree=0,sites[2]{},interior[2]{};
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        int d=grid(x-1,y)+grid(x+1,y)+grid(x,y-1)+grid(x,y+1);
        int c=(x+y+phase)&1;
        if(grid(x,y)){
            sites[c]++;
            degree+=d;
            interior[c]+=(d==4);
        }else if(d>=2)cand[c][n[c]++]={x,y,d};
    }
    assert(sites[0]+q[0]==N/2&&sites[1]+q[1]==N/2);
    assert(interior[0]<=13&&interior[1]<=14);
    assert(2*(sites[0]+sites[1])-degree/2<=P);
    if(n[0]>=q[0]&&n[1]>=q[1]){
        complete++;
        choose(0,0,q[0]);
    }
}

// For each (y, preceding row, vacancies left), bucket next rows by
// charge plus minimum future charge. Entries with cost above P are omitted.
struct Bucket{
    unsigned short mask[512];
    int upto[21];
} nextrow[14][512][27];

void prepare(int Z){
    for(int b=0;b<=F;b++){
        for(int c=0;c<=F;c++)charge[b][c]=count(c&~b)+count(c&~(c>>1));
        for(int z=0;z<=Z;z++)suffix[H][b][z]=z?100:0;
    }
    for(int y=H-1;y>=0;y--)for(int b=0;b<=F;b++)for(int z=0;z<=Z;z++){
        Bucket &B=nextrow[y][b][z];
        int num[21]{}, cost[512], best=100;
        int first=(y==0||y==H-1);
        for(int c=first;c<=F;c++){
            int t=z-W+count(c);
            int f=t<0?100:charge[b][c]+suffix[y+1][c][t];
            if(f<=P)num[f]++;
            cost[c]=f;
            best=min(best,f);
        }
        suffix[y][b][z]=best;
        int start[21]{}, end=0;
        for(int f=0;f<=P;f++){
            start[f]=end;
            B.upto[f]=(end+=num[f]);
        }
        for(int c=first;c<=F;c++)if(cost[c]<=P)B.mask[start[cost[c]]++]=c;
    }
}

// a and z count odd-color and total vacancies still required.
// e,f allow vacancies with <2 H neighbors. i,j allow interior H.
void grow(int y,int b,int p,int a,int z,int u,int v,int i,int j,int e,int f){
    if(y==H){
        if((u&1)&&(u&(1<<(W-1))))finish();
        return;
    }
    Bucket &B=nextrow[y][b][z];
    for(int pos=0;pos<B.upto[p];pos++){
        int c=B.mask[pos],t=z-W+count(c),r=a-vac[y][c];
        if(r<0||r>t)continue;
        int ni=i,nj=j,ne=e,nf=f;
        if(y){
            int l=b<<1,right=b>>1,k=((y-1+phase)%2)?0xaaa:0x555;
            int low=F&~(b|((l&right)|(v&c)|((l|right)&(v|c))));
            int inner=b&v&c&l&right;
            ni-=count(inner&k);
            nj-=count(inner&~k);
            ne-=count(low&k);
            nf-=count(low&~k);
            if(ni<0||nj<0||ne<0||nf<0)continue;
        }
        rows[y]=c;
        grow(y+1,c,p-charge[b][c],r,t,u|c,b,ni,nj,ne,nf);
    }
}

void solve(){
    F=(1<<W)-1;
    q[0]=4;q[1]=5;
    int Z=W*H-N+q[0]+q[1];
    assert(Z<27&&H<14&&W<=9);
    prepare(Z);
    complete=valid=disjoint=0;
    for(phase=0;phase<=1;phase++){
        labels::setup(W,H,phase);
        for(int y=0;y<H;y++)for(int c=0;c<=F;c++)
            vac[y][c]=count((F^c)&(((y+phase)%2)?0xaaa:0x555));
        int A=(W*H+1-phase)/2-N/2+q[0];
        grow(0,0,P,A,Z,0,0,13,14,A-q[0],Z-A-q[1]);
    }
    printf("%d %d %d  %ld  %ld  %ld\n",N,W,H,complete,valid,disjoint);

    fflush(stdout);
}

int main(){
    P=20;N=64;
    puts("N W H  H_layouts  caps  disjoint");
    for(W=1;2*W<=P-2;W++)
        for(H=W;W+H<=P-2;H++)if(W*H>=N)solve();
    cout<<"PASS no 51+ retained assignment through dimension sum 18, nodes "<<labels::nodes<<endl;
}
