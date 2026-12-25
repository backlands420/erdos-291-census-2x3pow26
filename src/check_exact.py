# Direct check from the definition for n <= M: a_n = L_n * H_n, compare gcd(a_n, L_n)==1 with the interval rule.
import sys
from math import gcd
M=int(sys.argv[1]); pairs=sys.argv[2]
bad=set()
for line in open(pairs):
    p,k=map(int,line.split()); q=p
    while k*q<=M:
        bad.update(range(k*q,min((k+1)*q,M+1))); q*=p
# exact harmonic numbers as numerator/denominator over L_n
num,den=0,1; L=1; mism=0; good=0
for n in range(1,M+1):
    num,den=num*n+den,den*n; g=gcd(num,den); num//=g; den//=g   # H_n reduced
    L=L*n//gcd(L,n)
    a=num*(L//den)                                               # H_n = a/L
    ok = gcd(a,L)==1
    good+=ok
    if ok == (n in bad): mism+=1; print('MISMATCH',n)
print('checked n<=%d good=%d mismatches=%d'%(M,good,mism))
