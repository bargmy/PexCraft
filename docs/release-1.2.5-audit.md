# PexCraft release 1.2.5 audit

Reviewed 18 December 2026. The target in the README is Java release 1.2.5. The code mixes Beta-era systems, release-era ports and later multiplayer behavior. The hunger loop already handles exhaustion, saturation, healing and starvation in `src/game/ingame_logic.c` (`player_foodstats_update`). The save code persists food state. The missing steak behavior was in item use.

This was a repository-wide static search across tracked source, platform and build files, followed by inspection of the paths below. Runtime checks covered Linux SDL2 only. The local Java 1.2.5 client was the primary reference. Later TeaVM and WASM builds provided secondary checks for bite timing. No exhaustive playthrough or cross-platform equivalence is implied.

## Measured differences

The biggest confirmed Beta carryover is crafting. Three stone blocks in a row yield a pressure plate instead of six slabs. Fixing the recipes alone would still leave several newly craftable items without a working interaction.

| Comparison | Result | Evidence |
|---|---|---|
| Crafting | 91 exact outputs, 84 empty, 7 different across 182 layouts | Ran the C matcher against one example per registered Java recipe |
| Furnace | 10 matching input conversions, 5 absent out of 15 | Compared the Java furnace registry with the C dispatch and output construction |
| Cow rear | Vertically inverted texture on the local positive-Y face, fixed in this revision | Compared bounds, rotation, vertex order and texture coordinates, then rendered a two-color test before and after |
| World progression | Several missing or partial paths below | Static inspection. Negative findings still need in-game checks |
| Platform builds | Five failures on [9bec98d](https://github.com/bargmy/PexCraft/actions/runs/50341833875) | GitHub Actions. No local cross-builds |

## Crafting and furnace detail

I enumerated shaped and shapeless entries in the installed Java 1.2.5 crafting registry, placed shaped inputs at the upper left and packed shapeless inputs in registry order. I used metadata zero for wildcard ingredients and compared output ID, quantity and metadata with crafting_output_for_grid on a 3×3 grid. The [full result table](recipe-comparison.csv) lists every outcome in registry order. This measures example layouts. It does not test every translation, mirror, ingredient ordering, wildcard variant, leftover container or extra recipe PexCraft accepts. Java's special tool repair logic runs outside the registry.

| Input | Java 1.2.5 | PexCraft |
|---|---|---|
| Ladder pattern | 3 ladders | 1 ladder |
| Three cobblestone | 6 cobblestone slabs | 3 stone slabs |
| Three stone | 6 stone slabs | 1 stone pressure plate |
| Three planks | 6 wooden slabs | 1 wooden pressure plate |
| Spruce, birch or jungle log, tested individually | 4 planks of the input species | 4 oak planks in all three tests |

The 84 empty results include 17 wool recipes and 16 dye recipes. Other examples include beds, maps, cake, shears, glass panes, iron bars, powered and detector rails, fence gates, pistons, dispensers, repeaters, brewing stands, enchantment tables and eyes of ender. An empty result can mean a different required layout. PexCraft expects nine slots for wool and glowstone where the release accepts a 2×2 square. It expects gold blocks around an apple where the release uses nuggets. Mushroom stew has specific shaped patterns in PexCraft, so a failed shapeless example does not mean stew is unobtainable.

In [inventory.c](../src/game/inventory.c#L5987), the matcher checks IDs and mirrors patterns. The result builder supplies zero metadata. The 99-recipe comment describes its Beta source. Subtracting 99 from 182 would miscount the differences. Both personal crafting and workbench crafting call the same function.

The Java furnace registry also accepts logs for charcoal, cactus for green dye, lapis ore for lapis, coal ore for coal and redstone ore for redstone. All five are absent in [furnace_smelting_result](../src/game/inventory.c#L5774). The output slot currently creates a stack with zero metadata. Charcoal and dyes need subtype-aware construction and stacking. Raw beef, chicken, fish and pork already cook.

## Rendering and animation

- **Cow and mooshroom.** Java's cow uses a 12×18×10 torso at pivot (0, 5, 2). The quarter-turn puts the positive-Y face at the rear. In [passive_fast_box](../src/game/mobs.c#L8426) that face read texture rows in the wrong direction. The fix reverses only those two vertical coordinates. A hidden OpenGL test on the rotated torso changed the upper sample from green to red and the lower sample from red to green as expected. The shared emitter also draws other mob and player parts. Their individual skins have not all been inspected.
- **Lighting.** The mob renderer chooses shading from local face normals before rotating the vertices. A rotated torso can therefore have the right texture and still shade differently from a world-oriented light. Test a stationary cow from both ends under one torch. The optional shader path also fixes eye brightness at (240, 240) in [shaders.c](../src/render/shaders.c#L11506).
- **Rails.** [The placed rail path](../src/render/world_view.c#L6716) emits one horizontal quad with a fixed tile. It cannot show ascending slopes or curved track there. Java checks power bit 8 for powered rails and curve metadata for normal track. The shared resolver checks the low three bits for powered and detector rails. Compare flat, curved, sloped and switched track separately from inventory icons.
- **Items and selection.** The note block, fence icons, thin snow lighting, narrow torch selection and HUD transparency were addressed in earlier revisions. A fence gate's solid inventory panel matches the release model. Placed gate interactions are a separate question. Ice passes the two-sided OpenGL depth check in both draw orders. Direct rendering backends still need a separate check.

## Highest-impact remaining gaps

| Area | Finding and source | Check to reproduce |
|---|---|---|
| Crafting | `src/game/inventory.c` → `crafting_output_for_grid` still describes a 99-recipe Beta set. Local Java registers 182 recipes. PexCraft lacks bed and map crafting outputs, although existing maps have a use handler and requires gold blocks around an apple where the release recipe uses nuggets. Counts alone cannot identify individual missing recipes. | Try wool over planks, paper around a compass, then nuggets around an apple. |
| Beds and cake | The creative list and collision boxes include these objects. I found no bed or cake item-to-block placement, sleep, respawn binding or cake bite handler in `ingame_right_click_impl`. | Place each from the hotbar, then interact at night or with missing hunger. |
| Drinking | `try_use_potion_item` applies drinkable potions immediately and starts an ordinary swing. Milking cows creates a milk bucket in `src/game/mobs.c`, but I found no bucket drinking or effect clearing path. | Release use before a potion finishes, then try drinking milk with an active effect. |
| Brewing and enchanting | Java has dedicated screens for both. PexCraft has block models, effects and enchantment data, but no corresponding single-player screens or workstations in the interaction dispatch. `pex_achievement_on_potion_taken` has no caller. | Right-click each station in a local world and check for slots, costs and output. |
| Fishing and bow visuals | Fishing rods have a recipe and durability, but I found no cast, bobber or reel-in path. Bow release calculates arrow power in `release_bow_item_use`. The first-person renderer uses the fixed bow icon in `src/render/item_render.c` and lacks a draw pose. | Cast into open water. Hold a bow through full draw and compare the hand and icon. |
| Redstone | Wire updates exist. The update loop scans a 16-block horizontal radius and three blocks vertically in either direction, then updates doors. I found no local piston movement, note tuning or dispenser activation path. Jukebox record handling is separate. | Power a piston with a movable solid in front and test sticky retraction. |
| Weather | `flat_light_sun_brightness` omits rain and thunder. `src/render/shaders.c` supplies zero rain strength despite weather options. | Check for a weather cycle, sky darkening and precipitation in a local world. |
| World generation | `src/worldgen/level.c` has a release-style biome pipeline. It calls `struct_place_simplified_stronghold` and `struct_place_simplified_mineshaft`. Matching a seed or candidate chunk does not guarantee matching rooms. | Compare room layouts in fresh worlds using the same numeric seed. |
| End fight | Correction to the earlier audit. [mobs.c](../src/game/mobs.c#L4725) implements seven hit regions, crystal damage, healing, rendering and saves. The runtime seeds ten fixed horizontal positions with a fallback height of 76, while [level.c](../src/worldgen/level.c#L4554) generates spikes separately. Crystals can therefore miss generated spikes. | Compare crystal bases against spike tops on two seeds, then reload after breaking one. |

## Version differences and false positives

- The mining profile is labeled 1.8.8. Comparing the 124 non-air base hardness entries against Java 1.2.5 found two differences. Flowing lava is 100 versus 0 and locked chest is 2.5 versus 0. Target selection and harvest rules are separate. These values alone do not prove a timing bug.
- Dropped stack merging explicitly follows 1.8.8 in `src/game/inventory.c`. Preserve the requested clumping behavior pending a separate gameplay decision.
- The Java protocol 47 and MCPE protocol 81 directories are compatibility backends. Shared gameplay needs separate review from intentional network translation. The browser build is offline and the Wii build includes multiplayer stubs.
- The Beta shears TODO in `passive_mob_can_shear_sheep` is in an inactive fallback. `ITEM_SHEARS` is defined and the active branch handles adult sheep. Likewise, old terrain helper names alone do not date the active generator.

## Checks completed in this pass

- Compared opacity, emission, ambient-occlusion material flags and neighbor brightness over IDs 0–124 using the local Java runtime tables. All four comparisons now match with Clear Water off. Chunk light-source detection now includes every emitter. Tests cover torch falloff through glass, solid occlusion, roof shade, removal, edit previews and scoped item light. Large updates, GPU backends and every visual setting remain unverified.
- Checked steak nutrition, 32-tick consumption, interrupted use, slot changes, multiplayer authority, bowl return, golden apple effects, bite particles and meat smelting. The Java, TeaVM and WASM use loops agree on the recurring bite check at 25 or fewer ticks remaining and multiples of four.
- Verified sound lookup and playback through SDL dummy audio. A hidden OpenGL check compared chest brightness at two light levels and steak position at rest and during use. These checks do not establish frame-by-frame visual parity.

## Other versions, saves and platforms

| Area | How to interpret the difference |
|---|---|
| Beta terrain terminology | A 128-high generation buffer does not set the desktop build limit. [common.h](../src/common/common.h#L1612) gives desktop and Android Y 0–255, Wii 0–63 and PSP profiles 0–95 or 0–127. Some constrained builds also select a separate terrain fallback. Compare a fresh seed on the same backend before attributing differences to random number generation. |
| Save compatibility | [world_session.c](../src/game/world_session.c#L96) uses a PexCraft-specific world data file alongside level metadata. The save/seed test checks PexCraft round trips. It does not prove that Java Anvil region files can be exchanged. |
| TeaVM 1.5.2 and WASM 1.8 | Earlier checks found the same six-tick base swing, halfway repeat gate, repeated eating cadence and ten crack textures in the supplied references. These checks cover named behaviors only. The recipe and cow results above use Java 1.2.5 directly. |
| Later movement options | [ingame_logic.c](../src/game/ingame_logic.c#L1206) keeps double-tap sprint and also accepts a dedicated sprint key. The 0.6 step in the protocol-47 movement code is separate from the ordinary 0.5 step. |
| Build failures | Android and TV could not install SDK package tools. Windows x86 could not find the i686 Ogg and Vorbis packages. ARM32 failed configuring its audio dependency under newer CMake. The WASM script lacked execute permission. These failures precede testing gameplay on those targets. |

## Recommended order

1. Fix metadata, shapeless inputs and furnace outputs. Replay all 182 layouts, add permutations and verify that the old invalid recipes stop matching. Test both grids, tool repair and milk buckets returned after baking cake.
2. Complete bed placement, sleep, respawn, milk and cake. Test interrupted use, container returns and save/reload.
3. Add workstation screens and their persistent state. Check survival costs, item transfers, brewing time and enchantment effects separately.
4. Test redstone, rail shapes and devices in a small repeatable world. Compare the same circuit across a chunk boundary and after reload.
5. Compare seed generation in stages, starting with biomes and heights, then structures, decoration and End crystals. Keep platform build repairs separate from gameplay changes.
