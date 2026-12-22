#!/usr/bin/env python3
"""Put the pictures back into the page. Writes index.html, one file that runs anywhere, also offline.
    python3 build.py            index.html (a full page, for a browser or GitHub Pages)
    python3 build.py --bare f   only the page's content, without <html>, for places that add their own"""
import re, sys, base64
from pathlib import Path
R = Path(__file__).resolve().parent; A = R / 'src/assets'
s = (R / 'src/game.html').read_text(encoding='utf-8')
s = re.sub(r'@@(\w+)\.(webp|png)@@', lambda m: f'data:image/{m.group(2)};base64,' + base64.b64encode((A / f'{m.group(1)}.{m.group(2)}').read_bytes()).decode(), s)
if '--bare' in sys.argv: out = Path(sys.argv[sys.argv.index('--bare') + 1])
else:
    out = R / 'index.html'
    s = '<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover"></head><body>' + s + '</body></html>'
out.write_text(s, encoding='utf-8'); print(out, len(s) // 1024, 'KB')
