#!/usr/bin/env python3
"""Author the remaining copper (layer 2 signals, layer 15 3V3, layer 16 GND)
using our own explicit 5-mil-grid A* path finder. Not the EasyEDA auto-router."""
import json, math, heapq, sys, time
from pathlib import Path
import numpy as np

HERE=Path(__file__).resolve().parent
STEP=2.0
W=3150.0; H=2165.0
NX=int(W/STEP)+1
NY=int(H/STEP)+1
XS=np.arange(NX,dtype=np.float32)*STEP
YS=np.arange(NY,dtype=np.float32)*STEP
X,Y=np.meshgrid(XS,YS)
CLEAR=6.0                      # actual minimum clearance we route to
EDGE=10.0
DIAG=math.sqrt(2.0)

def load():
    d=json.loads((HERE/'nand_reader_routed.json').read_text())
    return d

def through_holes(geom, layer, w, clearance):
    """JP1 (and any future multi-layer pads) as AABB obstacles; returned list."""
    out=[]
    for f in geom['footprints']:
        for p in f['pads']:
            # The official module footprint is through-hole in the real PCB even though
            # build.js --geometry reports its pads on layer 1. Treat U1 as all-layer.
            if p.get('layer')==12 or p.get('hole') or f['ref']=='U1':
                ww=p.get('width') or p.get('w'); hh=p.get('height') or p.get('h')
                x,y=p['boardAt']
                out.append((p['net'], x, y, ww, hh))
    return out

def blocks_for(net, layer, design, geom, width, clearance, exclude_vias=()):
    """bool array of forbidden node centres for a new route on `layer`."""
    hw=width/2.0
    m=(X < EDGE+hw) | (X > W-EDGE-hw) | (Y < EDGE+hw) | (Y > H-EDGE-hw)
    # vias on every layer
    for i,v in enumerate(design['pcb']['vias']):
        if v['net']==net or i in exclude_vias:
            continue
        rad=v['diameter']/2.0 + hw + clearance
        bx=v['at'][0]; by=v['at'][1]
        x0=max(0,int(math.floor((bx-rad)/STEP))); x1=min(NX-1,int(math.ceil((bx+rad)/STEP)))
        y0=max(0,int(math.floor((by-rad)/STEP))); y1=min(NY-1,int(math.ceil((by+rad)/STEP)))
        if x0>x1 or y0>y1: continue
        m[y0:y1+1,x0:x1+1] |= ((X[y0:y1+1,x0:x1+1]-bx)**2+(Y[y0:y1+1,x0:x1+1]-by)**2) < rad*rad
    # multi-layer (through-hole) pads; same-net pads are allowed
    for (pnet,cx,cy,pw,ph) in through_holes(geom,layer,width,clearance):
        if pnet==net: continue
        ex=pw/2.0 + hw + clearance; ey=ph/2.0 + hw + clearance
        m |= (np.abs(X-cx) < ex) & (np.abs(Y-cy) < ey)
    # existing copper tracks on this layer, other nets
    for t in design['pcb']['tracks']:
        if t['layer']!=layer or t['net']==net: continue
        rad=t['width']/2.0 + hw + clearance
        pts=t['points']
        for a,b in zip(pts,pts[1:]):
            ax,ay=a; bx,by=b
            x0=max(0,int(math.floor((min(ax,bx)-rad)/STEP))); x1=min(NX-1,int(math.ceil((max(ax,bx)+rad)/STEP)))
            y0=max(0,int(math.floor((min(ay,by)-rad)/STEP))); y1=min(NY-1,int(math.ceil((max(ay,by)+rad)/STEP)))
            xx=X[y0:y1+1,x0:x1+1]; yy=Y[y0:y1+1,x0:x1+1]
            vx=bx-ax; vy=by-ay; L2=vx*vx+vy*vy
            if L2<1e-9: d2=(xx-ax)**2+(yy-ay)**2
            else:
                tt=((xx-ax)*vx+(yy-ay)*vy)/L2
                tt=np.clip(tt,0,1); d2=(xx-(ax+tt*vx))**2+(yy-(ay+tt*vy))**2
            m[y0:y1+1,x0:x1+1] |= d2 < rad*rad
    return m

def nearest_free(blocked, ix, iy, maxr=12):
    if 0<=ix<NX and 0<=iy<NY and not blocked[iy,ix]: return ix,iy,0
    best=None
    for r in range(1,maxr+1):
        for dy in range(-r,r+1):
            for dx in range(-r,r+1):
                if max(abs(dx),abs(dy))!=r: continue
                x=ix+dx; y=iy+dy
                if 0<=x<NX and 0<=y<NY and not blocked[y,x]: return x,y,r
    return None

def astar(blocked, sxy, gxy):
    sx,sy=sxy; gx,gy=gxy
    if blocked[sy,sx] or blocked[gy,gx]: return None
    N=NX*NY
    INF=np.float32(1e9)
    gdist=np.full((NY,NX),INF,dtype=np.float32)
    parent=np.full((NY,NX),-1,dtype=np.int32)
    closed=np.zeros((NY,NX),dtype=np.bool_)
    gdist[sy,sx]=0.0
    def h(x,y): return math.hypot(gx-x,gy-y)  # step units, admissible
    heap=[(h(sx,sy),0.0,sx,sy)]
    dirs=[(1,0,1.0),(-1,0,1.0),(0,1,1.0),(0,-1,1.0),(1,1,DIAG),(1,-1,DIAG),(-1,1,DIAG),(-1,-1,DIAG)]
    while heap:
        f,g,x,y=heapq.heappop(heap)
        if closed[y,x]: continue
        closed[y,x]=True
        if x==gx and y==gy: break
        for dx,dy,c in dirs:
            nx=x+dx; ny=y+dy
            if nx<0 or nx>=NX or ny<0 or ny>=NY: continue
            if blocked[ny,nx] or closed[ny,nx]: continue
            if dx and dy:
                if blocked[y,nx] or blocked[ny,x]: continue
            ng=g+c
            if ng+1e-6 < gdist[ny,nx]:
                gdist[ny,nx]=ng; parent[ny,nx]=y*NX+x
                heapq.heappush(heap,(ng+h(nx,ny),ng,nx,ny))
    if parent[gy,gx]==-1 and not (gx==sx and gy==sy): return None
    cells=[]; x,y=gx,gy
    while True:
        cells.append((x,y))
        if x==sx and y==sy: break
        p=parent[y,x]; py,px=divmod(int(p),NX); x,y=px,py
    cells.reverse()
    pts=[(float(XS[x]),float(YS[y])) for x,y in cells]
    # drop collinear points
    out=[]
    for p in pts:
        if len(out)>=2:
            ax,ay=out[-2]; bx,by=out[-1]; cx,cy=p
            if abs((bx-ax)*(cy-by)-(by-ay)*(cx-bx))<1e-6: out[-1]=p; continue
        out.append(p)
    return out

def add_track(design, net, layer, width, pts):
    # remove consecutive duplicates
    q=[]
    for p in pts:
        p=(float(round(p[0],3)),float(round(p[1],3)))
        if not q or p!=q[-1]: q.append(p)
    if len(q)<2: raise RuntimeError('empty path')
    design['pcb']['tracks'].append({'net':net,'layer':layer,'width':width,'points':[[x,y] for x,y in q]})

def route_pair(design, geom, net, layer, width, a, b, log=print):
    """a,b are exact endpoints (via centres or through-hole pad)."""
    blocked=blocks_for(net,layer,design,geom,width,CLEAR)
    # block near other-net objects only; our own vias/pad are open.
    six=nearest_free(blocked,int(round(a[0]/STEP)),int(round(a[1]/STEP)),12)
    gix=nearest_free(blocked,int(round(b[0]/STEP)),int(round(b[1]/STEP)),12)
    if not six or not gix: raise RuntimeError(f'{net}: no free grid node near endpoint ({six},{gix})')
    sx,sy,_=six; gx,gy,_=gix
    path=astar(blocked,(sx,sy),(gx,gy))
    if path is None: raise RuntimeError(f'{net}: A* failed {a}->{b}')
    # L-shaped lead-in from exact via centre to snapped node, then A*, then lead-out
    pts=[]
    def lead(v, gx,gy):
        vx,vy=v; out=[]
        if abs(vx-gx)>1e-6: out.append((gx,vy))
        if abs(vy-gy)>1e-6: out.append((gx,gy))
        return out
    # start
    pts.append(tuple(a)); pts += lead(a,path[0][0],path[0][1]); pts += path[1:]
    # end: clean L lead-out from the last grid node to the exact endpoint b.
    # (The previous lead(b, path[-1]) emitted the points in reverse, creating a
    #  P->Q->P->B fold-back hairpin next to every via/pad — an acute-angle DFM
    #  defect. lead(path[-1], b) walks from the grid node to b without retracing.)
    pts += lead(path[-1], b[0], b[1])
    if not pts or tuple(pts[-1]) != tuple(b): pts.append(tuple(b))
    add_track(design,net,layer,width,pts)
    (HERE/'route_debug.json').write_text(json.dumps(design,ensure_ascii=False,indent=2)+'\n')
    log(f'  {net}: {len(pts)} pts, {sum(math.dist(p,q) for p,q in zip(pts,pts[1:])):.0f} mil')
    return pts

def main():
    design=load(); geom=json.loads((HERE/'geometry.json').read_text())
    # via lookup exact from stage1
    vias=design['pcb']['vias']
    bv=json.loads((HERE/'bga_vias.json').read_text())
    srcmap={'NAND_D0':(250,1025),'NAND_D1':(350,1025),'NAND_D2':(550,1025),'NAND_D3':(650,1025),'NAND_D4':(750,1025),'NAND_D5':(850,1025),'NAND_D6':(1050,1025),'NAND_D7':(1150,1025),'NAND_CLE':(1250,1025),'NAND_ALE':(1350,1025),'NAND_CE_N':(1550,1025),'NAND_WE_N':(1650,1025),'NAND_RE_N':(1750,1025),'NAND_RYBY_N':(1850,1025)}
    ballnet={'B2':'NAND_WP_N','B3':'NAND_ALE','B5':'NAND_CE_N','B6':'NAND_WE_N','B7':'NAND_RYBY_N','C3':'NAND_RE_N','C4':'NAND_CLE','G3':'NAND_D0','H3':'NAND_D1','J3':'NAND_D2','J4':'NAND_D3','J5':'NAND_D4','H6':'NAND_D5','J6':'NAND_D6','H7':'NAND_D7'}
    # order: try target bottom-to-top. D3 (lowest) first? We'll use a deliberate order.
    order=['J4','J3','H3','G3','J5','H6','J6','H7','C3','C4','B5','B6','B7','B3']
    print('== signals on layer 2 ==')
    for ball in order:
        net=ballnet[ball]
        route_pair(design,geom,net,2,8.0,srcmap[net],tuple(bv[ball]))
    # WP net: JP1 pin 2 -> U2.B2, then R22 via -> JP1 pin2
    print('== NAND_WP_N ==')
    route_pair(design,geom,'NAND_WP_N',2,8.0,(2250,960),tuple(bv['B2']))
    route_pair(design,geom,'NAND_WP_N',2,8.0,(2050,980),(2250,960))
    # power nets: nearest-neighbour tree
    for net,layer in [('3V3',15),('GND',16)]:
        nodes=[tuple(v['at']) for v in design['pcb']['vias'] if v['net']==net]
        print('==',net,'layer',layer,'nodes',len(nodes),'==')
        if not nodes: continue
        # start at the node nearest the board centre (2600,700) maybe
        cur=[nodes[0]]; remaining=set(nodes[1:])
        # Use Prim-like: each time connect nearest remaining to pervious connected node, A* to closest connected node
        while remaining:
            rem=min(remaining,key=lambda p: min(math.dist(p,q) for q in cur))
            target=min(cur,key=lambda q:math.dist(rem,q))
            route_pair(design,geom,net,layer,16.0,target,rem)
            cur.append(rem); remaining.remove(rem)
    (HERE/'nand_reader_routed.json').write_text(json.dumps(design,ensure_ascii=False,indent=2)+'\n')
    print('tracks',len(design['pcb']['tracks']),'vias',len(design['pcb']['vias']))

if __name__=='__main__': main()
