# Zombie Defense Idle

An idle tower-defence game in a single HTML file. Hold a bunker against waves of zombies with your own gun and a squad you place beside the road, rebuild the base behind it, and get to wave 500, where the Big Bad waits. After him you can walk on.

**Play:** https://calmelder.github.io/zombie-defense-idle/, or open `index.html` in a browser. It needs no server and no install, and it works on a phone. Your progress is saved in that browser; **Save and load** in the main menu gives you a code or a file to carry it to another one.

## What is where

| Folder | What it holds |
| --- | --- |
| `index.html` | The finished game, built from `src` |
| `src/game.html` | The game itself: page, styles and code, readable |
| `src/assets/` | Every picture in the game |
| `icons/`, `manifest.webmanifest` | The app icon, for adding the game to a phone's home screen |
| `build.py` | Puts `src` together into `index.html` |
| `studio/index.html` | Puppet Studio, the animation editor for the medic |
| `art/stage4/` | How the stage IV pictures were made: brief with prompts, reference pictures, Gemini's originals, check script |
| `tests/` | Browser checks: screens, gestures, saves, moving a save, the base, holding a button, barricades, panels, the weapon workshop, stage IV, hell and the last boss, speed, balance |
| `tools/` | How the art is made: a small 3D renderer, the soldier parts, the paintings they were cut from |
| `docs/ART_GUIDE.md` | The style guide for new art |

## The rules of a tour

A save carries a number, `rv`, for the rules its tour is played by. Tours that began before version 5.1 have 1 and keep the old rules (an endless climb) until the next evacuation. New tours have 2: past wave 200 airstrikes, spikes, wire and exploders are only as strong as the squad (`AID`), waves 401 to 500 are twice as tough and bite twice as hard (`HELL`), and the last boss stands on wave 500 (`BAD`).

## Change something

1. Edit `src/game.html`, or replace a picture in `src/assets` with one of the same name.
2. Run `python3 build.py`.
3. Open `index.html`.

In the source, a picture is written as `@@name.webp@@`; the build swaps in the file with that name.

## Check it

```
npm install
npx playwright install chromium
npm test
```

`tests/balance.js` lets a bot play for a while and prints how far it got: `node tests/balance.js index.html now 60 3` is three runs of an hour.

## The art tools

Only needed to redraw things. They want Python with `numpy`, `opencv-python` and `Pillow`, and a C compiler.

```
cd tools/renderer
gcc -O3 -march=native -ffast-math -fwrapv -o render render.c -lm -lpthread
mkdir -p final preview
python3 bikes.py     # the patrol bike from 24 sides
python3 wire2.py     # the three kinds of wire
python3 barr.py      # the road barricades
python3 zeds.py      # the zombies, walking; `python3 zeds.py bigbad` does only the last boss
python3 crown.py     # his crown on a post
```

`tools/soldiers/export.py` cuts the painted soldiers into a body, arms, hands and guns.
