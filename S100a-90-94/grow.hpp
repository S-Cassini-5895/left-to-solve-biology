// Geometry of 8 x 10. Odd labels on even x+y (phase 0).
using U=uint64_t;
inline int pc(unsigned x){return __builtin_popcount(x);}
int rev[256];
constexpr int even(int y){return y%2?170:85;}
inline int gain(int a,int b){return pc(a&b)+pc(b&(b>>1));}
int best[11][256][13][14];
void prepare(){
 for(int a=0;a<256;a++){
    for(int m=0;m<8;m++)rev[a]=rev[a]*2+((a>>m)&1);
    for(int i=0;i<=12;i++)for(int j=0;j<=13;j++)best[10][a][i][j]=(i||j)?-999:0;
 }
 for(int y=9;y>=0;y--)for(int i=0;i<=12;i++)for(int j=0;j<=13;j++)for(int a=0;a<256;a++){
    int high=-999;
    for(int b=(y==0||y==9);b<256;b++){
       int ii=i-4+pc(b&even(y)),jj=j-4+pc(b&even(y+1));
       if(ii<0||jj<0)continue;
       high=max(high,gain(a,b)+best[y+1][b][ii][jj]);
    }
    best[y][a][i][j]=high;
 }
}
// Four five-bit counters: low vacancies, interior sites.
unsigned data3(int a,int b,int c,int y){
 int l=(b<<1)&255,r=b>>1,high=(l&r)|(a&c)|((l|r)&(a|c));
 int low=255&~(b|high),inside=b&a&c&l&r,k=even(y);
 return pc(low&k)+(pc(low&~k)<<5)+(pc(inside&k)<<10)+(pc(inside&~k)<<15);
}
bool ok(unsigned d){
 return (d&31)<=8&&((d>>5)&31)<=8&&((d>>10)&31)<=13&&((d>>15)&31)<=14;
}
struct Arc{uint8_t row,i,j,c,ub;};
vector<Arc> arcs[5][256][13][14];
template<class Put>void grow(Put& put,int y,int a,int b,int i,int j,int e,int used,unsigned d,U packed,bool blank){
 if(y==5){put(a,b,i,j,e,used,d,packed,blank);return;}
 auto &v=arcs[y][b][i][j];
 if(v.empty()){
  for(int c=!y;c<256;c++){
    int ii=i-4+pc(c&even(y)),jj=j-4+pc(c&even(y+1));
    if(ii<0||jj<0)continue;
    int cost=gain(b,c),ub=cost+best[y+1][c][ii][jj];
    if(ub<0)continue;
    v.push_back({uint8_t(c),uint8_t(ii),uint8_t(jj),uint8_t(cost),uint8_t(ub)});
  }
  sort(v.begin(),v.end(),[](Arc x,Arc z){return x.ub==z.ub?x.row<z.row:x.ub>z.ub;});
 }
 for(auto t:v){
    if(e+t.ub<88)break;
    int c=t.row,ii=t.i,jj=t.j,f=e+t.c;
    unsigned more=d+(y?data3(a,b,c,y-1):0);
    if(!ok(more))continue;
    grow(put,y+1,b,c,ii,jj,f,used|c,more,(packed<<8)|c,blank||!c);
 }
}
template<class Put>void build(Put& put){
 grow(put,0,0,0,12,13,0,0,0,0,false);
}
