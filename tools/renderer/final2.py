import sys, json, os, subprocess; sys.path.insert(0,'.')
from one import render
import numpy as np
from PIL import Image
meta={}
for t in range(7):
    im=render('wall',t,200,60,100,44,42,0,1,snow=1 if t==2 else 0,px=4)
    A=np.array(im)[:,200:600]; ys=np.where((A[...,3]>4).any(1))[0]; y0,y1=ys.min(),ys.max()+1
    Image.fromarray(A[y0:y1]).save(f'final/wall{t}.webp',quality=80,method=6,alpha_quality=85)
    meta[f'wall{t}']=dict(w=100,h=round((y1-y0)/4,2),ax=0,ay=round(44-y0/4,2))
    subprocess.run(['./hdr',str(t),'2.8',f'g/h{t}.ppm'],check=True)
    Image.open(f'g/h{t}.ppm').save(f'final/hdr{t}.webp',quality=70,method=6)
    Image.open(f'g/g{t}.ppm').save(f'final/gnd{t}.webp',quality=70,method=6)
    Image.open(f'g/r{t}.ppm').save(f'final/road{t}.webp',quality=72,method=6)
cm=json.load(open('cut/meta.json'))
for n,m in cm.items():
    im=Image.open(f'cut/{n}_f.png').convert('RGBA'); k=620/ (m['src']*1.0)
    k=min(1,k); W,H=round(im.width*k),round(im.height*k)
    im.resize((W,H),Image.LANCZOS).save(f'final/{n}.webp',quality=78,method=6,alpha_quality=80)
    meta['cut_'+n]=dict(w=im.width/m['src'],h=im.height/m['src'],ax=m['cx']/m['src'],ay=m['by']/m['src'])
json.dump(meta,open('final/meta2.json','w'))
print(meta)
