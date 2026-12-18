# PexCraft release 1.2.5 audit

Reviewed 18 December 2026. The target in the README is Java release 1.2.5. The code mixes Beta-era systems, release-era ports and later multiplayer behavior. The hunger loop already handles exhaustion, saturation, healing and starvation in `src/game/ingame_logic.c` (`player_foodstats_update`). The save code persists food state. The missing steak behavior was in item use.

This was a repository-wide static search across tracked source, platform and build files, followed by inspection of the paths below. Runtime checks covered Linux SDL2 only. The local Java 1.2.5 client was the primary reference. Later TeaVM and WASM builds provided secondary checks for bite timing. No exhaustive playthrough or cross-platform equivalence is implied.

## Highest-impact remaining gaps

| Area | Finding and source | Check to reproduce |
|---|---|---|
| Crafting | `src/game/inventory.c` → `crafting_output_for_grid` still describes a 99-recipe Beta set. Local Java registers 182 recipes. PexCraft lacks bed and map outputs and requires gold blocks around an apple where the release recipe uses nuggets. Counts alone cannot identify individual missing recipes. | Try wool over planks, paper around a compass, then nuggets around an apple. |
| Beds and cake | The creative list and collision boxes include these objects. I found no bed or cake item-to-block placement, sleep, respawn binding or cake bite handler in `ingame_right_click_impl`. | Place each from the hotbar, then interact at night or with missing hunger. |
| Drinking | `try_use_potion_item` applies drinkable potions immediately and starts an ordinary swing. Milking cows creates a milk bucket in `src/game/mobs.c`, but I found no bucket drinking or effect clearing path. | Release use before a potion finishes, then try drinking milk with an active effect. |
| Brewing and enchanting | Java has dedicated screens for both. PexCraft has block models, effects and enchantment data, but no corresponding single-player screens or workstations in the interaction dispatch. `pex_achievement_on_potion_taken` has no caller. | Right-click each station in a local world and check for slots, costs and output. |
| Fishing and bow visuals | Fishing rods have a recipe and durability, but I found no cast, bobber or reel-in path. Bow release calculates arrow power in `release_bow_item_use`. The first-person renderer uses the fixed bow icon in `src/render/item_render.c` and lacks a draw pose. | Cast into open water. Hold a bow through full draw and compare the hand and icon. |
| Redstone | Wire updates exist. The piston IDs have hardness and lighting data, but I found no piston block movement handler in the shared gameplay code. | Power a piston with a movable solid in front and test sticky retraction. |
| Weather | `flat_light_sun_brightness` omits rain and thunder. `src/render/shaders.c` supplies zero rain strength despite weather options. | Check for a weather cycle, sky darkening and precipitation in a local world. |
| World generation | `src/worldgen/level.c` has a release-style biome pipeline. It calls `struct_place_simplified_stronghold` and `struct_place_simplified_mineshaft`. Matching a seed or candidate chunk does not guarantee matching rooms. | Compare room layouts in fresh worlds using the same numeric seed. |
| End fight | `src/game/mobs.c` documents missing multipart dragon and crystal behavior. `src/worldgen/level.c` also describes omitted crystal spawning on spikes. | Check spike crystals, healing and hit detection on the wings. |

## Version differences and false positives

- The mining profile is labeled 1.8.8. Comparing the 124 non-air base hardness entries against Java 1.2.5 found two differences. Flowing lava is 100 versus 0 and locked chest is 2.5 versus 0. Target selection and harvest rules are separate. These values alone do not prove a timing bug.
- Dropped stack merging explicitly follows 1.8.8 in `src/game/inventory.c`. Preserve the requested clumping behavior pending a separate gameplay decision.
- The Java protocol 47 and MCPE protocol 81 directories are compatibility backends. Shared gameplay needs separate review from intentional network translation. The browser build is offline and the Wii build includes multiplayer stubs.
- The Beta shears TODO in `passive_mob_can_shear_sheep` is in an inactive fallback. `ITEM_SHEARS` is defined and the active branch handles adult sheep. Likewise, old terrain helper names alone do not date the active generator.

## Checks completed in this pass

- Compared opacity, emission, ambient-occlusion material flags and neighbor brightness over IDs 0–124 using the local Java runtime tables. All four comparisons now match with Clear Water off. Chunk light-source detection now includes every emitter. Tests cover torch falloff through glass, solid occlusion, roof shade, removal, edit previews and scoped item light. Large updates, GPU backends and every visual setting remain unverified.
- Checked steak nutrition, 32-tick consumption, interrupted use, slot changes, multiplayer authority, bowl return, golden apple effects, bite particles and meat smelting. The Java, TeaVM and WASM use loops agree on the recurring bite check at 25 or fewer ticks remaining and multiples of four.
- Verified sound lookup and playback through SDL dummy audio. A hidden OpenGL check compared chest brightness at two light levels and steak position at rest and during use. These checks do not establish frame-by-frame visual parity.
