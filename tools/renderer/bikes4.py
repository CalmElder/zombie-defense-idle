# the war machine: a layer over the patrol bike (24 headings) and the mask of what stands in front of its gunner
import numpy as np, json, math, cv2, os
from PIL import Image
from bikeview4 import rb
B=json.load(open('final/bike24.json')); N,W,H,AX,AY,PX=(B[k] for k in ('n','w','h','ax','ay','px'))
A0=(W,H,AX,AY); W,H,AX,AY=58,50,29,32
full=lambda var:[np.asarray(rb(var,-i*360/N,PX,W,H,AX,AY)) for i in range(N)]
def sheet(fr):
    S=np.zeros((4*H*PX,6*W*PX,4),np.uint8)
    for i,f in enumerate(fr): r,c=divmod(i,6); S[r*H*PX:(r+1)*H*PX,c*W*PX:(c+1)*W*PX]=f
    return Image.fromarray(S)
A,Q,M=full(0),full(17),full(25); O=[]; edge=0
for b,q in zip(A,Q):
    edge=max(edge,q[0,:,3].max(),q[-1,:,3].max(),q[:,0,3].max(),q[:,-1,3].max())
    d=np.abs(q.astype(int)-b.astype(int)).max(-1)>10; d=cv2.dilate(cv2.morphologyEx(d.astype(np.uint8),cv2.MORPH_OPEN,np.ones((2,2),np.uint8)),np.ones((3,3),np.uint8)); o=q.copy(); o[...,3]=q[...,3]*d; O.append(o)
print('something at the frame edge:',edge,'| belongs to the base frame of',A0)
sheet(O).save('final/bike24_w.webp',quality=84,method=6)
fr=[]
for i,m in enumerate(M):
    x,y=B['seat'][i]; cx,cy=(AX+x)*PX,(AY+y)*PX; a=(m[...,3]>100).astype(np.uint8); a=cv2.morphologyEx(a,cv2.MORPH_OPEN,np.ones((3,3),np.uint8)); w=np.zeros_like(a); w[max(0,int(cy-18*PX)):int(cy+9*PX),max(0,int(cx-10*PX)):int(cx+10*PX)]=1
    a=cv2.GaussianBlur((a*w*255).astype(np.uint8),(3,3),0); f=np.zeros(m.shape,np.uint8); f[...,3]=a; fr.append(f)
sheet(fr).save('final/bike24_m2.webp',lossless=True,method=6)
for f in ('bike24_w.webp','bike24_m2.webp'): print(f,os.path.getsize('final/'+f)//1024,'kB')
# proof: base + layer must equal the full picture
a=A[2].astype(float); o=O[2].astype(float); k=o[...,3:]/255; r=a*(1-k)+o*k; print('largest difference',np.abs(r-Q[2])[Q[2][...,3]>200].max())
json.dump(dict(w=W,h=H,ax=AX,ay=AY),open('final/bike24w.json','w'))
