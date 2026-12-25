// Erdos #291, program A. For every prime p <= N/2 and 2 <= k <= min(p-1, N/p),
// report (p,k) when p divides the numerator of H_k = 1 + 1/2 + ... + 1/k.
// Uses S_k = k! H_k (mod p): S_k = k S_{k-1} + (k-1)!, F_k = k F_{k-1}; no inverses.
// p | num(H_k)  <=>  S_k == 0 (mod p), since k < p.
// Output: lines "p k" (unsorted) to stdout; progress to stderr.
#include <primesieve.hpp>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <cstdint>
#include <algorithm>
typedef uint64_t u64; typedef int64_t i64;
static u64 N; static std::vector<u64> B; static std::atomic<size_t> nxt{0};
static std::mutex mu; static std::vector<std::pair<u64,u64>> out; static std::atomic<u64> nprimes{0},steps{0};
static inline u64 mulmod_small(u64 u,u64 p,double inv){ // u < 2^62, result u mod p
  u64 q=(u64)((double)u*inv); i64 r=(i64)(u-q*p);
  while(r<0) r+=p; while((u64)r>=p) r-=p; return (u64)r;}
static void work(){
  std::vector<std::pair<u64,u64>> loc; u64 np=0,st=0;
  for(;;){ size_t i=nxt++; if(i+1>=B.size())break;
    primesieve::iterator it(B[i], B[i+1]); u64 p=it.next_prime();
    for(; p<B[i+1]; p=it.next_prime()){
      if(p<B[i]) continue; np++;
      u64 K=std::min(p-1, N/p); double inv=1.0/(double)p;
      u64 S=1%p, F=1%p; // k=1: S_1 = 1, F_1 = 1! = 1
      for(u64 k=2;k<=K;k++){ S=mulmod_small(k*S+F,p,inv); F=mulmod_small(k*F,p,inv); if(S==0) loc.push_back({p,k}); }
      st+=K; } }
  std::lock_guard<std::mutex> g(mu); out.insert(out.end(),loc.begin(),loc.end()); nprimes+=np; steps+=st; }
int main(int argc,char**argv){
  N=strtoull(argv[1],0,10); int T=argc>2?atoi(argv[2]):4; u64 P=N/2, R=(u64)sqrtl((long double)N);
  while((R+1)*(R+1)<=N)R++; while(R*R>N)R--;
  // segment boundaries: equal p^2 steps below sqrt(N), equal loglog steps above
  B.push_back(2); int A=200; for(int i=1;i<=A;i++){u64 b=(u64)sqrtl((long double)R*R*i/A); if(b>B.back())B.push_back(b);} 
  if(B.back()<R+1)B.push_back(R+1);
  int C=4000; double l0=log(log((double)R+1)), l1=log(log((double)P+1));
  for(int i=1;i<=C;i++){u64 b=(u64)exp(exp(l0+(l1-l0)*i/C)); if(i==C||b>P)b=P+1; if(b>B.back())B.push_back(b);} 
  std::vector<std::thread> th; for(int t=0;t<T;t++)th.emplace_back(work); for(auto&x:th)x.join();
  std::sort(out.begin(),out.end());
  for(auto&x:out)printf("%llu %llu\n",(unsigned long long)x.first,(unsigned long long)x.second);
  fprintf(stderr,"N=%llu primes=%llu steps=%llu pairs=%zu\n",(unsigned long long)N,(unsigned long long)nprimes.load(),(unsigned long long)steps.load(),out.size());
}
