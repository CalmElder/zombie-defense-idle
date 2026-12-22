# shared helpers: polygons, ink, painterly fills
import numpy as np, cv2
from PIL import Image
import os
H=os.path.dirname(os.path.abspath(__file__)); O=H+'/../paintings/cut/'; R=H+'/../paintings/bertha/'
INK=(20,15,11)
def load(p): return np.asarray(Image.open(p).convert('RGBA')).copy()
def save(a,p): Image.fromarray(a).save(p)
def smooth(P,n=8,closed=True):
    P=np.asarray(P,float); N=len(P); out=[]
    rng=range(N) if closed else range(N-1)
    for i in rng:
        if closed: p0,p1,p2,p3=P[(i-1)%N],P[i],P[(i+1)%N],P[(i+2)%N]
        else: p0,p1,p2,p3=P[max(i-1,0)],P[i],P[i+1],P[min(i+2,N-1)]
        for t in np.linspace(0,1,n,endpoint=False):
            out.append(.5*((2*p1)+(-p0+p2)*t+(2*p0-5*p1+4*p2-p3)*t*t+(-p0+3*p1-3*p2+p3)*t**3))
    if not closed: out.append(P[-1])
    return np.array(out)
def mask(P,sh,sm=True):                       # antialiased 0..1
    q=smooth(P) if sm else np.asarray(P,float); m=np.zeros((sh[0]*2,sh[1]*2),np.uint8)
    cv2.fillPoly(m,[np.round(q*2*16).astype(np.int32)],255,cv2.LINE_AA,4); return cv2.resize(m,(sh[1],sh[0]),interpolation=cv2.INTER_AREA).astype(np.float32)/255
def stroke(P,sh,w,sm=True,closed=False,taper=False):
    q=smooth(P,8,closed) if sm else np.asarray(P,float); m=np.zeros((sh[0]*2,sh[1]*2),np.uint8)
    if taper:
        n=len(q)
        for i in range(n-1):
            k=np.sin(np.pi*(i+.5)/n)**.5; cv2.line(m,tuple(np.round(q[i]*32).astype(int)),tuple(np.round(q[i+1]*32).astype(int)),255,max(1,int(round(w*2*k))),cv2.LINE_AA,4)
    else: cv2.polylines(m,[np.round(q*32).astype(np.int32)],closed,255,max(1,int(round(w*2))),cv2.LINE_AA,4)
    return cv2.resize(m,(sh[1],sh[0]),interpolation=cv2.INTER_AREA).astype(np.float32)/255
def over(dst,rgb,m):                          # paint rgb (tuple or HxWx3) with coverage m over dst (straight alpha)
    a=dst[...,3].astype(np.float32)/255; m=np.clip(m,0,1); oa=m+a*(1-m); c=np.asarray(rgb,np.float32); c=np.broadcast_to(c,dst.shape[:2]+(3,))
    with np.errstate(divide='ignore',invalid='ignore'): col=(c*m[...,None]+dst[...,:3].astype(np.float32)*(a*(1-m))[...,None])/np.maximum(oa,1e-6)[...,None]
    keep=oa<=1e-4; col[keep]=dst[...,:3][keep]; dst[...,:3]=np.clip(col,0,255); dst[...,3]=np.clip(oa*255+.5,0,255); return dst
def under(dst,rgb,m):                         # paint beneath
    a=dst[...,3].astype(np.float32)/255; return _under(dst,rgb,m,a)
def _under(dst,rgb,m,a):
    c=np.broadcast_to(np.asarray(rgb,np.float32),dst.shape[:2]+(3,)); mm=np.clip(m,0,1)*(1-a); oa=a+mm
    col=(dst[...,:3].astype(np.float32)*a[...,None]+c*mm[...,None])/np.maximum(oa,1e-6)[...,None]; k=oa>1e-4
    dst[...,:3][k]=np.clip(col[k],0,255); dst[...,3]=np.clip(oa*255+.5,0,255); return dst
def cut(dst,m): dst[...,3]=(dst[...,3]*(1-np.clip(m,0,1))+.5).astype(np.uint8); return dst
def blotch(sh,tones,seed=1,size=26):          # camo style: hard-edged patches of a few tones
    r=np.random.default_rng(seed); out=np.zeros(sh[:2]+(3,),np.float32); out[:]=tones[0]
    for i,t in enumerate(tones[1:]):
        s=size*(1-.15*i); n=r.random((int(sh[0]/s)+3,int(sh[1]/s)+3)).astype(np.float32); n=cv2.resize(n,(sh[1],sh[0]),interpolation=cv2.INTER_CUBIC)
        j=cv2.resize(r.random((int(sh[0]/7)+2,int(sh[1]/7)+2)).astype(np.float32),(sh[1],sh[0]),interpolation=cv2.INTER_CUBIC); n=n+.16*(j-.5)
        k=np.clip((n-.58)*22,0,1)[...,None]; out=out*(1-k)+np.array(t,np.float32)*k
    return out
def crop(a,pad=2):
    ys,xs=np.where(a[...,3]>8); x0,y0,x1,y1=max(0,xs.min()-pad),max(0,ys.min()-pad),min(a.shape[1],xs.max()+1+pad),min(a.shape[0],ys.max()+1+pad); return a[y0:y1,x0:x1].copy(),(x0,y0)
def bleed(a,n=6):                             # spread colour into transparent pixels so scaling leaves no halo
    rgb=a[...,:3].copy(); k=(a[...,3]>40).astype(np.uint8)
    for _ in range(n):
        d=cv2.dilate(k,np.ones((3,3),np.uint8)); new=(d>0)&(k==0); s=cv2.blur(rgb.astype(np.float32)*k[...,None],(3,3)); w=cv2.blur(k.astype(np.float32),(3,3)); 
        rgb[new]=np.clip(s[new]/np.maximum(w[new],1e-6)[...,None],0,255); k=d
    out=a.copy(); z=a[...,3]<=40; out[...,:3][z]=rgb[z]; return out
def show(a,s=1,bg=(96,110,150)):
    im=Image.fromarray(a); G=Image.new('RGB',im.size,bg); G.paste(im,(0,0),im); return G.resize((int(im.width*s),int(im.height*s)),Image.LANCZOS)
def row(ims,pad=8):
    W=sum(i.width for i in ims)+pad*len(ims); S=Image.new('RGB',(W,max(i.height for i in ims))); x=0
    for i in ims: S.paste(i,(x,0)); x+=i.width+pad
    return S
