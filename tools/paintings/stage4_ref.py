from PIL import Image, ImageDraw, ImageFilter
import numpy as np
from scipy import ndimage as nd
OUT='/home/claude/zombie-defense-idle/art/stage4/ref/'
W,H=1536,1024
# wipe: outlines (in the sheet's displayed pixels, minus the panel's corner) of haze, smoke and scraps to take off
f=2600/2458/2
cfg={
 'workshop':dict(src='art/final/v44/workshop_3.webp',o=(10,20),w=1000,left=250,base=940,wipe=[]),
 'tower':   dict(src='art/final/tower_3.webp',o=(1310,20),w=900,left=330,base=940,wipe=[[(1530,168),(1545,152),(1682,170),(1682,196),(1560,186)]]),
 'shelter': dict(src='art/final/v44/shelter_3.webp',o=(10,820),w=1000,left=250,base=940,wipe=[[(652,960),(800,960),(800,1050),(700,1010),(655,1003)],[(868,1150),(893,1085),(960,1070),(990,1090),(990,1130),(955,1160),(930,1165),(905,1180),(890,1196),(862,1196)]]),
 'bike':    dict(src='art/final/v44/bike_3.webp',o=(1310,820),w=960,left=330,base=880,wipe=[[(1512,830),(1600,830),(1612,850),(1605,870),(1608,900),(1580,918),(1555,945),(1500,945),(1504,900),(1520,905),(1545,925),(1558,900),(1520,872)]]),
}
for n,c in cfg.items():
    im=Image.open(c['src']).convert('RGBA'); a=np.array(im); m=a[:,:,3]>232
    d=Image.new('L',im.size,0); q=ImageDraw.Draw(d)
    for p in c['wipe']: q.polygon([((x*2600/2458-c['o'][0])/2,(y*2600/2458-c['o'][1])/2) for x,y in p],fill=255)
    m&=np.array(d)==0
    lab,k=nd.label(m); s=nd.sum(m,lab,range(1,k+1)); keep=[i+1 for i,v in enumerate(s) if v>700]; m=np.isin(lab,keep)
    ys,xs=np.where(m); box=(xs.min(),ys.min(),xs.max()+1,ys.max()+1)
    rgb=Image.fromarray(a[:,:,:3]).crop(box); al=Image.fromarray((m*255).astype('uint8')).crop(box)
    k=c['w']/rgb.width; sz=(c['w'],round(rgb.height*k)); rgb=rgb.resize(sz,Image.LANCZOS).filter(ImageFilter.UnsharpMask(2.2,90,2)); al=al.resize(sz,Image.LANCZOS).filter(ImageFilter.GaussianBlur(1.2)).point(lambda v:0 if v<118 else 255 if v>150 else (v-118)*8)
    o=Image.new('RGB',(W,H),(255,0,255)); o.paste(rgb,(c['left'],c['base']-sz[1]),al); o.save(OUT+n+'_ref.png'); print(n,sz,c['base']-sz[1])
o=Image.new('RGB',(W,H)); 
for i,n in enumerate(cfg): o.paste(Image.open(OUT+n+'_ref.png').resize((W//2,H//2)),(i%2*W//2,i//2*H//2))
o.save('s/ref4.png')
# close the two holes the old cut-outs left, so the generator sees whole shapes
def mg(a): return (a[:,:,0]>200)&(a[:,:,1]<90)&(a[:,:,2]>200)
p=OUT+'bike_ref.png'; a=np.array(Image.open(p)); R=np.zeros(a.shape[:2],bool); R[585:650,355:650]=True
lab,k=nd.label(nd.binary_dilation(mg(a),iterations=1)&R); 
for i in range(1,k+1):
    m=lab==i; ys,xs=np.where(m)
    if xs.max()-xs.min()>150: a[nd.binary_dilation(m,iterations=3)&R]=(52,50,34)
Image.fromarray(a).save(p)
p=OUT+'shelter_ref.png'; im=Image.open(p); a=np.array(im); d=Image.new('L',im.size,0); ImageDraw.Draw(d).polygon([(1035,625),(1072,638),(1112,668),(1150,712),(1160,745),(1040,760)],fill=255)
m=(np.array(d)>0)&nd.binary_dilation(mg(a),iterations=3); t=np.roll(a,(0,560),(0,1)); src=a[640:760,480:620].mean((0,1)) if 0 else np.array([112,82,58]); n=np.random.default_rng(3).normal(0,1,a.shape[:2]); n=nd.gaussian_filter(n,(9,2.5)); n/=n.std()
f=src[None,None,:]+n[:,:,None]*9; a[m]=np.clip(f[m],0,255).astype('uint8'); e=nd.binary_dilation(mg(a),iterations=5)&m; a[e]=(34,26,18); Image.fromarray(a).save(p)
o=Image.new('RGB',(W,H//2)); o.paste(Image.open(OUT+'shelter_ref.png').resize((W//2,H//2)),(0,0)); o.paste(Image.open(OUT+'bike_ref.png').resize((W//2,H//2)),(W//2,0)); o.save('s/ref4b.png')
