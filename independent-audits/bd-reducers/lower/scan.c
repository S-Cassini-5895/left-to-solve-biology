// Independent geng callback. Build for WORDSIZE=32. Rows stored as low n bits in uint16_t.
#include "gtools.h"
#include <stdint.h>
#include <gmp.h>
#include <assert.h>
#define F (1LL<<30)
static int64_t weight[11][11],reg,neg,zero,pos,tight,seen;
static mpq_t sum,term;
static int exact(int *a,int *d,int *t,int n){
 mpq_set_ui(sum,0,1);
 for(int i=0;i<n;i++){
   mpq_set_si(term,-t[i]*t[i],1);mpq_add(sum,sum,term);
   for(int j=0;j<i;j++)if(a[i]>>j&1){
     long val=2*t[i]*t[j]-2520/d[i]*t[i]-2520/d[j]*t[j];
     mpq_set_si(term,val*(d[i]+d[j]),2*d[i]*d[j]-d[i]-d[j]);mpq_canonicalize(term);mpq_add(sum,sum,term);
   }
 }
 return mpq_sgn(sum);
}
void audit(FILE *out,graph *g,int n){
 if(!seen++){
   mpq_init(sum);mpq_init(term);
   for(int i=1;i<=10;i++)for(int j=1;j<=10;j++)if(i+j>2)weight[i][j]=F*(i+j)/(2*i*j-i-j);
 }
 int a[11],d[11],t[11],u[11],diff=0;
 for(int i=0;i<n;i++){a[i]=g[i]>>(32-n);d[i]=__builtin_popcount(a[i]);diff|=d[i]^d[0];u[i]=2520/d[i];}
 if(!diff){reg++;return;}
 // nauty uses high bit for vertex zero
 for(int i=0;i<n/2;i++){int h=a[i];a[i]=a[n-1-i];a[n-1-i]=h;h=d[i];d[i]=d[n-1-i];d[n-1-i]=h;h=u[i];u[i]=u[n-1-i];u[n-1-i]=h;}
 int64_t s=0;
 for(int i=0;i<n;i++){
   int T=0;
   for(int b=a[i];b;b&=b-1)T+=u[__builtin_ctz(b)];
   t[i]=T;s-=F*T*T;
   for(int b=a[i]&((1<<i)-1);b;b&=b-1){
     int j=__builtin_ctz(b);
     s+=weight[d[i]][d[j]]*(2*T*t[j]-u[i]*T-u[j]*t[j]);
   }
 }
 // Absolute error in scaled units <= (11*2520)^2 + 10*2520*(11*2520) < 1.5e9
 if(s < -1500000000LL){neg++;return;}
 if(s<=1500000000LL){
   tight++;
   int z=exact(a,d,t,n);
   if(z<0){neg++;return;}
   if(!z)zero++;else pos++;
 }else pos++;
 uint16_t row[11];for(int i=0;i<n;i++)row[i]=a[i];
 if(fwrite(row,2,n,out)!=n)abort();
}
void summary(nauty_counter nout,double cpu){
 assert(seen==nout && reg+neg+zero+pos==seen);
 fprintf(stderr,"total %ld regular %ld negative %ld zero %ld positive %ld tight %ld seconds %.2f\n",seen,reg,neg,zero,pos,tight,cpu);
}
