// Half turn transports one five-row half to the same coordinate convention.
// Within each (vacancies left) bucket keep every physical prefix.
struct Item{U key,rows;};
struct Group{int b,a,e,start,len,used;unsigned d;};
struct Bucket{
 size_t n=0;
 vector<Item> v;
 vector<Group> groups;
 void seal(){
    assert(v.size()==n);
    sort(v.begin(),v.end(),[](Item a,Item b){return a.key==b.key?a.rows<b.rows:a.key<b.key;});
    for(int i=0,j;i<int(n);i=j){
       U key=v[i].key;
       for(j=i+1;j<int(n)&&v[j].key==key;j++){}
       groups.push_back({int(key>>30&255),int(key>>22&255),67-int(key>>38),i,j-i,int(key>>20&3),unsigned(key&1048575)});
    }
 }
};
Bucket g[13][14];
void init8(){
 prepare();
 auto count=[](int,int,int i,int j,int,int,unsigned,U,bool){g[i][j].n++;};
 build(count);
 U total=0;
 for(auto& a:g)for(auto &s:a){total+=s.n;s.v.reserve(s.n);}
 auto insert=[](int a,int b,int i,int j,int e,int used,unsigned d,U packed,bool){
    U side=(used&1)|((used>>6)&2);
    assert(e<=67&&d<(1<<20));
    U key=(U(67-e)<<38)|(U(b)<<30)|(U(a)<<22)|(side<<20)|d;
    g[i][j].v.push_back({key,packed});
 };
 build(insert);
 U groups=0;
 for(auto& a:g)for(auto &s:a){s.seal();groups+=s.groups.size();}
 cerr<<"prefixes "<<total<<" groups "<<groups<<" CPU "<<double(clock())/CLOCKS_PER_SEC<<endl;
}
struct Tally{
 U hist[23][13][14]{},rep=0;
 void add(const Tally& z){
   rep+=z.rep;
   for(int c=0;c<=22;c++)for(int a=0;a<=12;a++)for(int b=0;b<=13;b++)hist[c][a][b]+=z.hist[c][a][b];
 }
 void report(){
    U h=0,q=0;
    auto choose=[](int n,int k){U v=1;for(int j=0;j<k;j++)v=v*(n-j)/(j+1);return v;};
    for(int p=0;p<=22;p++)for(int a=4;a<=12;a++)for(int b=5;b<=13;b++)if(U v=hist[p][a][b]){
       U u=v*choose(a,4)*choose(b,5);
       cout<<"bin "<<p<<" "<<a<<" "<<b<<" "<<v<<" "<<u<<"\n";
       h+=v;q+=u;
    }
    assert(h==2*rep);cout<<"H "<<h<<" HQ "<<q<<" representatives "<<rep<<endl;
 }
};
struct Job{int i,j,l,r;};
vector<Job> tasks(){
 vector<Job> jobs;
 for(int i=0;i<=6;i++)for(int j=0;j<=13;j++){
   if(i==6&&j>6)continue;
   int n=g[i][j].groups.size();
   for(int l=0;l<n;l+=512)jobs.push_back({i,j,l,min(n,l+512)});
 }
 return jobs;
}
void run8(Job job,Tally& z){
 auto [i,j,l,r]=job;
 auto &s=g[i][j],&t=g[12-i][13-j];
 for(int idx=l;idx<r;idx++){
    const auto &a=s.groups[idx];
    for(const auto &b:t.groups){
       if(a.e+b.e+8<88)break;
       int e=a.e+b.e+pc(a.b&rev[b.b]);
       if(e<88)continue;
       if((a.used|((b.used&1)<<1)|(b.used>>1))!=3)continue;
       unsigned d=a.d+b.d;
       if(!ok(d))continue;
       d+=data3(a.a,a.b,rev[b.b],4)+data3(b.a,b.b,rev[a.b],4);
       if(!ok(d))continue;
       assert(e<=110);
       U reps=U(a.len)*b.len;z.rep+=reps;
       z.hist[110-e][12-(d&31)][13-((d>>5)&31)]+=2*reps;
#ifdef SOLVE
       for(int m=a.start;m<a.start+a.len;m++)for(int k=b.start;k<b.start+b.len;k++){
          U x=s.v[m].rows,y=t.v[k].rows;
          assert(x!=y);
          if(x>y)swap(x,y);
          Board rows;
          for(int j=0;j<5;j++){
            rows[4-j]=(x>>(8*j))&255;
            rows[5+j]=rev[(y>>(8*j))&255];
          }
          visit8(rows);
       }
#endif
    }
 }
}
