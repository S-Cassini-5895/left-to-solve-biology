// Independent H-first verifier. C++20. Counts both checkerboard phases.
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdio>
using namespace std;

int W,H,P,N,phase,F;
int rows[14],vac[14][256],charge[256][256];
int suffix[15][256][24];
int count(int x){return popcount(unsigned(x));}
long complete,valid,disjoint;

int grid(int x,int y){
    return x>=0&&y>=0&&x<W&&y<H&&((rows[y]>>x)&1);
}

struct Site{int x,y,d;};
int n[2],q[2];
Site cand[2][24],chosen[10];

// Enumerate combinations by color, then check degree-two conflicts.
void choose(int col,int start,int need){
    if(!need){
        if(!col){choose(1,0,q[1]);return;}
        valid++;
        bool used[12][12]{};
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
    unsigned char mask[256];
    int upto[21];
} nextrow[12][256][24];

void prepare(int Z){
    for(int b=0;b<=F;b++){
        for(int c=0;c<=F;c++)charge[b][c]=count(c&~b)+count(c&~(c>>1));
        for(int z=0;z<=Z;z++)suffix[H][b][z]=z?100:0;
    }
    for(int y=H-1;y>=0;y--)for(int b=0;b<=F;b++)for(int z=0;z<=Z;z++){
        Bucket &B=nextrow[y][b][z];
        int num[21]{}, cost[256], best=100;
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
    q[0]=4;q[1]=(N==60?4:5);
    int Z=W*H-N+q[0]+q[1];
    assert(Z<24&&H<12&&W<=8);
    prepare(Z);
    complete=valid=disjoint=0;
    for(phase=0;phase<=1;phase++){
        for(int y=0;y<H;y++)for(int c=0;c<=F;c++)
            vac[y][c]=count((F^c)&(((y+phase)%2)?0xaaa:0x555));
        int A=(W*H+1-phase)/2-N/2+q[0];
        grow(0,0,P,A,Z,0,0,13,14,A-q[0],Z-A-q[1]);
    }
    printf("%d %d %d  %ld  %ld  %ld\n",N,W,H,complete,valid,disjoint);
    assert(!disjoint);
    fflush(stdout);
}

int main(){
    puts("N W H  H_layouts  caps  disjoint");
    for(N=60;N<=62;N+=2){
        P=N==60?18:19;
        for(W=1;2*W<=P-2;W++)
            for(H=W;W+H<=P-2;H++)if(W*H>=N)solve();
    }
}
