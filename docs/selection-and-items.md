# Block selection and item audit against Java release 1.2.5

> Historical snapshot. See [the subsequent survival checks](survival-checks.md) for updated crafting, armor, drops, item use and remaining gaps.

The rail in the screenshot had three independent problems. Powered and detector rails inherited the full block selection box. The placed mesh always used the bright item texture. Placement also accepted ice. The fixes apply to new placement and rendering of stored states. They do not delete unsupported rails from old saves on load.

## What changed

- **Rails (27, 28, 66).** Flat selection is 1/8 block high. Raw states 2–5 use 5/8. The mesh sits 1/16 above the support and uses stored direction, slope and curve data. The powered rail uses tile 163 when idle and 179 with bit 8 set. The item icon stays red at 179. Detector rails use 195. Ordinary rails use 128 or curved tile 112. All 48 state lookups matched the installed Java client. Placement and support removal check the block below.
- **Plants.** Saplings, tall grass, ferns, dead bushes, yellow flowers, roses, both small mushrooms, wheat, reeds, pumpkin and melon stems, attached vines, lily pads and nether wart now use narrower or shorter boxes as appropriate. Stem height follows growth.
- **Other outlines.** Updated beds, piston bases and heads, upper slabs, wire, farmland, standing and wall signs, levers, snow layers, both fences, cake, both repeater states, trapdoors, gates, enchanting tables and End portals. Picking, outline and the generic damage overlay share these boxes. Collision and the visible model are separate systems.
- **Held items.** The hand previously looked up a single tile by ID. Eggs now draw shell and spots with separate species colors, potions draw tinted liquid and a normal or splash bottle, and dyes use their subtype. Flat terrain items use stack-specific tiles and tints in both views. The 25 PexCraft creative egg variants include extra giant, dragon and golem entries (53, 63, 97, 99). Rendering them does not establish that each creature behaves correctly.
- **Stacking and wear.** Rods now stack to one and experience bottles to 64. Corrected maximum damage for all five materials of shovel, pickaxe, axe, sword and hoe, all 20 armor pieces, flint and steel, bow and rod. Durability bars use the gameplay table. The break test uses greater-than, so a tool survives at its maximum damage value.

## Remaining discrepancies and checks

| IDs | Finding | How to check |
|---|---|---|
| 27, 28, 66, 328, 342, 343 | Stored track shapes render, but automatic routing, powered chains, detector output and cart acceleration are incomplete. In update_vehicles a cart snaps to a fixed height and applies drag. | Build a bend, a slope and a powered line. Compare a moving cart with a parked one. |
| 90, 51, 119 | The Nether portal still has a full box in the bounds helper. The local targeting loop accepts any non-liquid block, so non-targetable effects need separate ray tests. | Aim through a portal or fire at a solid block. |
| 50, 54, 65, 75, 76, 81 | Torch, chest, ladder, both redstone torches and cactus differ in the static scan. Java can adjust bounds during ray or collision queries. A full-cube fallback would be unsafe. | Test each attachment and graze the visible edges, including a double chest. |
| 64, 71, 85, 96, 101, 102, 106, 107, 113 | Neighbor and hinge cases remain unverified. Fence collision still has its own connection rules. A single box can cover empty space between connected arms. The interaction dispatch lacks a local gate or trapdoor toggle. | Check hinges, a gate between fences, an L-shaped pane, iron bars and a ceiling vine. |
| 44, 63, 68, 78, 92, 104, 105 | A matching selection box does not ensure the model or placement creates the state. Wall sign geometry has a fixed orientation. | Check upper slabs, rotated signs, snow thickness, eaten cake and growing stems. |
| 23, 25, 29, 33, 34, 55, 93, 94, 123, 124, 356 | No complete local dispenser, note tuning, piston, repeater or lamp simulation was found. Wire has an update loop but a fixed flat visual. | Connect each to a lever, change power and reload. |
| 261, 346, 358 | Bow firing exists but the hand lacks a staged draw. No rod casting or reeling handler found. Map data is drawn as a centered GUI overlay. | Hold use with arrows, cast into water, then walk with a map. |
| 332, 344, 368, 381, 384 | No local player throw handler found for snowballs, chicken eggs or ender pearls. Eyes insert into frames but no air launch was found. Experience bottles do have a projectile path. | Use in open air and against a block. |
| 321, 354, 355, 356, 361, 362, 372, 379, 380, 385 | No local item placement or use path found for paintings, cake, beds, repeaters, pumpkin seeds, melon seeds, nether wart, brewing stands, cauldrons or fire charges. | Try the item on its intended support in single player. |
| 335, 373, 374, 116, 117, 118 | Drinkable potions apply immediately. Milk drinking, bottle filling and complete enchanting, brewing and cauldron interactions were not found. Splash potions already launch. | Release use early, clear an effect with milk, fill a bottle, then try each station. |
| 256–259, 267–279, 283–286, 290–294, 298–317, 359 | Maximum damage now agrees. Ordinary mining, tilling and ignition lack consistent wear calls. Armor protection still uses the same slot values across materials and scales with remaining durability. Shears have a dedicated harvest path. | Compare wear after mining, tilling and lighting a fire. Compare fresh leather and diamond armor. |
| 333, 328, 342, 343 | Boat and minecart placement exists. The local update loop implements limited buoyancy, gravity and drag. | Check steering, impacts, chest storage and furnace fuel. |

These are code findings and test leads. A missing local handler does not establish multiplayer behavior. For recipes and smelting see the [release audit](release-1.2.5-audit.md) and [182 recipe examples](recipe-comparison.csv).

## Measurement and limits

The [block table](block-selection.csv) covers IDs 1–124, metadata 0–15, with empty neighbors. It compares all six bounds coordinates to within 0.00001 block before (1bb5102) and after. Of 1,984 combinations, the Java probe rejected four invalid piston-head directions. Differences fell from 655 to 147 across the 1,980 comparable states. The remaining 16 IDs include the special cases above, unsupported vine state 0, invalid piston directions, pressure plate states beyond 1, invalid button orientations, cake beyond five bites and stems beyond stage seven. A dash means no values in that column. The scan does not exercise all neighbor configurations, custom ray logic or collision.

The [item table](item-registry.csv) covers all 141 registered non-block IDs, with all 16 dyes for 156 samples. Stack limits and maximum damage match throughout. The only raw icon difference is potion 373. Java reports bottle 140 while PexCraft's base helper returns liquid 141 and the layered renderer draws both. A separate comparison of all 20 creative flat block stacks matched Java item tile indices. A tile match cannot verify color, pose, animation, crafting or use. The reference was the installed release client. Later browser ports were not used to override its values.
