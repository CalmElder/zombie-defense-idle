import subprocess, struct, sys, os
import numpy as np
from PIL import Image
HERE=os.path.dirname(os.path.abspath(__file__))
def render(scene,var,w,h,ax,ay,pitch=42,yaw=0,scale=1,pc=(120,60,50),snow=0,px=4,ink=1):
    raw=f'/tmp/r_{os.getpid()}.raw'
    subprocess.run([HERE+'/render',scene,str(var),*map(str,(w,h,ax,ay,pitch,yaw,scale)),*map(str,pc),str(snow),raw,str(px),str(ink)],check=True)
    b=open(raw,'rb').read(); W,H=struct.unpack('ii',b[:8]); os.remove(raw)
    return Image.fromarray(np.frombuffer(b[8:],np.uint8).reshape(H,W,4).copy(),'RGBA')
