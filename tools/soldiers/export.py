# everything on the 64-grid the bodies use (feet at 56.5, anchor 32,40), 6 px per grid unit
import io,base64,json
from lib import *
import bodies,hands,guns
LONG=1.14; PX=6; HAND=4.1
def webp(a,q=86):
    b=io.BytesIO(); Image.fromarray(a).save(b,'WEBP',quality=q,method=6,alpha_quality=95); return 'data:image/webp;base64,'+base64.b64encode(b.getvalue()).decode()
def scaled(a,w,h):
    a=bleed(a,8); f=a.astype(np.float32); al=f[...,3:]/255; f[...,:3]*=al; r=cv2.resize(f,(w,h),interpolation=cv2.INTER_AREA); al=np.maximum(r[...,3:]/255,1e-4); r[...,:3]=r[...,:3]/al; return bleed(np.clip(r+.5,0,255).astype(np.uint8),2)
def part(a,u,pts,q=86,sy=1):                       # a source image, u grid units per source px, named points -> part with those points in grid units
    c,(x0,y0)=crop(a); W,H=c.shape[1]*u,c.shape[0]*u*sy; d={'src':webp(scaled(c,max(1,round(W*PX)),max(1,round(H*PX))),q),'w':round(W,3),'h':round(H,3)}
    for k,p in pts.items(): d[k]=[round(float((p[0]-x0)*u),3),round(float((p[1]-y0)*u*sy),3)]
    return d
OUT={'men':{},'guns':{},'hands':{}}
ARM={'rifleman':1.06,'gunner':1.12,'grenadier':1.1,'flamer':1.12,'cryo':1.08,'sniper':1.06}
for n in bodies.C:
    o=bodies.run(n); T=o['torso']; H=T.shape[0]; k=50.5/H
    src=load(O+n+'.png'); boots=src[int(H*.88):,:,3]; xs=np.where(boots.max(0)>60)[0]; bcx=(xs.min()+xs.max())/2
    g=lambda p:[round(float(32+(p[0]-bcx)*k),3),round(float(56.5-(H-p[1])*k),3)]
    c=bodies.C[n]; J=o['J']; u=k*ARM[n]
    def frame(a):
        w,h=round(a.shape[1]*k*PX),round(H*k*PX); s=scaled(a,w,h); F=np.zeros((64*PX,64*PX,4),np.uint8); x,y=round((32-bcx*k)*PX),round((56.5-H*k)*PX); F[y:y+h,x:x+w]=s; return F
    d={'torso':{'src':webp(frame(T)),'w':64,'h':64},'shF':g(c['S']),'shB':g(FAR[n]) if 0 else None}
    if 'cape' in o: d['cape']={'src':webp(frame(o['cape'])),'w':64,'h':64}
    d['upper']=part(o['upper'],u,{'a':J['S'],'b':J['E']},sy=LONG); d['fore']=part(o['fore'],u,{'a':J['E'],'b':J['W']},sy=LONG)
    for q in('upper','fore'): a,b=d[q]['a'],d[q]['b']; d[q]['len']=round(float(np.hypot(b[0]-a[0],b[1]-a[1])),3)
    far={'rifleman':(388,408),'gunner':(352,412),'grenadier':(352,398),'flamer':(420,418),'cryo':(428,418),'sniper':(398,440)}[n]; d['shB']=g(far); d['k']=k; OUT['men'][n]=d
# guns: length on the grid, then points in gun px: butt/pivot, palm (trigger hand), fore (far hand), how it wraps, muzzle
GUN={'rifle':(30,(18,150),(283,238),(596,150),'up',(917,127)),'lmg':(34,(18,150),(281,246),(585,196),'up',(943,123)),'srifle':(37,(18,160),(214,186),(545,142),'up',(939,98)),
 'launcher':(23,None,(92,328),(742,322),'side',(931,145)),'flamegun':(24,None,(84,334),(542,340),'side',(905,158)),'cryogun':(24,None,(80,334),(586,350),'side',(917,148)),
 'shotgun':(25,None,(72,238),(660,150),'up',(944,52)),'pistol':(10.2,None,(92,206),(92,206),'pistol',(445,45))}
for n,(L,butt,palm,fore,mode,mz) in GUN.items():
    a=guns.clean(n); u=L/a.shape[1]; p={'palm':palm,'fore':fore,'m':mz}
    if butt: p['butt']=butt
    d=part(a,u,p); d['mode']=mode; OUT['guns'][n]=d
u=HAND/200
for k,h in hands.H.items():
    OUT['hands'][k]={'grip':part(h['grip'],u,{'c':(160,245),'j':(10,240)}),'fing':part(h['fing'],u,{'c':(158,242)}),'back':part(h['back'],u,{'c':(150,112),'j':(10,112)})}
json.dump(OUT,open('men.json','w')); tot=0
for t in OUT:
    for n,d in OUT[t].items():
        z=len(json.dumps(d))//1024; tot+=z; print(t,n,z,'kB',*( [d['shF'],d['shB'],round(d['k'],4),d['upper']['len'],d['fore']['len']] if t=='men' else [d['w'],d['h'],d['palm'],d['fore'],d['m']] if t=='guns' else []))
print(tot,'kB')
