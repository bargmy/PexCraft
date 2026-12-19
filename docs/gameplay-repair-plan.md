# PexCraft gameplay repair plan

Baseline [gameplay audit](gameplay-audit-26dbd07.md) at 26dbd07 and [297 mining differences](mining-differences.csv). All phases are open. Start with phase 1 after compaction. Keep Java 1.2.5 as the comparison baseline. Use the supplied later builds only as secondary evidence. Keep PexCraft extensions separate from release behavior.

## 1. Prevent item and enchantment loss

- [ ] In tests/gameplay.c reproduce death with zero, one and several free drop slots. Include mixed inventory, armor, cursor and crafting inputs, full stacks and distinct enchantments. Count all items before death, after respawn and after a save/reload.
- [ ] Trace inventory_drop_death_items and other callers that ignore spawn_item_stack failure. Preserve overflow across saves until it can spawn. Never discard an unrelated drop to free space. Cover repeated deaths and smaller platform limits.
- [ ] Make level zero identify empty enchantment slots consistently in setters, lookups, glint, comparison, network conversion and save loading. Keep Protection ID 0 with a positive level. Round-trip all 21 registered enchantments, mixed stacks and old saves. Confirm invalid entries are rejected. Previously erased data may be unrecoverable.

## 2. Death, respawn and dimension boundaries

- [ ] Test death XP at levels 0, 1, 10, 14 and 15, with a full orb pool and reload. Check the seven-per-level cap of 100, reset timing and duplicate rewards.
- [ ] Reproduce End exit far from spawn. Separate End return from Nether portal search and creation. Verify safe spawn fallback, no extra portal edits and normal Nether round trips.
- [ ] Give dimensions separate persistent state for mobs, drops, projectiles, vehicles, XP, containers and scheduled updates where shared. Test identical coordinates in all three dimensions, repeated travel, boss state and loading a pre-change world. Migrate only where needed.

## 3. Mining and harvest

- [ ] Re-run the 124 × 22 comparison before editing. Separate material permissions, tool speed, hardness and the non-harvestable branch. Check swords, axes, button drops and the two hardness outliers. Keep liquids excluded from ordinary mining.
- [ ] Test Efficiency, Mining Fatigue, Haste, Aqua Affinity, swimming, airborne mining and combinations. Preserve fast press/release, target changes, break delays, swing cadence and crack rendering.
- [ ] Compare all 2,046 positive-hardness non-liquid cases, including previous matches. Account for all 297 differences. Test zero-hardness and unbreakable blocks separately.
- [ ] Verify shears and cobwebs, leaves, seed drops, support loss, tool wear, Silk Touch, Fortune and Unbreaking. Check randomized drops over repeated trials.

## 4. Combat and equipment

- [ ] Recompare all 130 base attack values and fix the eight pickaxe and shovel mismatches. Verify durability on hit, critical conditions, higher Strength and Weakness levels, armor and damage cooldowns.
- [ ] Check all 21 enchantments by effect and applicable equipment. Cover Protection variants, respiration, melee bonuses, Fire Aspect, Looting, Knockback and bow Power, Punch, Flame and Infinity. Test Survival with zero and one arrow, Creative and partial draws.
- [ ] Verify sprint hits, knockback on ice, arrows, skeleton bow pose and burning mobs in a disposable world. Keep the existing projectile depth and fire tests.

## 5. Interactions and progression

- [ ] Implement bed placement, both halves, obstruction, sleep rules, time changes, respawn binding and invalid-bed fallback. Recheck End return with a valid bed. Test painting support, fit, removal and persistence.
- [ ] Implement rod casting, bobber motion, bites, catches, hooking, reel-in, durability and line rendering. Clean up on death, slot change and travel.
- [ ] Complete enchanting and brewing interfaces and mechanics. Verify bookshelf influence, costs, valid combinations, bottle slots, ingredients, timers, output, achievements, interrupted operations and reloads. Avoid later-version resource requirements.
- [ ] Complete airborne Eye tracking and frame validation. Test a reversed frame, incomplete ring, valid activation, portal rendering, arrival platform, crystal placement and boss exit. Retest Survival pearls separately.

## 6. Farming, redstone and transport

- [ ] Verify natural growth, light, soil hydration, drying, trampling, bone meal, stems, fruit, wart and harvesting. Compare wet and dry plots over loaded ticks and after reload.
- [ ] Establish neighbor updates and scheduled ticks before adding devices. Test wire, sources, doors, buttons, plates, torches, repeaters at all delays, lamps, pistons, sticky retraction, dispensers and note tuning. Check cycles, chunk edges and reload.
- [ ] Verify rail orientation and textures, corners, slopes, junctions, support removal, detector pulses, power propagation, braking, acceleration and rideable, chest and furnace carts. Include existing saved rails.

## Verification and handoff

For each phase, reproduce suspected gaps first. Mark each item fixed, already correct or still open with evidence. Keep the historical CSV intact and record new comparison results separately. Use isolated worlds and temporary save files. Never overwrite the player's world for testing.

Run the relevant Linux targets in Makefile.linux_sdl2, including test-gameplay, test-save-seed and test-translucency with PEX_TEST_ASSETS set to the installed asset directory. Run the optimized Linux build before launching. Use GitHub Actions for other platforms and check failed jobs individually. Record commit, tests, remaining gaps and next task in SESSION-MEMORY.md. Push completed changes and avoid launching a duplicate game.
