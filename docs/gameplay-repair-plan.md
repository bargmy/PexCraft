# PexCraft gameplay repair plan

Baseline [gameplay audit](gameplay-audit-26dbd07.md) at 26dbd07 and [297 mining differences](mining-differences.csv). The checklist tracks remaining coverage. See the verification notes below for partial results. Keep Java 1.2.5 as the comparison baseline. Use the supplied later builds only as secondary evidence. Keep PexCraft extensions separate from release behavior.

## 1. Prevent item and enchantment loss

- [x] In tests/save_seed.c reproduce death with zero, one and several free drop slots. Include mixed inventory, armor, cursor and crafting inputs, full stacks and distinct enchantments. Count all items before death, after respawn and after a save/reload.
- [ ] Trace inventory_drop_death_items and other callers that ignore spawn_item_stack failure. Preserve overflow across saves until it can spawn. Never discard an unrelated drop to free space. Cover repeated deaths and smaller platform limits.
- [ ] Make level zero identify empty enchantment slots consistently in setters, lookups, glint, comparison, network conversion and save loading. Keep Protection ID 0 with a positive level. Round-trip all 21 registered enchantments, mixed stacks and old saves. Confirm invalid entries are rejected. Previously erased data may be unrecoverable.

## 2. Death, respawn and dimension boundaries

- [x] Test death XP at levels 0, 1, 10, 14 and 15, with a full orb pool and reload. Check the seven-per-level cap of 100, reset timing and duplicate rewards.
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

- [x] Place beds only when both halves fit and have support. Break either half to remove the pair and drop one bed.
- [ ] Implement sleep rules, time changes, respawn binding and invalid-bed fallback. Recheck End return with a valid bed. Test painting support, fit, removal and persistence.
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

## 19 December verification

- The Linux gameplay, save and seed, and OpenGL tests passed with the optimized SDL2 build and installed assets. Save tests use temporary worlds. The overflow test fills all but zero to three slots, then checks both crafting grids, the cursor, armor with Protection and a second enchantment, and inventory. It verifies existing drops survive. All 21 registered enchantment IDs round-trip in the version 37 stack format.
- Saves use version 38 only while waiting drops exist. Older clients that accept up to version 37 cannot open those saves. A Linux build with 24 drop slots and 64 XP slots read 258 stacks and 612 XP from a desktop test save. It queued 234 stacks. This exercises the pool sizes without testing handheld hardware. Allocation failure and the 65,536 waiting-stack limit remain constraints.
- A temporary superflat travel test started in the End at X 2304, Z −1152 and returned at (0.5, 5.62, 0.5). No portal blocks appeared within 12 blocks of the origin. Subsequent Nether travel and return placed the player in portals. Dimension-specific entity persistence and bed binding remain open.
- Repeating the audit against the saved Java 1.2.5 results found zero differences among 2,046 positive-hardness, non-liquid base mining rates and 130 base attack values. The historical CSV retains the original 297 mining differences. Gameplay tests cover combined mining effects, water, Aqua Affinity, airborne movement, Strength and Weakness. These comparisons exclude timing and randomized loot.
- Gameplay checks cover consecutive manual placements within the held-use delay, diagonal edge support, moving out of settled sand while respecting another wall, and rejecting ladder support on leaves and vines. Java chest methods d and c both returned a unit box at the supplied coordinates. The OpenGL test samples depth across both double-chest orientations, including the centered latch. It also checks that fire leaves the top of the screen clear and disappears on death. World fire has a separate mesh check. A live visual playthrough remains open.
- Chest hover outlines now follow the inset model across both halves by request. Cracks cover only the targeted half. Ray targeting and collisions retain the full unit bounds measured above. The OpenGL test checks both halves along both axes and the single chest left after removal.
- Bow tests cover a short canceled draw, a partial shot with all four enchantments, normal arrow consumption and a Creative shot with no arrows. Java 1.2.5 bow class mm checks ammunition at draw start in Survival, preserves it for Infinity and disables pickup of free arrows. Power adds half a point per level plus half a point before speed scaling. Flame sets 100 seconds of fire. The existing serialized projectile metadata field stores arrow Power.

### Water travel and opening chests

- Local Java 1.2.5 probes exercised `acq.a_` with controlled water and collision callbacks. The Linux gameplay suite checks a 40-tick forward swim with jump held for the first 20 ticks, then released. It checks the position after 10, 20, 30 and 40 ticks within 0.00001 blocks. The level-bank fixture checks the first dry tick and the position after 21 ticks. It also checks that flooded and obstructed exits suppress the collision boost.
- Water contact follows the vertically contracted body scan in `nn.g_` and `xd`. Head immersion uses the separate `yw.I` offset and liquid level. The tests cover low flowing water, current push, air depletion, first drowning damage and resurfacing. Airborne movement now applies gravity after displacement, including the first tick out of water.
- The local chest screen drives one lid per single or joined chest. The hinge and latch use the model pivot, with ten ticks of travel and cubic interpolation from `hb`, `ahb` and `ajq`. Opening plays once from rest and closing plays when the lid passes below halfway. The gameplay suite checks opening from the second half, blocking above the first half, angle and closure. Inspected isolated OpenGL renders of a partially open single and a fully open double chest.
- These probes exercise selected conditions. Remote viewers, multiplayer corrections, all flowing-water geometries and a manual playthrough remain unverified.

### Streaming and placement checks

- OpenGL section meshes now use an absolute chunk ring. A window shift retires only the departing strips. Linux defers up to 512 pending deletions on the GL thread, with a 32-mesh or 0.35 ms cleanup budget per frame. A full queue falls back to immediate release. Tests cover diagonal shifts, negative coordinates, both render passes and bounded draining.
- In a hidden Linux OpenGL window, 120 alternating one-chunk shifts with 180 outgoing meshes per shift took 2.656 ms median and 2.854 ms p95 before, 0.016 ms median and 0.023 ms p95 after. This isolates the remap, excluding deferred cleanup, generation and drawing. It does not establish worst-case frame time.
- Compared 784 section snapshots byte for byte against the previous capture loop, including wrapped rows, missing neighbors and vertical boundaries. All matched. In this local fixture average capture time fell from 0.062 ms to 0.016 ms.
- The Linux placement preview uses terrain vertex attributes, triangle indices, lighting and alpha testing. A 32×32 OpenGL readback using installed textures found 282 differing pixels for grass and 531 for glass before the change. Grass, glass, stone and birch planks now match the installed section in this fixture. Other packs and shaders have not been exhaustively checked.

## Harvest and melee checks, 19 December

- The local Java 1.2.5 registry probe sampled 2,000 calls at Fortune 0 and III per registered block. The registry methods alone omit custom harvest callbacks. Separate checks covered shears, leaves, crops, nether wart, ice and wear. The Linux tests break cobwebs, leaves, dead bushes and vines and remove support from 100 mature wheat plants.
- The gameplay tests sample 10,000 Fortune III diamond drops and check the one-to-four distribution. They check the endpoints for lapis, redstone, glowstone, melons and mature wart, plus guaranteed flint. Silk Touch tests include glass, panes, ice, leaves, double slabs and lit redstone ore. Unbreaking III rolls once for each two-point wear event across 4,000 trials.
- Melee tests cover Smite and Bane target selection, Sharpness, falling diamond sword hits from 7 through 11 damage, critical exclusions, Fire Aspect II, repeated hits during damage cooldown, exhaustion, tool breakage and Creative wear. The base comparison still matches all 130 attack values, 2,046 mining rates and 16 foods.
- These checks compare rules, ranges and frequencies. PexCraft uses its own random sequence and can combine multiple drops in one stack. Critical particles, all equipment combinations, and a full Survival playthrough remain unverified.

## Block placement checks

The local 1.2.5 probes covered replaceable targets, slab merging, stair inversion, leaf persistence, vine attachments, sign and bed placement, piston facing, material solidity and directional textures. The Linux gameplay suite runs an isolated `--place` test with the following coverage.

- Place every one of the 123 Creative block entries with suitable support and check that the stack remains intact. Test the item forms of doors, signs, cake, redstone, repeaters, brewing stands, cauldrons, seeds, wart, reeds and beds in Survival.
- Check six clicked faces, occupied destinations, mob and player obstruction, replacement of snow and plants, upper and lower slab merging, inverted stair direction, blocked bed heads, breaking the head, loss of door support and a right-click on source water with a lily pad.
- Compare first-frame and rebuilt terrain pixels in 14 states with installed assets. The test also checks geometry for the upper slab, inverted stairs and both bed halves.

Most cases exercise the shared placement function directly. The tests do not exhaust every face, support and yaw for every item. Server reconciliation, sign text, sleeping, non-Linux rendering and custom shader packs remain outside this verification.

## Audio checks, 19 December

The initial comparison against 124 Java block IDs checked logical sound names. That missed an audible regression because the installed Release pack separates full block impacts from walking samples. Completed breaks and placements now use the pack's dig recordings, including dedicated sand and snow. Glass shatters on break and uses stone on placement. Footsteps and mining taps use step recordings. SDL dummy tests check the actual selected paths and pitches for nine placement and break pairs and a mining tap. A separate audit compared 5,040 randomized lookups across all 210 nonempty effect events with the installed sounds.json and found no mismatched files. The supplied reference uses a velocity-dependent entry splash without the later periodic swim effect.

The SDL mixer now keeps active samples out of cache eviction, interpolates pitched stereo samples, reserves separate music and record channels, and updates effect direction and distance as the listener moves. Music delays use simulation ticks. Effects include ground and landing sounds, cave and liquid ambience, fire, doors, tool breakage, and mob cues. Note blocks support five instruments, 25 pitches, tuning, Survival playback and rising redstone power. An optional level trailer stores up to 1,024 non-default tunings per save, keyed by dimension and position.

Linux SDL dummy output decoded 491 installed effects. Additional checks started 12 installed records and 12 game tracks, verified record exclusion of background music and concurrent UI playback with music. The tests cover gain, orientation, cache pressure, note tuning, power transitions, and save reload. Protocol 47 handles named effects, note and piston actions, record events and block-break effects.

Remaining checks include live multiplayer, in-game listening, weather and other missing world events, full mob timing, native non-SDL audio and exact waveform comparisons. The installed pack contains later assets and aliases. Decoding a file does not establish a match to an original recording.

## Movement and mining feedback, 19 December

Local travel now uses the ten-tick held-jump delay, with immediate reset on release. The block at the player's feet determines ladder or vine contact. Sneaking arrests descent, horizontal collision starts the climb, and gravity and drag apply after movement. A controlled local 1.2.5 travel probe measured a downward displacement capped at 0.15 blocks and an upward velocity of 0.1176000023 blocks per tick after wall contact. The probe supplied the collision flag, so it checks travel independently of world geometry.

Mining chips use the bounds of the targeted half of a connected model and the actual height of partial blocks. The inset is capped at half the available width on thin faces. The Linux gameplay target runs a separate `--travel` fixture for both slab orientations, all six hit faces, joined chests, vines, ladder contact, low ceilings, double-tap sprint jumps and momentum on stone and ice. These tests cover local simulation. Live multiplayer, visual checks of every block model and complete movement parity remain unverified.

## Music routing and full installed pack audit, 19 December

The title now selects only the four menu tracks. Without the menu pack it stays silent. The in-world selector checks the End and dragon state, Nether, Creative, then the ordinary world pool as a fallback. Linux gameplay tests inspect the SDL music channel on startup and after returning from each world context.

The installed legacy index matched all 491 effect files, 29 music files and 12 records by path, size and digest. FFmpeg decoded all 532. Two independent SDL runs started every file in opposite orders, checked the active mixer chunk and compared decoded PCM lengths and checksums. Two passes over the 210 effect events produced the sample sets listed in the installed sound manifest. The pack also contains classic_hurt and breath outside those event sets. Snow golem silence agrees with the local Java reference.

Of these files, 430 have a matching digest in the local pre-1.6 index. The other 102 include later assets and records packaged differently. File checks do not establish that every gameplay trigger, mix, pitch or timing matches Java. The credits track was checked directly, without a credits sequence.

## Snow generation and ice rendering, 19 December

A local Java 1.2.5 world and the generator each sampled 100 chunks of seed 42. For k from 0 through 99 the chunk coordinates were (43k mod 97 − 48, 13k mod 89 − 44). The Java probe loaded a 3×3 region around each target. It found 13,422 snow layers, 2,620 ice blocks and one unsupported snow layer. PexCraft initially produced 14,207 layers and 2,678 ice blocks. After correcting the transposed temperature lookup, cutoff, source-water check and support rules, it produced 13,207 layers and 2,723 ice blocks. Warm-column snow and ice went from 1,237 to zero. PexCraft still produced 13 layers over air in both runs. Population order and feature placement can differ. The canvas has no propagated block light. Existing saved chunks are untouched.

Direct3D 9 and 11 now resolve the closest translucent terrain surface before blending as OpenGL does. The Linux OpenGL test checks ice over water in Fast and Fancy with smooth lighting on and off. Native Windows appearance still needs verification.

## Cave light at streaming boundaries, 19 December

The regional light solver treated missing columns as open sky. While a neighboring chunk was unloaded, a covered cell one block from the boundary received skylight 14 instead of 0. The solver now skips unavailable columns when seeding, importing and committing light, and prevents light from crossing into missing chunks. Mesh sampling keeps its existing fallback.

A copied save reproduced the leak near a waterfall. The fixed solver matched the full regional light levels along the affected line in both loading orders. Across a 16×16×7 sample, two cells still differed after one pair of neighbor repairs. A further pass matched all 1,792 cells in both orders. This probe exercised the solver directly, without replaying frame timing. The gameplay suite now checks a covered tunnel beside an unloaded chunk and the same tunnel after opening its roof.

## Beds, travel, settings and cave repairs, 19 December

Local beds now accept either half at night, check nearby monsters, allow cancellation and advance to dawn after 100 ticks. A completed rest records the head position in an optional BED1 save extension. Respawning checks both halves and searches for a clear exit. A missing or obstructed bed falls back to world spawn. The model now leaves neighboring terrain visible behind its partial height and aligns the pillow and underside. The sleeping view and explosion outside the Overworld are simplified.

Dimension requests move from simulation to the loading screen before saving and rebuilding terrain. Nether deaths load Overworld terrain first. A disposable world completed Nether entry, return, re-entry and death respawn. A second run checked fallback from a missing bed at X and Z 2400. Creative enters immediately and can re-enter after stepping outside the portal. This intentionally differs from the release reference. Survival retains its 80-tick wait.

Slider labels update while dragging. Saving, frame limits, resolution changes and lighting rebuilds wait for release. The regression test sends 1,000 gamma changes and checks that no options file appears during the drag. This checks work performed, without measuring frame times on a particular GPU.

At the reported cave corner, a copied-world probe tried 1,440 headings with up to 32 diagonal jump ticks each. Collision failures dropped from 61 to zero. Section snapshots now include a second border cell for indirect brightness samples. Flower generation checks nearby light with a bounded search. Existing flowers in saves stay untouched. Ice now renders its entire submerged side. Linux OpenGL tests cover Fast and Fancy graphics with smooth lighting on and off. Native Windows appearance still needs a playtest.

## Bed orientation and sleeping view

The cuboid renderer reverses horizontal texture coordinates on opposite faces. Both long bed panels now run from the foot toward the pillow. The mesh checks cover both halves in each compass direction and compare the temporary placement drawing with the installed mesh.

The local sleeping camera uses the pillow position and looks toward the foot. This changes the rendered view while keeping the player's saved standing position separate. Sleep releases mouse capture and hides the hand, third-person player and selection outline. Escape or the Leave Bed button cancels sleep. Clicking outside the button leaves the player asleep.

A left press on the sleep overlay stays consumed until release, even if the player wakes before the next simulation tick. The regression test holds Leave Bed for 12 ticks in Creative, then verifies a new press can break the bed immediately. It also checks Survival when Escape closes the overlay while the mouse is held.

## Light left behind after breaking an emitter

The repair queue splits lighting work into 16×16 tiles. When a torch disappeared, each tile could import light left in the next tile by the same torch. A test using the real queue still measured level 11 beside the removed torch after the queue drained. The old whole-region test bypassed the split.

When emission decreases, the game now rebuilds block light within the old source's reach before queuing the full-height repair. Each step costs at least one light level, so the outside boundary cannot contain light from that source. Other emitters inside the volume contribute normally. The renderer refreshes nearby sections and workers reject stale calculations that started before the removal. The gameplay suite includes a separate `--light` case.

## Light through doors and roofs, 20 December

A 15-cell stone tunnel at X 13 through 27 crosses a chunk boundary. In a disposable Java 1.2.5 world, I recorded both light channels after 13 edits involving a floor torch, its support, stone, glass, ice and air. The same edits in the gameplay test now match all 390 values. The test compares settled light after draining the queue. It does not measure when a new mesh appears on screen.

The old 3×3 repair left the far end dark when a doorway reopened. Each player edit now keeps its 14-block lateral reach together with one extra ring for boundary input. Filtered sunlight loses a level per air block below ice. The worker skips sky cells whose neighbors are already too bright to benefit. Default opacity and emission matched all 124 registered Java blocks.

## Chest placement and covered liquids, 20 December

Java 1.2.5 rejects a chest touching an existing double chest, including the gap between two pairs. Diagonal contact is allowed. Single chests now use the placement yaw. Both halves of a pair share the new facing when it fits the join. Placement from an end also considers the first chest and walls beside either half. The placement suite covers 512 combinations. OpenGL depth checks locate the latch in all four directions.

A level-2 lava flow under cobblestone at (-408, 62, -192) lost its sloped top. The mesh test recreates the flow beside a falling column. A solid ceiling can leave a gap above the liquid surface, so only liquid of the same family suppresses that top.

Two Java runs gave identical face decisions. The comparison covered 67 terrain and liquid IDs against 125 neighbor IDs, six directions and both leaf modes. All 100,500 decisions matched at default metadata. This comparison excludes custom model geometry. The suite also checks the actual vertices of the covered lava slope.

## Liquid surface brightness, 20 December

The covered lava slope had a visible top but took its brightness only from the dark cobblestone above it. Java 1.2.5 samples the liquid cell for the top, the cell below for the bottom and the adjacent cell for each side. Each face combines that sample with the one directly above it, choosing the larger sky and block levels independently. The same rule now applies to chunk meshes and immediate rendering.

The four liquid IDs matched Java for all 262,144 pairs of packed light samples in two comparisons. The mesh test checks all 24 vertices per liquid and verifies that the slope under cobblestone retains block light 15. These tests cover lighting inputs before the final lightmap and texture are applied.

## Local fire and ignition checks

The placement suite checks Java 1.2.5 fire support over block IDs 0 through 124, light level 15, zero opacity, no collision or drop, and five floor and attached flame meshes. The mesh checks compare vertex order, positions rounded to 1/80 block and UVs rounded to atlas pixels. The two sets of 256 seeded updates cover a mixed-fuel fire and still lava. Their digests describe the tested arrangements only.

Local interaction tests cover occupied and empty targets, tool wear, charge consumption, TNT priming, punching fire, contact damage, wetness, immunity, all nine dispenser slots and shots in four directions. Pending fire delays do not survive reload. Dispensers save the remaining delay and the powered state separately. Multiplayer authority stays with the server.

## Local explosions, circuits and liquid updates

The blast test compares 64 seeded affected-block masks at strengths 1, 3, 4, 5 and 6 against Java 1.2.5. The combined digest is `be6762e276f931a0`. Separate tests cover exposure behind a wall, underwater resistance, chained TNT fuses, dropped items, XP orbs and fire above blast-resistant ground. Beds outside the Overworld and large fireballs can ignite exposed surfaces. The optional SIM1 save section stores active local TNT and remaining repeater, torch and lamp delays.

Redstone tests cover all 16 flat dust connection masks, three wire meshes, four repeater directions and delays, lamp shutoff, torch burnout and pressure plate release. Stone plates detect living entities. Wooden plates also detect dropped items and other entities. Plates recheck continued contact every 20 ticks.

Local water and lava updates are due 5 and 30 ticks after scheduling. A cell deferred by the per-tick change limit can run on the next tick. The tests cover staggered starts, displacement across 125 block IDs, water removing powered wire, falling flow and water meeting lava.

These checks cover specific inputs. The engine uses independent random streams, selection geometry for blast exposure, bounded queues and a limited circuit update region. Exact particle and drop sequences, piston and rail behavior, and complex circuit ordering remain unverified. Liquid deadlines and torch burnout history are temporary. Multiplayer simulation remains server-controlled.

## Distant local respawns

Java 1.2.5 checks terrain in 16-block steps from −128 through +128 along each horizontal axis. A distant local respawn now queues that 17×17 square regardless of view distance, within the platform's terrain window. Normal world entry and portal search keep their existing preload rules. When the destination is already loaded, the local shortcut still skips the loading screen.

The respawn screen uses the localized terrain label without the internal generation counters. Its progress bar measures work in the native terrain batch. The last status uses the Java simulation message as the game finishes loading. The regression test checks all 289 coordinates at four view distances, normal entry at distance 16, and the complete missing-bed fallback in a disposable world.

## 20 December block updates, combat and mob AI

Compared the local Java 1.2.5 rail, plant, player damage, arrow and monster methods with the native simulation. The Linux gameplay target now runs a separate `--updates` fixture in a temporary directory.

- All four uphill directions require support under the high end. The test removes that support for ordinary, powered and detector rails, including a powered metadata bit and a loaded chunk boundary. Cactus stacks respond to solid neighbors, reeds lose unsupported upper segments and lily pads require source water.
- Easy damage for applicable attackers uses integer division by two followed by adding one. Hard uses three times the damage divided by two, rounded down. Slime contact uses its size, magma cubes add two, and rejected cave spider hits leave poison unchanged.
- Skeletons measure range to the target's feet in three dimensions. The fixture checks ten-block range, the forward arrow origin, a blocked shot and reacquisition after cover clears. Arrow spread uses independent Gaussian samples. Spiders check two-block reach and vertical overlap. Slimes check vertical distance and play the contact sound on accepted hits.

This is a focused comparison. Full neighbor ordering, unloaded chunk transitions, piston and rail power behavior, pathfinding, partial-block visibility, equipment effects and exact random sequences remain open.

## Sand and gravel neighbor updates

The Java 1.2.5 sand block schedules a check three ticks after placement or a neighbor change. Gravel inherits this behavior. The native local world previously checked only the edited cell and the cell above it immediately. It now queues the edited cell and all six face neighbors if they contain sand or gravel. The check uses the current support at the deadline. Air, fire, water and lava allow the fall to begin. Raw terrain writes still leave natural overhangs alone.

The gameplay fixture breaks all six neighboring positions, including one across a loaded chunk boundary. It checks repeat notifications, diagonal edits, restored support, descent through water and a mixed stack. The queue is local to the loaded world. Pending gravity checks and moving sand are not serialized, and the shared entity pool can delay large collapses.

## 20 December redstone neighbor audit

The old redstone scan visited a 33×7×33 box around an edit, so tall circuits could stay powered and unrelated doors could close. Local updates now follow changes in wire strength, then check nearby receivers after the wire settles. Adjacent dust that keeps its strength can still change its output direction. Ordinary player placement, falling blocks, fire, fluid displacement and blast removals now refresh nearby circuits.

Compared Java 1.2.5 detector contact bounds, the 20-tick occupancy recheck, power into the supporting block, gate and trapdoor open bits, and the eight-link powered rail search. The gameplay suite covers all four rail directions with a slope, an isolated open door, a boat versus a cart, removing a dust branch, and placing and breaking a cover on a ten-step dust staircase across a loaded chunk boundary.

The checks establish specific power states. Minecart acceleration and braking, unloaded and reloaded timing, piston behavior and complete simultaneous update ordering are still open.

## Two-torch feedback clock

A pair of opposing wall torches under wool feeds the dust above their shared support. With both initially lit, Java 1.2.5 switches both off at tick 2. One side pulses first, then the other takes over after the first reaches eight shutoffs. Both have burned out by tick 58. They stay off without a new notification. Placing a block beside either torch at tick 100 restarts it at tick 102.

The local scheduler now preserves insertion order for equal deadlines and evaluates torch support when the scheduled tick runs. The regression checks both torch states and the dust level for 130 ticks on both axes with no restart and with a restart on either side. Different initial histories can change which torch pulses first.

## Piston and wooden pressure plate

The bent four-dust run ends at strength 12. In the Java 1.2.5 probe the east-facing base changes from metadata 5 to 13, with a moving block in front followed by a head. Releasing the plate returns it to 5. PexCraft now dispatches piston events after the neighbor pass. The moving block advances by half a block per tick and settles on the third tick.

The gameplay regression covers the plate and elbow, front input exclusion, all six directions, sticky pulls, wool metadata, player displacement, an obstruction, a cross-chunk 12-block push and a rejected 13-block push. The OpenGL regression compares placement previews with cached meshes and checks the side texture direction for the body and head.

## Piston timing and redstone updates

The Java 1.2.5 plate fixture with a sticky piston and dyed wool leaves the wool two cells ahead for one- and two-tick pulses. Pulses of three to five ticks return it to the adjacent cell. Tests check the intermediate block IDs, end positions and wool color. A centered entity 0.6 blocks wide moves from X 9.5 to 10.0625 and then 10.625. The OpenGL test samples the moving payload's depth at three points and checks for a duplicate at its destination.

A wall lever one cell above and beside the piston changes the sampled input without notifying the piston. An adjacent edit then triggers motion. A lever on the floor above an adjacent support notifies the piston directly through that support. The tests exercise both edges of both layouts.

The rail fixture uses a lever overhead and checks all four three-way junctions and a four-way crossing. The placement suite checks a repeater placed on live input in all four directions. The neighbor suite checks that water replacing powered dust closes a gate. Button and plate release timers now survive a save and reload, including detector rails that share the plate timer pool.

The local chunk format saves moving blocks at their destinations. It does not resume a fractional stroke. Remaining comparisons include simultaneous overlapping pistons, moving partial-block shapes and lighting, chunk eviction during movement, complex rail topology, and arbitrary update order in large circuits.

## Piston items and dispenser reload

Held and dropped piston items use the same upright facing as inventory icons. The OpenGL regression captures the item mesh for both piston types at all 16 metadata values and checks the cap, bottom and side textures and vertical orientation.

The optional DSP1 save record refers to the packed container list. A reload test uses sparse tile slots and advances the game clock between saving and loading. It checks both a pending shot after power was removed and a powered dispenser with no pending shot. A due shot waits for its chunk to be available before checking power.
