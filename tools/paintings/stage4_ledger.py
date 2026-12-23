# the ledger's own pictures of stage IV: the new building in the landscape of the stage III painting
import cv2, re, io, base64, numpy as np, os, sys
from PIL import Image
src=open('art/cut4.py').read(); ns={'cv2':cv2,'np':np}; exec(src[src.index('def key(im)'):src.index('def box3')],ns); key=ns['key']
RAW='/home/claude/zombie-defense-idle/art/stage4/raw/'; REF='/home/claude/zombie-defense-idle/art/stage4/ref/'
g=lambda x:cv2.cvtColor(x,cv2.COLOR_RGB2GRAY); K=3
for i,n in enumerate(['workshop','tower','shelter','bike']):
    P=np.array(Image.open(f's/paint3_{i}.png').convert('RGB')); W,H=480*K,320*K; big=cv2.resize(P,(W,H),interpolation=cv2.INTER_CUBIC); px,py=(33,44) if n=='workshop' else (0,0)
    if px: big=cv2.copyMakeBorder(cv2.copyMakeBorder(big,0,0,px*K,px*K,cv2.BORDER_REFLECT_101),py*K,0,0,0,cv2.BORDER_REPLICATE); H,W=big.shape[:2]
    ref=np.array(Image.open(REF+n+'_ref.png').convert('RGB')); im=np.array(Image.open(RAW+n+'_4.png').convert('RGB').resize((1536,1024),Image.LANCZOS))
    s=cv2.SIFT_create(5000); k1,d1=s.detectAndCompute(g(ref),None); k2,d2=s.detectAndCompute(g(big),None); m=[a for a,b in cv2.BFMatcher().knnMatch(d1,d2,k=2) if a.distance<.76*b.distance]
    A,inl=cv2.estimateAffinePartial2D(np.float32([k1[q.queryIdx].pt for q in m]),np.float32([k2[q.trainIdx].pt for q in m]),ransacReprojThreshold=5); print(n,int(inl.sum()),'of',len(m),'scale %.3f'%np.hypot(A[0,0],A[1,0]))
    col,al=key(im); pm=cv2.warpAffine(np.dstack([col*al[...,None],al*255]).astype(np.float32),A.astype(np.float32),(W,H),flags=cv2.INTER_AREA); a=np.clip(pm[...,3]/255,0,1); rgb=np.clip(pm[...,:3]/np.maximum(a[...,None],.03),0,255)/255
    # back from the brighter tone of the base to the tone of the paintings
    rgb=np.power(np.clip(rgb/1.10,0,1),1/.86); y=rgb.mean(2,keepdims=True); rgb=np.clip(y+(rgb-y)/1.16,0,1)
    # clear sky behind it: every row runs from its colour at the left edge to its colour at the right edge
    B=big.astype(np.float32)/255; hz=int(({'workshop':178,'tower':186,'shelter':178,'bike':182}[n]+py)*K); L=cv2.GaussianBlur(B[:,:26*K].mean(1,keepdims=True),(1,31),0); R=cv2.GaussianBlur(B[:,-26*K:].mean(1,keepdims=True),(1,31),0); t=np.linspace(0,1,W)[None,:,None]; sky=L*(1-t)+R*t
    sky+=cv2.GaussianBlur(np.random.default_rng(i).normal(0,1,(H,W)).astype(np.float32),(0,0),2.2)[...,None]*.02
    if n=='tower': rows=np.r_[30*K:150*K]; L2=B[:, -60*K:-10*K].mean(1,keepdims=True); sky=np.where(np.arange(H)[:,None,None]<150*K,cv2.GaussianBlur(L2,(1,31),0),sky)
    x=np.arange(W)[None,:]/K-px; yy=np.arange(H)[:,None]/K-py; box={'workshop':(36,452),'tower':(20,452),'shelter':(40,452),'bike':(40,440)}[n]
    f=np.clip((x-box[0])/14,0,1)*np.clip((box[1]-x)/14,0,1)*np.clip((hz/K-py-yy)/10,0,1); 
    if n=='tower': f=np.maximum(f,np.clip((330-x)/14,0,1)*np.clip((166-yy)/14,0,1))
    if n=='workshop': f=np.maximum(f,np.clip((x-300)/14,0,1)*np.clip((70-yy)/20,0,1))
    B=B*(1-f[...,None])+sky*f[...,None]
    sh=cv2.GaussianBlur(np.roll(a,(3*K,4*K),(0,1)),(0,0),4*K)*np.clip((yy-(hz/K-py)-20)/40,0,1); B*=1-.42*sh[...,None]
    O=B*(1-a[...,None])+rgb*a[...,None]
    if n in('workshop','shelter'):   # its light on the ground
        c={'workshop':(292,248),'shelter':(262,262)}[n]; q=np.exp(-(((x-c[0])/60)**2+((yy-c[1])/26)**2)); O+=q[...,None]*np.array([.20,.11,.03])*(1-a[...,None]*.6)
    O=cv2.resize(np.clip(O,0,1).astype(np.float32),(480,320),interpolation=cv2.INTER_AREA); Image.fromarray((O*255+.5).astype(np.uint8)).save(f'art/final/paint_{n}_4.webp',quality=80,method=6); print('  ',os.path.getsize(f'art/final/paint_{n}_4.webp'))
S=Image.new('RGB',(980,1300))
for i,n in enumerate(['workshop','tower','shelter','bike']): S.paste(Image.open(f's/paint3_{i}.png'),(0,i*325)); S.paste(Image.open(f'art/final/paint_{n}_4.webp'),(490,i*325))
S.save('s/paint4.png')
