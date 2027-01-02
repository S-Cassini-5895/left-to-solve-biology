#include "labels.hpp"
int main(int argc,char** argv){
 assert(argc==2);ifstream f(argv[1]);f>>word;assert(f);init();
 Board b;
 while(cin>>b[0]){
    for(int i=1;i<ht;i++) {cin>>b[i];assert(cin);}
    for(auto k:b)assert(k<1<<w);
    Solver s;Dom d;++stats.total;assert(!s.solve(b,d));
 }
 cout<<stats<<endl;
}
