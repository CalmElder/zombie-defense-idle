# stage IV: key the magenta, line the picture up with stage III, add the game's shadow
import cv2, json, sys, os, re, numpy as np
from PIL import Image
RAW='/home/claude/zombie-defense-idle/art/stage4/raw/'; REF='/home/claude/zombie-defense-idle/art/stage4/ref/'
W,H=1536,1024
src=open('art/ref4.py').read(); ns={}; exec(src[src.index('cfg={'):src.index('for n,c in cfg.items')],ns); cfg=ns['cfg']
M3={m[0]:[float(x) for x in m[1].split(',')] for m in re.findall(r"cut_(\w+): \[([\d.,]+),'@@W'",open('slim40.html').read())}
def key(im):
    a=im.astype(np.float32); bg=np.median(a[:30,:30].reshape(-1,3),0)
    m=np.minimum(a[...,0],a[...,2])-a[...,1]; M=min(bg[0],bg[2])-bg[1]; al0=1-np.clip((m-3)/(M-6),0,1)
    c=(a-(1-al0[...,None])*bg)/np.maximum(al0[...,None],.10); al=np.clip((al0-.16)/.76,0,1)
    # what is left of the pink goes: no colour in these pictures has more red and blue than green
    ex=np.maximum(0,np.minimum(c[...,0],c[...,2])-c[...,1]); c[...,0]-=ex; c[...,2]-=ex
    # and a stained pixel keeps its light but takes an earthy tone
    lum=c.mean(2,keepdims=True); w=np.clip((m-6)/46,0,1)[...,None]; c=c*(1-w)+lum*.82*np.array([1.08,1.0,.74])*w
    # pink (red over green with as much blue as green) does not exist here: brick, rust and wood all have less blue
    g=np.maximum(c[...,1],1); w=np.clip((c[...,0]/g-1.07)/.09,0,1)*np.clip((c[...,2]/g-.90)/.06,0,1); w=cv2.GaussianBlur(w.astype(np.float32),(0,0),.8); t=np.dstack([g*1.10,g*1.0,g*.70]); c=c*(1-w[...,None])+t*w[...,None]
    return np.clip(c,0,255),al
def box3(n):
    c=cfg[n]; a=np.array(Image.open(c['src']).convert('RGBA')); from scipy import ndimage as nd
    m=a[:,:,3]>232; lab,k=nd.label(m); s=nd.sum(m,lab,range(1,k+1)); 
    return a,m
meta={}
for n in (sys.argv[1:] or ['workshop','tower','shelter','bike']):
    if not os.path.exists(RAW+n+'_4.png'): print('no',n); continue
    im=np.array(Image.open(RAW+n+'_4.png').convert('RGB').resize((W,H),Image.LANCZOS)); col,al=key(im)
    ref=np.array(Image.open(REF+n+'_ref.png').convert('RGB'))
    # line up with the reference on what both have in common
    g=lambda x:cv2.cvtColor(x,cv2.COLOR_RGB2GRAY); sift=cv2.SIFT_create(4000); k1,d1=sift.detectAndCompute(g(im),None); k2,d2=sift.detectAndCompute(g(ref),None)
    mt=[a for a,b in cv2.BFMatcher().knnMatch(d1,d2,k=2) if a.distance<.74*b.distance]
    A,inl=cv2.estimateAffinePartial2D(np.float32([k1[m.queryIdx].pt for m in mt]),np.float32([k2[m.trainIdx].pt for m in mt]),ransacReprojThreshold=5)
    sc=float(np.hypot(A[0,0],A[1,0])); print(n,'matches',int(inl.sum()),'of',len(mt),'scale %.4f turn %.2f shift %.1f %.1f'%(sc,np.degrees(np.arctan2(A[1,0],A[0,0])),A[0,2],A[1,2]))
    A=np.float32([[sc,0,A[0,2]+0],[0,sc,A[1,2]+0]])
    # canvas -> pixels of the stage III picture
    c=cfg[n]; exec_box={}
    a3=np.array(Image.open(c['src']).convert('RGBA')); from scipy import ndimage as nd
    from PIL import ImageDraw
    m=a3[:,:,3]>232; d=Image.new('L',(a3.shape[1],a3.shape[0]),0); q=ImageDraw.Draw(d)
    for p in c['wipe']: q.polygon([((x*2600/2458-c['o'][0])/2,(y*2600/2458-c['o'][1])/2) for x,y in p],fill=255)
    m&=np.array(d)==0; lab,k=nd.label(m); s=nd.sum(m,lab,range(1,k+1)); m=np.isin(lab,[i+1 for i,v in enumerate(s) if v>700]); ys,xs=np.where(m); bx,by,bw=xs.min(),ys.min(),xs.max()+1-xs.min(); bh=ys.max()+1-ys.min()
    kk=c['w']/bw; top=c['base']-round(bh*kk)      # canvas = (p-box)*kk + (left, top)
    # keep the canvas resolution for the cut-out, then shrink once
    pad=160; T=np.float32([[1,0,pad],[0,1,pad]])@np.vstack([A,[0,0,1]]).astype(np.float32); sz=(W+2*pad,H+2*pad)
    pm=np.dstack([col*al[...,None],al*255]).astype(np.float32); pm=cv2.warpAffine(pm,T,sz,flags=cv2.INTER_AREA if sc<1 else cv2.INTER_CUBIC); a=np.clip(pm[...,3]/255,0,1); rgb=np.where(a[...,None]>.02,pm[...,:3]/np.maximum(a[...,None],.02),0); rgb=np.clip(rgb,0,255)/255
    lab,k=nd.label(a>.5); s=nd.sum(a>.5,lab,range(1,k+1)); bad=[i+1 for i,v in enumerate(s) if v<220]; kill=cv2.dilate(np.isin(lab,bad).astype(np.uint8),np.ones((5,5),np.uint8))>0; a[kill&(cv2.dilate(np.isin(lab,[i+1 for i,v in enumerate(s) if v>=220]).astype(np.uint8),np.ones((3,3),np.uint8))==0)]=0
    r=int(1.5*kk*1.62)|1; ink=cv2.GaussianBlur(cv2.dilate(a,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(2*(r//2)+3,2*(r//2)+3))),(0,0),1.1); body=a; rgb=rgb*body[...,None]+np.array([.066,.05,.04])*(1-body[...,None]); a=np.maximum(a,ink)
    ys,xs=np.where(a>.5); y0,y1,x0,x1=ys.min(),ys.max(),xs.min(),xs.max(); s=kk*1.62
    # the same shadow as the other stages: the silhouette laid flat to the right, and a soft pool under it
    base=y1; ST=np.float32([[1,-.62,.62*base],[0,.20,base*.80-3*s]]); sh=cv2.warpAffine(a,ST,(a.shape[1],a.shape[0])); sh=cv2.GaussianBlur(sh,(0,0),3.4*s)*.52
    band=np.zeros_like(a); lo=base-int(14*s); band[lo+int(3*s):base+int(3*s)]=a[lo:base]; ctx=cv2.GaussianBlur(band,(0,0),5*s)*.6; sh=np.maximum(sh,ctx)
    # fade to nothing before the picture ends
    yy,xx=np.mgrid[0:a.shape[0],0:a.shape[1]]; X1=x1+int(.10*(x1-x0)); fx=np.clip((X1-xx)/(22*s),0,1)**1.4; fx0=np.clip((xx-(x0-int(8*s)))/(6*s),0,1); Y1=y1+int(11*s); fy=np.clip((Y1-yy)/(8*s),0,1); sh*=fx*fx0*fy*(yy>y1-(y1-y0)*.45)
    al2=np.maximum(a,sh*(1-a)); out=np.dstack([rgb*a[...,None]+np.array([.055,.045,.04])*(1-a[...,None]),al2])
    ys,xs=np.where(al2>.012); Y0,Y1,X0,X1=ys.min(),ys.max()+1,xs.min(),xs.max()+1; out=out[Y0:Y1,X0:X1]
    # premultiplied shrink to about the size of the others
    f=(bw*1.0)/c['w']*1.12; tw,th=round(out.shape[1]*f),round(out.shape[0]*f); p=np.dstack([out[...,:3]*out[...,3:],out[...,3:]]).astype(np.float32); p=cv2.resize(p,(tw,th),interpolation=cv2.INTER_AREA); al3=np.clip(p[...,3:],0,1); o=np.dstack([np.clip(p[...,:3]/np.maximum(al3,.01),0,1),al3])
    b=cv2.GaussianBlur(o[...,:3],(0,0),.9); o[...,:3]=np.clip(o[...,:3]+(o[...,:3]-b)*.45*(al3>.9),0,1)
    I=Image.fromarray((o*255+.5).astype(np.uint8),'RGBA'); I.save(f'art/final/{n}_4.webp',quality=82,method=6,alpha_quality=85)
    w3,h3,ax3,ay3=M3[n+'_3']; one=a3.shape[1]/w3                     # pixels of the stage III picture in one unit of width
    ox=(X0-pad-c['left'])/kk+bx; oy=(Y0-pad-top)/kk+by               # where this picture's corner sits on the stage III picture
    w=out.shape[1]/kk/one; h=out.shape[0]/kk/one; meta[n]=[round(w,4),round(h,4),round(ax3-ox/one,4),round(ay3-oy/one,4)]
    print('   ',I.size,os.path.getsize(f'art/final/{n}_4.webp'),'meta',meta[n],'stage III',M3[n+'_3'],'body',(x1-x0)/kk/one)
old=json.load(open('art/final/meta4.json')) if os.path.exists('art/final/meta4.json') else {}; old.update(meta); json.dump(old,open('art/final/meta4.json','w'))
# side by side, both stages on the ground they will stand on, drawn with their anchors
S=Image.new('RGB',(1500,1500),(96,76,64)); 
for i,n in enumerate(['workshop','tower','shelter','bike']):
    for j,st in enumerate((3,4)):
        f=f'art/final/{n}_{st}.webp'
        if not os.path.exists(f): continue
        w,h,ax,ay=old[n] if st==4 else M3[n+'_3']; k=360; p=Image.open(f).convert('RGBA').resize((round(w*k),round(h*k)),Image.LANCZOS); cx,cy=(i%2)*750+180+j*375,(i//2)*740+480; S.paste(p,(round(cx-ax*k),round(cy-ay*k)),p)
S.save('s/st4.png')
