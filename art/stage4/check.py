#!/usr/bin/env python3
"""Measures the stage IV pictures in raw/ against their references and writes raw/preview.png.
Usage: python3 check.py            needs: pip install pillow numpy"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
W, H = 1536, 1024
# how much wider and taller than stage III each one may be
LIMIT = {'workshop': (1.10, 1.50), 'tower': (1.08, 1.20), 'shelter': (1.08, 1.20), 'bike': (1.22, 1.15)}


def subject(im):
    """True where the picture is not background, and how pure the background is."""
    a = np.asarray(im.convert('RGB').resize((W, H), Image.LANCZOS)).astype(int)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    dist = np.sqrt((r - 255) ** 2 + g ** 2 + (b - 255) ** 2)
    return a, dist > 120, dist


def box(m):
    # rows and columns with a few stray pixels do not count
    xs, ys = np.where(m.sum(0) > 3)[0], np.where(m.sum(1) > 3)[0]
    return (xs[0], ys[0], xs[-1] + 1, ys[-1] + 1) if len(xs) and len(ys) else None


def check(name):
    path = os.path.join(HERE, 'raw', name + '_4.png')
    if not os.path.exists(path):
        return None, ['missing: raw/%s_4.png' % name]
    im, bad = Image.open(path), []
    if im.width < 1000:
        bad.append('too small: %d x %d, at least 1000 wide please' % im.size)
    if abs(im.width / im.height - 1.5) > 0.06:
        bad.append('not 3:2 landscape: %d x %d' % im.size)
    if im.mode in ('RGBA', 'LA') and np.asarray(im.getchannel('A')).min() < 250:
        bg = Image.new('RGBA', im.size, (255, 0, 255, 255)); bg.alpha_composite(im.convert('RGBA')); im = bg
    a, m, dist = subject(im)
    edge = np.concatenate([dist[:20].ravel(), dist[-20:].ravel(), dist[:, :20].ravel(), dist[:, -20:].ravel()])
    if (edge < 90).mean() < 0.97:
        bad.append('the background at the edges is not flat magenta #FF00FF, or something touches the edge')
    # dark or pale magenta beside the subject: a painted shadow, smoke or glow
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    haze = (np.minimum(r, b) - g > 70) & (dist > 90) & (np.abs(r - b) < 60)
    if haze.mean() > 0.012:
        bad.append('a shadow, smoke, glow or pink part: %.1f%% of the picture is a shade of magenta' % (haze.mean() * 100))
    ref = box(subject(Image.open(os.path.join(HERE, 'ref', name + '_ref.png')))[1]); me = box(m & ~haze)
    if me is None:
        return im, bad + ['nothing but background']
    wide, tall = (me[2] - me[0]) / (ref[2] - ref[0]), (me[3] - me[1]) / (ref[3] - ref[1])
    lw, lh = LIMIT[name]
    if wide > lw: bad.append('too wide: %.2f times the reference, at most %.2f' % (wide, lw))
    if wide < 0.88: bad.append('too narrow: %.2f times the reference. Same size and position, please' % wide)
    if tall > lh: bad.append('too tall: %.2f times the reference, at most %.2f' % (tall, lh))
    if tall < 0.88: bad.append('too low: %.2f times the reference' % tall)
    if abs(me[3] - ref[3]) > 45: bad.append('the ground line moved by %d px (of %d)' % (me[3] - ref[3], H))
    return im, bad


def main():
    sheet = Image.new('RGB', (W, H + 40), (92, 72, 60)); d = ImageDraw.Draw(sheet); fails = 0
    for i, name in enumerate(LIMIT):
        im, bad = check(name); fails += bool(bad)
        print('%-9s %s' % (name, 'OK' if not bad else 'NOT YET')); [print('          - ' + b) for b in bad]
        if im is None: continue
        a, m, _ = subject(im); r, g, b = a[..., 0], a[..., 1], a[..., 2]
        keep = m & ~((np.minimum(r, b) - g > 70) & (np.abs(r - b) < 60))
        p, k = Image.fromarray(a.astype('uint8')), Image.fromarray((keep * 255).astype('uint8'))
        x, y = i % 2 * W // 2, i // 2 * H // 2
        sheet.paste(p.resize((W // 2, H // 2), Image.LANCZOS), (x, y), k.resize((W // 2, H // 2), Image.LANCZOS))
        # top left of each panel: about the size it has on a phone
        sheet.paste(p.resize((192, 128), Image.LANCZOS), (x + 6, y + 6), k.resize((192, 128), Image.LANCZOS))
        d.text((x + 210, y + 10), name + (' : ok' if not bad else ' : ' + str(len(bad)) + ' problem(s)'), fill=(255, 230, 180))
    sheet.save(os.path.join(HERE, 'raw', 'preview.png')); print('\nraw/preview.png written'); return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
