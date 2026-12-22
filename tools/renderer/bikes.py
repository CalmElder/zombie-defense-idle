# the patrol bike: 24 headings (15 degrees each, 0 = right, clockwise on screen), 3 wheel frames, plating as an overlay,
# and a mask of what stands in front of the gunner
import numpy as np, json, math, sys
from PIL import Image
from bikeview import rb
N=24; PX=4; W,H,AX,AY=46,42,23,28
def full(var): return [np.asarray(rb(var,-i*360/N,PX,W,H,AX,AY)) for i in range(N)]
def sheet(fr):
    S=np.zeros((4*H*PX,6*W*PX,4),np.uint8)
    for i,f in enumerate(fr): r,c=divmod(i,6); S[r*H*PX:(r+1)*H*PX,c*W*PX:(c+1)*W*PX]=f
    return Image.fromarray(S)
def seat(i):
    a=-i*2*math.pi/N; x,y,z=-1.0,9.3,-5.2; X=math.cos(a)*x+math.sin(a)*z; Z=-math.sin(a)*x+math.cos(a)*z; p=math.radians(42); return X, -y*math.cos(p)+Z*math.sin(p)
A=[full(k<<1) for k in range(3)]; P=full(1); M=[full(8),full(9)]
for k in range(3): sheet(A[k]).save(f'final/bike24_{k}.webp',quality=84,method=6)
import cv2
O=[]
for b,q in zip(A[0],P):
    d=np.abs(q.astype(int)-b.astype(int)).max(-1)>10; d=cv2.dilate(cv2.morphologyEx(d.astype(np.uint8),cv2.MORPH_OPEN,np.ones((2,2),np.uint8)),np.ones((3,3),np.uint8)); o=q.copy(); o[...,3]=(q[...,3]*d).astype(np.uint8); O.append(o)
sheet(O).save('final/bike24_p.webp',quality=84,method=6)
for v in range(2):
    fr=[]
    for i,m in enumerate(M[v]):
        x,y=seat(i); cx,cy=(AX+x)*PX,(AY+y)*PX; a=(m[...,3]>100).astype(np.uint8); a=cv2.morphologyEx(a,cv2.MORPH_OPEN,np.ones((3,3),np.uint8)); w=np.zeros_like(a); w[max(0,int(cy-18*PX)):int(cy+9*PX),max(0,int(cx-10*PX)):int(cx+10*PX)]=1
        a=cv2.GaussianBlur((a*w*255).astype(np.uint8),(3,3),0); f=np.zeros(m.shape,np.uint8); f[...,3]=a; fr.append(f)
    sheet(fr).save(f'final/bike24_m{v}.webp',lossless=True,method=6)
json.dump(dict(n=N,w=W,h=H,ax=AX,ay=AY,px=PX,seat=[[round(v,2) for v in seat(i)] for i in range(N)]),open('final/bike24.json','w'))
import os
for f in sorted(os.listdir('final')):
    if f.startswith('bike24'): print(f,os.path.getsize('final/'+f)//1024,'kB')
