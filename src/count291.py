# bad n: exists prime p, k in [2,p-1] with p | num(H_k), e>=1, n in [k p^e, (k+1) p^e - 1].
import sys
pairs=sys.argv[1]; N=int(sys.argv[2]); cps=[int(x) for x in sys.argv[3:]] or [N]
iv=[]
for line in open(pairs):
    p,k=map(int,line.split()); q=p
    while k*q<=N:
        iv.append((k*q,min((k+1)*q-1,N))); q*=p
iv.sort()
merged=[]
for a,b in iv:
    if merged and a<=merged[-1][1]+1: merged[-1][1]=max(merged[-1][1],b)
    else: merged.append([a,b])
def good_upto(X):
    bad=sum(min(b,X)-a+1 for a,b in merged if a<=X)
    return X-bad
for X in cps: print('G(%d) = %d'%(X,good_upto(X)))
# good intervals (complement) up to N
g=[];prev=0
for a,b in merged:
    if a>prev+1: g.append((prev+1,a-1))
    prev=max(prev,b)
if prev<N: g.append((prev+1,N))
L=max(g,key=lambda t:t[1]-t[0])
import bisect
def bad_in(lo,hi):  # count bad n in [lo,hi)
    return sum(max(0,min(b,hi-1)-max(a,lo)+1) for a,b in merged if a<hi and b>=lo)
a=1
while 2*3**a<=N:
    lo,hi=3**a,2*3**a; gd=(hi-lo)-bad_in(lo,hi); print('GAP a=%2d [%d,%d) good=%d frac=%.6f'%(a,lo,hi,gd,gd/(hi-lo))); a+=1
a=1
while 3**(a+1)<=N:
    lo,hi=2*3**a,3**(a+1); assert bad_in(lo,hi)==hi-lo, a; a+=1
print('check: every n in [2*3^a,3^(a+1)) is bad, up to N: OK')
print('bad intervals (merged):',len(merged),' good intervals:',len(g),' longest good:',L,L[1]-L[0]+1, ' last good interval:',g[-1])
