# hands: Bertha's painted ones, taken off her pistol and syringe; glove versions recoloured from the same paint
from lib import *
P=load(R+'p2_0.png'); Y=load(R+'p2_1.png'); B=load(R+'p2_3.png')
GRIP=[(10,190),(24,176),(45,162),(68,145),(84,139),(98,146),(100,154),(128,148),(170,146),(215,146),(250,153),(282,162),(306,172),(315,184),(308,196),(288,200),(262,199),(236,194),(208,196),(214,205),(228,220),(236,229),(262,226),(280,235),(284,254),(274,272),(268,280),(262,298),(250,306),(247,320),(238,336),(218,345),(192,346),(174,338),(162,322),(158,311),(120,317),(60,315),(30,312),(12,304),(0,285),(-4,240),(0,210)]
FING=[(118,206),(136,205),(145,196),(143,180),(150,162),(172,154),(200,156),(216,170),(219,190),(210,204),(207,212),(210,228),(205,244),(194,252),(189,262),(186,276),(174,288),(164,294),(160,306),(150,318),(132,325),(112,322),(96,308),(90,292),(95,278),(98,266),(94,252),(98,240),(108,232),(108,216)]
NG=[[(186,240),(216,240),(216,266),(186,266)],[(174,274),(201,274),(201,300),(174,300)],[(165,304),(193,304),(193,329),(165,329)],[(281,168),(309,168),(309,196),(281,196)]]
NY=[[(136,178),(160,178),(160,206),(136,206)],[(110,216),(140,216),(140,242),(110,242)],[(96,244),(124,244),(124,272),(96,272)],[(96,275),(121,275),(121,300),(96,300)]]
def take(a,poly):
    m=mask(poly,a.shape[:2]); o=a.copy(); o[...,3]=(o[...,3]*m).astype(np.uint8); return o
def skinm(a): r,g,b=[a[...,i].astype(int) for i in range(3)]; return (r>95)&(r-b>28)&(r-g>14)
grip=take(P,GRIP)
# the wood of the grip behind the finger goes: only skin and ink stay
fing=take(Y,FING); back=B.copy()
back[:30,95:]=0; 
def clean(a,k=0):                                # re-ink the outline, dropping leftovers of the gun
    al=cv2.morphologyEx(a[...,3],cv2.MORPH_OPEN,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(9,9))); a[...,3]=al
    ins=cv2.erode((al>120).astype(np.uint8),cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(17,17)),borderValue=0).astype(np.float32); over(a,INK,(1-cv2.GaussianBlur(ins,(3,3),0))*(al>0)); a[...,3]=al; return a
grip=clean(grip); fing=clean(fing)
# the wrist end of the gripping hand stays open: the cuff covers it
RAMP={'skin':None,'flamer':[(20,15,11),(50,41,35),(88,72,60),(112,93,77)],'cryo':[(20,30,44),(66,86,110),(116,142,165),(162,186,203)],'sniper':[(20,15,11),(72,58,38),(112,92,61),(138,116,80)]}
def glove(a,nails,ramp):
    if ramp is None: return a
    rgb=cv2.cvtColor(a[...,:3],cv2.COLOR_RGB2BGR)
    if nails:
        m=np.zeros(a.shape[:2],np.uint8)
        for q in nails: cv2.fillPoly(m,[np.array(q,np.int32)],255)
        L=rgb.max(-1); keep=(L<70); m[cv2.dilate(keep.astype(np.uint8),np.ones((3,3),np.uint8))>0]=0; rgb=cv2.inpaint(rgb,m,7,cv2.INPAINT_TELEA)
    L=rgb.astype(np.float32)@np.array([.114,.587,.299],np.float32); xs=[25,120,182,212]
    o=a.copy()
    for i in range(3): o[...,i]=np.interp(L,xs,[r[i] for r in ramp]).astype(np.uint8)
    return o
H={}
for k,r in RAMP.items(): H[k]=dict(grip=glove(grip,NG,r),fing=glove(fing,NY,r),back=glove(back,None,r))
if __name__=='__main__':
    S=[row([show(H[k][p],1.4) for p in('grip','fing','back')]) for k in H]; W=max(s.width for s in S); T=Image.new('RGB',(W*2+10,S[0].height*2)); 
    for i,s in enumerate(S): T.paste(s,((i%2)*(W+10),(i//2)*S[0].height))
    T.save('preview/hands.png'); print(T.size)
