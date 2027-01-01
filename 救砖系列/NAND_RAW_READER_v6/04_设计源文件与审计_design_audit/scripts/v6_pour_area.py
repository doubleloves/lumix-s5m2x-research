import json,math,sys
def flatten(ring):
    pts=[]; i=2
    x,y=ring[0],ring[1]; pts.append((x,y))
    while i < len(ring):
        t=ring[i]
        if t=='L':
            i+=1
            while i+1<len(ring) and isinstance(ring[i],(int,float)) and isinstance(ring[i+1],(int,float)):
                x,y=ring[i],ring[i+1]; pts.append((x,y)); i+=2
        elif t=='ARC':
            i+=1
            while i+2<len(ring) and isinstance(ring[i],(int,float)):
                ang=ring[i]; ex,ey=ring[i+1],ring[i+2]; i+=3
                c=math.hypot(ex-x,ey-y)
                if c<1e-9: x,y=ex,ey; continue
                r=c/(2*math.sin(math.radians(abs(ang))/2)) if ang else 0
                cx,cy=(x+ex)/2,(y+ey)/2; nx,ny=-(ey-y)/c,(ex-x)/c
                d=math.sqrt(max(r*r-(c/2)**2,0))
                best=None
                for sg in (1,-1):
                    ccx,ccy=cx+nx*d*sg,cy+ny*d*sg
                    a0=math.atan2(y-ccy,x-ccx); a1=math.atan2(ey-ccy,ex-ccx)
                    sw=(a1-a0+math.pi)%(2*math.pi)-math.pi
                    err=abs(abs(sw)-abs(math.radians(ang)))
                    if best is None or err<best[0]: best=(err,ccx,ccy,a0,sw)
                _,ccx,ccy,a0,sw=best
                n=max(2,int(abs(ang)/10)+1)  # ang is already in degrees
                for k in range(1,n+1):
                    a=a0+sw*k/n; pts.append((ccx+r*math.cos(a),ccy+r*math.sin(a)))
                x,y=ex,ey
        else: i+=1
    return pts
def area(pts):
    a=0
    for i in range(len(pts)):
        x1,y1=pts[i]; x2,y2=pts[(i+1)%len(pts)]; a+=x1*y2-x2*y1
    return a/2
if __name__=='__main__':
    fn=sys.argv[1] if len(sys.argv)>1 else 'PCB1.epcb2'
    s=open(fn).read(); lines=[l for l in s.split('\n') if '"type":"POURED"' in l]
    print('poured records',len(lines))
    for li,l in enumerate(lines):
        j=json.loads(l.split('||',1)[1].strip().rstrip('|'))
        tot=0
        for fi,f in enumerate(j['pourFill']):
            rings=f['path']; areas=[]
            for ri,ring in enumerate(rings):
                pts=flatten(ring); areas.append(area(pts))
            net=abs(areas[0])-sum(abs(a) for a in areas[1:])
            tot+=net
            print(' item',fi,'rings',len(rings),'area_units2',round(net),'mm2',round(net*0.254*0.254))
        print(' record total mm2',round(tot*0.254*0.254))
