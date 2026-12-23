import sys
live={}
for line in open('archive.txt','rb').read().decode('latin1').split('\n'):
    p=line.rstrip('\r').split('\t')
    if len(p)>=6 and p[0].isdigit() and p[5].strip().isdigit():
        live[(int(p[0]),int(p[1]),int(p[2]))]=int(p[5])
W='/home/vlad/slime/inhabitants/sweeper/home/frontier-covering/share63/high77/overlap/wave/'
rows=[l.split() for l in open(W+'outputs.txt') if l.strip()]
beat=eq=worse=miss=0; bl=[]
for r in rows:
    v,k,t,n=map(int,r[:4]); L=live.get((v,k,t))
    if L is None: miss+=1; continue
    if n<L: beat+=1; bl.append((v,k,t,n,L,r[4]))
    elif n==L: eq+=1
    else: worse+=1
print('rows',len(rows),'beat',beat,'equal',eq,'worse',worse,'no-live-row',miss)
for b in bl: print(b)
