# concertina wire across the road: a real helix projected with the game's camera and drawn stroke by stroke, far side first
import numpy as np, cv2, math, sys
from PIL import Image
SS=20; P=math.radians(42); cP,sP=math.cos(P),math.sin(P); INK=(17,13,10)
def proj(p,yaw,ax,ay): # p: along, up, across
    a,y,c=p; X,Z=(a,c) if yaw==0 else (-c,a); return ((ax+X)*SS,(ay-y*cP+Z*sP)*SS), Z*cP+y*sP
class Cv:
    def __init__(s,W,H): s.rgb=np.zeros((int(H*SS),int(W*SS),3),np.uint8); s.a=np.zeros((int(H*SS),int(W*SS)),np.uint8); s.sh=np.zeros_like(s.a)
    def line(s,a,b,w,col):
        A,B=[tuple(int(round(v*16)) for v in q) for q in (a,b)]; t=max(1,int(round(w*SS))); cv2.line(s.rgb,A,B,col,t,cv2.LINE_AA,4); cv2.line(s.a,A,B,255,t,cv2.LINE_AA,4)
    def poly(s,pts,col,ink=.2):
        q=[np.round(np.array(pts)*16).astype(np.int32)]; t=max(1,int(round(ink*SS*2)))
        for img,c in((s.rgb,INK),(s.a,255)): cv2.polylines(img,q,True,c,t,cv2.LINE_AA,4)
        cv2.fillPoly(s.rgb,q,col,cv2.LINE_AA,4); cv2.fillPoly(s.a,q,255,cv2.LINE_AA,4)
def mixc(a,b,t): return tuple(int(x+(y-x)*t) for x,y in zip(a,b))
def wire(tier,yaw,W,H,ax,ay,L,px=5,seed=3):
    r=np.random.default_rng(seed+yaw); C=Cv(W,H); R=3.5; items=[]
    # two coils wound against each other: open enough to look through
    for h,(pitch,ph,hand,rad) in enumerate([(4.3,0,1,1.0),(4.9,.45,-1,.95)] if tier<2 else [(4.9,0,1,1.0),(5.6,.45,-1,.95)]):
        n=int(2*L/pitch*34); t=np.linspace(-L,L,n); a=2*np.pi*(t/pitch+ph)*hand; wob=.35*np.sin(t*1.3+h*2)+.22*np.sin(t*3.1+h)
        pts=np.stack([t+.35*np.sin(a*.5+h),R+.3+(R*rad+wob)*np.sin(a),(R*rad+wob)*np.cos(a)],1); pts[:,1]=np.maximum(pts[:,1],.12)
        for i in range(n-1):
            _,d=proj((pts[i]+pts[i+1])/2,yaw,ax,ay); items.append((d,'w',pts[i],pts[i+1],h,('w',h,i)))
        step=max(3,int(34/(5 if tier==0 else 6)))
        for i in range(2+h,n-2,step):
            _,d=proj(pts[i],yaw,ax,ay); items.append((d+.05,'b',pts[i],pts[i+1]-pts[i-1],h))
    def post(a,b,w,col,back=0):
        a,b=np.array(a,float),np.array(b,float); k=8
        for j in range(k):
            p,q=a+(b-a)*j/k,a+(b-a)*(j+1)/k; _,d=proj((p+q)/2,yaw,ax,ay); items.append((d+.6-back,'p',p,q,(w,col),('p',tuple(np.round(b,2)),j)))
    WOOD=(134,98,60); RUST=(146,88,52); STEEL=(108,112,112)
    if tier==0:
        for s in(-1,1):
            x=s*(L-.8); post((x-.5,-.2,-3.6),(x+.3,8.2,3.2),.95,WOOD); post((x+.4,-.2,3.6),(x-.3,8.2,-3.2),.95,WOOD)
        post((-L+.6,4.4,0),(L-.6,4.4,0),.62,WOOD,.8)
    elif tier==1:
        for s in(-1,0,1):
            x=s*(L-.9); k=1 if s else .92; post((x-1.5*k,0,-3.2),(x+1.5*k,8.6*k,2.6),1.05,RUST); post((x+1.5*k,0,3.0),(x-1.5*k,8.6*k,-2.4),1.05,RUST); 
            if s: post((x-2.6,2.4,1.2),(x+2.6,5.6,-.8),1.0,RUST)
    else:
        for s in(-1,0,1):
            x=s*(L-1.0); post((x,-.2,.2),(x,11.4,.2),1.15,WOOD)
    # shadow on the ground
    for it in items:
        if it[1] in('w','p'):
            (a,b)=it[2],it[3]; g=lambda q:((q[0]+q[1]*.62,0,q[2]-q[1]*-.10) if yaw==0 else (q[0]+q[1]*.10,0,q[2]-q[1]*.62)); A,_=proj(g(a),yaw,ax,ay); B,_=proj(g(b),yaw,ax,ay)
            cv2.line(C.sh,tuple(int(v*16) for v in A),tuple(int(v*16) for v in B),255,int((.5 if it[1]=='w' else it[4][0])*SS),cv2.LINE_AA,4)
    items.sort(key=lambda q:q[0]); lo=items[0][0]; hi=items[-1][0]
    # ink first, then the core; the neighbours along the same strand are touched up so no ink shows between them
    done={}
    def core(it):
        d,k,a,b,m,key=it; t=(d-lo)/(hi-lo+1e-6); A,_=proj(a,yaw,ax,ay); B,_=proj(b,yaw,ax,ay)
        if k=='w':
            f=.42+.58*t; base=(196,200,198) if tier else (178,176,166)
            if math.sin(a[0]*.9+a[1]*.8+m*2)>.62: base=(150,92,58)
            C.line(A,B,.20+.12*t,tuple(int(v*f) for v in base))
        else:
            w,col=m; f=.72+.28*t; C.line(A,B,w,tuple(int(v*f) for v in col)); o=np.array([-.22,-.22])*SS*w; C.line(tuple(np.array(A)+o),tuple(np.array(B)+o),w*.28,tuple(int(min(255,v*f*1.28)) for v in col))
    for it in items:
        d,k,a,b,m=it[:5]; t=(d-lo)/(hi-lo+1e-6); A,_=proj(a,yaw,ax,ay)
        if k in 'wp':
            B,_=proj(b,yaw,ax,ay); C.line(A,B,(.34+.30*(.5+.5*t)) if k=='w' else m[0]+.62,INK); core(it); q=it[5]; done[q]=it
            for o in((-1,1) if k=='w' else (-2,-1,1,2)):
                z=done.get((q[0],q[1],q[2]+o)); 
                if z: core(z)
        else:
            tan=np.array(b,float); tan/=np.linalg.norm(tan)+1e-9; Q,_=proj(a+tan,yaw,ax,ay); u=np.array(Q)-np.array(A); u/=np.linalg.norm(u)+1e-9; v=np.array([-u[1],u[0]]); f=.5+.5*t; c=np.array(A)
            if tier==0:
                for s in((u*.45+v*.62),(u*.45-v*.62)): C.line(tuple(c-s*SS),tuple(c+s*SS),.42,INK)
                for s in((u*.45+v*.62),(u*.45-v*.62)): C.line(tuple(c-s*SS*.92),tuple(c+s*SS*.92),.18,tuple(int(x*f) for x in(214,214,204)))
            else:
                l,w=1.05*SS,.52*SS; C.poly([c-u*l,c-u*l*.25+v*w,c+u*l,c+u*l*.25-v*w],tuple(int(x*f) for x in(226,232,234)),.13)
    if tier==2:
        for s in(-1,0,1):
            x=s*(L-1.0)
            for j in range(3):
                c,_=proj((x,3.4+j*3.2,.9),yaw,ax,ay); c=np.array(c)
                for w,h,col in((1.35,1.0,INK),(1.12,.78,(226,222,206)),(.62,.3,(255,253,244))): 
                    for img,cc in((C.rgb,col),(C.a,255)): cv2.ellipse(img,tuple(int(v*16) for v in c),(int(w*SS*16),int(h*SS*16)),0,0,360,cc,-1,cv2.LINE_AA,4)
        for j in range(3):
            q=[]; 
            for t in np.linspace(-1,1,41):
                x=t*(L-1.0); s=abs(math.sin(t*math.pi)); q.append(proj((x,3.4+j*3.2-.55*s,1.3),yaw,ax,ay)[0])
            for A,B in zip(q,q[1:]): C.line(A,B,.62,INK)
            for A,B in zip(q,q[1:]): C.line(A,B,.30,(224,142,72))
        sx=(L-1)/2*(1 if yaw==0 else .95); c=np.array(proj((sx,5.4,1.9),yaw,ax,ay)[0]); w,h=2.3*SS,1.75*SS
        C.poly([c+(-w,-h),c+(w,-h),c+(w,h),c+(-w,h)],(232,182,46),.34); C.poly([c+np.array(v)*SS for v in((.25,-1.3),(-.95,.2),(-.1,.2),(-.4,1.35),(.95,-.25),(.1,-.25),(.55,-1.3))],(26,22,18),.02)
    # compose and shrink
    sh=cv2.GaussianBlur(C.sh,(0,0),SS*.35).astype(np.float32)/255*.42; al=C.a.astype(np.float32)/255; oa=al+sh*(1-al); rgb=C.rgb.astype(np.float32)*al[...,None]; out=np.dstack([rgb,oa*255]).astype(np.float32)
    o=cv2.resize(out,(int(W*px),int(H*px)),interpolation=cv2.INTER_AREA); a=np.maximum(o[...,3:]/255,1e-3); o[...,:3]=np.clip(o[...,:3]/a,0,255); return Image.fromarray(np.clip(o+.5,0,255).astype(np.uint8),'RGBA')
SPEC={0:(44,22,20,15,17.2),90:(22,50,9,29,23.0)}      # w, h, ax, ay, half length (longer when seen end-on, the camera shortens it)
if __name__=='__main__':
    S=Image.new('RGB',(3*44*8,22*8+50*8),(120,104,76))
    for v in range(3):
        a=wire(v,0,*SPEC[0],8); S.paste(a,(v*352,0),a); b=wire(v,90,*SPEC[90],8); S.paste(b,(v*352+80,176),b)
    S.save('preview/wire3d.png'); print(S.size)
    import json,os
    for v in range(3):
        for y,n in((0,'h'),(90,'v')): f=f'final/coil_{n}{v}.webp'; wire(v,y,*SPEC[y],5).save(f,quality=88,method=6); print(f,os.path.getsize(f)//1024,'kB')
    json.dump({f'coil_{n}{v}':SPEC[y][:4] for v in range(3) for y,n in((0,'h'),(90,'v'))},open('final/coil.json','w'))
