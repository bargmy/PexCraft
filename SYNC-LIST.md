# PexCraft sync list · Java Edition 1.2.5

Reviewed 27 December 2026 against PexCraft `d5eb554`. The reference is the installed Java 1.2.5 client. The PexCraft comparisons cover local single-player on Linux SDL2.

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
| [x] Biomes | Biome IDs | Both Overworld samples |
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

**Whole-world comparison remains open.** After population, 817 of 5,308,416 block IDs differed across the two Overworld samples. A separate 625-chunk region around the twin villages had 582,769 differing IDs out of 20,480,000. The individual matches above do not establish identical spawn, mineshafts, interiors, fluid flow or decoration.

Evidence — [generation tests](tests/gameplay.c) (`test_seed_regions`, `test_twin_villages`, `test_generation_reference`), [Java plant, loot and structure probes](docs/java-1.2.5-review.md).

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
| [x] Light registry | Opacity, emission and neighbor brightness flags | IDs 0–124 with normal water |
| [x] Light propagation | Settled sky and block light across a chunk boundary | 15 tunnel cells × 2 channels × 13 edits, all 390 values in each of two runs |
| [x] Face visibility | Draw or cull decision | 67 terrain and liquid IDs × 125 neighbors × 6 faces × 2 leaf modes, 100,500 decisions at default metadata |
| [x] Liquid lighting | Packed brightness before texture and lightmap application | 262,144 sample pairs across the four water and lava IDs |
| [x] Block hit and break debris | Particle texture tile from side 0 and metadata | 1,980 comparable states with fancy leaves. Java rejects four invalid piston-head directions |

Evidence — [lighting and face comparisons](docs/gameplay-repair-plan.md), [lighting review](docs/java-1.2.5-review.md), [debris and light fixtures](tests/gameplay.c).

## How to maintain this list

- Add a row only when the Java reference and PexCraft agree on a named output. Record the input range, any exclusions and a test or comparison report.
- Keep approximate results separate. Boat steering, swimming and Eye of Ender trajectories use numerical tolerances. Passing those tests does not establish exact equality.
- Recheck affected rows when their implementation changes. The [gameplay suite](tests/gameplay.c) retains many reference values. Historical external comparisons require separate Java probes.
- Keep browser ports, multiplayer, custom saves and PexCraft-only behavior outside this Java 1.2.5 list.
