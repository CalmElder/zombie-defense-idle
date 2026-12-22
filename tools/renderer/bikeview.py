import sys,time; import one; from PIL import Image
import subprocess,struct,os,numpy as np
def rb(var,yaw,px=4,W=48,H=46,ax=24,ay=31,ink=.5,scale=1.0):
    raw=f'/tmp/b_{os.getpid()}.raw'; subprocess.run(['./render','bike',str(var),*map(str,(W,H,ax,ay,42,yaw,scale)),'120','60','50','0',raw,str(px),str(ink)],check=True)
    b=open(raw,'rb').read(); w,h=struct.unpack('ii',b[:8]); os.remove(raw); return Image.fromarray(np.frombuffer(b[8:],np.uint8).reshape(h,w,4).copy(),'RGBA')
if __name__=='__main__':
    t=time.time(); ims=[rb(v,y,8) for v,y in((0,0),(1,-35),(0,-90),(0,90),(1,180),(0,145))]; print(time.time()-t)
    w,h=ims[0].size; S=Image.new('RGB',(w*3,h*2),(150,130,84))
    for i,im in enumerate(ims): S.paste(im,((i%3)*w,(i//3)*h),im)
    S.save('preview/bk3d.png'); print(S.size)
