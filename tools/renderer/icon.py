# the app icon: a walker looking over the sandbags, 1024 px
import numpy as np, cv2; from PIL import Image, ImageDraw, ImageFilter
import subprocess, struct
def r(sc,var,w,h,ax,ay,pitch,yaw,px,ink=.6,snow=0):
    raw='/tmp/ic.raw'; subprocess.run(['./render',sc,str(var),*map(str,(w,h,ax,ay,pitch,yaw,1)),'0','0','0',str(snow),raw,str(px),str(ink)],check=True)
    b=open(raw,'rb').read(); W,H=struct.unpack('ii',b[:8]); return Image.fromarray(np.frombuffer(b[8:],np.uint8).reshape(H,W,4).copy(),'RGBA')
N=1024
def bbox(a): return a.crop(a.getbbox())
z=r('zed',0,26,28,13,26.5,12,-16,56,.42); b=bbox(r('sandbags',0,70,30,35,22,12,0,20,.55))
yy,xx=np.mgrid[0:N,0:N].astype(np.float32)/N; d=np.hypot(xx-.5,(yy-.40)*1.05); t=np.clip(d/.72,0,1)[...,None]
bg=np.array([232,150,52])*(1-t)**1.5+np.array([116,52,30])*(1-(1-t)**1.5); bg=bg*(1-.45*np.clip(d-.45,0,1)[...,None]*2)
I=Image.fromarray(np.clip(bg,0,255).astype(np.uint8)).convert('RGBA')
# rays of dusk behind him
L=Image.new('L',(N,N),0); q=ImageDraw.Draw(L)
for k in range(12):
    a=k*np.pi/6+.13; q.polygon([(N*.5,N*.42),(N*.5+1500*np.cos(a-.10),N*.42+1500*np.sin(a-.10)),(N*.5+1500*np.cos(a+.10),N*.42+1500*np.sin(a+.10))],fill=34)
I=Image.composite(Image.new('RGBA',(N,N),(255,206,110,255)),I,L.filter(ImageFilter.GaussianBlur(5)))
S=2.02; zz=z.resize((int(z.width*S*.5),int(z.height*S*.5)),Image.LANCZOS)
# find the head: put its centre in the middle of the icon
hx,hy=int(zz.width*.505),int(zz.height*.275); ox,oy=N//2-hx,int(N*.42)-hy
sh=Image.new('RGBA',(N,N)); sh.paste((40,14,6,150),(ox+16,oy+20),zz.getchannel('A')); I.alpha_composite(sh.filter(ImageFilter.GaussianBlur(16)))
I.alpha_composite(zz,(max(ox,0),max(oy,0)),(max(-ox,0),max(-oy,0)))
k=N*1.55/b.width; bb=b.resize((int(b.width*k),int(b.height*k)),Image.LANCZOS); y=int(N*.785); s2=Image.new('RGBA',(N,N)); s2.paste((20,8,4,170),(-int(N*.27),y-14),bb.getchannel('A')); I.alpha_composite(s2.filter(ImageFilter.GaussianBlur(14)))
I.alpha_composite(bb,(0,y),(int(N*.27),0)); 
print(z.size,b.size,bb.size,(ox,oy)); I.convert('RGB').save('preview/icon-1024.png')
def masked(im,s,rad):
    a=im.convert('RGBA').resize((s*4,s*4),Image.LANCZOS); m=Image.new('L',a.size,0); ImageDraw.Draw(m).rounded_rectangle((0,0,s*4-1,s*4-1),rad*s*4,fill=255); a.putalpha(m); return a.resize((s,s),Image.LANCZOS)
P=Image.new('RGB',(1000,620),(38,44,60)); a=masked(I,560,.23); P.paste(a,(20,30),a)
for i,(s,rd) in enumerate(((180,.5),(120,.23),(96,.23),(48,.23))): a=masked(I,s,rd); P.paste(a,(620+(i%2)*200,40+(i//2)*230),a)
P.save('preview/icon-sizes.png')
