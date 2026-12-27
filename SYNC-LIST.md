# PexCraft sync list · Java Edition 1.2.5

Reviewed 27 December 2026. Earlier measurements use PexCraft `d5eb554` and the installed Java 1.2.5 client. Terrain version 2 comparisons identify Fancraft as their reference. The PexCraft comparisons cover local single-player on Linux SDL2.

A checked row means **the named values matched exactly for the stated inputs** in a recorded comparison. Some large comparisons use checksums of the listed data. A row covers only those fields and cases. For example, matching every door in two villages says nothing about the contents of their chests.

## Items, crafting and progression

| Match | Compared data | Scope |
| --- | --- | --- |
| [x] Item limits | Maximum stack size and maximum damage | All 265 registered items, including block items |
| [x] Item icons | Raw atlas index | 155 of 156 non-block samples, including dye variants. Potion 373 uses a layered renderer and is excluded |
| [x] Flat block icons | Item tile index | All 20 sampled Creative flat block stacks |
| [x] Creative inventory | Position, ID and metadata | First 298 stacks in the reference order. PexCraft appends six extras |
| [x] Crafting | Output ID, count, metadata or no result | 182 recipes, 48,754 trials across 42,498 distinct grids. Includes 35,206 no-result trials |
| [x] Smelting | Output item and subtype | 15 conversions |
| [x] Furnace fuel | Burn duration in ticks | 23 fuel IDs |
| [x] Armor | Protection points | All 20 pieces across five materials |
| [x] Swords and axes | Base attack damage before modifiers | All five tiers of each at metadata zero |
| [x] Food | Hunger, saturation modifier and permission to eat when full | 16 foods |
| [x] Experience | XP required to fill the level bar | Java method `yw.aE()` formula |
| [x] Brewing | Resulting potion damage value, checked by digest | 11 ingredients × 32,768 input values, 360,448 transformations |
| [x] Achievements | Parent, map position, icon and special flag | All 27 Java entries. PexCraft's extra Cruelty entry is excluded |

Evidence — [survival comparisons](docs/survival-checks.md), [item registry](docs/item-registry.csv), [icon comparison](docs/selection-and-items.md), [combat and food audit](docs/gameplay-audit-26dbd07.md), [inventory and brewing review](docs/java-1.2.5-review.md).

## Terrain, structures and plants

The two Overworld samples use new Default worlds with seeds `123456` and `42`. Each covers chunks −4 through 4 on both axes, Y 0–127, for 162 chunks total. Legacy saves retain their earlier generator.

| Match | Compared data | Scope |
| --- | --- | --- |
| [x] Nether fortress starts and branches | 49 regions, 14 starts and 1,681 ordered piece bounds and orientations against Fancraft | Seed 42, region X and Z from −3 to 3 |
| [x] Nether fortress rooms | 150,260 sampled cells across 158 isolated pieces, including stair metadata and a support layer | Seed 42, start chunk (9, 4), all 14 piece types before immediate lava updates |
| [x] Biomes | Biome IDs | Both Overworld samples |
| [x] Structure loot tables | Fancraft library, mine, smith, stronghold corridor and crossing rolls | 256 starting random seeds per table, all 27 slots including item counts and damage |
| [x] World spawn X/Z | Fancraft reference seeds 42, 123456 and 1523398331 | (−256, −124), (243, 41), (−98, 189) before player safety checks |
| [x] Mineshaft layouts | All 350 ordered piece bounds in three Fancraft layouts | Seed 42 at (9, 5) and two forced starts at (−22, 31) and (14, −8) |
| [x] Raw terrain | Block arrays after base generation, surface replacement, caves and ravines | Both samples, before decoration |
| [x] Ore placement | Gold, iron, coal, lapis, diamond and redstone ore IDs at each coordinate | Both samples after population, with other IDs masked out |
| [x] Twin villages | All 18 lower door coordinates including Y, both well columns and a lava block at (−540, 61, 260) | Seed `1523398331`, structures enabled. Wells at X/Z (−652, 212) and (−508, 228) |
| [x] Stronghold locations | All three candidate centers per seed | Seeds 0–7, 24 centers |
| [x] Stronghold layout | Ordered piece types, orientations, depths and all six bounding coordinates | 5,040 pieces across 32 starts, including vertical shifts |
| [x] Dungeon loot | Final contents of all 27 slots after eight rolls with replacement | 256 seeds |
| [x] Tree growth | Generated block IDs and metadata on flat plots | Oak, spruce, birch, jungle and large jungle, 32 seeds each |
| [x] Giant mushrooms | Generated block IDs and metadata on flat plots | Brown and red, 32 seeds each |
| [x] Sugar cane | Age 15 after 15 eligible ticks, growth on tick 16, delayed break after water removal and a direct neighbor update | Isolated plant test with sand physics disabled |
| [x] Cactus | Same age progression, new tip breaks beside a cobweb on tick 16 | Same isolated test |

**Whole-world comparison remains open.** The following counts are the pre-version-2 baseline. After population, 817 of 5,308,416 block IDs differed across the two Overworld samples. A separate 625-chunk region around the twin villages had 582,769 differing IDs out of 20,480,000. The individual matches above do not establish identical spawn, mineshafts, interiors, fluid flow or decoration.

Evidence — [generation tests](tests/gameplay.c) (`test_mines_and_spawn`, `test_seed_regions`, `test_twin_villages`, `test_generation_reference`), [Java plant, loot and structure probes](docs/java-1.2.5-review.md).

## Block updates, circuits and travel

| Match | Compared data | Scope |
| --- | --- | --- |
| [x] Sand and gravel | Delay scheduled after placement or a neighbor change | 3 ticks for both blocks |
| [x] Pressure plates | Occupancy recheck interval while pressed | 20 ticks for wood and stone |
| [x] Detector rails | Occupancy recheck interval | 20 ticks |
| [x] Powered rails | Maximum powered-rail search depth | 8 links |
| [x] Double chests | Facing after placing the second chest | 512 combinations of offset, wall placement and player headings |
| [x] Liquid displacement | Material blocking and replaceability by water and lava | IDs 0–124 |
| [x] Fire support | Whether fire can be placed above the block | IDs 0–124 |
| [x] Fire spread | Seeded update results by digest | 256 mixed-fuel cases |
| [x] Still lava | Seeded ignition update results by digest | 256 cases |
| [x] Explosions | Affected-block masks by digest | 64 seeded cases covering strengths 1, 3, 4, 5 and 6 |
| [x] Two-torch clock | Both torch states and dust strength each tick | 130 ticks on each axis, uninterrupted and restarted from either side. Both burn out by tick 58 |
| [x] Plate-driven piston | Bent wire ends at strength 12, east-facing base metadata follows 5 → 13 → 5 | Wooden plate and four dust segments |
| [x] Sticky piston | Final position and color of dyed wool | Pulses of 1–2 ticks leave the wool extended, 3–5 ticks pull it back |
| [x] Distant respawn | Terrain coordinates requested around the destination | 17 × 17 chunks, 289 positions at four view distances within the terrain window |
| [x] Nether portal placement | Opening Y and fallback platform | Floor Y 50 gives Y 51. Unsupported targets at Y 40 and 125 give Y 70 and 118. Fallback uses 18 obsidian blocks |
| [x] End arrival | Platform and arrival orientation | 5 × 5 obsidian floor at Y 51 centered on X/Z (100, 0), three clear layers, yaw 90° |

Evidence — [block and circuit comparisons](docs/gameplay-repair-plan.md), [dimension probes](docs/java-1.2.5-review.md), [gameplay fixtures](tests/gameplay.c).

## Lighting and rendering

| Match | Compared data | Scope |
| --- | --- | --- |
| [x] Title screen | Random threshold for swapping logo letters | Random draw below 0.0001 |
| [x] Select World scrolling | Fancraft GuiSlot and GuiWorldSlot row positions, 18-pixel wheel steps, drags, short-list centering and scroll limit | 427×240 GUI, 11 synthetic worlds with fourth-row GL readback and clipped click targets, then two worlds |
| [x] Rejoining inside a block | Preserve saved coordinates and rotation on world entry, including while suffocating. New worlds and respawns still select a spawn point. | [Save regression](tests/save_seed.c) reloads a living player inside obsidian and checks pose, health, seed and block after entry. |
| [x] Inside-block textures | Fancraft normal-cube classification and side 2 texture indices for all 52 normal cubes | IDs 1–124. OpenGL tests confirm stone hides both backgrounds at 10% brightness and obsidian renders identically with a standalone or packed terrain sheet. The crop follows Fancraft ItemRenderer, including its unusual atlas offsets. |
| [x] Light registry | Opacity, emission and neighbor brightness flags | IDs 0–124 with normal water |
| [x] Light propagation | Settled sky and block light across a chunk boundary | 15 tunnel cells × 2 channels × 13 edits, all 390 values in each of two runs |
| [x] Face visibility | Draw or cull decision | 67 terrain and liquid IDs × 125 neighbors × 6 faces × 2 leaf modes, 100,500 decisions at default metadata |
| [x] Liquid lighting | Packed brightness before texture and lightmap application | 262,144 sample pairs across the four water and lava IDs |
| [x] Block hit and break debris | Particle texture tile from side 0 and metadata | 1,980 comparable states with fancy leaves. Java rejects four invalid piston-head directions |

Evidence — [lighting and face comparisons](docs/gameplay-repair-plan.md), [lighting review](docs/java-1.2.5-review.md), [debris and light fixtures](tests/gameplay.c).

## Unsynced with Java 1.2.5

**Confirmed** means a comparison found a difference or the current implementation lacks part of the interaction. **Needs comparison** means the available evidence cannot establish equality. An unchecked item in that second group is an investigation, not a confirmed bug.

### Confirmed differences and missing behavior

| Open item | Observed difference | What to compare after the fix |
| --- | --- | --- |
| [ ] Mineshafts | Older worlds retain fixed corridors. New worlds use branching layouts with approximate interior placement | Piece order, bounds, height, rails, supports, webs, chests and cave spider spawners for the same seeds |
| [ ] Populated Overworld | Seeds 123456 and 42 had 215 and 602 differing block IDs respectively, plus 197 and 332 metadata-only differences | Compare IDs and metadata after each population stage, including writes across chunk edges |
| [ ] Twin-village region | The wells and doors match, but only 41,021 of 42,240 mapped surface columns match in both top ID and height | Repeat seed 1523398331 at X −708…−445 and Z 146…305. Check underground differences separately |
| [ ] Water and lava generation | The sampled worlds differ in flowing and stationary fluids, flow levels and some lava contacts | Compare spring placement, downward and sideways spread, hardening and update order |
| [ ] Natural vegetation | The samples contain differences in tree blocks and leaf metadata despite matching isolated growth plots | Trace decoration order, neighboring trees and leaf flags |
| [ ] Chest minecarts | Placement, rendering and break drops exist. Storage interaction is missing | Open, transfer, save, reload and break a loaded cart |
| [ ] Furnace minecarts | The cart exists without the full coal-fueling and propulsion behavior | Fuel duration, push direction, slopes, collisions and reload |
| [ ] Fishing | Rod registration and durability exist. The local cast-to-catch sequence is incomplete | Casting, hook movement, bites, catches, reeling entities and durability |
| [ ] Signs | Posts and wall signs can be placed. Text editing is incomplete | Enter, render, save and reload four lines on both types |
| [ ] Paintings | The item exists without complete wall placement | Motif fit, orientation, overlap, support loss and drops |
| [ ] Dragon egg | The egg appears after the dragon fight. Its teleport interaction is incomplete | Attack and use, destination selection, particles and falling after support loss |
| [ ] Brewing interface | The progress display is custom even though potion transformations match | Compare slot positions, progress and bubble animation at fixed brewing ticks |

Evidence — [world generator](src/worldgen/level.c), [interactions and vehicles](src/game/inventory.c), [vehicle rendering](src/render/world_view.c), [dragon fight](src/game/mobs.c), [Java review](docs/java-1.2.5-review.md). The population, fluid and vegetation rows overlap. Their counts cannot be added.

### Needs comparison

Start with spawn and structure population. They affect how easily a player can reproduce a reported seed. Keep controlled tests separate from comparisons of a whole running world.

| Area | Remaining Java comparison |
| --- | --- |
| [ ] World spawn | Verify first player position after decoration and safety checks across land, coast and island seeds |
| [ ] Structure population | Trace random draws, clipping, ground height and generation order across chunks loaded in different sequences |
| [ ] Stronghold interiors | Compare placed blocks, doors, stairs, libraries, portal rooms, liquid rejection and decoration after layout selection |
| [ ] Loot and spawners | Check actual populated chest positions and contents slot by slot across chunk loading orders, then spawner timing, activation and persistence |
| [ ] Nether and End | Compare raw and populated chunks by seed, fortress pieces, islands, pillars and travel in both directions |
| [ ] Enchanting visuals | Seven book parts, independent page turns and seeded phrases implemented. Seed 12345 matches all three Java phrases. Verify lighting and animation in side-by-side captures. |
| [ ] Inventory and brewing | Exercise full inventories, Shift-click conflicts, mixed bottles, interrupted batches and container closure |
| [ ] Achievements | Check every unlock event, prerequisite and statistic independently of the matching achievement table |
| [ ] Growth and weather | Compare random-tick selection, growth under cover, storms, lightning, freezing and snow buildup |
| [ ] Redstone and gravity | Exercise simultaneous updates, long circuits, overlapping pistons, moving entities and unloaded chunk boundaries |
| [ ] Boats and swimming | Repeat the controlled motion tests with live input, currents, crowded collisions, camera interpolation and wake timing |
| [ ] Rail travel | Compare passenger motion over curves, slopes, powered rails, collisions and long routes |
| [ ] Mob AI and combat | Trace spawning, despawning, navigation, sight, pursuit, pushing, attack timing and dragon hitboxes |
| [ ] Movement and picking | Compare sneak transitions, sprinting, view bobbing, partial-block selection and third-person camera clipping |
| [ ] End travel | Check Eye trajectories beyond the tolerance-based sample, portal activation and streamed round trips |
| [ ] Lighting and atmosphere | Compare final rendered smooth lighting, held and dropped items, entities, particles, sky, fog and underwater visibility |
| [ ] Effects and maps | Check particle lifetimes and motion, End portal animation, first-person map pose and marker motion during travel, sound triggers, pitch and volume |

**Intentional PexCraft differences** include the debug world, sprint binding, extra Creative stacks and the Cruelty achievement. Track these separately from missing behavior. Browser ports, multiplayer protocols and save-format compatibility are outside this single-player comparison.

## Fancraft source audit · 27 December 2026

Compared the supplied Fancraft client with PexCraft `b372db9`. The inventory covered 1,060 Java files under Fancraft’s `src` and 212 tracked PexCraft source, test and build files. The audit combined tree-wide searches, targeted code review and isolated Java and Linux C probes. Only the cases below were measured. No personal worlds were used.

### Direct comparisons

| Check | Result | Scope |
| --- | --- | --- |
| Vine support | All 124 block IDs checked against Fancraft | Placement and jungle generation use the same support rules. Neighbor updates remove unsupported faces down a hanging column. A five-block test loses one face and then the other. Existing blocks update when neighbors change. |
| Mob registry | 25 of 25 IDs agree | Fancraft `EntityList` living mob IDs 50–63, 90–99 and 120 against [PexCraft mob definitions](src/game/mobs.c). This excludes nonliving entities and spawn egg availability. |
| Mob dimensions and health | 23 of 23 agree | Constructor width and height rounded to three decimals and integer maximum health against base definitions. Excludes variable-size slimes and magma cubes. |
| Enchantment IDs | All 21 agree | Scanned IDs 0–255 in `Enchantment.enchantmentsList` and [valid_enchantment_id](src/common/common.h). |
| Biome spawn lists | 69 of 69 ordered lists agree after fixes | Repeated the comparison of entity IDs, weights and group limits for 23 biomes × 3 categories. Removed extra animals and squid from Hell and Sky, removed squid from both mushroom biomes and moved ocelots to the end of both jungle monster lists. The original audit matched 61 lists. |
| Map palette | 124 of 124 indices agree after fixes | Compared [block colors](src/game/inventory.c) with the Fancraft material table for IDs 1–124. The initial audit matched 29. [Regression tests](tests/gameplay.c) check all 124. |
| Map sampling | All eight sampled colors agree | Fancraft ItemMap and PexCraft on glass-roofed 8×8 plots with competing block IDs and three water depth patterns gave 41/41, 50/49, 49/48 and 48/48. Tests also cover visibility, rotation, half-pixel position and no-sky edge dithering. The [held map](src/render/world_view.c) uses both arms, pitch, equip and swing. The sheet, map pixels and marker now use the same lightmap as the arms. Hidden GL checks pitch and a white pixel under RGB multipliers 0.25, 0.5 and 0.75. Compare motion and lighting in live captures. |
| Enchanting | Seven matching hashes across 7,168 seeded cases | Compared three offers and a weighted roll per seed against Fancraft EnchantmentHelper for bows, swords, tools and armor. [Table tests](tests/gameplay.c) cover shelf obstruction, eligibility, XP, Creative, close drops and serialization. [Protection](src/game/enchanting.c) runs after potions. [Rare equipment](src/game/mobs.c) uses the same weighted rolls at level 5. |
| Boat camera | All 10 sampled turns and remount agree | Fancraft `Entity.updateRidden` with an `EntityBoat` and [PexCraft riding tests](tests/gameplay.c). The view follows half the accumulated turn, capped at 10° per tick, after movement and held-item updates. Includes wraparound, reversal, residual turn and remount reset. |
| Breeding | Mixed pairs rejected in both orders after fixes | [AI tests](tests/gameplay.c) cover cows and mooshrooms, interrupted courtship, birth on update 60, heart particles, calf age −24,000 and parent cooldown 6,000. Fancraft checks exact species for mating. Parent following accepts subclasses, so a cow calf can follow a mooshroom but the reverse fails. |

The third-person hand mirrors block models. A GL depth test now verifies that the near trapdoor face and its openings survive culling. Glass and ice use the same correction.

The desktop title panorama keeps Fancraft’s 256-pixel square when it fits. On smaller framebuffers the square shrinks to the shorter edge to avoid copying outside the window. Verified the full blur at 529×213 and uniform coverage at 32×32.

### Recommended order of work

| Priority | Confirmed difference | Verification target |
| --- | --- | --- |
| 2 | [Natural spawning](src/game/mobs.c) retains the highest allocated section when a platform is cleared in a loaded chunk. The rendering mask still clears. | A disposable save cleared a platform at Y 240 and retained the bound until reload, then returned to 128 as expected from AnvilChunkLoader. Compare streaming eviction and actual spawn rates under matched light, terrain and population caps. |
| 2 | [Nether fortresses](src/worldgen/fortress.inc) replace the fixed crossing in new normal worlds using terrain version 4. Older saves retain their generators. All 16 cave masks match. Both generation paths retain blaze spawners and stair directions. Fortress spawns use weights 10/10/3 for blazes, pig zombies and magma cubes even with Overworld structures off. | Compare fully populated chunks, lava flow, intersecting pieces and live pack rates. Isolated room checks appear above. |
| 2 | [End spikes](src/worldgen/level.c) now validate and generate complete foundations across chunk boundaries in terrain version 3. A four-chunk corner and cap pass in both generation orders. | Terrain v3+ crystal counts match generated caps for seeds 0–63 over chunks −12…12, including 112 caps outside the previous search. Seed 21 keeps 20 of 21 after removing and saving one. Compare the world random stream after ores and overlapping pillars. PexCraft still uses deterministic per-chunk candidates. |
| 2 | [Weather](src/game/fire.c) now freezes exposed water edges, deposits snow, strikes and ignites blocks, converts pigs and charges creepers. [Rendering](src/render/world_view.c) includes branched lightning, rain impacts and thunder. | Simultaneous strikes now have independent random streams, damage, expiry and rendering with a shared two-tick sky flash. All four rain and thunder flag combinations reload with Java initial strengths and preserved timers. Fast and Fancy radii are 5 and 10. Java random samples cover rain scroll and snow drift. Hidden GL checked roof clipping and both modes at distance 7. Compare sound playback, motion and live lighting. |
| 2 | [End exit](src/game/dimension_logic.c) awards the achievement and opens the [End roll](src/ui/gui.c) using installed texts. Escape and timeout request Overworld travel. | Seeded obscured words, wrapped styling, fractional scroll, fade and vignette implemented. Disposable return passed with health, inventory and XP intact. Valid bed and distant missing bed tested. Compare live playback with Java. |
| 3 | [World creation](src/ui/screen_state_input.c) offers Survival and Creative. The menu reads Hardcore labels but [the writer](src/save/nbt_gzip_save.c) sets Hardcore to zero. | Compare creation, difficulty lock, persistence and death choices only in disposable worlds. |
| 3 | [Desktop input](src/platform/sdl2_app.c) lacks middle-click pick block, F1 HUD toggle, F2 screenshot, F8 smooth camera and F3+A/F/S/T actions. Fancraft also binds attack, use, player list, pick block and zoom. | Compare `Minecraft.runTick`, `clickMiddleMouseButton` and `GameSettings`. Preserve PexCraft sprint and debug bindings. |
| 3 | [Video options](src/settings/options.c) share the anaglyph flag with V-Sync. Fancraft `EntityRenderer` has separate stereo rendering and hold-to-zoom behavior. | Verify independent settings, field of view, stereo passes and persistence. |

These priorities supplement the existing fishing, sign, painting, minecart, dragon egg, brewing and Overworld work. The older population counts above were measured before terrain version 2. Repeat those samples on fresh worlds before treating them as current totals.

**Separate compatibility decisions.** Fancraft `NetClientHandler` uses Java protocol 29. PexCraft’s [Java backend](multiplayer/java/protocol_47je/protocol_47je.h) uses 47. Fancraft’s Anvil region files also differ from [PexCraft’s chunk saves](src/game/world_session.c). Treat protocol support and save conversion as separate projects. Keep existing backends and saves intact.

## Fancraft chat comparison

Tab completes player names only. Command and argument suggestions would be a PexCraft extension. The supplied Fancraft client leaves slash syntax to the server. PexCraft retains [local commands and offline chat](docs/commands.md). This comparison is separate from the single-player match counts.

- Ran Fancraft’s compiled `ChatAllowedCharacters` and `ChatClickData` pattern with Java URI parsing. The [gameplay tests](tests/gameplay.c) match the filtered mixed-language sample and nine accepted or rejected address cases.
- Checked the editor, history, completion, scroll increments and bed controls against `GuiTextField`, `GuiChat`, `GuiIngame` and `GuiSleepMP` source. The tests also decode a queued Java protocol 47 command containing repeated spaces and multibyte characters. This verifies client forwarding only.
- PexCraft keeps Unicode scalar boundaries intact, joins wrapped links and rejects malformed UTF-8. Controller and clipboard support depend on the platform. Live server execution and visual parity remain unverified.

## How to maintain this list

- Mark a row as matched only when the Java reference and PexCraft agree on a named output. Record the input range, any exclusions and a test or comparison report.
- Keep approximate results separate. Boat steering, swimming and Eye of Ender trajectories use numerical tolerances. Passing those tests does not establish exact equality.
- Recheck affected rows when their implementation changes. The [gameplay suite](tests/gameplay.c) retains many reference values. Historical external comparisons require separate Java probes.
- Keep browser ports, multiplayer, custom saves and PexCraft-only behavior outside this Java 1.2.5 list.
