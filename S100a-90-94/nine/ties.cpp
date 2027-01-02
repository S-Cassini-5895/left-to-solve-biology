// Independent fixed-layout enumeration on 9x9 via contour variation,
// triangular prefixes and final site-by-site eligibility.
#include <bits/stdc++.h>
#ifdef NDEBUG
#error Enable assertions
#endif
using namespace std;
using B=array<uint16_t,9>;
using U=uint64_t;
int rev[512],runs[512],pc[512];
int phase,mode;
B image(B b,int op){
 B c{};
 for(int y=0;y<9;y++)for(int x=0;x<9;x++)if((b[y]>>x)&1){
    int i=x,j=y;
    if(op&4)swap(i,j);
    if(op&1)j=8-j;
    if(op&2)i=8-i;
    c[j]|=1<<i;
 }
 return c;
}
U choose(int n,int k){U c=1;for(int i=1;i<=k;i++)c=c*(n+1-i)/i;return c;}
struct Entry{U h=0,hq=0;};
Entry totals[8];
set<B> representatives;
U valid(const B& b){
 if(!b[0]||!b[8])return 0;
 int occ=0,h[2]{},q[2]{},inside[2]{},e=0;
 auto site=[&](int x,int y){return x>=0&&x<9&&y>=0&&y<9&&(b[y]>>x&1);};
 for(int y=0;y<9;y++){
    occ|=b[y];
    for(int x=0;x<9;x++){
      int d=site(x-1,y)+site(x+1,y)+site(x,y+1)+site(x,y-1);
      int p=(x+y+phase)%2;
      if(site(x,y)){++h[p];e+=d;inside[p]+=d==4;}
      else q[p]+=d>=2;
    }
 }
 if((occ&257)!=257||h[0]!=28||h[1]!=27||inside[0]>13||inside[1]>14||q[0]<4||q[1]<5||e<176)return 0;
 return choose(q[0],4)*choose(q[1],5);
}
void accept(const B& b){
 auto q=valid(b);if(!q)return;
 auto inc=[&](int k){totals[k].h++;totals[k].hq+=q;};
 assert(image(b,mode)==b);
 inc(mode);
 if(mode==3&&image(b,5)==b)inc(5);
 B best=b;
 for(int k=1;k<8;k++)best=min(best,image(b,k));
 representatives.insert(best);
}
struct Next{int bound,cost,b,n;};
struct Node{int bound;vector<Next> z;};
Node dp[10][512][56];
int stop;
B board;
void prepare(){
 stop=mode==4?9:4;
 for(int y=stop;y>=0;y--)for(int a=0;a<512;a++)for(int n=0;n<=55;n++){
    auto &node=dp[y][a][n];
    node.z.clear();node.bound=100;
    if(y==stop&&mode==4){
       if(n==0){node.bound=0;node.z.push_back({0,0,0,0});}
       continue;
    }
    for(int b=0;b<512;b+=(mode==4?1<<y:1)){
       if(!y&&!b)continue;
       if(mode==4){
          int count=2*pc[b]-((b>>y)&1),more=n-count;
          if(more<0)continue;
          int cost=count-pc[b&(b>>1)]-pc[a&b];
          int bound=cost+dp[y+1][b][more].bound;
          if(bound<=11){node.bound=min(node.bound,bound);node.z.push_back({bound,cost,b,more});}
       }else if(y==stop){
          if(pc[b]!=n||(mode==3&&rev[b]!=b))continue;
          int cost=runs[b]+pc[a^b];
          node.bound=min(node.bound,cost);
          node.z.push_back({cost,cost,b,0});
       }else{
          int more=n-2*pc[b];if(more<0)continue;
          int cost=2*runs[b]+pc[a^b];
          int bound=cost+dp[y+1][b][more].bound;
          if(bound<=22){node.bound=min(node.bound,bound);node.z.push_back({bound,cost,b,more});}
       }
    }
    sort(node.z.begin(),node.z.end(),[](Next l,Next r){return l.bound<r.bound;});
 }
}
void walk(int y,int a,int n,int budget){
 for(auto [bound,cost,b,more]:dp[y][a][n].z){
    if(bound>budget)break;
    if(y==stop){
       if(mode==4){
          B expanded=board;
          for(int i=0;i<9;i++)for(int j=i+1;j<9;j++)if(board[i]>>j&1)expanded[j]|=1<<i;
          accept(expanded);
       }else{board[4]=b;accept(board);}
    }else{
       board[y]=b;
       if(mode!=4)board[8-y]=mode==1?b:rev[b];
       walk(y+1,b,more,budget-cost);
    }
 }
}
int main(int argc,char**argv){
 assert(argc==5);phase=atoi(argv[1]);assert(phase==0||phase==1);
 for(int a=0;a<512;a++)for(int i=0;i<9;i++){
    rev[a]=(rev[a]<<1)|(a>>i&1);
    pc[a]+=a>>i&1;
    runs[a]+=(a>>i&1)&&(!i||!(a>>(i-1)&1));
 }
 for(int k:{1,3,4}){
    mode=k;prepare();
    walk(0,0,55,k==4?11:22);
 }
 totals[2]=totals[1];totals[7]=totals[4];totals[6]=totals[5];
 ifstream census(argv[2]);assert(census);
 string names[8]={"","reverse_y","reverse_x","half_turn","diagonal","counterclockwise","clockwise","other_diagonal"};
 bool seen[8]{};
 Entry blanks[2]{};
 U orbits[9]{};
 for(string line;getline(census,line);){
    istringstream in(line);string name;in>>name;
    if(name=="orbits"){int i;in>>i;assert(in&&i>=1&&i<=8);in>>orbits[i];assert(in);}
    if(name=="blank_rows_1"||name=="blank_columns_1"){
       auto &a=blanks[name=="blank_columns_1"];in>>a.h>>a.hq;assert(in);
    }
    for(int k=1;k<8;k++)if(name==names[k]){
       auto [a,b]=totals[k];U x,y;in>>x>>y;assert(in&&a==x&&b==y);
       cout<<name<<" "<<a<<" "<<b<<"\n";seen[k]=true;
    }
 }
 for(int k=1;k<8;k++)assert(seen[k]);
 ifstream raw(argv[3],ios::binary);assert(raw);
 set<B> observed;B b;
 U sizes[9]{};
 while(raw.read((char*)b.data(),sizeof(B))){
    assert(valid(b));B canon=b;
    set<B> orbit;
    for(int k=0;k<8;k++)orbit.insert(image(b,k));
    canon=*orbit.begin();
    assert(orbit.size()<8);
    ++sizes[orbit.size()];
    assert(observed.insert(canon).second);
 }
 assert(raw.eof()&&!raw.bad()&&!raw.gcount());
 assert(observed==representatives);
 for(int i=1;i<8;i++)assert(sizes[i]==orbits[i]);
 cout<<"PASS fixed-set equality phase "<<phase<<" tied orbits "<<observed.size()<<endl;

 ifstream linefile(argv[4],ios::binary);assert(linefile);
 vector<B> keys;
 Entry counts[2]{},positions[2][9]{};
 U intersection=0;
 while(linefile.read((char*)b.data(),sizeof(B))){
    auto q=valid(b);assert(q);
    set<B> orbit;
    for(int k=0;k<8;k++)orbit.insert(image(b,k));
    keys.push_back(*orbit.begin());
    bool overlap=representatives.count(*orbit.begin());
    assert(overlap==(orbit.size()<8));intersection+=overlap;
    for(auto& im:orbit){
       int used=0;
       for(int y=0;y<9;y++)used|=im[y];
       int nr=count(im.begin(),im.end(),0),nc=9-pc[used];
       assert(nr+nc==1);
       int j=nr?(find(im.begin(),im.end(),0)-im.begin()):__builtin_ctz(511^used);
       assert(j>0&&j<8&&j!=4);
       ++counts[nc].h;counts[nc].hq+=q;
       ++positions[nc][j].h;positions[nc][j].hq+=q;
    }
 }
 assert(linefile.eof()&&!linefile.bad()&&!linefile.gcount());
 sort(keys.begin(),keys.end());
 assert(adjacent_find(keys.begin(),keys.end())==keys.end());
 for(int k=0;k<2;k++){
    auto a=counts[k];
    assert(a.h==blanks[k].h&&a.hq==blanks[k].hq);
    cout<<(k?"blank_columns_1":"blank_rows_1")<<" "<<a.h<<" "<<a.hq<<"\n";
 }
 for(int j=1;j<8;j++){
    auto a=positions[0][j],b=positions[1][j],c=positions[0][8-j];
    assert(a.h==b.h&&a.hq==b.hq&&a.h==c.h&&a.hq==c.hq);
    cout<<"blank_row_index "<<j<<" "<<a.h<<" "<<a.hq<<"\n";
 }
 cout<<"PASS blank expansion phase "<<phase<<" orbits "<<keys.size()<<" also_tied "<<intersection<<endl;
}
