# the painted guns without the hands that were drawn on them; what the hands covered is painted back in
from lib import *
import sys
# hands: rough boxes round the drawn hands; solid: gun parts under them (polygon, tones or None = grow from the paint around)
# grip: palm centre of the trigger hand, its scale (hand px -> gun px) and turn; fore: where the far hand holds, 'up' = fingers wrap up from below, 'side' = round a vertical grip
G={
 'rifle':dict(box=[(215,160,372,290),(530,112,655,202)],
   solid=[([(262,170),(334,180),(326,215),(314,255),(304,302),(243,288),(254,240),(260,200)],[(66,52,38),(80,64,46),(52,41,31)]),([(520,100),(662,100),(662,160),(520,164)],[(92,80,56),(106,92,64),(78,67,47)])],
   lines=[([(318,186),(322,214),(336,226),(352,228)],8),([(500,166),(590,163),(690,160)],8),([(262,182),(334,184)],7)]),
 'lmg':dict(box=[(212,180,366,300),(520,160,645,258)],
   solid=[([(256,188),(330,194),(322,225),(308,270),(300,308),(240,294),(248,245),(256,215)],[(52,52,50),(64,64,61),(41,41,40)]),([(520,160),(650,160),(650,202),(520,202)],[(74,72,70),(86,83,79),(62,60,59)]),([(500,204),(650,203),(650,224),(500,226)],[(92,94,90),(108,110,105)])],
   lines=[([(500,203),(655,202)],7),([(500,226),(655,223)],7),([(252,196),(332,198)],7),([(318,200),(322,226),(338,238),(352,239)],8)]),
 'srifle':dict(box=[(165,110,318,240),(472,100,592,192)],
   solid=[([(196,124),(222,136),(262,118),(300,140),(292,158),(262,172),(250,200),(246,256),(188,240),(165,212),(172,170),(182,142)],[(92,86,60),(112,104,70),(72,68,48)]),([(470,100),(596,100),(596,148),(470,157)],[(92,86,60),(112,104,70),(72,68,48)])],
   lines=[([(262,170),(284,176),(300,190),(326,192)],8),([(468,160),(530,154),(598,150)],8)]),
 'launcher':dict(box=[(0,232,172,396),(646,238,814,392)],
   solid=[([(80,208),(172,222),(152,292),(120,402),(108,440),(4,408),(34,330),(66,268)],[(46,44,40),(58,55,49),(36,34,31)]),([(704,232),(778,232),(770,402),(700,402)],[(72,70,64),(86,83,75),(58,56,52)])],
   lines=[([(152,232),(150,296),(118,404)],8),([(84,232),(66,270),(32,332),(6,404)],8),([(706,250),(701,400)],8),([(776,250),(769,400)],8),([(704,300),(772,300)],5),([(704,330),(772,330)],5),([(704,360),(772,360)],5)]),
 'flamegun':dict(box=[(-5,236,162,404),(452,256,620,410)],
   solid=[([(92,212),(172,222),(150,300),(104,404),(92,446),(2,412),(28,330),(60,262)],[(112,58,36),(130,70,44),(90,46,29)]),([(504,232),(584,238),(568,300),(566,424),(498,410),(510,300)],[(112,58,36),(130,70,44),(90,46,29)])],
   lines=[([(166,226),(150,300),(104,404)],8),([(92,226),(60,264),(28,332),(4,408)],8),([(506,240),(511,300),(499,408)],8),([(580,240),(567,300),(565,424)],8)]),
 'cryogun':dict(box=[(-5,236,170,404),(498,270,668,424)],
   solid=[([(74,222),(162,230),(146,300),(112,402),(108,446),(4,412),(34,326),(60,262)],[(108,132,146),(126,150,163),(88,110,125)]),([(552,246),(624,246),(614,300),(616,440),(544,436),(552,300)],[(168,196,208),(188,214,224),(142,172,188)])],
   lines=[([(158,232),(146,300),(112,402)],8),([(80,232),(60,264),(34,328),(6,408)],8),([(556,262),(552,300),(545,430)],8),([(620,262),(613,300),(616,430)],8)]),
 'shotgun':dict(box=[(-5,142,168,308),(580,94,742,250)],
   solid=[([(56,120),(148,150),(128,222),(108,344),(2,318),(24,240),(50,170)],[(48,46,43),(60,57,52),(38,36,34)]),([(570,96),(745,96),(745,172),(570,176)],[(66,63,59),(78,74,69),(54,51,48)])],
   lines=[([(140,152),(127,224),(106,342)],8),([(56,150),(26,240),(4,316)],8),([(566,180),(660,176),(750,175)],8),([(610,110),(608,160)],5),([(632,110),(630,160)],5),([(654,110),(652,160)],5),([(676,110),(674,160)],5),([(698,110),(696,160)],5),([(720,110),(718,160)],5)]),
 'pistol':dict(box=[(-5,112,216,278)],
   solid=[([(62,108),(160,126),(146,200),(138,300),(24,290),(52,200)],[(84,56,40),(100,68,48),(68,45,33)])],
   lines=[([(156,128),(146,200),(139,296)],8),([(62,120),(52,200),(26,286)],8)]),
}
def clean(n):
    A=load(O+n+'.png'); sh=A.shape[:2]; g=G[n]; ink=(28,40,54) if n=='cryogun' else INK
    r,gg,b,al=[A[...,i].astype(int) for i in range(4)]; box=np.zeros(sh,np.uint8)
    for x0,y0,x1,y1 in g['box']: box[max(0,y0):y1,max(0,x0):x1]=1
    skin=((al>150)&(r>195)&(gg>135)&(gg<222)&(b>95)&(b<190)&(r-b>45)&(box>0)).astype(np.uint8)
    lab,k,st,_=cv2.connectedComponentsWithStats(skin); m=np.zeros(sh,np.uint8)
    for i in range(1,lab):
        if st[i,4]>250: m|=(k==i).astype(np.uint8)
    m=cv2.morphologyEx(m,cv2.MORPH_CLOSE,np.ones((9,9),np.uint8))
    d=cv2.dilate(m,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(27,27)))
    # the brown outline of the hand is redder than the gun's ink
    red=((r-b>22)&(r>70)&(d>0)).astype(np.uint8); m=cv2.dilate(m|red if n not in('flamegun',) else m,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(9,9)))|cv2.dilate(m,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(21,21) if n not in('rifle','lmg','srifle','pistol') else (15,15)))
    mf=cv2.GaussianBlur(m.astype(np.float32),(3,3),0); T=A.copy(); cut(T,mf*1.2)
    patch=np.zeros_like(A)
    for i,(poly,tones) in enumerate(g['solid']): over(patch,blotch(sh,tones,11+i,22),mask(poly,sh,False))
    for q,w in g['lines']: over(patch,ink,stroke(q,sh,w,True)*(cv2.dilate(patch[...,3],np.ones((5,5),np.uint8))>0))
    under(T,patch[...,:3].astype(np.float32),patch[...,3]/255.*cv2.dilate(m,np.ones((5,5),np.uint8)))
    lab,k,st,_=cv2.connectedComponentsWithStats((T[...,3]>90).astype(np.uint8)); big=1+int(np.argmax(st[1:,4])); keep=np.zeros(sh,np.uint8)
    for i in range(1,lab):
        if i==big or st[i,4]>1500: keep|=(k==i).astype(np.uint8)
    T[...,3]=(T[...,3]*cv2.dilate(keep,np.ones((5,5),np.uint8))).astype(np.uint8)
    # ink where the cut left a raw edge
    gone=((T[...,3]<90)&(m>0)).astype(np.uint8); ring=cv2.GaussianBlur(cv2.dilate(gone,cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(13,13))).astype(np.float32),(3,3),0); a=T[...,3].copy(); over(T,ink,ring*(a>0)); T[...,3]=a
    return T
if __name__=='__main__':
    ns=list(G); ims=[show(clean(n),1.0) for n in ns]; S=Image.new('RGB',(1920,sum(max(ims[i].height,ims[i+1].height) for i in range(0,8,2)))); y=0
    for i in range(0,8,2): S.paste(ims[i],(0,y)); S.paste(ims[i+1],(960,y)); y+=max(ims[i].height,ims[i+1].height)
    S.save('preview/guns.png'); print(S.size)
