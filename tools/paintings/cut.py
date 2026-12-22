import numpy as np, os, sys
from PIL import Image
from scipy import ndimage
H=os.path.dirname(os.path.abspath(__file__)); IN=H; OUT=H+'/cut'; os.makedirs(OUT, exist_ok=True)

def gutters(a):
    lum=a.sum(-1); H,W=lum.shape
    cs=lum.mean(0); rs=lum.mean(1)
    c=int(np.argmin(cs[int(W*.4):int(W*.6)]))+int(W*.4)
    r=int(np.argmin(rs[int(H*.4):int(H*.6)]))+int(H*.4)
    return c,r

def key(a):
    r,g,b=a[...,0],a[...,1],a[...,2]
    bd=np.concatenate([a[:8].reshape(-1,3),a[-8:].reshape(-1,3),a[:,:8].reshape(-1,3),a[:,-8:].reshape(-1,3)])
    bg=np.median(bd,axis=0)
    d=np.sqrt(((a-bg)**2).sum(-1))
    mag=np.minimum(r,b)-g
    alpha=np.clip((d-40)/(115-40),0,1)
    am=1-np.clip((mag-25)/150,0,1)
    alpha=np.minimum(alpha,am)
    m=np.clip(np.minimum(r,b)-g,0,None)
    rgb=np.stack([r-m,g,b-m],-1)
    return np.dstack([rgb,alpha*255]).clip(0,255).astype(np.uint8)

def panels(name):
    im=np.asarray(Image.open(f'{IN}/{name}').convert('RGB')).astype(np.float32)
    H,W,_=im.shape; c,r=gutters(im); m=14
    boxes=[(m,m,c-m,r-m),(c+m,m,W-m,r-m),(m,r+m,c-m,H-m),(c+m,r+m,W-m,H-m)]
    return [im[y0:y1,x0:x1] for (x0,y0,x1,y1) in boxes]

def clean(rgba, drop_top=0):
    al=rgba[...,3].copy()
    if drop_top: al[:int(al.shape[0]*drop_top)]=0
    # keep only the biggest connected blobs (drops stray specks and leftover label bits)
    lab,n=ndimage.label(al>40)
    if n>1:
        sizes=ndimage.sum(np.ones_like(al),lab,range(1,n+1))
        keep=[i+1 for i,s in enumerate(sizes) if s>sizes.max()*0.02]
        mask=np.isin(lab,keep)
        mask=ndimage.binary_dilation(mask,iterations=3)
        al=np.where(mask,al,0)
    rgba=rgba.copy(); rgba[...,3]=al
    ys,xs=np.where(al>20)
    return rgba[ys.min():ys.max()+1, xs.min():xs.max()+1]

res={}
for sheet,names,drop in [('bodies_a.jpg',['rifleman','gunner','medic','grenadier'],0),('bodies_b.jpg',['sniper','flamer','cryo','hull'],0),
                         ('guns_a.jpg',['rifle','lmg','pistol','srifle'],0.26),('guns_b.jpg',['launcher','flamegun','cryogun','shotgun'],0.26)]:
    for nm,p in zip(names,panels(sheet)):
        o=clean(key(p),drop)
        Image.fromarray(o,'RGBA').save(f'{OUT}/{nm}.png'); res[nm]=o.shape[:2]
        print(nm,o.shape[1],'x',o.shape[0])
