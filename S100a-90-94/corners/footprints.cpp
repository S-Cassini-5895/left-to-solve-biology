// Secondary K-footprint count. Top, bottom and each intervening row occupied.
// Neighbouring rows overlap. Require both outside columns at the last row.
// No interior column can be missing for a passing set, see REVIEW.md.
#include <array>
#include <bit>
#include <cassert>
#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;
struct Step {int mask,missing0,missing1,cost;};
int W,H,F,N,P;
vector<Step> steps[2][256];
int64_t memo[12][256][7][7][20][4];
int64_t calc(int y,int prev,int a,int b,int budget,int edges){
 if(y==H)return (!a&&!b&&edges==3);
 auto& n=memo[y][prev][a][b][budget][edges];
 if(n>=0)return n;
 n=0;
 for(auto [r,x,z,c]:steps[y%2][prev]){
   if(x>a||z>b||c>budget)continue;
   n+=calc(y+1,r,a-x,b-z,budget-c,edges|(r&1)|((r&(1<<(W-1)))?2:0));
 }
 return n;
}
int pop(int z){return popcount(static_cast<unsigned>(z));}
int main(){
 const int expected[]={1,1172,3915,4500,32,163668,760,668298};
 int i=0;
 for(int n:{60,62}){N=n;
   P=(N==60?18:19);
   for(W=1;2*W<=P-2;W++)for(H=W;W+H<=P-2;H++)if(W*H>=N){
     F=(1<<W)-1;
     for(int y=0;y<=1;y++)for(int p=0;p<=F;p++){
       auto& s=steps[y][p];s.clear();
       for(int r=1;r<=F;r++)if(!p||(r&p)){
         int missing=F^r,red=pop(missing&(y?170:85));
         int cost=2*pop(r)-pop(p&r)-pop(r&(r>>1));
         s.push_back({r,red,pop(missing)-red,cost});
       }
     }
     int a=(W*H+1-N)/2,b=W*H-N-a;
     for(int y=0;y<H;y++)for(int r=0;r<=F;r++)for(int x=0;x<=a;x++)
       for(int z=0;z<=b;z++)for(int c=0;c<=P;c++)for(auto& v:memo[y][r][x][z][c])v=-1;
     auto count=calc(0,0,a,b,P,0);
     cout<<N<<" "<<W<<" "<<H<<" "<<count<<endl;
     if(i>=8||count!=expected[i++])return 1;
   }
 }
 return i!=8;
}
