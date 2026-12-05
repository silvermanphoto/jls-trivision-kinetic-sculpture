import json,sys
sys.path.insert(0,sys.argv[3])
from plan import build_ramp,dur_ticks,steps_of,RS,CAP
TEN=10; MAXF=2.0; GAP=100
up=build_ramp(CAP,TEN)
d=json.load(open(sys.argv[1])); d.pop('markers',None)
B=[0,2050,2560,4300,4560,5400,5850,6200,6800,7450,8300,9400,99999]
names=["Waterfall, three rounds","Rewind, land together","Waterfalls, looser each time","All start at once","Even waterfall","Center out","Edges in","Uneven, left to right","Uneven, right to left","Scatter","Waterfalls, quicker then even","Finale"]
moves=[]  # p, f0, f1, dv, steps
for p in range(1,13):
    k=d[str(p)]; mv=[]
    for a,b in zip(k,k[1:]):
        dv=round(b[1]-a[1])
        if abs(dv)>=1: mv.append([a[0],b[0],dv])
    m2=[]
    for m in mv:
        if m2 and abs(m2[-1][1]-m[0])<0.5 and (m2[-1][2]>0)==(m[2]>0): m2[-1][1]=m[1]; m2[-1][2]+=m[2]
        else: m2.append(m)
    deg=0
    for f0,f1,dv in m2:
        s=abs(steps_of(deg+dv)-steps_of(deg)); deg+=dv
        moves.append(dict(p=p,f0=f0,f1=f1,dv=dv,deg=deg,s=s))
mind=lambda m: dur_ticks(m['s'],CAP,up)/20000  # seconds at the cap
shift=0.0; rep=[]
for k in range(12):
    ms=[m for m in moves if B[k]<=m['f0']<B[k+1]]
    a=min(m['f0'] for m in ms)/24; e=max(m['f1'] for m in ms)/24
    if k==1:
        land=max(m['f0']/24+mind(m) for m in ms)
        for m in ms: m['t0']=m['f0']/24+shift; m['T']=land-m['f0']/24
        newlen=land-a; f=newlen/(e-a)
    else:
        f=max(1.0,max(mind(m)/((m['f1']-m['f0'])/24) for m in ms)); f=min(f,MAXF)
        for m in ms: m['t0']=a+shift+(m['f0']/24-a)*f; m['T']=(m['f1']-m['f0'])/24*f
        newlen=(e-a)*f
    nxt=(B[k+1] if k<11 else None)
    rep.append((k+1,names[k],round(a+shift,1),round(e-a,1),round(newlen,1),round(f,2)))
    shift+=newlen-(e-a)
# pick cruise per move; simulate per-prism lateness
out=[]; late=[]
for p in range(1,13):
    free=0
    for m in sorted([m for m in moves if m['p']==p],key=lambda m:m['t0']):
        want=m['T']*20000
        if dur_ticks(m['s'],CAP,up)>want: ct=CAP
        else:
            lo,hi=CAP,RS
            while lo<hi:
                mid=(lo+hi+1)//2
                if dur_ticks(m['s'],mid,up)<=want: lo=mid
                else: hi=mid-1
            ct=lo
        st=m['t0']*1000; real=max(st,free)
        if real-st>500: late.append((p,round(m['t0'],1),m['dv'],round((real-st)/1000,1)))
        dur=dur_ticks(m['s'],ct,up)/20; free=real+dur+GAP
        out.append((p,int(round(st)),m['deg'],ct,real+dur))
end=max(o[4] for o in out)
for r in rep: print("section %d %-30s starts %6.1fs  blender %5.1fs  now %5.1fs  x%.2f"%r)
print("late moves:",late)
print("show length %.1f s, moves %d, fastest %.2f RPM"%(end/1000,len(out),375/min(o[3] for o in out)))
json.dump(dict(up=up,moves=out,end=end,sections=[(r[1],r[2]) for r in rep]),open(sys.argv[2],'w'))
