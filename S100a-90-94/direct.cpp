// Independent retained assignment test for the exceptional H layouts.
// One bit per padded site, no checkerboard packing and no flank/role quotas.
#include <bits/stdc++.h>
using namespace std;
using Mask=__uint128_t;
int cnt(Mask t){return __builtin_popcountll(t)+__builtin_popcountll(t>>64);}
Mask bit(int i){return Mask(1)<<i;}
int val(Mask v){return uint64_t(v)?__builtin_ctzll(v):64+__builtin_ctzll(v>>64);}
int w,h,s,ph;
string word;
vector<int> R,b;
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
long nodes,leaves;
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
    leaves++;
    cout<<"leaf";for(int r:b)cout<<" "<<r;cout<<" |";for(Mask x:d)cout<<" "<<val(x);cout<<endl;
}
int main(int argc,char **argv){
    assert(argc==4);
    ifstream f(argv[1]);f>>word;assert(word.size()==100);
    w=atoi(argv[2]);h=18-w;s=w+2;ph=atoi(argv[3]);
    assert(w>=7&&w<=9);
    for(int i=0;i<100;i++)if(word.substr(max(0,i-1),i?3:2).find('H')!=string::npos)R.push_back(i);
    assert(R.size()==77);
    b.resize(h);
    for(int y=0;y<h+2;y++)for(int x=0;x<s;x++){
        auto t=bit(y*s+x);
        colors[(x+y+ph)%2]|=t;
        if(x+1<s)can[0]|=t;
        if(x)can[1]|=t;
        if(y+1<h+2)can[2]|=t;
        if(y)can[3]|=t;
    }
    while(cin>>b[0]){
        H=0;
        for(int y=0;y<h;y++){
            if(y){cin>>b[y];assert(cin);}
            for(int x=0;x<w;x++)if(b[y]>>x&1)H|=bit((y+1)*s+x+1);
        }
        Sites d;
        for(int k=0;k<77;k++)d[k]=colors[R[k]%2]&(word[R[k]]=='H'?H:~H);
        visit(d);
        cerr<<"nodes "<<nodes<<" leaves "<<leaves<<" CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
    }
}
