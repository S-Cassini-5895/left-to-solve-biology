// Independent sign proof. Data: n native little-endian uint16_t adjacency rows per graph.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <algorithm>
#include <gmpxx.h>
using namespace std;
using I=long long;
using W=__int128;
const I L=2520,Q=1LL<<39;
int fallback=0; long double nearest=1;
template<int N>
int sign_of(const uint16_t* a){
 constexpr int M=N*(N-1)/2, R=((M+8)/8)*8;
 int u[N],T[N]{},id[N][N]{},sum=0;
 for(int i=0;i<N;i++){assert(a[i] && !(a[i]>>N) && !(a[i]>>i&1));sum+=u[i]=L/__builtin_popcount(a[i]);}
 for(int i=0,z=0;i<N;i++){
   for(int j=0;j<i;j++){assert((a[i]>>j&1)==(a[j]>>i&1));id[i][j]=id[j][i]=z++;}
   for(int b=a[i];b;b&=b-1) T[i]+=u[__builtin_ctz(b)];
 }
 // Symmetric positive definite: row i,j of D_L scaled by u_i u_j.
 alignas(64) double H[M][R]{},x[M];
 for(int i=1;i<N;i++)for(int j=0;j<i;j++){
   int z=id[i][j];double w=u[i]*u[j];
   H[z][z]=w*(T[i]+T[j]);H[z][M]=w*L;
   for(int b=a[i]&~(1<<j);b;b&=b-1){int k=__builtin_ctz(b);H[z][id[k][j]]=-w*u[k];}
   for(int b=a[j]&~(1<<i);b;b&=b-1){int k=__builtin_ctz(b);H[z][id[k][i]]=-w*u[k];}
 }
 // Update upper triangle, with padding in the unused lower triangle.
 for(int h=0;h<M;h++){
   double inv=1/H[h][h];
   for(int i=h+1;i<M;i++){
     double mul=H[h][i]*inv;
     if(mul==0)continue;
     for(int j=(i/8)*8;j<R;j++)H[i][j]-=mul*H[h][j];
   }
 }
 I y[N][N]{};
 for(int i=M-1;i>=0;--i){
   double r=H[i][M];
   for(int j=i+1;j<M;j++)r-=H[i][j]*x[j];
   x[i]=r/H[i][i];
   if(!(x[i]>0 && x[i]<300))goto retry;
 }
 {
 I rho=0;
 W v=0;
 for(int i=1;i<N;i++)for(int j=0;j<i;j++){
    I t=y[i][j]=y[j][i]=(I)(Q*x[id[i][j]]+0.5);
    assert(t>=0 && t<=300*Q);
    if(a[i]>>j&1)v+=(W)4*u[i]*u[j]*t;
 }
 for(int i=1;i<N;i++)for(int j=0;j<i;j++){
   I r=(T[i]+T[j])*y[i][j]-Q*L;
   for(int b=a[i];b;b&=b-1){int k=__builtin_ctz(b);r-=u[k]*y[k][j];}
   for(int b=a[j];b;b&=b-1){int k=__builtin_ctz(b);r-=u[k]*y[k][i];}
   rho=max(rho,abs(r));
 }
 W m=(N-1)*sum;
 W a0=v-m*Q*L, bound=m*rho;
 if(rho<Q*L && (a0>bound || a0< -bound)){
   nearest=min(nearest,(long double)(a0>0?a0:-a0)/(long double)(m*Q*L));
   return a0>0?1:-1;
 }
 }
 retry:
 fallback++;
 mpq_class B[M][M+1];
 for(int i=1;i<N;i++)for(int j=0;j<i;j++){
    int z=id[i][j];B[z][z]=T[i]+T[j];B[z][M]=2520;
    for(int k=0;k<N;k++){
      if(k!=j && (a[i]>>k&1))B[z][id[k][j]]-=u[k];
      if(k!=i && (a[j]>>k&1))B[z][id[k][i]]-=u[k];
    }
 }
 for(int h=0;h<M;h++){
    assert(B[h][h]>0);
    for(int j=M;j>=h;j--)B[h][j]/=B[h][h];
    for(int i=0;i<M;i++)if(i!=h && B[i][h]!=0){
       mpq_class w=B[i][h];for(int j=h;j<=M;j++)B[i][j]-=w*B[h][j];
    }
 }
 mpq_class residual=-(N-1)*sum*2520;
 for(int i=1;i<N;i++)for(int j=0;j<i;j++)if(a[i]>>j&1)residual+=4*u[i]*u[j]*B[id[i][j]][M];
 return sgn(residual);
}
template<int N> void check(bool compare){
 int plus=0,minus=0;
 uint16_t a[N];
 while(fread(a,sizeof(a),1,stdin)==1){
   bool bit=a[0]>>15;a[0]&=32767;
   int z=sign_of<N>(a);
   if(!z || (compare && (z>0)!=bit)){fprintf(stderr,"FAIL %d %d, graph",z,bit); for(auto x:a)fprintf(stderr," %u",x);fprintf(stderr,"\n");abort();}
   if(z>0){a[0]|=32768;plus++;}else minus++;
   if(!compare && fwrite(a,sizeof(a),1,stdout)!=1)abort();
 }
 assert(feof(stdin));fprintf(stderr,"neg %d pos %d gmp %d closest %.10Le\n",minus,plus,fallback,nearest);
}
int main(int argc,char** argv){
 #define TEST(n) case n:check<n>(argc>2);break;
 switch(atoi(argv[1])){TEST(6) TEST(7) TEST(8) TEST(9) TEST(10) TEST(11) default:abort();}
}
