# Survival items and crafting in PexCraft

Checked on 19 December 2026 with the local Java release 1.2.5 client. The earlier [release audit](release-1.2.5-audit.md) and [selection audit](selection-and-items.md) describe the baseline before these changes.

## What was measured

| Area | Result | Scope |
|---|---|---|
| Creative inventory | All 298 release stacks matched by position, ID and metadata | Six PexCraft extras follow the standard list. Egg order can depend on Java map iteration. |
| Non-block items | [141 registered IDs](item-registry.csv) | The previous audit covered icon indices, maximum stack size and damage. An item can exist but lack its full use behavior. |
| Crafting | 182 recipes, 143 shaped and 39 unordered | Both crafting grids use [the same table](../src/game/crafting_recipes.inc). Previously 91 of 182 reference layouts produced the expected result. |
| Crafting comparisons | 48,754 trials, 42,498 distinct input grids, zero differences | Compared output ID, count and metadata. Java returned no result in 35,206 trials. |
| Smelting | 15 conversions and 23 fuel IDs matched | Output includes subtype. Compared burn times in ticks, including 100 for saplings and 2,400 for blaze rods. |
| Armor | All 20 protection values matched | Leather, chain, iron, diamond and gold provide 7, 12, 15, 20 and 11 points per complete suit. Wear consumes at least one point per damaging hit, otherwise one per four incoming damage. |

The comparison used the installed client's recipe manager and separate C and Java command-line drivers. For each shaped recipe the driver tried fitting translations and reflections. For unordered inputs it tried permutations of occupied slots, including gaps. It also varied subtypes, replaced cells with stone and tested pairs of items with damage 50 and 55. Repeated inputs occur for symmetric layouts and repeated ingredients. This sample does not cover every possible grid, custom tags or multiplayer plugins. The Java client and temporary drivers are outside the repository.

The gameplay test in [tests/gameplay.c](../tests/gameplay.c) exercises each table entry on every fitting grid size, mirrors or reverses the ingredients, and checks representative independent examples. Run it with `make -f Makefile.linux_sdl2 test-gameplay`. The [old recipe comparison](recipe-comparison.csv) is retained as a historical baseline.

## What to try in a world

| Interaction | Expected after this change |
|---|---|
| Click a solid block while standing in the only placement cell | Creative lowers the held item and raises it over three updates. Survival leaves the same stack raised on failure. An air click does not trigger the block reset. |
| Craft from birch or jungle logs, combine dyes, or make slabs | The output preserves the selected subtype. Three stone blocks yield six stone slabs. Two give a pressure plate. |
| Repair two iron picks with damage 200 and 180 | One pick with damage 105, including a 10% repair bonus. |
| Bake cake | The three buckets return. Eat six slices when hungry for two food points each. |
| Smelt a log over a stack of coal | Charcoal waits until the coal is removed. Lapis and cactus also produce distinct dyes. |
| Drink a potion or milk | Hold use for 32 ticks. Releasing early cancels it. Milk clears effects. Survival returns a bottle or bucket. Splash potions launch immediately. |
| Fill bottles | Water sources remain intact. A full cauldron supplies three bottles. |
| Plant crops | Wheat, pumpkin and melon seeds need farmland. Nether wart needs soul sand. |
| Mine colored wool, clay, bookshelves, glass and ores | Wool retains color, clay gives four balls, bookshelves give three books and ordinary glass gives nothing. Lapis yields 4–8 blue dye and redstone yields 4–5 dust without enchantments. |
| Mine or till | Picks, axes and shovels wear by one per broken block, swords by two. Successful tilling and flint ignition wear the tool. A fire charge is consumed in survival. |
| Use a bow, snowball, egg or ender pearl | Bow icons change on ticks 1, 14 and 18. Eggs can hatch chicks. Pearls are survival-only and attempt to find clear space on the last flight segment. |
| Click a gate, trapdoor or repeater | Hinges change state. Repeaters cycle through four delay settings. |

## Remaining gaps

The measurements above do not establish full gameplay equivalence. In particular, crafting a bed, painting, rod, brewing stand, enchanting table or powered rail does not prove that its full interaction works.

- Bed placement and sleep, painting placement, fishing, brewing and enchanting still need dedicated interaction work. Ender eyes can fill frames but air tracking remains absent.
- Repeater delay metadata does not implement a redstone scheduler. Rail routing, detector output, minecart behavior, pistons, dispensers and note tuning remain incomplete.
- Crop placement and harvest need a full growth and hydration pass. Loot still needs checks for enchantments, support loss, leaf drops, randomness and entity splitting.
- The bow has draw icons but needs pose work. Gate, cauldron, brewing stand and repeater geometry is approximate. Projectile launch offsets, scatter, particles and impacts need visual and trajectory tests. The pearl collision guard may reject a destination in tight spaces.
- Automated checks do not cover every interaction in a running world, other platforms or server authority. Test those separately before changing the version baseline.

## Follow-up checks

- [Command reference and server boundaries](commands.md)
- Placing or removing track updates nearby straight sections, simple slopes and ordinary corners. Isolated track still defaults to north–south. Existing lines need a nearby edit to refresh. Junction selection, power propagation, detector output and cart simulation need further work.
- The End uses a separate ambient light calculation, a textured sky and no Overworld clouds. Filled frames render an Eye. The portal surface is opaque and lacks the full layered effect. New crystal placement checks generated spike caps within 96 blocks of the origin when first seeded. Late-loaded spikes and legacy crystal positions need more testing.
- Bottle impacts use fragments and colored particles. In release 1.2.5 the pearl use handler exits early for Creative players and mounted players. The gameplay test checks the Creative restriction and a Survival throw.
- Survival pearls use the pre-impact position and try nearby clearance for overlaps. A blocked landing still teleports to the pre-impact position, which may clip into terrain. Unloaded destinations remain guarded. Tests cover a wall, floor, ceiling and low tunnel. Local simulation discards dragons outside the End without triggering boss death. The shared mob pool still needs separate per-dimension persistence.
