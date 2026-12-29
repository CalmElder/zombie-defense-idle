# his crown on a post (sc_crown in scenes.h) -> final/crown.webp, and the numbers for the ART table
import subprocess, struct, numpy as np
from PIL import Image
sz = (30, 42, 15, 36); px = 6
subprocess.run(['./render', 'crown', '0', *map(str, (*sz, 26, 24, 1)), '0', '0', '0', '0', '/tmp/crown.raw', str(px), '.72'], check=True)
b = open('/tmp/crown.raw', 'rb').read(); W, H = struct.unpack('ii', b[:8]); a = np.frombuffer(b[8:], np.uint8).reshape(H, W, 4)
m = a[..., 3] > 6; ys, xs = np.where(m); y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
Image.fromarray(a[y0:y1, x0:x1].copy()).save('final/crown.webp', quality=84, method=6)
print([(x1 - x0) / px, (y1 - y0) / px, sz[2] - x0 / px, sz[3] - y0 / px])
