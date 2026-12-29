import sys, json, os, subprocess, struct
import numpy as np
from PIL import Image
N=['walker','runner','brute','spitter','exploder','screamer','helmet','bloater','mender','riot','riotbare','leaper','hulk','charred','frostbite','jammer','hazmat','boss','brood','gravedigger','juggernaut','bigbad']
meta=json.load(open('final/zeds.json')) if os.path.exists('final/zeds.json') else {}
only=sys.argv[1:] or N
for n in only:
    t=N.index(n); big=t>=17; mid=t in(2,7,12); sz=(170,150,72,128) if n=='bigbad' else (110,100,46,86) if big else (72,72,30,60) if mid else (56,52,24,43); px=3.4 if n=='bigbad' else 3.5 if big else 4 if mid else 4.5
    F=[]
    for f in range(6):
        raw=f'/tmp/z_{n}.raw'
        subprocess.run(['./render','zed',str(t*10+f),*map(str,(*sz,26,38,1)),'0','0','0','0',raw,str(px),'.72'],check=True)
        b=open(raw,'rb').read(); W,H=struct.unpack('ii',b[:8]); F.append(np.frombuffer(b[8:],np.uint8).reshape(H,W,4).copy())
    m=np.max([a[...,3] for a in F],0)>6; ys,xs=np.where(m); y0,y1,x0,x1=ys.min(),ys.max()+1,xs.min(),xs.max()+1
    S=np.concatenate([a[y0:y1,x0:x1] for a in F],1); Image.fromarray(S).save(f'final/z_{n}.webp',quality=78,method=6,alpha_quality=80)
    meta[n]=dict(w=round((x1-x0)/px,2),h=round((y1-y0)/px,2),ax=round(sz[2]-x0/px,2),ay=round(sz[3]-y0/px,2)); json.dump(meta,open('final/zeds.json','w'))
print(sum(os.path.getsize(f'final/z_{n}.webp') for n in N if os.path.exists(f'final/z_{n}.webp'))//1024,'KB',meta)
