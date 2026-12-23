# Stage IV buildings: picture brief

> **Done.** All four were made with Gemini (Nano Banana 3) on 23 December 2026 and are in the game since version 5.0. The brief stays here as a recipe for the next set.

For **Google Antigravity** (or Gemini, by hand). Written by Claude, who builds the pictures into the game afterwards.

## The job
Make **4 pictures**, one for each building of the base in *Zombie Defense Idle*. Each one shows a building the player already knows (stage III), one last step further.

| # | Attach this picture | Save the result as | Stage IV is called | What it will do in the game |
|---|---|---|---|---|
| 1 | `ref/workshop_ref.png` | `raw/workshop_4.png` | **Foundry** | The forge makes two pieces at once |
| 2 | `ref/tower_ref.png` | `raw/tower_4.png` | **Steel tower** | A heavy rifle picks off the toughest zombie on the road |
| 3 | `ref/shelter_ref.png` | `raw/shelter_4.png` | **Settlement** | The base keeps working for 24 hours while you are away, not 12 |
| 4 | `ref/bike_ref.png` | `raw/bike_4.png` | **War machine** | Patrols hit much harder and ram zombies back |

## How to work
1. Do them **one at a time**: one picture per request, never a grid or a sheet.
2. **Edit** the attached reference picture. Do not paint a new building from scratch. The same camera, position and scale are the whole point: the game swaps stage III for stage IV on the same spot.
3. Paste the prompt below as it is.
4. Save the full-size PNG in `raw/` under the name from the table. Do not crop, cut out, resize or compress it.
5. Run `python3 check.py` (needs `pip install pillow numpy`). It measures every picture in `raw/` and writes `raw/preview.png`, all of them on the game's ground colour. Open the preview and look at it.
6. If a picture fails, ask for a correction in the same chat ("Same picture, but ...") instead of starting over. Stop after three tries and keep the best one.

**Only write inside `art/stage4/raw/`.** Do not touch `src/`, `index.html`, `build.py` or any other file: the game code belongs to Claude.

## Rules for all four (already part of each prompt)
- **Background:** one flat colour, pure magenta `#FF00FF`, everywhere the building is not. That includes gaps you can look through, like between the tower's legs.
- **No shadow on the ground, no smoke, no sparks, no light haze outside the building.** The game draws those itself, moving. Painted ones cannot be cut out cleanly. This went wrong with some stage III pictures.
- Lit windows, lamps, hot metal and fire are fine **inside** the building's outline.
- **Nothing magenta, pink or purple** in the building.
- **No text, letters, numbers, flags or emblems.**
- **No new people.**
- Every added thing touches the building or stands right against it. No loose bits floating beside it.
- It should be recognisable when only **3 cm wide on a phone**: a few big, clear additions rather than many small ones.

---

## Prompt 1: Foundry
Attach `ref/workshop_ref.png`. Save as `raw/workshop_4.png`.

> Edit the attached picture. It is a building from a mobile game: a small workshop garage in a post-apocalyptic military base. Upgrade it into a FOUNDRY, the final and proudest stage of the same building.
>
> KEEP exactly: the camera angle, the position and size of the building on the canvas, the cinder-block walls, the lit window on the left wall, the corrugated roof shape, the anvil on its tree stump, and the painting style (gritty hand-painted game art, thick dark outlines, muted weathered colours, warm lamp light against cold grey steel).
>
> ADD:
> 1. Replace the thin stove pipe on the right of the roof with a tall, thick smokestack of dark red brick with two black iron bands, about three times as tall as the old pipe. It stands on the same spot of the roof. No smoke coming out.
> 2. The roller door is now fully open. Inside glows a melting furnace: a big round steel crucible full of bright orange molten metal, lighting the walls inside.
> 3. Above the door a heavy steel beam sticks out towards the viewer with a chain hoist and a large iron hook hanging from it.
> 4. Dark riveted steel plates reinforce the front corner of the building and the frame of the door.
> 5. The pile of flat steel sheets at the front left becomes a neat stack of chunky steel ingots, the top one still glowing dull orange.
>
> The building must not become wider than it is now; it may only grow upwards. Do not add text, letters, numbers, flags, emblems or people. No smoke, no sparks, no shadow on the ground and no glow outside the building. The background is one perfectly flat pure magenta (#FF00FF), also in every gap. No pink, purple or magenta in the building. Landscape format 3:2.

## Prompt 2: Steel tower
Attach `ref/tower_ref.png`. Save as `raw/tower_4.png`.

> Edit the attached picture. It is a building from a mobile game: a timber watchtower inside a ring of sandbags in a post-apocalyptic military base. Upgrade it into an armoured STEEL TOWER, the final and proudest stage of the same tower.
>
> KEEP exactly: the camera angle, the position and size of the tower on the canvas, the ring of sandbags with its opening on the right, the ladder, the pointed corrugated roof, the open space between railing and roof, and the painting style (gritty hand-painted game art, thick dark outlines, muted weathered colours).
>
> ADD:
> 1. The four legs are now riveted steel girders, grey-green and rusty at the joints, with steel cross-braces instead of the broken timber ones.
> 2. The wooden railing of the platform is covered with overlapping plates of scrap armour: riveted dark steel, one plate olive green, one rusty.
> 3. A long, heavy anti-tank rifle with a big muzzle brake rests on the right-hand railing on a steel mount. It points to the RIGHT, and its barrel sticks out clearly past the platform. Nobody is holding it.
> 4. A torn olive camouflage net hangs from the left edge of the roof.
> 5. A thin whip antenna stands on the left rear corner of the platform.
>
> The very top of the roof must stay completely empty: no lamp, no searchlight, no flag, no antenna there. The platform must stay empty: no people. The space between railing and roof stays open so that you can see through it. The building must not become wider than the sandbag ring. Do not add text, letters, numbers, flags or emblems. No shadow on the ground, no smoke, no glow. The background is one perfectly flat pure magenta (#FF00FF), also between the legs and through the platform. No pink, purple or magenta in the building. Landscape format 3:2.

## Prompt 3: Settlement
Attach `ref/shelter_ref.png`. Save as `raw/shelter_4.png`.

> Edit the attached picture. It is a building from a mobile game: an earth-covered shelter with a blast door in a post-apocalyptic military base, where survivors live. Upgrade it into a small SETTLEMENT, the final and proudest stage of the same shelter. It should look like people have made a home here: safe, warm and a little bit hopeful.
>
> KEEP exactly: the camera angle, the position and size of the shelter on the canvas, the earth mound with grass, the concrete door frame, the sandbags, the burning barrel on the right with the one man sitting beside it on his crate, and the painting style (gritty hand-painted game art, thick dark outlines, muted weathered colours, warm lamp light).
>
> ADD:
> 1. The round-wheel steel door stands half open, and warm yellow light shines from inside.
> 2. On top of the mound, on the left, a rusty round water tank on short steel legs, with a pipe running down into the earth. It replaces the thin mast.
> 3. On top of the mound, on the right, two tilted dark blue solar panels on a simple frame.
> 4. A string of small round warm light bulbs hangs across the front of the concrete door frame, close against it.
> 5. In front of the sandbags on the left, two raised vegetable beds made of old planks, with bright green cabbages and small tomato plants.
>
> The shelter must not become wider than it is now. Do not add more people. Do not add text, letters, numbers, flags or emblems. No washing line. No smoke, no shadow on the ground and no glow outside the shelter. The background is one perfectly flat pure magenta (#FF00FF), also in every gap, for example under the water tank. No pink, purple or magenta in the building. Landscape format 3:2.

## Prompt 4: War machine
Attach `ref/bike_ref.png`. Save as `raw/bike_4.png`.

> Edit the attached picture. It is a vehicle from a mobile game: an old olive-green military motorcycle with a sidecar and a machine gun in a post-apocalyptic military base. Upgrade it into a WAR MACHINE, the final and proudest stage of the same motorcycle.
>
> KEEP exactly: the camera angle, the direction it faces, the position and size of the motorcycle on the canvas, the olive-green paint, the engine, the wheels, the seats, the ammunition box on the ground on the right, and the painting style (gritty hand-painted game art, thick dark outlines, muted weathered colours).
>
> ADD:
> 1. The single machine gun on the sidecar becomes a heavy TWIN machine gun: two thick parallel barrels with cooling holes, behind a larger angled gun shield with a viewing slit.
> 2. The sidecar is armoured with riveted steel plates, scratched and partly rusty, and is one solid closed shape without holes.
> 3. A low V-shaped ram of welded rusty steel, with three short blunt teeth, is mounted in front of the front wheel and the sidecar.
> 4. A belt of brass cartridges runs from an ammunition box on the sidecar up to the guns.
> 5. A steel plate protects the rider's legs, and a rolled canvas and a spare fuel can are strapped to the back.
>
> The headlight has plain glass and is switched OFF: no beam, no glow, no haze around it. The motorcycle may become a little longer at the front because of the ram, but not taller. No riders. Do not add text, letters, numbers, flags, emblems or stars. No exhaust smoke and no shadow on the ground. The background is one perfectly flat pure magenta (#FF00FF), also between the spokes, under the frame and between the gun and the headlight. No pink, purple or magenta in the vehicle. Landscape format 3:2.

---

## Last look before handing over
- [ ] `python3 check.py` says OK for all four.
- [ ] Next to its reference, each picture is clearly the **same building** from the same angle.
- [ ] Shrunk to about 3 cm wide, you can still see what is new: chimney and molten metal, steel legs and long rifle, water tank and solar panels, twin gun and ram.
- [ ] No letters, no emblems, no extra people.

Then commit the files in `raw/` with the message `Stage IV pictures` and push. If pushing does not work, give the four PNG files to Kris; he sends them to Claude in the chat.
