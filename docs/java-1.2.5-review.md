# Java 1.2.5 gameplay review

21 December 2026 · Baseline `8fb006e` · Local single-player, Linux SDL2

## Scope and evidence

The baseline scan indexed functions and call sites across 264 tracked files, including 247 text files and 17 binary assets. The reference scan covered 1,109 classes from the installed Java 1.2.5 client. Manual tracing and executable comparisons focused on the systems below. This is a repository-wide inventory with targeted checks. Untested branches, other platforms and live multiplayer remain open.

All 265 registered Java item stack limits and maximum damage values matched the C lookup functions. One example per registered recipe gave **182 of 182** matching output IDs, counts and metadata. The earlier recipe mismatch totals in [the historical review](release-1.2.5-audit.md) are obsolete. These examples do not enumerate all ingredient substitutions, invalid recipes or special tool repairs. The block inventory covered 124 registered Java blocks.

## Reproduced differences and repairs

| Area | Baseline evidence | Change and regression coverage |
| --- | --- | --- |
| Boat attack | A held click destroyed the boat and the flower behind it. The next mining tick cast a fresh ray. | A destructive vehicle hit consumes the press through release. The click test holds for five ticks and then breaks the flower with a new press. This input safeguard is a PexCraft choice. |
| Furnace | A dark center with illuminated neighbors produced dark vertices on the special cube. | Both states use ordinary world face lighting and metadata facing. Mesh tests check light and texture coordinates, then compare preview and final pixels. |
| Title | The renderer always drew the swapped slices. | The ordinary logo uses the intact first 155 pixels. Java's menu threshold is 0.0001. The GL test compares both branches with the atlas. |
| Pressure plates | A powered chunk without a matching timer remained powered after loading. | Preserve saved deadlines and schedule a missing check at 20 ticks. Java class `ul` tests occupancy again while pressed. Reload tests cover an orphaned stone plate and a wooden plate with seven ticks left. Recovery of missing timers is a compatibility repair. |
| Gravity | Saving airborne sand alongside primed TNT restored only TNT. | Optional GRV1 records preserve age, motion and queued sand or gravel checks. Unloaded columns keep their deadlines. |
| Dimensions | A terrain-only reset exposed the same 11 diamonds and boat in another dimension. | Transfer now saves local records separately on departure and loads them on return. A temporary world alternates same-position inventories, timers and vehicles while retaining maps, bed and potion state. Legacy pooled contents stay with the active dimension. Their original ownership cannot be inferred. |
| End entry | The old platform was centered at (8,64,8) and arrival targeted the origin. Seven of eight sampled seeds had air there at Y=64. | An isolated Java replay of the client positioning calls and teleporter `ox` produced eye position (100,53.62,0), yaw 90°, floor Y=51. Test the 5×5 floor across Z=0, three clear layers, and an untouched block outside. Existing old platforms are left alone. |
| Maps | Two crafts 500 blocks apart in different dimensions both returned map 0. | Allocate on pickup, retain the creation dimension, avoid cross-dimension terrain updates and markers, and use the Nether ceiling pattern from `ra`. |
| Dispensers | An arrow emerged as dropped item 262. | Added arrows, eggs, snowballs, splash potions, XP bottles and spawn eggs following `alj`. Tests exercise the five projectile types. Fire charges retain their existing path. |
| Growth | The random tick loop handled leaves, fire and lava without agricultural updates. | Added hydration, drying, wheat, stems and fruit, reeds, cactus, Nether wart, grass and mycelium. Tests cover water at the diagonal limit, planted dry soil, crowding, wheat maturity and cactus height. |

### Sugar cane and cactus follow-up

An isolated Java 1.2.5 world ran the original plant methods (`ago`, `aer`) and neighbor dispatch (`xd`) with scheduled sand physics disabled. Both tips reached age 15 after 15 eligible random ticks. On tick 16 the cane grew and the cactus beside a cobweb lost its new tip. Removing the water left the cane standing until a direct neighbor changed, then both segments broke. PexCraft now checks all six adjacent cells on block changes, fluid changes and plant age updates, including the age reset after growth.

Regression tests cover the three-block natural limit, blocked growth, harvesting the middle segment and receiving both drops, delayed support loss, cactus farming, player contact from above and beside, and destruction of dropped items. Rendering checks cover untinted cane sheets and full cactus tiles with inset sides. These tests exercise selected block ticks. Actual time to grow depends on random selection and the active simulation radius.

The earlier boat work compared a controlled Java lake trace through 200 powered ticks, 16 turning ticks, four coasting ticks and 14 reverse ticks. Existing tests also exercise player and mob pushes, currents, collisions, wake particles, Fancraft rider camera rotation and hull depth. Remaining comparisons include crowded collisions, live camera interpolation, random splash sequences and third-person obstruction near partial blocks.

## December 25 follow-up

The Linux SDL2 regression suite now checks the following local single-player behavior.

- **World data.** A truncated map previously loaded successfully with the map, bed and pending gravity checks missing. Required potion and map records now fail closed. Version 39 adds an environment record and completion marker. Keep a backup before moving worlds to older clients, which cannot read version 39. The suite reads a version 38 fixture and tests partial raw chunk data, saved fire and fluid deadlines, dimension switches and a piston saved halfway through its movement. This does not provide an atomic transaction across all world files.
- **Plants.** Isolated Java 1.2.5 generators supplied block and metadata checksums for 32 seeds each of oak, spruce, birch, jungle, large jungle and both giant mushrooms. All 224 layouts matched on the tested flat plots. Tests also cover obstruction and farmland fall thresholds. The fixture calls growth directly and does not measure elapsed time in a streamed world.
- **Weather.** Rain and thunder follow separate timers and fade strengths. TeaVM 1.5.2 and WASM 1.8 static references corroborate the timer constants and Eye steering constants. They were not runtime comparisons. Lightning effects and a synchronized random sequence across whole worlds remain unverified.
- **Structures.** Java dungeon rolls matched the final 27 slots over 256 seeds. A generated chest at (0,23,5) in seed 24 was opened and reopened. Dungeon loot is replayed on first use, which can add latency. New spawners carry their type in local metadata. Legacy spawners retain the context fallback. Generation now consumes slot draws, so regenerating previously unsaved terrain can change decoration. Library, mineshaft and smith loot use PexCraft's existing tables and are not verified against Java.
- **End travel.** All three stronghold candidate centers matched Java for seeds 0 through 7. A controlled Eye flight from (0,80,0) toward (48,70,64) matched within 0.00003 blocks per axis at ticks 20, 40, 60 and 80. The last inserted eye sets the portal search direction. The stronghold planner matched Java's ordered piece types, directions, depths and six bounds for 5,040 pieces in 32 controlled starts (seed i, chunk i−7, 2i−30). Tests check inward-facing frames and a silverfish spawner in all four orientations. The planner also supplies the portal room lookup. Previously generated terrain is unchanged. Decoration uses per-piece randomness. Liquid rejection, persisted structure starts, individual room details and loot can still differ.

## Inventory, lighting and travel checks

- **Inventory.** All 265 registered stack limits matched the local Java table. The new `--inventory` fixture exercises two profiles, an empty survival start, the debug kit, Shift-click routing, repeated crafting, furnace output, pumpkin equipment and workbench hit areas. Shift-click uses local containers. Multiplayer still uses its own protocol handlers.
- **Achievements.** All 27 Java entries matched by parent, map position, icon and special flag. PexCraft retains its extra Cruelty entry. Pending changes stay with the original profile during a username switch. Inventory opening, melee damage and leaving the End now use their respective gameplay events. This is local profile persistence. No Java profile files are imported.
- **Lighting and sight.** The opacity, emission and neighbor flags matched for IDs 0 through 124 with normal water. Tests cover partial-block skylight, block light entering air-only sections, colored item lighting, portal and flame light channels, and sight over a slab. Gamma no longer influences AI brightness. The camera and local picking rays share the sneak offset. The sprint binding is a PexCraft extension alongside double-tapping forward.
- **Nether travel.** A Java teleporter probe exercised all four starting orientations on a platform, a narrow strip, lava and two unsupported target heights. The floor at Y=50 produced openings at Y=51. Unsupported targets at Y=40 and Y=125 produced openings at Y=70 and Y=118. The fallback used 18 obsidian blocks including the two exit ledges. Existing portals remain in place. Rotation is randomized locally, so the checks control the initial orientation.

## Additional single-player checks

- **Containers and brewing.** Closing a local container drops the cursor stack and any temporary crafting inputs. The stand has three bottle slots, one ingredient slot and a 400-tick timer. Ingredient transformation hashes match Java across 11 ingredients and 32,768 damage values each. Tests cover cancellation, transfer rules, saving an active batch and taking a brewed potion. The interface uses a custom progress bar. Older PexCraft versions may reject a save containing the optional BRW1 section while brewing is in progress.
- **Travel and collisions.** Rideable minecarts support mounting, rider drag and distance statistics. On A Rail measures displacement from the starting block in three dimensions. Local tests cover mounting by interaction, impulses, powered motion and achievement prerequisites. Living collisions use horizontally expanded bounds and impulses based on the larger horizontal separation.
- **View and light.** The camera interpolates the sneak drop between ticks. Selection outlines follow that transition. Gameplay and mob sight use the tick position. CPU lightmap sampling interpolates fractional channels for particles. Vehicles sample light at body height and render at full brightness when burning.
- **Redstone ore.** Mining, using or stepping on ore activates it. Tests count exposed dust particles and force a random tick to return glowing ore to normal.

## Remaining work in priority order

1. **World data and generation.** Exercise actual portal round trips with streamed chunks, interrupted saves, full entity pools and worlds moved between platforms. Back up the entire world directory, including `entities.<dimension>.dat`. Check queue saturation, interrupted multi-file saves and first-use loot after streaming across chunk borders. Compare populated stronghold interiors and mineshaft layouts by seed.
2. **Progression.** Check mixed potion batches, full inventories, enchanting costs and multiplayer container transactions. Complete fishing, sign text, painting placement and dragon egg interactions. Check growth under partial cover, storms, lightning and snow accumulation.
3. **Vehicles and combat.** Check passenger behavior on longer rail routes and implement storage and furnace cart inventory and fuel handling. Compare general mob pushing, sight rays and dragon part positions against moving Java entities.
4. **Presentation and platforms.** Compare End portal rendering, map colors and markers, particle timing and camera clipping. The asset installer checks file size without validating contents. Desktop protocol 47 and MCPE 81 are separate network targets. Neither demonstrates Java 1.2.5 network compatibility.

## Repeating the checks

Set `PEX_TEST_ASSETS` to an installed asset directory and run the following with an OpenGL display. The gameplay and save fixtures create temporary directories.

```sh
make -j4 -f Makefile.linux_sdl2 TARGET=build/pexcraft-game all test-gameplay test-translucency test-save-seed
```

The Java registry exports, disassembly and isolated probes were local investigation aids. No client jar or extracted assets are included.
