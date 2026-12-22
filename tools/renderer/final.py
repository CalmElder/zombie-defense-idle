import sys, json, os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from one import render
import numpy as np
from PIL import Image
from concurrent.futures import ThreadPoolExecutor
B=(150,62,50); PX=4
# name: scene,var,w,h,ax,ay,pitch,yaw,colour,snow,ink
L={}
def a(n,sc,var,w,h,ax,ay,p=42,y=0,pc=B,snow=0,ink=1): L[n]=(sc,var,w,h,ax,ay,p,y,pc,snow,ink)
a('house0','house',0,90,84,45,58,42,-28); a('house1','house',1,90,84,45,58,42,24)
a('post','post',0,84,90,40,66,42,-28); a('sandbags','sandbags',0,90,36,45,24); a('crate','crate',0,40,46,20,32,42,-20)
a('cabin0','cabin',0,90,84,45,58,42,-28,B,1); a('cabin1','cabin',1,90,84,45,58,42,26,B,1)
a('pine','pine',0,40,56,20,46,42,0,B,1); a('fence','fence',0,90,32,45,24,42,0,B,1)
a('contR','container',0,84,56,40,42,42,-24,(150,52,44)); a('contB','container',1,84,60,40,46,42,-24,(48,82,118)); a('contO','container',2,84,60,40,46,42,-8,(178,98,44))
a('barrels','barrels',0,40,36,20,24,46); a('ruin0','ruin',0,90,80,45,54,42,-28); a('ruin1','ruin',1,90,80,45,54,42,22)
a('rubble','rubble',0,64,40,32,26); a('car','car',0,70,44,35,26,42,-18,(92,84,74)); a('tombs','tombs',0,84,36,42,24); a('tomb1','tomb1',0,34,34,17,22)
a('crypt','crypt',0,84,90,42,62,42,-28); a('deadtree0','deadtree',0,72,78,36,66,34,0); a('deadtree1','deadtree',1,72,78,36,66,34,40)
a('stilt0','stilt',0,90,90,45,62,42,-28); a('stilt1','stilt',1,90,90,45,62,42,24); a('reeds','reeds',0,76,40,38,32,36,0,B,0,.5)
a('cypress','cypress',0,52,64,26,54,40); a('pool','pool',0,92,54,46,28,46)
for t in range(4):
    for s in (0,1): a(f'bunker{t}'+('s' if s else ''),'bunker',t,120,136,58,86,52,-12,B,s)
for t in range(3): a(f'scrap{t}','scrap',t,60,44,30,28,42,0,(120,120,84)); a(f'plates{t}','plates',t,40,38,20,26,42,-20); a(f'boxes{t}','boxes',t,50,40,22,28,42,-12)
a('fuel','fuel',0,44,36,22,24,42,-10); a('range','range',0,80,64,40,36); a('gener','gener',0,40,38,20,26,42,-24); a('fire','fire',0,50,26,25,14); a('pole','pole',0,24,52,12,44,32,-20); a('gate','gate',0,84,34,42,24,38)
a('rock','rockA',0,26,20,13,12,46); a('rock_s','rockA',0,26,20,13,12,46,30,B,1)
for t in range(3): a(f'tuft{t}','tuft',t,20,20,10,14,42,0,B,0,.45)
a('fern','fern',0,28,22,14,13,46,0,B,0,.6); a('bones0','bones',0,30,20,15,11,48); a('bones1','bones',1,30,20,15,11,48,20); a('tyre','tyre',1,32,24,14,13,46); a('stump','stump',0,28,24,14,14,44); a('stump_s','stump',0,28,24,14,14,44,0,B,1)
a('hedge','hedge',0,28,28,14,17); a('wreckpole','wreckpole',0,28,34,12,28,34,-20)
M=20; meta={}
def one(n):
    sc,var,w,h,ax,ay,p,y,pc,sn,ink=L[n]
    import one as O
    raw=f'/tmp/f_{n}.raw'
    import subprocess,struct
    subprocess.run(['./render',sc,str(var),*map(str,(w+2*M,h+2*M,ax+M,ay+M,p,y,1)),*map(str,pc),str(sn),raw,str(PX),str(ink)],check=True)
    b=open(raw,'rb').read(); W,H=struct.unpack('ii',b[:8]); os.remove(raw)
    A=np.frombuffer(b[8:],np.uint8).reshape(H,W,4)
    ys,xs=np.where(A[...,3]>4); y0,y1,x0,x1=ys.min(),ys.max()+1,xs.min(),xs.max()+1
    im=Image.fromarray(A[y0:y1,x0:x1].copy(),'RGBA'); im.save(f'final/{n}.webp',quality=80,method=6,alpha_quality=80)
    meta[n]=dict(w=round((x1-x0)/PX,2),h=round((y1-y0)/PX,2),ax=round((ax+M)-x0/PX,2),ay=round((ay+M)-y0/PX,2))
def raw(sc,var,w,h,ax,ay,p,y,sn):
    import subprocess,struct
    f=f'/tmp/b_{var}_{sn}.raw'; subprocess.run(['./render',sc,str(var),*map(str,(w+2*M,h+2*M,ax+M,ay+M,p,y,1)),'0','0','0',str(sn),f,str(PX),'1'],check=True)
    b=open(f,'rb').read(); W,H=struct.unpack('ii',b[:8]); os.remove(f); return np.frombuffer(b[8:],np.uint8).reshape(H,W,4).copy()
def bunkers(tiers=range(4)):
    # the full bunker, and a second picture with only the near half of each sandbag ring, cut out of the same render
    g=(120,136,58,86,52,-12); mask=raw('bunker',10,*g,0); from PIL import ImageFilter
    m=mask[...,3].copy(); near=(mask[...,:3].max(-1)>40)|(m>250); m=np.where(m>235,m,0).astype(np.uint8)
    for t in tiers:
        for s in (0,1):
            n=f'bunker{t}'+('s' if s else ''); A=raw('bunker',t,*g,s); ys,xs=np.where(A[...,3]>4); y0,y1,x0,x1=ys.min(),ys.max()+1,xs.min(),xs.max()+1
            C=A[y0:y1,x0:x1]; Image.fromarray(C).save(f'final/{n}.webp',quality=82,method=6,alpha_quality=80)
            F=C.copy(); F[...,3]=np.minimum(C[...,3],m[y0:y1,x0:x1]); F[F[...,3]==0]=0; Image.fromarray(F).save(f'final/{n}f.webp',quality=84,method=6,alpha_quality=90)
            d={k:round(float(v),2) for k,v in dict(w=(x1-x0)/PX,h=(y1-y0)/PX,ax=(g[2]+M)-x0/PX,ay=(g[3]+M)-y0/PX).items()}; meta[n]=d; meta[n+'f']=dict(d); print(n,d,flush=True); json.dump(meta,open('final/meta.json','w'))
only=sys.argv[1:]
if only: meta=json.load(open('final/meta.json'))
if only==['bunkers']: bunkers(); sys.exit()
for n in (only or L): one(n)
json.dump({k:{a:float(b) for a,b in v.items()} for k,v in meta.items()},open('final/meta.json','w'))
if not only:
    tot=sum(os.path.getsize(f'final/{n}.webp') for n in L); print(len(L),'sprites',tot//1024,'KB')
