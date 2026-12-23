# Zombie Defense Idle: Art & UI Handbook for Gemini

**Version covered:** v2.7.5 (December 2026)
**Purpose:** let Gemini improve the look of the game, its UI and the soldiers on the field, with its image generation, **without breaking anything in the code.**

Read this whole file before drawing anything. Each section ends with a **"What you can safely improve"** list and a **"Never change"** list.

---

## 0. The ground rules (read first)

1. **The game is a single HTML file** (about 1.1 MB). It has no server, no asset folder and no build step. Every picture lives *inside* the file as a `data:image/webp;base64,...` string or as inline SVG.
   - External image URLs **do not load**: the page runs under a strict content security policy.
   - Fonts come only from Google Fonts.
2. **Deliver art as image files, not as code.** Claude (the coding side) converts them to WebP, embeds them and wires them in. Gemini's job is the pictures plus a short note for each one: what it is, its size and its anchor point.
3. **Keep every size, aspect ratio, facing direction and anchor point exactly as specified below.** The code positions, rotates and flips sprites using these numbers. If they are off by a few pixels, soldiers float, guns detach from hands, or muzzle flashes appear in the air.
4. **Transparent backgrounds.** If transparency is hard, use a **solid flat pure magenta (#FF00FF)** background with no shadow on it. Claude keys magenta out cleanly (this is how all current portraits were made).
5. **No copyrighted material**: no logos, brand marks, real insignia or text in images. In particular, nothing from Valve / Half-Life or GSC / S.T.A.L.K.E.R. assets (names, audio or art).
6. **Small file size matters.** Every picture is embedded in the file. Aim for each finished sprite at **≤ 30 KB** as WebP, and each UI texture at **≤ 60 KB**.

---

## 1. Screen layout and coordinates

The game draws on one fixed **400 × 720 logical-pixel** stage, letterboxed and scaled to the window by a CSS variable `--u` (1 logical px = `--u` real px). Everything below is in logical pixels.

| Band | y from | y to | What is there |
|---|---|---|---|
| Header (sky) | 0 | 110 | Painted theme sky and scenery (cacti, towers, trees). The HUD floats over it. |
| Top wall | 110 | 142 | Brick or sandbag wall strip. |
| **Field** | 142 | 600 | The road, the bunker on the left, soldiers on a 16 × 18 grid of 25 px cells (grid starts at y 146). |
| Bottom wall | 600 | 632 | Sandbags and decoration. |
| Bottom deck (UI) | 632 | 720 | HTML panel: base HP strip + 4 nav buttons. |

Seven **themes** change the field art every 10 waves: `jungle`, `desert`, `snow`, `night`, `city`, `grave`, `swamp`. `night` and `grave` get an extra darkness and lights pass on top.

The **field** is a `<canvas id="cv">`. The **UI** is ordinary HTML and CSS on top of it.

---

## 2. The UI: how it is built

### 2.1 Design language: "late-90s PC shooter console"
- Gunmetal panels with square edges and thin gray-green rules.
- Amber text, bright amber for values and focus, glowing white uppercase headings.
- Faint CRT scanlines over everything (strength set by the player).
- One dark look on purpose: it is a game screen, with no light mode.
- Motion: only `transform` and `opacity` animate, with a strong ease-out, under 300 ms.

### 2.2 Colour and font tokens (CSS variables on `:root`)
| Token | Value | Used for |
|---|---|---|
| `--amber` | `#d4a13d` | default text, borders of active controls |
| `--amber-hi` | `#fff4a3` | numbers, focus, highlights |
| `--alert` | `#c94a3a` | danger, boss, low HP |
| `--won-bg` | `#121418` | panel ground |
| `--won-line` | `#32373f` | thin rules |
| `--won-mute` | `#5c6356` | inactive borders |
| `--won-off` | `#4a473e` | disabled text |
| `--won-text` / `--won-text2` | `#cfc6a4` / `#9a9479` | body text / secondary text |
| `--hud-bg` | `rgba(8,9,12,.8)` | HUD pill backgrounds |
| `--won-title` | Arial Black / Archivo Black | big uppercase headings |
| `--won-font` | Trebuchet MS / Fira Sans | body |
| `--won-mono` | ui-monospace / Courier New | numbers, labels |
| `--crt` | 0..1 | scanline strength (player setting) |
| `--pa` | 0..1 | panel opacity (player setting) |

### 2.3 Components (class names the code depends on)
- **Top HUD** `#hud`:
  - `.round` square buttons: pause `#setBtn` and RUSH `#rushBtn`.
  - `.wave` pill `#wavePill`, with a progress `.fill`, a 50% `.rmark` notch, `.wave.boss` and `.wave.em` (emission) states.
  - `.mode` button `#modeBtn` (NEXT/HOLD).
  - `.coins` counter.
- **Second HUD row** `#hud2`: `.chip` items (rate, medals, GUN with an XP bar, ORDERS, speed). The `.dot` class adds a small notification dot.
- **Field buttons** `.strike` (58 × 58 squares over the field): AIR STRIKE, RALLY, BUILD, TRAIN, BASE.
  - Each has a `.ring` cooldown fill that rises from the bottom.
  - States: `.ready`, `.aiming`, `.active`.
- **Bottom deck** `#bar`: base HP strip plus `#nav` with 4 `.nav` buttons (SQUAD, COMMAND, ARMORY, LEVEL UP).
- **Bottom sheet** `#sheet`: slide-up panel for squad, command and soldier details.
  - `.row` list items: icon `img` 40 × 40, title `b`, subtitle `small`, and a `.buy` button on the right.
  - `.stats` grid of `dt/dd` number boxes.
- **Full-screen pages** `.won.won-page`: Armory, Arsenal (gun), Base, Training, Range drill, plus the main menu and its sub-pages.
  - `.won-group` framed boxes with an `h3` legend.
  - **Armory cards:** `.ucard` / `.uc-face` / `.uc-art` (4:3 picture) / `.uc-eff`, with rarity colours via `--fr` and `--glow`.
- **Banner** `#banner`: big centred title just under the HUD. **Tips** `.tip`: bubbles with an arrow.
- **Buttons:**
  - `.buy` has a small uppercase label plus a big value. The value usually shows a crown coin icon, a medal, or a plate/bolt icon.
  - States: `.poor` (can't afford) and `:disabled`.
- **Icons:** inline SVG strings in the code, 24 × 24 viewBox, mostly `fill="currentColor"` so they take the amber colour. The full set:
  - Header and HUD: CROWN, PAUSE, LOCK, STAR, SKULL, GEAR, SOUND.
  - Field buttons: JET, HORN, BUILD, TARGET.
  - Base and command: WIRE, ANVIL, SCRAP, PLATE, BOLT, WRENCH.
  - Wave controls: ADV, RUSH, HOLD.
  - Plus portrait art and card art generated in code.

### 2.4 How the UI updates (so nothing breaks)
- The HTML skeleton is static. JavaScript fills text, numbers and pictures into elements **by id**.
- The list of ids the code uses:
  - **HUD:** `hud, setBtn, wavePill, waveFill, rushMark, waveNum, zoneLbl, waveCnt, rushBtn, modeBtn, coinNum, hud2, rateChip, medalNum, gunBtn, gunLbl, gunXp, ordBtn, ordN, speedBtn`.
  - **Field buttons:** `strikeBtn, rallyBtn, buildBtn, yardBtn, trainBtn`.
  - **Build bar and planning:** `buildBar, bbRow, planBar`.
  - **Overlays:** `tip, banner, sheet, shBody`.
  - **Bottom deck:** `bar, baseHpFill, nav, navSquad, navCmd, navArm, navLvl`.
  - **Pages:** `armory, arsenal, yard, training, drill, menu`.
  - **Dialogs:** `pgCfg, pgRec, pgMan, wonDlg, modal`.
- A refresh loop runs about 5 times a second and only touches what changed.
- Panels such as the Base page are rebuilt from JavaScript when opened. Their structure comes from code, and their look comes from CSS.

### 2.5 What Gemini can safely improve in the UI
Deliver these as **images plus a short CSS suggestion**. Claude wires them in.

1. **Panel textures:** a subtle worn-metal or canvas texture for `.won-group`, `.row`, `.nav` and `.strike` backgrounds.
   - Deliver tileable 256 × 256 PNG/WebP, dark (average luminance under 12%), low contrast, so amber text stays readable.
2. **Frame art:** a 9-slice frame (corners plus edges) for the big page panels and the Armory cards: riveted steel, taped edges, stencil scratches.
   - Deliver one PNG with a transparent centre and state the slice insets in px.
3. **Icon set upgrade:** painted or stencilled versions of the icons listed in 2.3.
   - **Rule:** they must still read at **16–24 px**. Deliver 96 × 96 transparent PNGs with a solid silhouette.
   - If they should stay amber-tinted, make them **single-colour white on transparent**; the code then tints them with CSS masks.
4. **Nav button icons** (SQUAD, COMMAND, ARMORY): 64 × 64 transparent, single silhouette.
5. **Main menu backdrop:** one painted scene, 800 × 1440 (9:16), dark, with empty space in the left two-thirds for the menu text.
6. **Theme header art:** one per theme, 800 × 220 (it covers the 0–110 sky band at 2×).
   - Keep the **bottom 20 px plain**, where it meets the wall, and the **top 75 px calm**, where the HUD sits.
7. **Banner background:** a horizontal torn-tape or stencil strip, 800 × 120, transparent ends.
8. **Base page building art:** currently 20 Gemini paintings (4 buildings, from ruin to stage IV), 480 × 320 each. These can be refined in the same style.

### 2.6 Never change (UI)
- Element ids, class names, the 400 × 720 stage and the `--u` scaling.
- Readability: text must stay at least 4.5:1 contrast on its background.
- Button sizes: tap targets are at least 34 logical px.
- The amber-on-gunmetal identity. Improve the texture and polish, not the palette.

---

## 3. The field: how it is drawn

### 3.1 Render pipeline (once per frame, in this order)
1. **Static layer:** the theme's ground, road, wall, header scenery and obstacles, pre-painted once into an off-screen canvas `staticCv`.
2. **Decals and corpses:** blood stains, and dead zombies tipping over and fading out.
3. **Wire, grid** (only while building), **sandbag bases** under each soldier, the **veteran ring** on the sandbags, the **selection** ring, and **brass casings**.
4. **Units, sorted by y** (painter's order): zombies and soldiers together, so lower units draw on top.
5. The sidecar **bike** on patrol, zombie HP bars, soldier **level badges** (with chevrons and a veteran star).
6. Shots and tracers, effects (smoke, sparks, rings, glints, medic crosses), floating text and **speech bubbles**.
7. Weather, night darkness, lights, the **emission** red tint and lightning.
8. The player's gun on the bunker, rooftop **lookouts**, the air strike, and the bunker HP bar.
- A **camera** can zoom in on one soldier (the "close-up" when you inspect a soldier). Small screen shake and recoil kicks are applied to the whole scene.

### 3.2 Sprites: from SVG to canvas
Every character and weapon is written in code as an **SVG string** and then baked into a canvas:
```
addSprite(name, svgString, viewBoxW, viewBoxH, scale, anchorX, anchorY)
→ SPR[name] = { cv: <canvas>, hurt: <red-tinted copy>, w, h, ax, ay }
```
- The SVG is rasterised at `RES` = 2–5× (it follows the screen density), so it stays sharp.
- `w = viewBoxW × scale` and `h = viewBoxH × scale` are the **logical size on the field**.
- `(ax, ay) = (anchorX × scale, anchorY × scale)` is the **pivot**: the point that sits exactly on the unit's position.
- **Gritty style pass:** when "Soldier style: Gritty" is on, every soldier and weapon canvas is post-processed once:
  - 24% desaturation and a warm tint
  - a dark 1-px outline
  - blotchy grime noise
  - mud fading in on the lower legs
- **Chibi style** keeps the clean drawings.

### 3.3 The sprite table (what exists and its numbers)
| Sprite | Who | viewBox | Scale | Anchor (viewBox units) | Size on field |
|---|---|---|---|---|---|
| `rifleman` | Rifleman, player, lookouts | 64 × 64 | 0.42 | (32, 40) | ≈ 27 × 27 |
| `gunner` | Gunner | 64 × 64 | 0.45 | (32, 40) | ≈ 29 × 29 |
| `medic` | Medic (Bertha) | 64 × 64 | 0.42 | (32, 40) | ≈ 27 × 27 |
| `sniper` | Sniper | 64 × 64 | 0.42 | (32, 40) | ≈ 27 × 27 |
| `grenadier` | Grenadier | 64 × 64 | 0.42 | (32, 40) | ≈ 27 × 27 |
| `flamer` | Flamethrower | 64 × 64 | 0.44 | (32, 40) | ≈ 28 × 28 |
| `cryo` | Cryo Trooper | 64 × 64 | 0.42 | (32, 40) | ≈ 27 × 27 |
| `rifle` | Rifleman's gun | 48 × 16 | 0.41 | (11, 8) | ≈ 20 × 7 |
| `pistol` | Medic's / player's pistol | 30 × 14 | 0.41 | (10, 7) | ≈ 12 × 6 |
| `srifle` | Sniper rifle / player Marksman | 64 × 16 | 0.41 | (13, 8) | ≈ 26 × 7 |
| `lmg` | Gunner's / player's MG | 56 × 20 | 0.43 | (11, 9) | ≈ 24 × 9 |
| `launcher` | Grenade launcher | 48 × 18 | 0.41 | (11, 9) | ≈ 20 × 7 |
| `flamegun` | Flame gun | 44 × 16 | 0.41 | (9, 8) | ≈ 18 × 7 |
| `cryogun` | Cryo gun | 48 × 16 | 0.41 | (11, 8) | ≈ 20 × 7 |
| `shotgun` | Player's shotgun | 52 × 16 | 0.41 | (12, 8) | ≈ 21 × 7 |
| `hull` | Tank body (top-down) | 80 × 56 | 0.34 | (40, 28) | ≈ 27 × 19 |
| `turret` | Tank turret (top-down) | 64 × 36 | 0.34 | (21, 18) | ≈ 22 × 12 |
| `tbase` | Sandbag ring under each soldier | 40 × 40 | 0.95 | (20, 20) | ≈ 38 × 38 |

Zombies use the same system: 64 × 64 sprites with anchor (32, 40), and 96 × 96 for bosses.

### 3.4 Drawing conventions inside a 64 × 64 soldier
- The character **faces right**. The code mirrors it for facing left.
- **Feet stand at y ≈ 54–56.** A soft shadow ellipse sits at (32, 56).
- The **anchor (32, 40) is the belt / hip.** It is also where the weapon pivots, nudged 1.6 px forward.
- **Chibi proportions:** a big round head (radius ≈ 12) centred near (32, 20), with a helmet or hat on top; a small torso from y 28 to 50; legs from y 46 to 56.
- **Bean eyes:** two tall rounded rectangles, about 3.2 × 6.5. The face is offset slightly to the right, because the character looks right.
- **The body has NO hands and NO weapon.** The hands are drawn **on the weapon sprite**, as skin-coloured circles at the grip and fore-grip, so they rotate with the gun.
- Dark outlines of about 1.5 px (≈ 0.6 px on the field). The colours are flat with a soft gradient.

### 3.5 Inside a weapon sprite
- The weapon **points right**. The **pivot `(ax, ay)` is the rear grip**, where the soldier's body holds it.
- The **muzzle is the right edge**: the code computes `muzzle x = w − ax` and spawns the flash there. **The barrel tip must touch the right edge of the canvas.**
- The hands are skin circles (#e9b489 with a #8a5a3a outline) sitting on the grip and the fore-grip.
- The weapon's vertical centre line runs through the anchor y.

### 3.6 How a soldier is animated (`drawSoldier`)
The **body** and the **weapon** are two separate pictures. Every frame:

1. **Position:** `translate(x, y)`, plus a breathing bob (`sin(time) × 0.55 px` while relaxed), plus recoil pushback along the aim line.
2. **Bump:** `scale(b)`, a 14% pop when the soldier is placed or levels up.
3. **Vodka sway:** a slight rotation, ±0.09 rad, while a vodka rally is active (Budmo). During a hangover the soldier sits 1 px lower.
4. **Medic only:** a faint green aura circle.
5. **Body:** drawn **mirrored by facing** (`scale(-1, 1)` when facing left). The body **does not rotate**; it only flips.
6. **Weapon:** moved 1.6 px forward, then **rotated to the aim angle**, plus a "lowered" droop when idle (for example 0.85 rad for the medic and 0.25 for the sniper). It is flipped vertically when facing left so it is never upside down, and shifted back on recoil.
7. **Muzzle flash** at the weapon's right edge: a yellow triangle and a white core (icy blue for Cryo). The soldier being inspected gets a big star-shaped flash instead.
8. **Extras:**
   - the flamethrower's blue-orange pilot light
   - a sniper scope glint every ~3 seconds while idle
   - brass casings flicking out sideways (Rifle, Sniper, Medic, some Gunner shots)
   - green "+" crosses floating up from the medic

**Behaviour states** (computed in `updateTower`):
- `aim`: turns toward the target at a per-class speed.
- `lower`: 0 = weapon up, 1 = relaxed.
- `face`: ±1, with a dead zone so it doesn't flicker.
- `state`: `fire` / `track` / `idle`.
- `kick`: recoil 1→0 over about 140 ms.
- `flash`: 90 ms.
- `bump`: 260 ms.
- `ph`: a random phase so soldiers don't breathe in sync.

Idle styles per class: sweep, low, look, scan, turret.

**Tank:** the hull rotates to its heading and the turret rotates to aim (both are top-down). On firing, the turret recoils back and a flash appears at its muzzle.

**Above every soldier:**
- A level badge sits under the feet: a dark box with the level number, gold chevrons (up to 3) and a veteran star.
- The veteran ring colours on the sandbags: bronze at level 50, silver at 75, gold at 100, red Elite at 150.

### 3.7 How Gemini can improve the field soldiers (safely)
**The goal:** more character and grit, the same readability, and *zero* changes to the code's assumptions.

Deliver for each soldier type:
1. **Body sprite:**
   - Transparent PNG at **256 × 256**, which is the 64 × 64 viewBox × 4.
   - Same layout as 3.4: faces right, feet at y ≈ 216–224, belt/hip at (128, 160), **no hands and no weapon**, arms hanging or bent at the shoulders so a gun can sit in front at hip height.
   - Silhouette readable at 27 px: a big head, a **strong dark outline (6–8 px at 256)**, at most 4–5 main colour areas, and each class's signature item large and clear: red bandana, white red-cross helmet with Bertha's braid, ghillie hood, orange hazmat, white cryo helmet, red beret.
2. **Weapon sprite** at **4× its viewBox** (for example rifle 192 × 64, LMG 224 × 80):
   - Points right, with the barrel tip touching the right edge.
   - Hands (skin circles) on the grip and fore-grip.
   - **Say the anchor pixel**: where the rear grip / hand sits.
3. **Optional extra frames:** a "firing" body frame and a "hurt" frame.
   - The code can use these later; today it uses one body frame plus transforms.
   - Keep the exact same canvas size and anchor across frames.
4. **Tank:** hull 320 × 224 and turret 256 × 144, **top-down view**. The hull points right; the turret pivot is (84, 72) and its barrel touches the right edge.
5. **Sandbag ring** `tbase`: 160 × 160, top-down ring of sandbags, transparent centre area.

**Style target:** *gritty caricature*. Big heads, weathered faces, worn and grimy gear, warm dusk light, the same character designs as the painted portraits, but simplified for a 27 px sprite.

**Prompt template** that worked well for the portraits (adapt it for sprites):
> "Game sprite for a zombie tower-defense game. One soldier, full body, side view facing RIGHT, chibi-caricature proportions (head about as big as the torso), gritty weathered painted style, thick dark outline, flat readable colours, NO weapon and NO hands (arms bent at the sides), standing, feet at the bottom. Solid flat pure magenta (#FF00FF) background, no shadow, no text. Character: ⟨signature details⟩."

Generate several characters in one **2 × 2 grid of square panels with thin dark gutters**. Claude cuts the grid, keys out the magenta, trims and scales the sprites.

### 3.8 Never change (field)
- **Facing:** sprites face right.
- **Anchors and sizes:** the viewBox sizes and anchors in table 3.3.
- **Body and weapon stay separate.** The body never contains the gun or hands.
- **Muzzle:** the barrel tip touches the right edge of the weapon sprite.
- **Tank:** top-down; the body is drawn from the side.
- **No baked effects:** no shadows, flashes or glows baked into sprites (the code draws those), and no background colour.

---

## 4. Painted art already in the game (made with Gemini)
| Set | Size | Where it shows |
|---|---|---|
| Base buildings: Workshop, Watchtower, Shelter, Sidecar bike, ruin to stage IV | 480 × 320 WebP | Base page; motor pool icon |
| Soldier portraits, **gritty** (8 + Bertha's card pose) | 256 × 256 WebP, transparent | Armory cards, Squad list, soldier panel, BUILD bar, command icons |
| Soldier portraits, **chibi** (8) | 256 × 256 WebP, transparent | The same places, when "Soldier style: Chibi" is chosen |

**Size in the base.** A soldier there stands 22 logical px tall, so one metre is about 12.6 px. A building is scaled by what is painted in it: garage door 2.8 m, bunker door just over a man, railings chest high, and the sidecar bike as long as the one that drives on the road. The sizes are in `YARD_POS` in `src/game.html`.

**A new stage of an existing building:** give the generator the last stage on a magenta canvas and ask it to *edit* that picture, one building per request. Position, angle and scale then stay the same and the new picture can be laid over the old one. `art/stage4/BRIEF.md` has the prompts that worked on the first try, `art/stage4/check.py` measures the result, `tools/paintings/stage4_cut.py` cuts it out and lines it up.

**The pipeline that works:**
1. Ask for a 2 × 2 grid with a magenta background.
2. Cut the panels.
3. Key out magenta: distance from the sampled background colour, plus a "magenta-ness" test so dark outlines survive, plus despill of the pink fringe.
4. Trim to the content and pad to a square.
5. Resize, export WebP and embed.

**Characters (keep consistent):**
| Character | Look |
|---|---|
| Rifleman | Camo helmet, backpack, rifle |
| Gunner | Bearded, red bandana, dark vest, brass ammo belt, bipod MG |
| Medic (Bertha) | A big, heavy-set powerhouse of a woman: thick braid, scuffed white red-cross helmet, white first-aid backpack, pistol plus bandage or giant syringe; grins or scowls |
| Grenadier | Dark red beret with gold badge, cheek scar, green grenade strap, stubby launcher |
| Sniper | Leafy ghillie hood, scoped rifle |
| Flamethrower | Scorched orange hazmat suit, round amber gas-mask goggles, two red tanks |
| Cryo Trooper | White helmet, ice-blue goggles, frost-crusted suit, pale blue tank, ice gun |
| Tank | Battered olive camo, round headlights |

---

## 5. Checklist for every delivery
- [ ] Transparent PNG, or a flat #FF00FF background with no shadow.
- [ ] Exact pixel size from the tables above, at 4× the viewBox.
- [ ] Faces right. For weapons, the barrel touches the right edge.
- [ ] Anchor pixel stated (body: belt at (128, 160) for 256 × 256; weapon: rear grip).
- [ ] Body sprites have no hands and no weapon.
- [ ] Reads clearly at 27 px tall (squint test: can you tell the class?).
- [ ] No text, logos or real insignia, and nothing from Valve or GSC games.
- [ ] One short note per file: name, what it is, size, anchor.

Claude will:
- embed the art as WebP,
- swap `addSprite(svg…)` for an image-based loader with the same scale and anchor numbers,
- keep the SVG versions as a fallback, and keep the "Soldier style" switch working,
- run the headless tests,
- publish to the same artifact link.
