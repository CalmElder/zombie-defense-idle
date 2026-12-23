import subprocess, numpy as np, sys
from PIL import Image
W,H,AX,AY=54,46,27,29
def rb(var,yaw,px=4,snow=0,tag='x',ink=1.0):
    f=f'/tmp/barr_{tag}.raw'; subprocess.run(['./render','barr',str(var),str(W),str(H),str(AX),str(AY),'42',str(yaw),'1','120','120','110',str(snow),f,str(px),str(ink)],check=True)
    b=open(f,'rb').read(); w,h=np.frombuffer(b[:8],np.int32); return Image.fromarray(np.frombuffer(b[8:],np.uint8).reshape(h,w,4).copy())
if __name__=='__main__':
    px=5; rows=[]
    for v in (0,1,2,3,10,11,12,13,20,21,22,23,100):
        rows.append([rb(v,y,px) for y in (0,180,90,-90)])
    o=Image.new('RGB',(W*px*8,H*px*7),(112,104,92))
    for i,r in enumerate(rows):
        for j,im in enumerate(r): o.paste(im,(((i%2)*4+j)*W*px,(i//2)*H*px),im)
    o.save('preview/barr.png'); print(o.size)
