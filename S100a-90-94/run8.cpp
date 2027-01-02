#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
#include "labels.hpp"
static_assert(w==8&&ph==0);
thread_local uint64_t blankRows=0,blankCols=0;
inline void visit8(const Board& b){
  unsigned u=0;bool gap=false;
  for(int r:b)u|=r,gap|=!r;
  blankRows+=gap;blankCols+=u!=255;
  ++stats.total;
  Solver s;Dom d;assert(!s.solve(b,d));
}
#define SOLVE
namespace eight {
#include "grow.hpp"
#include "box8.hpp"
}
int main(int argc,char**argv){
 assert(argc==2);ifstream f(argv[1]);f>>word;assert(f);init();
 eight::init8();
 auto jobs=eight::tasks();eight::Tally z;
 Counts full;uint64_t br=0,bc=0;
 #pragma omp parallel
 {
    eight::Tally part;
    #pragma omp for schedule(dynamic)
    for(size_t k=0;k<jobs.size();k++){
       eight::run8(jobs[k],part);
       if(!(k%512))fprintf(stderr,"job %zu/%zu cpu %.2f\n",k,jobs.size(),double(clock())/CLOCKS_PER_SEC);
    }
    #pragma omp critical
    {
       z.add(part);
       full.total+=stats.total;full.pre+=stats.pre;full.prop+=stats.prop;
       full.nodes+=stats.nodes;full.leaves+=stats.leaves;br+=2*blankRows;bc+=2*blankCols;
    }
 }
 z.report();cout<<"empty H rows "<<br<<" columns "<<bc<<endl<<full<<endl;
 assert(z.rep==full.total);
}
