# PexCraft gameplay audit at 26dbd07

19 December 2026 · Single-player Linux SDL2 · Local Java release 1.2.5 reference

## Fix these first

1. **Death can delete inventory.** An isolated call to [inventory_drop_death_items](../src/game/inventory.c#L9949) with 256 active stone stacks and 32 diamonds in slot zero ended with zero diamonds in inventory and zero on the ground. With 255 active stacks, all 32 diamonds appeared. [spawn_item_stack](../src/game/inventory.c#L5546) reports failure when full. Death clears the original slot regardless and [saves immediately](../src/game/ingame_logic.c#L328). Armor and carried stacks use the same pattern. Test an inventory with more stacks than available slots, including tagged items, and verify total counts after reloading. The ordinary drop key already has a capacity test.
2. **Protection disappears on load.** The installed client's enchantment registry identifies ID 0 as general Protection. In a temporary file round trip through [the version 37 item writer and reader](../src/game/world_session.c#L15), a diamond chestplate with Protection II came back with level zero. The other 20 registered IDs retained level II in this serialization test, irrespective of whether they apply to chestplates. [The item helpers](../src/game/inventory.c#L7) also reject ID zero. An empty enchantment slot must be distinguishable from a positive level at ID zero. This test injected a stack directly and does not establish how often players acquire one.
3. **Leaving the End can create a Nether portal.** [The transition](../src/game/dimension_logic.c#L415) copies the End coordinates into the Overworld, then searches for or creates a Nether portal for any Overworld destination. The comment promises a spawn return. This is a code finding. Test a disposable world with spawn far from the origin, exit the End and check position and unintended block edits.
4. **Death XP appears to be missing.** The reference player method `yw.b(yw)` computes up to 100 XP at seven per level. [Respawn](../src/game/ingame_logic.c#L487) resets XP. I found orb creation for bottles, mobs and the dragon but no local player death call. Check a level 10 death for 70 recoverable points.

## Mining test

[Every differing combination](mining-differences.csv) includes both harvest flags and damage increments to reach a break. Of 2,728 combinations across IDs 1–124 and 22 held states, 2,046 involved positive reference hardness and non-liquid blocks. **297 differed across 60 block IDs**. PexCraft took more increments in 247 and fewer in 50. These counts include internal block states. They do not measure input latency, animation duration or the delay between targets.

| Held item and target | Java increments | PexCraft increments | Effect |
|---|---:|---:|---|
| Iron pickaxe on obsidian | 5,001 | 834 | Neither yields obsidian |
| Gold pickaxe on diamond ore | 301 | 25 | Neither yields diamonds |
| Empty hand on stone button | 15 | 51 | PexCraft also denies the drop |
| Iron axe on melon | 30 | 5 | Axe bonus applied |
| Iron sword on dirt | 10 | 15 | Sword bonus missing |
| Iron axe on ladder | 13 | 2 | Axe bonus applied |

The reference uses the block hardness, material harvest flag and item stack methods from the installed client. I evaluated the two branches of `pb.a(yw)` for a grounded player in air without status effects or enchantments, then compared with [block_relative_strength](../src/game/inventory.c#L4951) from a compiled C test driver. Both rates were accumulated in single precision until reaching one, so rounding can add an increment. Held states were the empty hand, shears and all five material tiers of sword, axe, pickaxe and shovel. No player saves were used.

- In 30 cases both sides denied the drop, but PexCraft still multiplied mining progress by tool speed. Java uses a fixed rate for these. Another 17 differed on harvest permission, all stone buttons. The remaining 250 allowed harvesting on both sides. Swords account for 235 of the 297 differences overall.
- Separately, [the effects calculation](../src/game/inventory.c#L4975) leaves 30% speed at Mining Fatigue I and 9% at II. Reference `yw.a(pb)` leaves 80% and 60%. Efficiency checks harvest permission in Java and base speed above one in PexCraft. These are outside the table.
- The hardness values for flowing lava and locked chests also differ. Liquids are skipped by the mining handler. Neither difference is part of the 297.

## Combat, enchantments and drops

The reference stack attack method `aan.a(nn)` and [held_damage_vs_mob](../src/game/mobs.c#L2024) disagreed for eight of 130 item IDs from 256 through 385 at metadata zero. These are base damage points before armor, critical hits and effects. All five sword and axe tiers matched.

| Tool | Java | PexCraft |
|---|---:|---:|
| Wooden or golden pickaxe | 2 | 1 |
| Stone pickaxe or iron shovel | 3 | 1 |
| Iron pickaxe or diamond shovel | 4 | 1 |
| Diamond pickaxe | 5 | 1 |
| Stone shovel | 2 | 1 |

Further code findings to verify in a world follow.

- [Local melee](../src/game/mobs.c#L2604) applies Knockback and sprint impulses. I found no weapon wear on successful hits, falling critical calculation, Sharpness, Smite, Bane of Arthropods or Fire Aspect in this path. Strength III adds 9 here and 12 in the reference. Weakness III subtracts 6 here and 8 in the reference.
- [Bow release](../src/game/inventory.c#L9030) consumes an arrow on every Survival shot even with Infinity. Test with one arrow. The reference also checks for ammunition when starting the draw. Punch is wired up, but I found no equivalent Power or Flame handling on release.
- [Mining drops](../src/game/inventory.c#L7226) take block ID and metadata without Silk Touch or Fortune. [Tool wear](../src/game/inventory.c#L7575) always charges the full amount without Unbreaking. Check glass with Silk Touch, repeated ore drops with Fortune and durability over many uses.
- The shears branch returns a web block for cobwebs. Compare with the string result of ordinary web harvest. The sheep-shearing TODO is a disabled fallback because ITEM_SHEARS is defined.

## Progression and interaction gaps

| Area | Observed in PexCraft | Next in-world check |
|---|---|---|
| Beds and paintings | Both fail the generic placement test, while cake passes. I found no dedicated placement handlers. | Place a two-block bed, sleep, respawn, then hang a painting on a wall. |
| Fishing | Rod icon, recipe and durability exist. No local cast and reel path found. | Cast into open water and check for a bobber and line. |
| Enchanting and brewing | Models, potion effects and enchantment data exist. No corresponding local station screens found. | Open each placed station and check input slots and output. |
| Farming | Tilling, planting, bone meal and harvest exist. No regular hydration or natural wheat maturation loop found. | Compare wet and dry farmland in loaded daylight without bone meal. |
| Redstone | [Nearby updates](../src/game/inventory.c#L6953) recalculate wire and doors. Repeater settings and rail shapes exist. | Check delayed output, piston movement, lamp switching, dispenser activation, detector output and powered acceleration separately. |
| End progression | [Ring validation](../src/game/block_logic.c#L88) checks frame IDs and eye bits only. Eyes fill frames. No airborne stronghold search found. | Try one outward-facing frame and throw an Eye away from a frame. |
| Dimension isolation | [Save snapshots](../src/game/world_session.c#L474) capture shared entity pools. A dragon-specific guard exists. | Drop a named or distinctive stack before travel, check both dimensions and reload. Leakage of individual entities needs confirmation. |

## Checks that passed and limits

All 16 foods matched on hunger points, saturation modifier and permission to eat when full. The XP bar formula matches reference `yw.aE()`. These results do not test every status effect or timing. The earlier [survival checks](survival-checks.md) supersede old claims about missing recipes, milk and cake. The earlier [selection audit](selection-and-items.md) covers outlines and icons.

This review used temporary compiled drivers and code inspection. It did not modify a player world, run a complete playthrough, test multiplayer authority or validate every platform. The measurements describe commit 26dbd07. No gameplay changes are included.
