import json,sys
RS=1333; CAP=63  # 375/63 = 5.95 RPM
def build_ramp(cruise, tenths):
    v0=1/RS; vc=1/cruise; mean=(v0+vc)/2
    n=int(mean*tenths*2000); n=max(2,min(800,n)); T=n/mean
    def ex(u): u3=u*u*u; return T*(v0*u+(vc-v0)*(u3-0.5*u3*u))
    up=[]; up_prev=0; tp=0
    for i in range(n):
        lo,hi=up_prev,1.0
        for _ in range(20):
            mid=(lo+hi)/2
            if ex(mid)<i+1: lo=mid
            else: hi=mid
        t=hi*T; tk=int(t-tp+0.5); tk=max(cruise,min(RS,tk)); up.append(tk); up_prev=hi; tp=t
    return up
def dur_ticks(steps, ct, up):
    n=len(up); tot=RS  # first step waits RAMP_START
    for i in range(1,steps):
        r=steps-1-i
        a=up[i] if i<n else 0; b=up[r] if r<n else 0
        tot+=max(a,b,ct)
    return tot
def steps_of(deg): return (deg*80+ (4 if deg>=0 else -4))//9
def plan(tenths, gap_ms=100):
    up=build_ramp(CAP,tenths)
    d=json.load(open(sys.argv[1])); d.pop('markers',None)
    out=[]; stretched=[]; maxlate=0
    for p in range(1,13):
        k=d[str(p)]; mv=[]
        for a,b in zip(k,k[1:]):
            dv=round(b[1]-a[1])
            if abs(dv)>=1: mv.append([a[0],b[0],dv])
        m2=[]
        for m in mv:
            if m2 and abs(m2[-1][1]-m[0])<0.5 and (m2[-1][2]>0)==(m[2]>0): m2[-1][1]=m[1]; m2[-1][2]+=m[2]
            else: m2.append(m)
        deg=0; free=0
        for f0,f1,dv in m2:
            st=steps_of(deg+dv)-steps_of(deg); deg+=dv; s=abs(st)
            want=(f1-f0)/24*20000  # ticks
            ct=CAP
            if dur_ticks(s,CAP,up)<=want:
                lo,hi=CAP,RS
                while lo<hi:
                    mid=(lo+hi+1)//2
                    if dur_ticks(s,mid,up)<=want: lo=mid
                    else: hi=mid-1
                ct=lo
            else: stretched.append((p,round(f0/24,1),dv,round(want/20000,2),round(dur_ticks(s,CAP,up)/20000,2)))
            start=f0/24*1000; real=max(start,free); maxlate=max(maxlate,real-start)
            dur=dur_ticks(s,ct,up)/20
            free=real+dur+gap_ms
            out.append((p,int(round(start/100)),deg,ct,round(real),round(dur)))
        assert deg%120==0,(p,deg)
    end=max(o[4]+o[5] for o in out)
    return up,out,stretched,maxlate,end
for t in (8,10,15):
    up,out,st,ml,end=plan(t)
    print(f"ramp {t/10}s: {len(up)} steps, moves {len(out)}, stretched {len(st)}, worst late {ml/1000:.1f}s, show ends {end/1000:.1f}s")
up,out,st,ml,end=plan(10)
for s in st: print("  stretched",s)
json.dump({'up':up,'moves':out},open(sys.argv[2],'w'))
