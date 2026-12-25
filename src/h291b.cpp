// Erdos #291, program B (independent of A): own segmented sieve of Eratosthenes,
// H_k mod p accumulated with modular inverses inv[k] = -(p div k) * inv[p mod k] (mod p).
// For each prime p <= N/2: list k in [2, min(p-1, N/p)] with H_k == 0 (mod p).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <algorithm>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 N,P; static std::vector<u64> small; static std::atomic<u64> seg{0}; static const u64 SEG=1<<22;
static std::mutex mu; static std::vector<std::pair<u64,u64>> out;
static void handle(u64 p,std::vector<u64>&inv,std::vector<std::pair<u64,u64>>&loc){
  u64 K=std::min(p-1,N/p); if(K<2)return; if(inv.size()<K+1)inv.resize(K+1);
  inv[1]=1; u64 H=1;
  for(u64 k=2;k<=K;k++){ u64 q=p/k, r=p%k; inv[k]=(u64)(( (u128)(p-q)*inv[r])%p); H+=inv[k]; if(H>=p)H-=p; if(H==0)loc.push_back({p,k}); } }
static void work(){ std::vector<char> s(SEG); std::vector<u64> inv; std::vector<std::pair<u64,u64>> loc;
  for(;;){ u64 lo=seg++*SEG; if(lo>P)break; u64 hi=std::min(lo+SEG,P+1); // [lo,hi)
    std::fill(s.begin(),s.end(),1);
    for(u64 q:small){ if(q*q>=hi)break; u64 st=std::max(q*q,(lo+q-1)/q*q); for(u64 m=st;m<hi;m+=q)s[m-lo]=0; }
    for(u64 n=std::max<u64>(lo,2);n<hi;n++) if(s[n-lo]) handle(n,inv,loc); }
  std::lock_guard<std::mutex> g(mu); out.insert(out.end(),loc.begin(),loc.end()); }
int main(int c,char**v){ N=strtoull(v[1],0,10); int T=c>2?atoi(v[2]):4; P=N/2;
  u64 r=(u64)sqrtl((long double)P)+2; std::vector<char> b(r+1,1);
  for(u64 i=2;i<=r;i++) if(b[i]){ small.push_back(i); for(u64 j=i*i;j<=r;j+=i)b[j]=0; }
  std::vector<std::thread> th; for(int t=0;t<T;t++)th.emplace_back(work); for(auto&x:th)x.join();
  std::sort(out.begin(),out.end()); for(auto&x:out)printf("%llu %llu\n",(unsigned long long)x.first,(unsigned long long)x.second);
  fprintf(stderr,"N=%llu pairs=%zu\n",(unsigned long long)N,out.size()); }
