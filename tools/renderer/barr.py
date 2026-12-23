# the road barricades: 3 grades, each whole / dented / battered / torn down, from 4 sides (face to the viewer, away, right, left), and the spikes as a layer
import numpy as np, json, os
from PIL import Image
from barrview import rb,W,H,AX,AY
PX=4; YAW=(0,180,90,-90); cells=[(g*10+d,y) for g in range(3) for d in range(4) for y in YAW]+[(101,0)]+[(100,y) for y in YAW[1:]]; C=8; R=-(-len(cells)//C)
S=np.zeros((R*H*PX,C*W*PX,4),np.uint8)
for i,(v,y) in enumerate(cells):
    f=np.asarray(rb(v,y,PX,ink=.56)).copy(); a=f[...,3].astype(np.float32); sh=(f[...,:3].max(-1)<46)&(a<200)          # shadow: take off the faint skirt the renderer leaves
    a=np.where(sh,np.clip((a-26)*1.16,0,255),a); yy,xx=np.mgrid[0:H*PX,0:W*PX]; e=np.clip(np.minimum(np.minimum(xx,W*PX-1-xx),np.minimum(yy,H*PX-1-yy))/7.,0,1); a=np.where(sh,a*e,a); f[...,3]=a.astype(np.uint8); f[f[...,3]==0]=0
    r,c=divmod(i,C); S[r*H*PX:(r+1)*H*PX,c*W*PX:(c+1)*W*PX]=f
Image.fromarray(S).save('final/barr.webp',quality=84,method=6)
json.dump(dict(w=W,h=H,ax=AX,ay=AY,px=PX,cols=C),open('final/barr.json','w')); print(S.shape,os.path.getsize('final/barr.webp')//1024,'kB')
o=Image.new('RGB',(S.shape[1],S.shape[0]),(118,104,84)); im=Image.fromarray(S); o.paste(im,(0,0),im); o.save('preview/barr.png')
