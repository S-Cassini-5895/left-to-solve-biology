// Compile with -DPHASE=0 or -DPHASE=1 for the two independent calculations.
#include <bits/stdc++.h>
#include <omp.h>
#define WIDTH 9
#include "labels.hpp"
#define HOOK
namespace geo {
void visit(const ::Board& b,FILE*);
#include "nine.cpp"
}
using Batch=vector<Board>;
Batch queue9;
void flush9(){
 Batch* a=new Batch;
 a->swap(queue9);
 #pragma omp task firstprivate(a)
 {
    Solver s;Dom d;
    for(auto &b:*a){
       ++stats.total;
       assert(!s.solve(b,d));
    }
    delete a;
 }
 queue9.reserve(16384);
}
void geo::visit(const ::Board& b,FILE*){
 queue9.push_back(b);
 if(queue9.size()==16384)flush9();
}
int main(int argc,char**argv){
 assert(argc==2);
 ifstream f(argv[1]);f>>word;assert(f);
 init();
 geo::init(ph);
 Counts result{};
 #pragma omp parallel
 {
   #pragma omp single
   {
      for(int m=0;m<512;m++)geo::run(m);
      if(!queue9.empty())flush9();
      #pragma omp taskwait
   }
   #pragma omp critical
   {
      result.total+=stats.total;result.pre+=stats.pre;result.prop+=stats.prop;
      result.leaves+=stats.leaves;result.nodes+=stats.nodes;
   }
 }
 geo::Stat total;
 for(auto &s:geo::tables)total.add(s);
 total.print();
 cout<<result<<endl;
 assert(total.canonical==result.total);
}
