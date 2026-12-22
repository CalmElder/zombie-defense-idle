#!/usr/bin/env python3
"""Take a finished game page apart: every embedded picture becomes a file in src/assets, the rest stays readable
in src/game.html. build.py puts it back together. Usage: python3 tools/split.py page.html
names.json gives the pictures without a name of their own a readable one (by content hash)."""
import re, json, base64, hashlib, sys
from pathlib import Path
R = Path(__file__).resolve().parent.parent; A = R / 'src/assets'; A.mkdir(parents=True, exist_ok=True)
KNOWN = json.loads((R / 'tools/names.json').read_text())
t = Path(sys.argv[1]).read_text(encoding='utf-8')
for f in A.iterdir(): f.unlink()
used, by, out, pos = set(), {}, [], 0
for m in re.finditer(r'data:image/(webp|png);base64,([A-Za-z0-9+/=]+)', t):
    out.append(t[pos:m.start()]); pos = m.end(); d = base64.b64decode(m.group(2)); h = hashlib.sha1(d).hexdigest()
    if h not in by:
        n = KNOWN.get(h)
        if not n:   # named after the entry it sits in: "  name: [..., 'picture', 'second picture']"
            line = ''.join(out)[-3000:].split('\n')[-1]; k = re.findall(r"([A-Za-z_]\w*)['\"]?\s*:", line); n = k[-1] if k else 'pic'
            i = line[line.rfind(n):].count('@@') // 2; n = f'{n}_{i}' if i else n
        b, i = n, 2
        while n in used: n = f'{b}_v{i}'; i += 1
        used.add(n); by[h] = f'{n}.{m.group(1)}'; (A / by[h]).write_bytes(d)
    out.append(f'@@{by[h]}@@')
s = ''.join(out) + t[pos:]; (R / 'src/game.html').write_text(s, encoding='utf-8'); print(len(used), 'pictures,', len(s) // 1024, 'KB of source')
