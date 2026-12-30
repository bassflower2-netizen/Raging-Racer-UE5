# UE5 migration roadmap
- [x] Pin Godot reference and transfer design canon; create C++ project skeleton.
- [ ] Verify Unreal installation/version, compile editor and run automation tests.
- [ ] Port catalog, points, ledger, progression, saves, dealer and upgrades.
- [ ] Implement arcade driving, input, camera, collisions, race director and opponents.
- [ ] Port combat, pickups, world mechanics and vehicle profiles.
- [ ] Integrate career menus, HUD, audio, Windows package.
- [ ] Build original 3D assets, distinct tracks and effects; practical balance and hardware tests.
- [ ] Network multiplayer, security and performance validation.
No UE gameplay is confirmed yet. Godot 0.0.71 is reference, not UE completion.

- [ ] Define all twelve unique four-action loadouts; implement forward/rear/special/active-defense actions and test independent resources and inputs (docs/VEHICLE_ACTIONS.md).

- [x] 0.0.2: C++ action identity catalog (48 IDs), provisional active effect design; source CI pending, Unreal tests unrun.

- [x] 0.0.3: isolated four-slot action resource state and authored UE regression; runtime integration and compilation pending.

- [x] 0.0.4: action input lookup and authority-gated component scaffold; source CI pending, UE compile and runtime integration open.

- [x] 0.0.5: typed effect profiles and contextual prerequisites; runtime execution and UE compile pending.

- [x] 0.0.6: timed effect state and authority component integration; physical effect consumers and UE compile pending.

- [x] 0.0.7: typed defense damage resolver and authority adapter; actual damage events, health and targeting integration pending.

- [x] 0.0.8: isolated vehicle health/destruction/respawn lifecycle; integration into race simulation and UE compilation pending.

- [x] 0.0.9: authoritative combat lifecycle adapter; world transform consumer, actor integration tests and UE compilation pending.

- [x] 0.0.10: isolated race reward ledger; trusted event producers and persistent settlement pending.

- [x] 0.0.11: isolated three-world career progression and in-memory settlement; session binding, garage and save pending.

- [x] 0.0.12: isolated career garage ownership and test dealer purchase; persistence and race/menu integration pending.

- [x] 0.0.13: isolated vehicle-specific workshop upgrades; runtime stat application, save and UI pending.

- [x] 0.0.14: isolated validated career race session and in-memory ledger settlement; driver/profile identity, race director and durable save pending.

- [x] 0.0.15: profile identity and validated in-memory career snapshots; disk encoding and recovery pending.

- [x] 0.0.16: bounded binary save codec; disk transaction, recovery and engine verification pending.

- [x] 0.0.17: local save store and backup creation; explicit recovery and durable transaction integration pending.

- [x] 0.0.18: explicit backup inspection and recovery; persistent career transaction and UI integration pending.

- [x] 0.0.19: persistent career transaction adapter and autosave on successful finish/purchase at domain layer; UI and real race integration pending.

- [x] 0.0.20: transaction-level backup inspection and recovery; UI and engine verification pending.

- [x] 0.0.21: in-memory pending finish reconciliation and explicit retry; UI, crash persistence and engine verification pending.

- [x] 0.0.22: pending settlement retry hardening; journal and engine tests pending.

- [x] 0.0.23: pending result record and codec; journal persistence and transaction integration pending.

- [x] 0.0.24: pending result journal file adapter; transaction and startup replay integration pending.

- [x] 0.0.25: journal-backed settlement and startup replay; engine verification and playable race integration pending.

- [x] 0.0.26: ordered checkpoint/lap state; physical gate detection, race director and UE compilation pending.

- [x] 0.0.27: race director state, countdown, clock and ranking; physical gate sweep and actor integration pending.

- [x] 0.0.28: checkpoint geometry and swept crossing calculation; physical actor binding and chronological dispatch pending.

- [x] 0.0.29: chronological motion batch and fractional finish timing; real vehicle movement integration pending.

- [x] 0.0.30: planar arcade driving model; pawn, input, camera and collision integration pending.

- [x] 0.0.31: initial greybox pawn and swept drive/input adapter; race coordinator, test world, action execution and engine verification pending.

- [x] 0.0.32: greybox race game mode and fixed-step pawn/director integration; map setup, visible test track, opponents and engine verification pending.

- [x] 0.0.33: procedural greybox track geometry and gate alignment; map setup, rivals and engine verification pending.

- [x] 0.0.34: three prototype rivals integrated into greybox race; runtime lap validation, recovery, combat and engine compilation pending.

- [x] 0.0.35: rival obstacle probes and provisional reverse recovery; real lap testing and rear clearance pending.

- [x] 0.0.36: rear clearance sensing and guarded reverse recovery; real lap testing and combat integration pending.

- [x] 0.0.37: pawn combat lifecycle and race-time integration; weapon dispatch, overlap resolution and engine tests pending.

- [x] 0.0.38: V01 self-action input and boost drive modifiers; forward/rear weapon producers and remaining chassis effects pending.

- [x] 0.0.39: temporary V01 forward damage producer for development; actual guided projectile, rear weapon and AI combat pending.

- [x] 0.0.40: provisional AI front attack and rear guard decisions; canonical projectile/hazard execution pending.

- [x] 0.0.41: provisional V01 rear hazard and shared player/AI deployment; final equipment effects and runtime validation pending.

- [x] 0.0.42: prototype V01 guided projectile actor; runtime verification and final weapon visuals pending.

- [x] 0.0.43: confirmed destruction attribution and development credits; randomized pickups, HUD and career integration pending.

- [x] 0.0.44: randomized three-category pickups and shared collection; chronological contention, HUD, career integration and engine verification pending.

- [x] 0.0.45: development HUD; map launch, lighting, runtime validation and career integration pending.

- [x] 0.0.46: local editor build/launch preparation and fixture lighting; actual build, map asset and runtime smoke test pending.

- [x] 0.0.47: deferred pawn blocking at occupied respawn; runtime clearance and collision tests pending.

- [x] 0.0.48: chronological pickup contention within motion batch; unified gate/pickup/combat timing and UE execution pending.

- [x] 0.0.49: unified gate/pickup timing; combat event timeline and engine verification remain open.

- [x] 0.0.50: repeatable development race lifecycle; career settlement and UE smoke tests pending.

- [x] 0.0.51: opt-in P01 career settlement integration; menu, later worlds, upgrades and runtime verification pending.

- [x] 0.0.52: persistent career progress and finish feedback in development HUD; garage, later tracks and runtime verification pending.

- [x] 0.0.53: P01 V01 post-finish upgrade purchases and prototype runtime modifiers; controller UI, world progression and runtime verification pending.

- [x] 0.0.54: controller garage selection and purchase confirmation; further worlds and engine verification pending.

- [x] 0.0.55: V02 dealer purchase and ownership display after P02 qualification; V02 action consumers and P02 track pending.

- [x] 0.0.56: V02 initial forward/special/defense consumers; freeze mine and race integration pending.

- [x] 0.0.57: V02 freeze mine and four prototype action consumers; launch integration and runtime verification pending.

- [x] 0.0.58: owned Cryo-Fang race selection and mixed prototype rivals; second world and runtime verification pending.

- [x] 0.0.59: shared P01/P02 course geometry foundation; career world routing, ice handling and runtime verification pending.

- [x] 0.0.60: P01/P02 career selection and world-bound settlement; ice handling, persistent selection, P03 and engine verification pending.

- [x] 0.0.61: initial sand/ice drive coefficients and chassis-specific traction; surface-aware AI driving, visuals, P03 and engine verification pending.

- [x] 0.0.62: surface-aware rival drive planning and contextual special actions; runtime lap verification, P03 and engine build pending.

- [x] 0.0.63: Bog-Prime geometry and mud surface profiles, Mire-Crusher mobility foundation; V03 weapon consumers and P03 routing pending.

- [x] 0.0.64: V03 prototype four action consumers; collision damage producer, P03 career/HUD integration and engine verification pending.

- [x] 0.0.65: deferred collision damage and SplitterGuard integration; P03 career/HUD, debris and runtime verification pending.

- [x] 0.0.66: three-world career routing and V03 garage/HUD; P04 progression schema and runtime verification pending.

- [x] 0.0.67: four-world progression and backward-compatible save/journal codecs; Vulcanis geometry, heat, V04 combat and routing pending.

- [x] 0.0.68: Vulcanis ash/heat foundation and 16 surface pairs; V04 action consumers and P04 routing pending.

- [x] 0.0.69: Magma-Breaker four prototype action consumers; P04 career/HUD integration and engine verification pending.

- [x] 0.0.70: four-world career routing and V04 garage/HUD; P05 progression, water physics and runtime verification pending.

- [x] 0.0.71: twelve-slot persistence foundation with legacy compatibility; Pelagia water physics, V05 and future dealer offers pending.

- [x] 0.0.72: Pelagia geometry and planar water physics foundation; V05 actions and career integration pending.

- [x] 0.0.73: Hydro-Dart four prototype actions and guided-target disruption; P05 career/HUD integration pending.

- [x] 0.0.74: five-world career and V05 garage/HUD; P06 wind/lift foundation and UE verification pending.

- [x] 0.0.75: Aeolus planar wind and Gale-Phantom drive foundation; vertical lift and V06 combat consumers pending.

- [x] 0.0.76: Gale-Phantom four prototype action consumers and bounded vertical lift; P06 career/HUD integration pending.

- [x] 0.0.77: six-world career and V06 garage/HUD; P07 corrosion foundation pending.

- [x] 0.0.78: Corrosia environmental corrosion and Acid-Runner drive foundation; lingering corrosion and V07 actions pending.

- [x] 0.0.79: Acid-Runner four prototype action consumers; P07 career integration pending.

- [x] 0.0.80: seven-world career and V07 garage/HUD; P08 gravity foundation pending.

- [x] 0.0.81: Baryon variable gravity surface foundation and Gravity-Titan profiles; V08 action consumers pending.

- [x] 0.0.82: Gravity-Titan four prototype actions; P08 career integration pending.

- [x] 0.0.83: eight-world career and V08 garage/HUD; P09 organic terrain foundation pending.

- [x] 0.0.84: Mycelia organic terrain and spore impairment foundation; V09 actions pending.

- [x] 0.0.85: Spore-Stalker four prototype action consumers; P09 career integration pending.

- [x] 0.0.86: nine-world career and V09 garage/HUD, corrected projectile/hazard wiring; P10 canyon foundation pending.

- [x] 0.0.87: Rubicon terrain and pure jump/landing foundation; V10 action and swept movement integration pending.

- [x] 0.0.88: Canyon-Wraith action consumers and swept jump integration; P10 career routing pending.

- [x] 0.0.89: ten-world career and V10 garage/HUD; P11 low-gravity foundation pending.

- [x] 0.0.90: Selene-V lunar terrain and bounded flight/return foundation; V11 action consumers pending.

- [x] 0.0.91: Zero-G Striker four prototype actions and lunar flight initiation; P11 career routing pending.

- [x] 0.0.92: eleven-world career and V11 garage/HUD; P12 urban terrain foundation pending.

- [x] 0.0.93: Aethelgard urban terrain and full 12x12 profile matrix; V12 action consumers pending.

- [x] 0.0.94: Neon-Bastion action consumers; 48/48 authored. P12 career integration pending.

- [x] 0.0.95: twelve-world career and V12 garage/HUD; career completion milestone and technical stabilization pending.

- [x] 0.0.96: persistent career completion milestone and HUD; technical audit and viewport/engine validation pending.

- [x] 0.0.97: first movement/lifecycle audit fixes; continue combat dispatch, geometry and persistence audit.

- [x] 0.0.98: typed combat dispatch and trap/projectile audit; geometry and persistence audit next.

- [x] 0.0.99: geometry and pickup clearance audit; persistence, HUD and compilation audit pending.

- [x] 0.0.100: persistence and recovery audit; HUD and compilation audit next.

- [x] 0.0.101: adaptive HUD and scrollable garage; compilation audit and engine verification pending.

- [x] 0.0.102: compile-readiness pass and stronger source checks; real UE 5.7 build remains required.

- [x] 0.0.103: local UE build/automation harness; execute on provisioned Windows x64 UE 5.7 host before claiming compilation.

- [x] 0.0.104: canonical driver catalog and rival modifiers; offense behavior, player selection and persistence next.

- [x] 0.0.105: all six driver attribute consumers and session-local driver cycling; persistent selection and pre-race choice next.

- [x] 0.0.106: persistent driver selection and save migration; pre-race selection next.

- [x] 0.0.107: pre-race driver selection and explicit confirmation; rival AI refinement next.

- [x] 0.0.108: driver-specific pace, braking and combat preferences; pickup targeting and overtaking next.

- [x] 0.0.109: need-aware rival repair/recharge targeting; active overtaking next.

- [x] 0.0.110: active rival passing foundation; position-aware strategy and integration tuning next.

- [x] 0.0.111: position/lap-aware rival decisions; continuous sector ranking and defensive lane strategy next.

- [x] 0.0.112: continuous sector ranking; defensive lane strategy and integration tuning next.

- [x] 0.0.113: defensive rival line selection; integration audit, AI planning cost and route recovery next.

- [x] 0.0.114: AI planning cost and lifecycle audit; route recovery and integration checks next.

- [x] 0.0.115: checkpoint-aware route recovery foundation; corner transition and integration audit next.

- [x] 0.0.116: centerline lookahead and corner recovery improvements; generalized track definition and integration next.

- [x] 0.0.117: generalized planar track definition for gate geometry and ranking; topology validation, road mesh/collision and route integration next.

- [x] 0.0.118: procedural planar road and barrier builder foundation; topology/width parity and opt-in runtime track integration next.

- [x] 0.0.119: opt-in Desert nonrectangular development track; arbitrary-track recovery and clearance validation next.

- [x] 0.0.120: defined-road navigation and recovery; width parity and generic tactical diversion integration next.

- [x] 0.0.121: defined-track tactical AI integration; width parity and topology validation next.

- [x] 0.0.122: conservative gate width and topology validation; varied-width prototype layouts and pickup clearance next.

- [x] 0.0.123: Desert width variation and defined-road randomized pickups; Glacies prototype and shared world selection next.

- [x] 0.0.124: Glacies defined-world prototype and shared catalog; surface presentation and world-specific zones integration next.

- [x] 0.0.125: defined environment zone geometry and classification; localized physics integration and surface materials next.

- [x] 0.0.126: localized Glacies ice handling; Bog-Prime defined course and mud integration next.

- [x] 0.0.127: Bog-Prime defined track and local mud; Vulcanis defined course and heat integration next.

- [x] 2026-12-15: User-approved baseline migration to UE 5.9; project association, native build and test guards, discovery and script fixtures updated. Native build, plugin integration and packaged gameplay still pending.

- [x] 2026-12-16: Owner-reported UE 5.9 local interactive race startup, controller/buttons and lap counter working; native automation/package evidence not supplied.
- [ ] Vulcanis defined prototype: eight segments and eight gates; three localized heat zones with existing vehicle-specific heat protection, isolated development selection; authored source and tests, native and CI validation pending.

- [x] Vulcanis source and portable C++ CI passed (runs 49680814267 / 49680814349); native playtest pending.
- [ ] Pelagia opt-in defined prototype: nine-segment/nine-gate lagoon circuit, two shallow and two deep water zones; shared live-position water physics/action context for player and rivals. Planar prototype only; new CI and native tests pending.

- [x] Pelagia source and portable C++ CI passed (runs 49681295420 / 49681295273); native playtest pending.
- [ ] Aeolus opt-in defined prototype: ten segments and gates, four alternating crosswind zones, deterministic gusts and existing chassis exposure; shared live environment data for Pelagia/Aeolus. Planar prototype; CI and native testing pending.

- [x] Aeolus source and portable C++ CI passed (runs 49681742398 / 49681742418); native playtest pending.
- [ ] Corrosia opt-in defined prototype: ten segments and gates, two acid pool and two corrosive mist sections, existing vehicle-dependent corrosion and active defenses, height limits preserved. CI and native testing pending.

- [x] Corrosia source and portable C++ CI passed (runs 49682175451 / 49682175419); native playtest pending.
- [ ] Baryon opt-in defined prototype: ten segments and gates, two high-gravity and two low-gravity zones, common location query for drive tuning, HUD and AI special; existing Gravity-Titan stabilization and legacy arcade factors retained. CI and native testing pending.

- [x] Baryon source and portable C++ CI passed (runs 49682667634 / 49682667659); native playtest pending.
- [ ] Mycelia opt-in defined prototype: ten segments and gates, organic floor and spore zones, two alternating blocking root obstacles, pickup clearance and shared local surface/spore effects. CI and native testing pending.

- [x] Mycelia source and portable C++ CI passed (runs 49683180189 / 49683180203); native playtest pending.
- [ ] Rubicon opt-in defined prototype: eleven segments and gates, three gravel sections and three blocking canyon rocks; shared obstacle/pickup plan and local gravel drive tuning; existing V10 jump/landing/defense and AI probes retained. CI and native testing pending.

- [x] Rubicon source and portable C++ CI passed (runs 49683675027 / 49683675007); native playtest pending.
- [ ] Selene-V opt-in defined prototype: eleven segments and gates, two .16g and two zero-g zones, ambient .35g, four blocking meteor obstacles, shared local gravity for flight, HUD and drive; existing V11 launch/return and AI retained. CI and native testing pending.

- [x] Selene-V source and portable C++ CI passed (runs 49684117679 / 49684117776); native playtest pending.
- [ ] Aethelgard opt-in defined prototype: twelve segments and gates, two expressway and two slick sections, four paired urban barriers, shared local urban grip and pickup clearance; existing Neon-Bastion actions retained. All twelve defined courses now authored; CI and native testing pending, menu/career routing not yet migrated.

- [x] Aethelgard source and portable C++ CI passed (runs 49684643773 / 49684643788); all twelve authored geometry prototypes pass portable checks.
- [ ] Development Race Setup menu: independent world/vehicle/driver selection, 12 entries each, retained across menu return/restart, unchanged direct smoke launches and career unlock/save isolation. CI and UE input/viewport tests pending. Career defined-world routing is a separate next step.

- [x] Development Race Setup source and portable C++ CI passed (runs 49685137368 / 49685137171); native playtest pending.
- [ ] Career now resolves the same twelve defined circuits only after existing profile access validation; no save schema change, no development override, and preserved independent driver/vehicle choices and world settlement. Authored UE full-progression geometry/access regression; native execution pending.

- [x] Career defined circuit source and portable C++ CI passed (runs 49685570850 / 49685570779); native career regression pending.
- [ ] Defined AI route chords now reject authored obstacle bounds, permit bounded alternate targets and preserve reverse recovery when no route is found. Portable closed-loop single-car trial extended from 3 to all 12 circuits (three laps, static obstacle collision, motion feedback); CI result pending. Not a complete environmental/combat or UE race simulation.

- [x] All twelve single-car closed-loop trials passed (36 laps, zero blocked motions, zero route-recovery ticks; portable run 49686020141, source run 49686020207).
- [ ] Extend portable four-car traffic harness to every defined circuit, retain separate P01 combat regressions; authored obstacle-aware probes, passing chord clearance, swept obstacle contact and missing-route recovery. Require all four finishers and unique ranks per circuit. CI pending; no full environment simulation or UE collision claim.

- [x] All twelve four-car traffic trials passed (48 finishers, 144 laps, unique ranks, 3,917,180 assertions across full suite; run 49686467096; source run 49686467474). Rubicon recorded 497 blocked motion ticks across two cars; all recovered and finished.
- [ ] Extract exact existing local surface composition into production/portable shared helper. Sample grid and zone midpoints for all 12 chassis and 12 drivers on every world; verify finite positive drive parameters, single-step integration, repeatability and specialist proportional grip advantages. CI pending. No new mixed-car full race, wind/status/vertical simulation or final balance claim.

- [ ] Mixed four-car race matrix on all 12 worlds: home specialist plus three visitors, independent driver rotation, production local-surface composition each step, deterministic wind and timed environmental spores. Baseline identical-car and P01 combat regressions retained. Require 48 mixed finishers/144 mixed car-laps, unique ranks, zone and relevant effect exposure. CI pending. Heat/corrosion health, special actions, vertical movement, and UE collision remain outside this mixed planar suite.

- [x] Local surface profile matrix passed (7,344 samples; 3,984,112 assertions across suite; run 49686986742 / source 49686986825).
- [ ] Defined heat uses legacy vertical limits 0–300 cm. Portable controlled exposure tests for all chassis on P04/P07, guard mitigation/expiry and exact uncredited environmental respawn; controlled special action scenarios for twelve chassis including lift and jump/return. This is not a full mixed damage/flight race; actual UE sweeps and action dispatch remain untested. Mixed traffic run still pending at commit time.

- [x] Mixed four-car environment handling matrix passed on all 12 worlds (48 finishers, 144 laps, 7,069,105 assertions overall, portable run 49687407174/source 49687407101). Home chassis won all scenarios but always started first; not a controlled balance result.
- [ ] Two additional mixed full-distance traffic trials on Vulcanis and Corrosia include post-motion heat/corrosion, specialist shields with finite charges, environmental deaths, exact one-second respawn with unchanged checkpoint progress, and zero kill credits. Require all eight finishers and unique ranks. Controlled guard sample reset corrected a test-only resource exhaustion; latest rerun pending. Mixed projectile/hazard combat and 3D flight remain separate.

- [ ] Career and free development Race Setup now share a deterministic three-rival catalog selection excluding the player chassis and driver independently, with home chassis preferred if not already driven by player and placed at the rear. Circular adjacent visiting chassis are a provisional fixture choice, not opponent unlocks or final race balancing. Direct/smoke fixtures unchanged. Portable exhaustive 1,728 selection cases plus invalid input checks authored; native execution pending.

- [ ] Native full-race smoke accepts all twelve defined worlds and records world in success marker. Optional sequential PowerShell matrix with per-world timeouts and CSV results, preserving default P01 and startup smoke. Actual UE execution pending. Portable CI optimized (-O2, strict warnings retained), bounded 15-minute timeout because expanded race suite outgrew five-minute budget.

- [x] Optimized portable suite passed (7,529,834 assertions; 1,728 roster cases; 26 environmental destructions and matching respawns; all eight damage-race finishers). Source/Windows script checks passed at 6d30277792166a8823aa1b4366fbd09275ffdde6 (runs 49689321211 / 49689321269 / 49689321225).
- [ ] Main menu exposes CAREER entry via fresh absolute map travel. Return to development menu from driver selection, save error or completed/aborted career race on generated map. Existing profile format, unlocks and development settings unchanged; no live-race exit. Portable and native menu-state regression extended; actual travel/save behavior requires UE playtest.

- [x] Career entry menu source and portable checks passed at 3e1a547fd45414432d70091ec607289e8bba4c3c (49689816774, 49689816746).
- [ ] Career pre-race selector after driver confirmation. Latest unlocked world as default, owned starter vehicle by default, both independently navigable through the existing access gate, no schema or ownership changes. Portable selection regression across 12 unlock patterns and native actual career progression test authored; UE playtest pending.

- [x] Pre-race career selector portable and source checks passed (7,530,063 assertions; runs 49690311338 / 49690311347).
- [ ] Pre-race garage/dealer page browses all twelve chassis and four upgrade categories. Existing transactional purchase API, qualification and ownership rules, explicit confirm with release gate, no new prices or save schema. Returning preserves race selection; newly purchased chassis becomes selectable. Portable menu regressions authored; native UI/persistence execution pending.

- [x] Pre-race garage menu portable/source checks passed (7,530,088 assertions; runs 49690767370 / 49690767590).
- [ ] Career result page presents rank/lap times/points/credits/save confirmation; R/Menu returns to the shared pre-race selector and garage after cleanup, preserving authorized world/vehicle. No post-finish purchase polling; in-memory pending finish prevents map exit until retried. Added portable resume checks and native isolated disk purchase/reload regression. UE execution pending.

- [x] Unified result/next race portable and source checks passed (7,530,094 assertions; runs 49691217873 / 49691217970).
- [ ] Show newly unlocked planet only after successful result settlement, default next selection to newly unlocked world (retain owned vehicle), preserve selections when returning from driver change. Replay does not create another unlock, no P13, failed save never advertises an unlock. Portable exhaustive transition tests authored; UE playtest pending.

- [x] Career advancement source and portable checks passed (7,530,770 assertions, runs 49691626639 / 49691626666).
- [ ] Read-only galactic progress screen from race setup: all twelve planets, raw points, capped visual progress, locked/available/qualified state and home-chassis ownership, total qualified/owned counts and credits. No save mutation or race start. Preserve selection on return, release-gated navigation; portable regressions authored. Native rendering pending.

- [x] Galactic progress portable/source checks passed (7,531,718 assertions; runs 49692129838 / 49692129874).
- [ ] Generated-map local career pause on ESC/View during countdown or race. Existing coordinator stops stepping vehicles/projectiles/hazards; career uses shared audio/display/camera settings. Restart or return to main requires separate confirmation; abort does not settle ledger, pending finish cannot be discarded. Portable confirmation/release regression and native abort/restart ledger test authored. UE input, audio, HUD and actual pause timing pending; cosmetic world-time effects are not frozen.

- [x] Career pause menu portable/source checks passed (7,531,735 assertions; runs 49692615605 / 49692615344).
- [ ] Native FullCampaignPersistence regression authored: isolated temporary profile, all twelve worlds, sixty simulated settled wins, twelve aborted attempts, eleven purchases, twelve engine upgrades, independent drivers, authorized track and roster selection, duplicate settlement rejection, exact reward accounting and per-world reload. Existing Test-Editor runner discovers it automatically. This tests campaign persistence inside Unreal automation, not sixty driven races. UE execution pending.

- [ ] Original primitive chassis silhouettes for all 12 vehicles: catalog-driven hulls, wheels, track/skid/hover modules, distinct equipment and provisional body/accent palettes, grid-slot marker. Fixed 32-component mesh pool per pawn, no collision changes; unused slots have no mesh. Portable geometry/count regression authored. Native rendering, material support, visibility, performance and approved final art reference review pending. These are not final models or moving suspension/weapon geometry.

- [x] Chassis geometry portable/source checks passed (7,532,510 assertions; runs 49693537252 / 49693537109).
- [ ] Twelve distinct nonblocking primitive world scenery themes and road/ground/wall palettes: deterministic roadside formations, outside full road footprint plus 350 cm margin, bounded 192 parts and at most nine instanced groups per track. Existing road, zones, obstacles and checkpoints unchanged. Portable clearance/count/determinism tests authored; native art, lighting, occlusion and performance pending. Not final landscape assets.

- [x] World scenery portable/source checks passed (7,539,835 assertions; runs 49693944728 / 49693944754; 58–128 parts per world).
- [ ] Twelve distinct provisional world lighting profiles: directional light, four track-distributed unshadowed fill lights, capped low-opacity distance fog (none on Selene-V). No additional per-frame updates, geometry or gameplay changes. Portable parameter and fill-placement regression authored. Native appearance, exposure, fog API compilation and GPU performance pending; no claim of validated visibility or actual weather.

- [x] Lighting profile portable/source checks passed (7,540,147 assertions; runs 49694349176 / 49694349211).
- [ ] Prototype ambient particles for eleven atmospheric worlds; Selene-V has none. Bounded deterministic wrapped field near player (maximum 96 instances, one mesh group, updates capped at 20 Hz), race coordinator only updates during active simulation and skips smoke modes. No collision, no gameplay events or damage changes. Portable bounds/determinism tests authored; actual appearance and CPU/GPU cost pending. Not Niagara or final weather.

- [x] Weather portable/source checks passed (7,559,643 assertions; runs 49694787392 / 49694786998).
- [ ] Cosmetic drivetrain animation: rotating wheel tread markers, sliding track surface markers and speed-dependent thruster nozzle pulse. Signed committed swept displacement drives markings; reverse reverses rotation, no movement means no rotation. Reused bounded component pool, transforms capped at 30 Hz, reset on restart/respawn, skipped in native smoke. Portable pose/invariance tests authored. Native appearance and performance pending; not skeletal suspension, animated full track belts or physical thrust.

- [x] Drivetrain animation portable/source checks passed (7,560,499 assertions; runs 49695240603 / 49695240470).
- [ ] Prototype action cues for all 48 chassis-slot combinations using existing accepted action broadcast and effect state. Four reusable nonblocking meshes per pawn; short forward/rear flashes, special and defense markers, duration and early consumed guard respected; clear on reset/death, do not reveal cloaked rivals. Portable profile/timing tests authored. Native material, visibility, performance pending. These are local cues, not final projectile trails, full shields, or a change to weapon geometry.

- [x] Action cues portable/source checks passed (7,561,173 assertions; runs 49695696624 / 49695696582).
- [ ] Nine projectile appearance profiles with three short noncolliding rolling trail segments per projectile, sampled from committed flight, discarded on destruction/expiry or discontinuity. Projected confirmed hit, destruction and respawn bursts also enabled in career; separate existing development tags/map unchanged. Portable history and burst geometry tests authored; actual renderer, material colors, GPU/CPU cost and native compile pending. No changed damage, sweeps or respawn timing; not final particle explosions.

- [!] Projectile visual source check passed; portable run 49696144798 failed on GCC maybe-uninitialized in history indexing. Reworked fixed newest-first initialized history and explicit index bounds, no warning suppression; retest pending.
- [ ] Ground visual prototypes: bounded 12-mark pool per pawn, moving/braking ground marks, dust, snow, mud, spray, ash/spores/mist with short lifetimes; skip stationary, airborne and hover vehicles, clear on cloak/death/restart; sample existing ice/mud/water state and world palette. Cosmetic only, no collision, no changed driving or damage. Native appearance and performance pending; not continuous decals or fluid simulation.

- [x] Corrected projectile trail bounds and ground effects passed source and portable checks (7,561,938 assertions; runs 49696603929 / 49696604008).
- [ ] Original procedural mono PCM engine timbres for all 12 chassis and 48 chassis-slot sound variants, effect-family selection, speed-dependent pitch, deterministic synthesis and cache invalidation when changing chassis. Existing local volume/pause/death lifecycle retained; headless full-race audio disabled. Portable PCM determinism, duration, level and identity checks authored. Native listening, seam quality, mix and audio performance unverified; opponent spatial audio, ambient planet loops and music integration remain open.

- [x] Vehicle sound source and portable checks passed (7,562,348 assertions; runs 49696973492 / 49696973603).
- [ ] Original procedural world ambience: eleven bounded deterministic two-second PCM noise/rumble textures, silent atmospheric layer on Selene-V. One local ambient stream independent of the engine, follows master audio settings, stops on pause/race end/world change, survives vehicle respawn, no additional rival streams. Cache per world, no external recordings. PCM identity, levels, seam endpoints and silence checks authored; native listening, mixing, pause and stream performance pending.

- [x] World ambience source and portable checks passed (7,562,469 assertions; runs 49697396667 / 49697396693).
- [ ] Local rival audio: attached spatialized engine and accepted action streams, planar gain falloff to zero at 35 m, hidden/cloaked/dead rivals suppressed, one engine and up to four one-shot components per racer. Pause stops all racer streams and resume reapplies local master setting; no new rival ambience. Distance gain regression authored. Native spatialization API, actual pan/mix, cleanup and performance pending; not networked audio or full acoustic occlusion.

- [x] Rival audio portable/source checks passed (7,566,478 assertions; runs 49697826887 / 49697826908).
- [ ] Audio mixer settings page: independent engine, effects, ambience and reserved music channels, 10% directional adjustments, master volume retained. V2 CSV settings atomically decoded with backward-compatible v1 migration and range checks; player and rival use listener channel mix. Muting engine does not mute weapons. Music level is stored but no music playback installed yet. Portable navigation, migration and gain checks authored; native UI/audio validation pending.

- [x] Audio mixer source and portable checks passed (7,566,634 assertions; runs 49698363572 / 49698363671).
- [ ] Local soundtrack player: scan ignored Saved/Music for WAV PCM16, bounded RIFF parser, alphabetical repeat, skip invalid tracks, one current file and limited queued PCM, music/master gain, pause/resume and race lifecycle. Portable parser and playlist index checks authored. The original Godot external MP3 workflow is not copied verbatim; local WAV conversion needed. No user audio available in UE repo; no files copied or public music release. Native stream playback, transition timing, I/O stutter and packaged path pending.

- [x] Local WAV playlist source and portable parser/index checks passed (7,568,935 assertions; runs 49698807773 / 49698807886).
- [ ] Original Canvas menu art: top-down catalog-derived chassis schematics and twelve planet palette discs on main menu, test setup, career selection and garage; planet discs in career overview. No additional image assets, no changed commands, access gates or save data. Portable preview bounds/order tests authored. Native screen layout, text sizes and actual appearance remain pending; not final vehicle portraits or 3D showroom.

- [x] Menu schematic source/portable checks passed (7,569,802 assertions; runs 49699151556 / 49699151525).
- [ ] Driver menu redesigned with six signed modifier bars (zero center), retained exact 72 canon values and existing strength/weakness text, signature chassis and home palette previews. Four base loadout rows for selected chassis in garage and race selection, sourced directly from action/effect catalog and default resource configuration; actual race cooldowns can differ by driver/upgrades. No altered selection, prices or gameplay. Portable identity/bounds checks authored. Native text fit, menu rendering and final portraits pending.

- [x] Driver/loadout UI source and portable checks passed (7,570,476 assertions; runs 49699616081 / 49699616187).
- [ ] Unified race HUD for career and development: planar speed, prominent rank/lap, live hull band, four action cards with catalog identity/charges/cooldown and EMP/empty/inactive states, shared minimap and checkpoint markers, bounded condition list and credit panel. No changed race or reward logic. Removes legacy text-only career race HUD and unreachable fallback garage drawing; active pre-race garage and result pages retained. Layout tests across six resolutions authored. Native text fit, actual rendering and compile pending.

- [!] Unified HUD source checks passed (49700075780); portable compile failed because the test-only FMath shim lacked FloorToInt (49700075798). Added exact std::floor adapter; no game math changed. Retest pending.
- [ ] Native integration preparation: verified career campaign/abort/garage test APIs against CareerProgress, CareerRaceSession and transaction implementation; verified smoke flags and track node getter; use explicit Track.Get() validity check and omit weather particle allocation in both headless smoke modes. Added RagingRacer.Presentation.NativeValueTypes to exercise HUD, driver/loadout schematics, PCM synthesis and settings with actual UE types on next local run. Source review is not an Unreal build. Native compile, automation suite, 12-world smoke and visual/audio tests still required.

- [x] Corrected HUD source and portable checks passed (7,570,700 assertions; runs 49701160085 / 49701160042).
- [ ] Interactive launch diagnostics now distinguish menu initialization from valid four-racer fixture initialization on any P01-P12, reject later runtime errors, record observed worlds and never set runtimeVerified based solely on markers. Native startup/full-race gates remain unchanged. Mock PowerShell log tests authored; CI pending. Free soundtrack file buffer on track stop. Local UE 5.9 build and manual acceptance still required.

- [x] Interactive launch diagnostics source and Windows script checks passed (49701532062 / 49701531976); 93 declared native tests detected, not executed in UE.
- [ ] Playtest support tooling: local whitelisted diagnostic ZIP with manifest, latest run per stage, explicit exclusion of career/music, 64 MiB per-log limit and reparse-point checks. Mock filesystem regression authored. Private C++ changes now trigger the portable workflow too. No gameplay source changes in this revision; local UE 5.9 playtest remains the release gate.

- [x] Playtest support tooling verified on candidate efa1f1eb6cb2955bc50a9baf5f5ab98cbf7d86b9: source run 49702344567, Windows script run 49702344894 (including diagnostic archive exclusion/selection mock test), portable run 49702344670 (7,570,700 assertions). No native UE build or new practical race confirmed. Freeze this exact source revision for the second local playtest; further gameplay changes require its native build and acceptance feedback.

- [x] Corrected second candidate c2af20d: owner reports game works, identifies legacy single-tier upgrade cap. Owner approves five tiers and requests batched rather than per-change manual testing.
- [x] Five-tier upgrade source and portable CI passed (49779262425 / 49779262462); native tier tests remain pending.
- [ ] Garage portfolio: per-category five-segment bars, affordability/status, installed upgrade value and remaining upgrade cost; galactic overview shows per-owned-chassis and campaign-wide tiers out of 240. Read-only derived view, no new save fields. Added portable pricing, portfolio, maximum and driving multiplier assertions. CI/native validation pending; batch with later changes.

- [x] Garage portfolio source and portable C++ CI passed (49779754293 / 49779754214); native UI pending.
- [ ] Chassis detail pass: twelve model-specific front/rear lamp pairs, metallic wheel hubs and tracked side plates. Shared schematic colors, bounded 40-component noncolliding pool, geometry/preview regression assertions. No physics, canonical weapons, collision, active effects or actual dynamic lights changed. Original primitive placeholder art; native visuals and performance pending.

- [x] Chassis detail source and portable C++ CI passed (49780258118 / 49780258200); native presentation pending.
- [ ] Cosmetic drive animation: front wheel and hub steering with shared pivot and eased input, outside wheel markings follow signed travel and steering, rear lamp geometry expands under braking. Uses existing 30 Hz cosmetic update, no extra components or physical changes. Portable regression covers signed travel, steering bounds, reversals, brake scaling and invalid input; native rendering pending.

- [x] Steering/braking animation source and portable CI passed (49780724754 / 49780724752); native visuals pending.
- [ ] Damage presentation: normalized 50%/25% hull thresholds darken original paint on band changes, emit rising gray/dark smoke from existing 12-mark pool, restore paint on repair band change/respawn, hide/clear marks with existing cloak and lifecycle rules. Health bars on visible racer tags; eight bounded projected debris streaks during confirmed destruction. No additional actors, collision, damage or economy changes. Portable tests authored; native material, rendering and performance checks pending.

- [x] Damage presentation source and portable C++ CI passed (49781358321 / 49781358494); native presentation pending.
- [ ] World landmark layer: twelve canon-aligned landmark styles from dune ridges, glaciers, swamps and volcanic cones to raised islands, giant fungi, mesas, craters and ruined towers. At most 48 extra visual instances within the existing 192-part/9-group scenery budget, deterministic placement and whole-road footprint clearance. Extended portable and native-value tests; rendering, sightlines and performance not measured in Unreal.

- [!] Landmark source checks passed (49781842386), portable compilation failed (49781842231): test FVector shim lacks unary minus. Replaced three unary negations with equivalent signed scalar products; no intended geometry change. Retest pending.
- [ ] Track guidance: regular contrasting wall-top reflectors and paired orange approach markings, start-grid strips derived from actual validated starting positions, three nonblocking instanced groups and bounded 160-mark plan. Existing checkerboard/checkpoint chevrons, track collision and race rules unchanged. Twelve-world portable geometry assertions added. Native readability and rendering pending.

- [x] Corrected landmark and track guidance source/portable CI passed (49782431670 / 49782431223); native visuals pending.
- [ ] Rival combat resource policy: reserve last 1–2 forward charges according to existing driver preferences unless close, closing quickly or target hull is critical. Defense checks credible visible forward threat, remaining ammunition, facing, cooldown, direction and existing damage/effect family; environmental and collision defenses retain their separate consumers. No player changes, driver stat changes or bonus AI resources. Portable and native policy regressions authored; actual race behavior and balance pending.

- [x] Rival combat policy source/portable CI passed (49782986186 / 49782986232); native combat behavior pending.
- [ ] Passing policy: predict other traffic in candidate lane at 0/.35/.70 seconds, reject approaching/crossing occupancy, prefer more clearance or shorter lateral shift in near ties, abort existing pass when health or forward clearance drops or straight horizon ends. Retain swept collision and road checks, side commitment and retry cooldown. Integrated same policy into portable traffic harness. No physical or driver-stat changes; CI and native balance pending.

- [x] Passing traffic prediction source/portable CI passed (49783485447 / 49783485904); native behavior pending.
- [ ] Rival resource decisions: independent front/rear ammunition deficits, increased critical repair urgency at <=25% health, existing rank/lap strategy weighting and 12% score preference for a previously selected valid pickup. Raw score threshold and road/sweep validation unchanged; value pickups still not deliberately targeted. Portable full-traffic harness uses independent ammo needs, added policy tests. No changes to pickup quantities, spawn rules, player rewards or vehicle stats. Native behavior/balance pending.

- [x] Rival resource policy source/portable CI passed (49783998244 / 49783998305); native behavior pending.
- [ ] Defined-course bend advisory: sector-constrained projection scans upcoming heading changes up to 2400 cm, including beyond a gate; provisional entry speed accounts for bend severity, nominal segment width, effective local grip/brake and existing driver/race braking margins. Caps requested speed only, disabled in route recovery and legacy routes. Added portable policy, closed-loop and traffic harness integration plus native-value tests; CI/native behavior pending.

- [x] Predictive bend advisory source/portable CI passed (49784605435 / 49784605494); native behavior pending.
- [ ] Driver-specific AI race preferences: twelve provisional personality profiles for additional overtaking closing-speed/horizon margins and repair/recharge priority. Aggressive drivers retain existing minimum safety checks, cautious profiles only add margins. Critical repair urgency cannot be reduced. Canonical 72 driver stats unchanged. Shared helpers exercised in portable traffic harness and native policy tests; CI/native balance pending.

- [x] Individual driver decision preferences source/portable CI passed (49785117079 / 49785117113); native behavior pending.
- [ ] Live timing HUD: current lap excludes grid approach, last and best completed laps, signed delta against previous best only after two valid laps, two-second rank change cue scoped to race GUID and simulation elapsed time. Existing conditions panel shifted down; nine-panel non-overlap checks at six viewport sizes. No changes to timing authority, scoring, saves or race simulation. Native visual verification pending.

- [x] Live timing and rank cue source/portable CI passed (49785693898 / 49785693944); native visual verification pending.
- [ ] Live standings sorted by authoritative rank for four entrants with driver short names, player highlight, lap/finished state; no hidden world position or health disclosure. Countdown lights, GO for 1.25 simulation seconds and final-lap notice for 2.5 seconds after actual lap start; existing finish screens unchanged. Extended twelve-rectangle layout checks and race-signal tests. Native readability and CI pending.

- [ ] Result screen classification: both career and free-race finish screens now display all four entrants with real recorded finish times for confirmed finishers, explicitly labelled unfinished order at race closure for others. Victory title for first place, existing rewards/save/retry and navigation unchanged. Wider two-column result layout and tests for frozen finish state and viewport fit. Prior live standings source CI passed (49786485165); portable 49786485073 still running at time of edit. New CI/native verification pending.

- [x] Result classification source/portable CI passed (49786708201 / 49786708417); native rendering pending.
- [ ] Local race announcement sounds: five additional original short PCM sweeps for position gain/loss, final lap, finish and victory; rank stability .35 s, rank-cue interval 1.5 s, final-lap priority and per-race reset. Existing countdown/GO, effects mixer/mute and one-shot budget retained; finish plays after idempotent teardown. Portable event and PCM checks plus UE test authored. Native audio and CI pending.

- [!] Announcement source checks passed (49787279899); portable compile failed (49787279992) on mixed int/double Max in test. Explicit integer conversion applied; retest pending.
- [ ] Driving audio: seven new original PCM effects for tire skid, gravel, mud, water, ice, tracks and collision. Local player surface selection uses existing world/vehicle/contact state, bounded speed/slip intensity and .45 s cadence, silent airborne/hover/lunar contact. Engine pitch and gain use smoothed throttle/brake plus existing chassis speed/pitch profile for all audible racers. Confirmed local collision cue uses existing deferred collision amount. Existing mixer, one-shot budget and smoke suppression retained. Portable and UE policy checks authored; native audio/balance pending.

- [x] Corrected announcement and driving audio source/portable CI passed (49787835477 / 49787835489); native playback pending.
- [ ] Camera presentation: smooth 90–96 degree FOV based on planar speed, existing speed-dependent lift retained, braking reduces lookahead by up to 25%. Brief bounded viewport-edge collision accent based on actual health loss from collision/obstacle/landing damage, no camera shake. Reset on camera mode/drive reset; both overhead modes and all controls unchanged. Portable camera tests expanded and native-value checks authored; CI/native visual verification pending.

- [x] Adaptive camera source/portable CI passed (49788275448 / 49788275317); native visual verification pending.
- [ ] Twelve provisional chassis finish profiles with shared menu/race color palette, individualized opaque glass proxy, metal and dark running gear tint, and requested body roughness/metallic values. Apply scalar overrides only if the existing dynamic material exposes exact named parameters, otherwise retain color-only fallback. Canonical body/accent colors, race marker, damage tint, geometry and physics unchanged. No new shaders, textures or actual transparent glass. Portable/native-value tests authored; CI/native material support and appearance pending.

- [x] Chassis finish profiles source/portable CI passed (49788811660 / 49788811495); native material support pending.
- [ ] Twelve track finish profiles: world-specific edge/center marking colors, optional road roughness/metallic scalars, and up to 128 subtle one-centimetre-thick surface accents in one additional nonblocking instance group. Road polygon corner clearance, gate and environment zone exclusion, deterministic placement. Existing zone overlays, collision, course geometry, lighting, and drive coefficients unchanged. No new textures or shader assets. Portable/native-value tests authored; CI/native appearance pending.

- [x] World track finish source/portable CI passed (49789327912 / 49789327822); native rendering pending.
- [ ] World light accents: twelve profiles, alternating tint on the existing four fill lights, slowly phased intensity modulation capped at +/-8% (period 16–26 seconds, no flashing); static lunar profile. Existing sun/fog, light placement/radius and physics unchanged. Updates limited to 10 Hz; no additional light components; dynamic updates suppressed in dedicated/smoke runs. Portable and UE value tests authored, CI/native appearance pending.

- [x] World light accents source/portable CI passed (49789816326 / 49789816291); native appearance pending.
- [ ] Weather motion: deterministic type-specific sway and size modulation, smooth size taper at wrapped XY/height boundaries, rain streaks aligned to falling velocity, dust/gust/ember/spore motion individualized. Existing per-world particle counts (max 96), one noncolliding instance group, 20 Hz updates, smoke/dedicated suppression and no lunar weather retained. No changes to weather gameplay or physics. Portable/native-value pose checks authored; CI/native appearance pending.

- [x] Weather motion source/portable CI passed (49790349217 / 49790349121); native appearance pending.
- [ ] Animated scenery details on Bog-Prime, Vulcanis, Pelagia, Corrosia and Mycelia: bounded vertical deformation of selected reeds, pools, low islands and fungal caps, anchored bottom and unchanged horizontal footprint. Up to 12 existing instances per track, distributed along candidate list, 10 Hz updates, no extra meshes, collisions, lighting or physics changes. Other worlds retain static landmarks and existing weather. Portable and UE value tests authored; CI/native appearance pending.

- [x] Animated planetary scenery source/portable CI passed (49790894698 / 49790894735); native appearance pending.
- [ ] Pickup presentation: distinguish gold rotating credit token, green cross and blue ammo pair using existing two mesh components; deterministic bounded hover and pulse at up to 20 Hz. Root/contact radius, random layout, collection eligibility and rewards unchanged. Confirmed local player collection notice in existing HUD banner for two simulation seconds, lower priority than race/save/respawn alerts; reset per race. No extra physics or audio changes. Portable/native-value tests authored; CI/native appearance pending.

- [x] Animated pickup presentation source/portable CI passed (49791462998 / 49791463023); native appearance pending.
- [ ] Animated action visuals: shared bounded temporal poses for all 48 canonical vehicle/slot profiles. Forward muzzle proxy recedes/shrinks, rear deployment proxy moves back/shrinks, specials pulse, defense proxy deploys. Additional cylinder/tint distinctions for single-hit, lock disruption and blast guards. Existing four mesh components, activation durations, effect cancellation, body/cloak visibility and collision unchanged. Portable/native-value tests authored; CI/native appearance pending.

- [x] Animated vehicle action visuals source/portable CI passed (49791954214 / 49791954095); native appearance pending.
- [ ] Nine projectile visual profiles with bounded core pulse and phase-offset trail width, preserving three existing trail segments and explicit independent sweep radius. Confirmed destruction cue gains two delayed fading world-projected shockwaves (24 sides each) within its existing .8-second lifetime. Existing cloak/event/cleanup rules retained; rename nested HUD Y to avoid shadowing. Portable/native-value tests authored; CI/native appearance pending.

- [x] Projectile and destruction presentation source/portable CI passed (49792549751 / 49792549122); native appearance pending.
- [ ] Eleven rear hazard appearance profiles using existing marker sizes, differentiated basic shape/color and one decorative noncolliding accent. Accent rotates and pulses after existing arming threshold, capped at 20 Hz and suppressed in dedicated/smoke runs. Root remains stationary at original spawn location; damage, lifetime, owner immunity, trigger radius, obstruction trace and single-use semantics unchanged. Portable/native-value tests authored; CI/native appearance pending.

- [x] Rear hazard visual profiles source/portable CI passed (49793027393 / 49793027044); native appearance pending.
- [ ] Read-only twelve-cell catalog strip in development race setup, career race selection and pre-race garage. Career states derived from actual overview rows (owned/available/locked and world qualified/available/locked), free setup clearly marked TEST. Selection highlight and text labels complement colors; existing controller navigation, selection gates, purchases and rewards unchanged. Footer layout adjusted. Portable/native-value tests authored; CI/native rendering pending.

- [x] Catalog status strip source/portable CI passed (49793557598 / 49793557503); native rendering pending.
- [ ] Read-only setup/garage performance panel: same base world, driver and upgrade composition as race drive tuning, speed cap, acceleration, grip, brake, weapon multiplier and incoming damage multiplier before other effects. Compare selected setup to stock home chassis on same world/driver, or selected owned chassis to next upgrade tier without purchasing. Explicitly excludes local zones, active abilities, status effects, individual weapon damage and measured race results. No economy/input changes. Portable all 1728 world/vehicle/driver combinations and native value tests authored; CI/native layout pending.

- [ ] Performance portable CI 49794166550 failed on -Werror=parentheses in test-only ratio expression (source 49794166516 passed); explicitly parenthesized without changing formula. Recheck full matrix.
- [ ] Read-only qualification goals from saved points, remaining points and minimum races at each podium rank, overview and saved result progress bar, distinct confirmed unlock panel. No change to qualification, settlement, pricing or career state. Static emphasis rather than timed unlock animation; portable/native tests authored. Native rendering pending.

- [x] Performance test correction and qualification goal source/portable CI passed (49794686939 / 49794686841).
- [ ] Track records foundation: bounded fixed integer millisecond timing for confirmed three-lap ranks 1–4, finish/win/podium counts, independent best lap/race and cumulative duration. Validate finite positive samples, lap count and sum <= elapsed (grid approach excluded from laps), reject invalid values without mutation. Portable/native-value tests authored. Not connected to live settlement or disk yet.
- [ ] Record integration gate: inspect pending journal byte contract and recovery tests first; carry optional timing through initial stage, sealed retry and replay, update exactly once alongside rewards in the candidate profile. Version snapshot and journal with independently encoded legacy fixtures; legacy records start unknown/empty, do not infer historical counts. Failed/missing timing must not deny legitimate rewards. Only publish records after durable save. Add HUD once this chain is complete; native UE verification required before calling records persistent.

- [x] Track record foundation source/portable CI passed (49795307845 / 49795307561).
- [ ] Persistence integration: career profile v6 adds twelve fixed 28-byte record aggregates; decodes v1–5 with empty statistics. Timed journal v4 adds two int32 millisecond fields (68 bytes including CRC); untimed records retain legacy format. Confirmed race timing flows through settlement, stage, sealed retry and replay. Duplicate race IDs cannot update statistics; invalid/missing timing does not deny points or credits. Native save migration, replay and transaction tests authored, execution pending. UI pending.

- [x] Versioned record persistence source/portable CI passed (49796097486 / 49796097578); native storage validation pending.
- [ ] Saved track records presentation: read-only per-planet personal best race/lap and timed finish counts on Galactic Progress, saved bests and finish/win/podium counts on confirmed career results. Guard against unavailable/blocked profiles; no fabricated legacy times, no free-race statistics, no new record claim on ties or invalid samples. Native layout and CI pending.

- [x] Saved track records presentation source/portable CI passed (49812288011 / 49812287945); native viewport pending.
- [ ] Live personal-best timing: frozen career baseline at successful race start, signed completed-lap delta, strict confirmed result accolades (first/race/lap/both), exact aggregate transition guard, ties neutral, legacy and free-race fallback. Portable/native-value regressions authored. Real sector comparisons require future sector timing data; CI/native pending.

- [x] Live personal-best timing source/portable CI passed (49813206666 / 49813206883); native viewport pending.
- [ ] Checkpoint split timing: bounded player-only cumulative gate samples, compare against one actual fastest completed lap in the current race. Invalid gate events never produce split data; first grid crossing excluded, strict faster-lap replacement, fresh race resets history. HUD displays current split or signed session reference delta independently of saved lap PB. No persistent sector history yet. Portable/native tests authored; CI/native pending.

- [ ] Checkpoint split portable CI correction: replace three unsupported TArray Reset calls; source previously passed (49813756510), portable failed (49813756659), retest pending.
- [ ] Persistent split reference foundation: 64 fixed cumulative millisecond entries, canonical empty state, nondecreasing samples, exact complete-lap time, mandatory layout revision and matching gate count. Invalid input preserves previous reference. Before storage integration, bind explicit track revisions to actual geometry, carry optional reference through atomic settlement/journal/retry/replay, and migrate old saves without inferring splits. No schema or runtime changes in this foundation.

- [x] Split correction and reference foundation source/portable CI passed (49814288927 / 49814288994).
- [ ] Persistent split reference integration: profile v7, journal v5, fixed-width validated fields; runtime captures fastest completed lap on quantized geometry revision; confirmed atomic settlement/replay/retry; compatible saved split HUD with session fallback. Legacy aggregate bests remain independent of captured split reference. Native codec/migration/replay/retry and portable regression checks authored. CI and UE pending; fingerprint collisions and physics-only changes not detected.

- [ ] Persistent split portable build fix (49815055888): use standard uint32_t from cstdint; source passed (49815055855). New CI pending.
- [ ] Clarify stored split reference versus aggregate PB in career setup and confirmed results. Native journal v4/v5 compatibility, size, duplicate replay and malformed count checks; portable optional timing and obsolete layout cases. No schema or economy changes. Native execution pending.

- [x] Persistent split compatibility/reference correction source/portable CI passed (49815529089 / 49815529056); native storage/viewport pending.
- [ ] Start presentation: three sequential red circular lamps, green release, bounded pulse and progress strip from simulation countdown/elapsed. No independent timer or change to input release, audio or race rules. Portable/native-value tests authored; CI/native appearance pending.

- [x] Start presentation source/portable CI passed (49816163415 / 49816163610); native appearance pending.
- [ ] Finish presentation: rank-specific 1st/2nd/3rd/4th result badge, animated checkered motif and bounded reveal, both career and free race, keyed to race identity and post-finish presentation time. No gameplay or settlement delay, no fake rival finish results. Native and portable value regressions authored; CI/native viewport pending. Physical podium/cinematic camera not implemented.

- [x] Finish presentation source/portable CI passed (49816805672 / 49816805918); native appearance pending.
- [ ] Confirmed podium HUD: three-step schematic (2/1/3), actual confirmed finishers only, empty slots marked OPEN, retain full four-racer closure order and unfinished status. Player highlight, shared career/free results, no new rank/settlement logic. Portable/native tests authored; CI/native appearance pending. Not a 3D ceremony.

- [x] Confirmed podium source/portable CI passed (49817472129 / 49817472233); native appearance pending.
- [ ] Finish camera pullback: 2.5-second smooth bounded overhead camera move, local player, no camera actor or control rotation change, real-time presentation only, restore driving pose on successful reset. Save-blocked finish skips animation. Portable/native-value tests authored; CI/native camera integration pending. Not replay or physical ceremony.

- [x] Finish camera source/portable CI passed (49818139145 / 49818139117); native integration pending.
- [ ] Gate decoration: cyan start/finish brackets, amber checkpoint brackets, bounded and deterministic, actual gate geometry and all-corner road clearance. Two noncolliding instanced groups on defined tracks, no race logic changes. Portable/native tests authored for twelve worlds; CI/native appearance pending.

- [x] Gate decoration source/portable CI passed (49822002077 / 49822004434); native appearance pending.
- [ ] Start zone lighting: two optional bounded-radius shadow-free local point lights, authoritative red/green/neutral/finish/off state, update only on state changes, skip smoke/dedicated rendering. No physics or save changes; portable/native tests authored. Native illumination/performance pending.

- [x] Start zone lighting source/portable CI passed (49822560060 / 49822560073); native illumination pending.
- [ ] Active checkpoint highlight: one optional noncolliding instanced overlay, accepted player checkpoint sequence only, cached validated footprints, update on transition; clear at finish/abort/reset. No proximity-based advancement or gameplay changes. Portable/native tests authored; CI/native visibility pending.

- [x] Active checkpoint highlight source/portable CI passed (49823183921 / 49823183890); native visibility pending.
- [ ] Wrong-way guidance: actual velocity against track tangent, suppress ambiguous corner/off-road/stationary samples, require 1.25 s continuous reversing, read-only HUD warning. Portable/native tests authored; CI/native driving and false-positive tuning pending.

- [x] Wrong-way guidance source/portable CI passed (49823872611 / 49823872374); native tuning pending.
- [ ] Checkpoint route distance: expected-sector centreline distance including lap wrap, explicit direct-distance fallback for unavailable projection, no changes to crossing/rewards. Portable/native tests authored; CI/native viewport pending.

- [x] Checkpoint route distance source/portable CI passed (49824439596 / 49824439686); native viewport pending.
- [ ] Checkpoint recovery guidance: valid on-road projection outside expected sector, return to checked approach point, orange minimap marker and warning precedence over wrong-way. No automatic driving or crossing changes. Tests authored; CI/native pending.

- [x] Checkpoint recovery guidance source/portable CI passed (49825108109 / 49825107996); native viewport pending.
- [ ] Active minimap route line: exact remaining centreline sector polyline with intermediate vertices and lap wrap, no chords across corners, hide on invalid projection/recovery/finish, bounded by node count. Tests authored; CI/native appearance pending.

- [x] Active minimap route line source/portable CI passed (49825736961 / 49825737006); native viewport pending.
- [ ] Speed-sensitive corner preview: next meaningful centreline bend, left/right, sharp warning and estimated distance, bounded horizon and no control effects. Portable/native tests authored; CI/native tuning pending.

- [x] Speed-sensitive corner preview source/portable CI passed (49826425490 / 49826425532); native tuning pending.
- [ ] Unified navigation frame: one nearest-centreline projection shared by distance, route, recovery, corner and wrong-way consumers; consistent lifecycle and precedence. Portable/native regressions authored; CI/native performance pending.

- [x] Unified navigation source/portable CI passed (49830482814 / 49830482943); native performance pending.
- [ ] Action HUD: active self-effect timer and context-blocked label; shared self-action prerequisites, preserved independent slot resources, EMP and inactive priority. Portable/native tests authored; CI/native UI pending.

- [x] Active-effect action HUD source/portable CI passed (49831231922 / 49831231937); native UI pending.
- [ ] Local action attempt feedback: independent per-slot one-second notice for actual local input edge, confirmed placement overlap and generic fallback, clear on lifecycle transitions. No action/resource changes. Tests authored; CI/native UI pending.

- [x] Local action attempt feedback source/portable CI passed (49859760083 / 49859760077); native UI pending.
- [ ] Local rejection audio: distinct empty/blocked synthesized cues, shared cadence, local input only, existing audio settings and one-shot budget. Portable/native tests authored; CI/native audibility pending.

- [x] Local rejection audio source/portable CI passed (49860385844 / 49860385714); native audio pending.
- [ ] Confirmed credit feedback: independent destruction/value pickup positive ledger deltas, short grouped notifications in existing credits HUD, no reward or save changes. Tests authored; CI/native layout pending.

- [x] Confirmed credit feedback source/portable CI passed (49861068918 / 49861068844); native layout pending.
- [ ] Shared reward statistics: live confirmed KO/value counts and matching career/free result breakdown directly from ledger summary; no new persistent fields. Tests authored; CI/native layout pending.

- [x] Shared reward statistics source/portable CI passed (49861631286 / 49861631326); native layout pending.
- [ ] Persistent career combat statistics: profile v8 and pending journal v6, captured per-world counts and credit source amounts, old formats retain unknown history, settlement/replay deduplication. Tests authored; CI/native save migration pending; career UI follows.

- [ ] Profile v8 portable test scope fixed (prior source pass 49862437959, portable fail 49862437664); full profile import checks in native suite, portable aggregate tests retained.
- [ ] Career combat overview: second read-only page with per-world source counts and credits, explicit unknown history, controller/keyboard page switching. CI/native pending.

- [x] Career combat overview and corrected portable test scope source/portable CI passed (49863015251 / 49863015274); native migration/layout pending.
- [ ] Combat-stat native persistence regression coverage: stale-write replay, idempotent retry, exact summary conflict, timed v6 and malformed data; reject invalid finish ranks. CI/native disk checks pending.

- [x] Combat-stat persistence regression source/portable CI passed (49863584178 / 49863584316); native disk tests pending.
- [ ] Career combat totals and coverage: captured/all settled counts, represented worlds, captured earnings and event totals, overflow checks. No schema change. CI/native UI pending.

- [x] Career combat totals source/portable CI passed (49864196824 / 49864196809); native UI pending.
- [ ] AI pickup decisions: critical repair priority over optional passing, grip-sensitive lateral pickup approach pace, unchanged safety/route checks; portable/native regressions authored. CI/native balance pending.

- [x] AI pickup decisions source/portable CI passed (49864890704 / 49864890733); native balance pending.
- [ ] AI acceleration abilities: validated straight horizon plus clearance, suppress optional boost during maneuvers/recovery; remove duplicate V03 defense request. Portable/native tests authored; CI/native balance pending.

- [x] AI acceleration ability policy source/portable CI passed (49865451871 / 49865452168); native balance pending.
- [ ] AI rear actions: reject recovery, reverse/near-stationary and airborne ground hazard deployment; retain projectile distinction and existing action validation. Tests authored; CI/native balance pending.

- [x] AI rear action context source/portable CI passed (49866097071 / 49866097819); native balance pending.
- [ ] AI defensive threat refinement: reject EMP-disabled and vertically separated potential attackers, preserve final charge for credible immediate opportunities, side scan stops only on success. Tests authored; CI/native balance pending.

- [x] AI defensive threat refinement source/portable CI passed (49866793006 / 49866792957); native behavior pending.
- [ ] Checkpoint navigation periodic sector correction: shared nearest interval mapping, preserve distance/recovery grace and reject invalid projection; tests across twelve worlds. CI/native UI pending.

- [x] Checkpoint navigation periodic correction source/portable CI passed (49867330692 / 49867330856); native UI pending.
- [ ] Shared expected-sector projection for AI straight/bend planning and rank interpolation; fix modulo horizon at tolerated gate boundary. Twelve-world regression coverage; CI/native pending.

- [x] Shared tactical projection source/portable CI passed (49868027535 / 49868027654); native behavior pending.
- [ ] AI route recovery uses the same accepted-sector coordinate, correct wrap-safe return direction and existing clearance checks; initial/closing gate regression across twelve worlds. CI/native pending.

- [x] AI route recovery sector consistency source/portable CI passed (49868667861 / 49868667440); native pending.
- [ ] Unconfirmed gate-plane reapproach: detect physical plane side despite clamped sector tolerance; preserve legitimate approach and scoring, twelve-world regression. CI/native pending.

## Combat and race feedback — 2026-12-17
- [x] Repair the portable caltrops build and display seven live race-time impairment countdowns, including oil. V07 displays a purge prompt when its special card is available. Source and portable CI passed on 401a197.
- [x] Share ground hazard impact rules and exercise the armed mixed field on P01–P12. Preserve the existing V01 stress races and separate environment and unarmed runs.
- [ ] Investigate specific AI opportunities before changing balance. Across local portable seeds 173, 17 and 42, all 12 chassis landed front and rear hits. Eight used their special and eight used active defense at least once. Specials absent from these mixed races were V01, V05, V06 and V12. Defenses absent were V04, V08, V09 and V12. Some require specific damage classes or collision events absent from this grid. Use controlled scenarios to separate missing opportunities from faulty decisions. The default CI matrix uses seed 173.
- [ ] In the next batched UE 5.9 playtest, verify condition label spacing, countdown pause, oil refresh, V07 purge availability under EMP, respawn cleanup, trap placement near barriers and obstruction of hits. The last owner-reported working baseline remains c2af20d. Keep that build and personal save backups.
- [x] V05 follow-up on Pelagia. Shared speed-deficit decision, active jet pacing on open water and coverage for dry road, traffic, braking, bend caps and charge use. All three local mixed runs triggered the HydroJet.
- [ ] Check the value of retaining later-lap charges before changing resource strategy. V01, V06 and V12 still need their own opportunity analysis. Include V05 timing on shallow and deep water at the next batched native test.
- [x] V01/V04/V12: replace throttle percentage heuristics with shared forward speed-deficit policy, retain clear route and per-chassis probe requirements; cover all three activations in the seeded armed mixed grid. Native playtest pending.
- [ ] V06 HoverLift opportunity analysis and lap-aware special charge conservation. Compare retained charges and actual outcomes before changing resource strategy; do not lower safety checks merely to force activation.

## Rival hazard navigation — 2026-12-19
- [x] Share entry and exit validation across runtime and portable race planning. Include arrival time for second-leg trap checks and release a held detour when the straight ends early, the route becomes invalid or the timer expires.
- [ ] In the next batched UE 5.9 run, check both sides of a two-waypoint detour at speed, including a late mine, a passing racer and a nearby checkpoint. Actual motion may differ from the constant-speed forecast.
- [x] Check V06 flight through landing and exit against the available straight. Check timed trap contact along V06 and V10 flight segments. The pre-change mixed-grid runs with pickup seeds 173, 17 and 42 saw one V06 lift in twelve starts. Do not treat activation alone as proof of a safe pass.
- [ ] At the next native batch verify ascent, touchdown, low-gravity jump arcs and interrupted flight. Portable traffic collision remains planar.
- [x] Use sustained clear-straight pace for V01 and V04 only. Compare elapsed time across three seeds against the same flight code. Rejected higher V12 pace after P12 regressions, including a trial with grip and lateral speed limits.
- [ ] Batch-test braking and traffic after active land boosts in UE. Investigate V12 losses on P12 separately from changes to charge conservation.

## Player combat readability — 2026-12-19
- [x] Add an on-course warning for the first visible hostile ground hazard, including non-damaging traps. Test timing, approach direction, vertical separation, obstruction and priority in portable code.
- [ ] At the next native batch check both camera modes, small screens and color-independent urgency. Verify a course change, flight, another racer consuming a mine, respawn and restart remove the cue. Check overlap with pickup and checkpoint labels.
- [x] Share live trap discovery within a fixed step and check the whole planned leg. Portable comparisons cover distant landings, both directions, arming, expiry and lane edges.
- [ ] Profile the native hazard pass on a busy grid, including a catch-up frame after a hitch. Verify firing and consuming a trap between steps in the same frame.
- [x] Cover a live trap outside the 16 m detour range but inside the high-speed acceleration path. Preserve the short steering horizon, arming and expiry checks.

## Reproducible race comparisons — 2026-12-19
- [x] Record actual special spends per lap, including cloak, and per-car trap contacts. Run selected armed planets with a fixed pickup seed. See docs/BUILD.md.
- [ ] Investigate MudSurge exit timing before changing V03. On P03 with seeds 17, 23, 42, 71, 173 and 612, applying the speed-deficit rule without the throttle floor lost 0.59 s on average. Also restoring pace with the base mud speed ratio lost 0.62 s. Retain the current rules.
- [x] Add an incoming projectile direction marker with guided lock feedback. Exercise curved paths, blocked segments, earliest threat and 24 screen directions at three scales.
- [ ] Verify projectile marker and actual hit side in UE for a side pass and two simultaneous shots. Check occlusion, breaking guidance, name-tag clearance and frame cost in the next native batch.

## Driver portraits · 2026-12-28
- [x] Rename D01 to Pippo in UE and show his portrait in career driver selection and free Race Setup. Preserve save compatibility.
- [ ] In editor and packaged builds, cycle D12 → D01 → D02 and back via gamepad, confirm the image appears only for Pippo and stays clear of text at 720p and 1080p. Confirm the saved selection and results screen.

## Crossfire · 2026-12-28
- [x] Support two independent player warnings, retaining the earliest projected shot and suppressing overlapping directions. Include opposite shots, blocked paths, lost projection, adjacent sectors and guidance in portable tests.
- [ ] Check both camera modes under real UE crossfire, including actor tag clearance and sweep cost with several guided salvos. Instrument before tuning the projection threshold.

## Race intervals · 2026-12-28
- [x] Add live checkpoint intervals and confirmed winner gaps. Cover out-of-order and reverse crossings, lapping, restart, exact ties and unconfirmed results.
- [ ] Verify alignment with the longest driver name at 720p. Check an overtake between two checkpoints and confirm both cars must pass the next checkpoint to update the interval.

## Circuit preview · 2026-12-28
- [x] Preview all twelve tracks in both race selectors. Test the course bounds, actual start position, total highlighted length and preview changes.
- [ ] Verify thumbnail text and highlighted row contrast on the 720p UE canvas with Pippo selected. Check planet, driver and vehicle switches separately.

## Fixed course obstacles on maps · 2026-12-30
- [x] Add collision-plan blocker markers to both race selectors and the live minimap, with projected positions, world-switch invalidation and four-world coverage.
- [ ] Native UE 5.9 verification at 720p/1080p: check visibility of nearby paired P12 blockers, route and driver portrait clearance, and stale marker removal when switching to P01.

- [x] Local source checks and strict C++20 portable suite passed (10,927,868 assertions; 98 added). All recorded race simulation output matched the starting revision. Six simulated map-bootstrap tests passed. Native UE remains unverified.

## AI RCS return safety · 2026-12-30
- [x] Share timed return sample traversal with portable tests; query the current race-step hazards before optional V11 rapid descent. Preserve existing native sweeps and player action.
- [x] Source checks; strict portable complete suite 10,928,011 assertions (+143); seed 17 four V11 grids 1,125,334 assertions. All recorded race simulation outputs unchanged from previous revision.
- [ ] Native verification: compare actual landings, collision interruption and trap arming/expiry, no automatic immunity or guarantee of safe natural descent.
- [ ] Next: investigate passing commitment losing its selected lead as lateral separation increases.

## AI passing commitment · 2026-12-30
- [x] Pin lead identity, retain lane target while alongside, clear on timeout/abort/reset; preserve safety checks and author portable/native automation cases.
- [x] Fix portable sphere-sweep numerical corner case exposed by seed 173 P10. Source and full strict portable suite passed (10,900,068 assertions); seed 173 P10 passed (332,740); four seed 42 races passed (975,930).
- [ ] Investigate P09 block steps in the matched-solver comparison (97 → 674). Instrument pass starts, completed passes and cancellation reasons rather than treating committed ticks as success. Native overtaking, traffic and balance checks remain pending.

- [x] Instrument portable pass start/end accounting and classify abort reasons. Seed 42 P09: 15 starts; 8 moving-traffic cancellations, 2 side-clearance, 2 detour, 1 route, 2 reset; zero observed clearance releases. Investigate lead vs third-party forecast before changing safety margins.
- [x] Strict full portable regression (10,900,546 assertions); all 428 pre-existing output lines byte-identical to the previous verified run after excluding diagnostic lines and aggregate assertion total. Separate P09 diagnostic experiment identified 7/8 traffic cancellations as the selected lead, 1/8 third-party traffic. No forecast tuning shipped yet.

- [x] Save the rejected committed-lead forecast to `experiment/committed-lead-forecast-20261230` (a0ac333), not main. Its full suite passed (10,906,263 assertions), but the default seed 173 armed P10 regression (758 → 1,598 blocks, +47.341 summed seconds) outweighed the seed 42 P09 improvement. Across both default mixed grids blocks increased 1275 → 1945. Retain the conservative forecast on main.
- [x] Add a strict comparison tool for complete matched `--mixed` logs with optional per-world block/time gates, synthetic negative-path tests and portable CI integration. This is diagnostic only; explicit experimental limits must not be interpreted as native or release acceptance.

## Off-map player locator · 2026-12-30
- [x] Add an explicit hollow off-map player bearing and restore the exact marker on re-entry. Use the existing visibility gate; preserve opponent and navigation behavior. Cover all twelve road maps, 24 bearings per world, invalid input and exact on-map regression.
- [ ] Native check at 720p/1080p for edge marker/legend clarity and re-entry/respawn, including a world switch. No gameplay or route-recovery change.
- [x] Strict complete portable suite passed (10,903,044 assertions, 2,498 added); all 532 pre-existing result/diagnostic output lines identical after excluding assertion summary. Source checks passed; native UE not run.

## Next native batch · 2026-12-30
- [x] Refresh the README verification boundary and preserve the original first-playable gate as historical baseline. Add [current native playtest checklist](NEXT_NATIVE_PLAYTEST.md) with safe isolated checkout/profile, build, targeted/full smoke matrix, manual controls/HUD/AI/career and evidence requirements.
- [ ] Execute on the owner's trusted Windows x64 UE 5.9 host and record the precise revision and actual results. Do not equate any previous portable run or owner report with current native compatibility.

## Whole-lap standings gap · 2026-12-30
- [x] Add a read-only signed gap in whole laps of accepted checkpoint progress when the last shared gate timestamp cannot be compared. Preserve existing seconds and unavailable labels; test positive, negative, multiple laps, closing the gap, unstarted/aborted and long gate counts.
- [ ] Native visual check at 720p and 1080p and lapping/rejoining run. No rank, scoring or persistent changes.
- [x] Strict complete portable suite passed (10,903,134 assertions, 90 added); all 532 previous result/diagnostic output lines identical excluding aggregate assertion total. Source checks passed; native UE not run.

## Lap checkpoint progress strip · 2026-12-30
- [x] Add a read-only current-lap checkpoint-sector progress indicator using actual accepted local player progress. Test gate counts 2/3/5/8/12/16/65, reverse/offline/wrong participant attempts, lap reset and finish. No checkpoint/scoring change.
- [ ] Native visual check at 720p/1080p, including short and long gate counts, countdown/restart and finish. Strip shows checkpoint progress, not physical distance.
- [x] Strict complete portable suite passed (10,905,746 assertions; 2,612 added); all 532 previous result/diagnostic output lines identical except aggregate assertion total. Source checks passed; native UE pending.

## Native smoke passing trace · 2026-12-30
- [x] Add an opt-in command-stage trace of start/end/changed commitment identity and first observed reason to full native race smoke. Retain all original safety decisions; no per-tick logging in normal play. Portable/native-value tests cover trace transitions; native execution remains pending.
- [ ] Inspect actual UE log events from P09/P10/P11 and correlate with native smoke progress and player observation. An observed clearance is not a confirmed rank overtake; lifecycle resets outside the command path may lack terminal events.
- [x] Strict complete portable suite passed (10,905,752 assertions, 6 added); all 532 previous result/diagnostic output lines identical except aggregate assertion total. Source checks passed. Native log integration unexecuted.

- [x] Support explicit full-suite comparison of the armed matrix, validate both grids and final PASS marker, preserve targeted mode, and add real full-output parser self-check to portable CI. All 12 Python tests (including map fixtures) passed; actual main logs matched with zero-tolerance gates, rejected experiment was flagged on P08/P10. No gameplay changes.

## HoverLift decision diagnostics · 2026-12-30
- [x] Record and account for V06 ready decision ticks in the portable armed fixture. Default seed 173 plus seeds 17 and 42 on P03/P06/P09/P12: 240,481 ready ticks; 240,469 rejected by approach conditions (command/clearance/speed), 11 by competing maneuvers only, one by flight route, none by activation and zero uses. These are repeated decision ticks, not obstacle encounters. This sample supports investigating decision timing before charge conservation.
- [x] Strict complete portable suite passed (10,905,760 assertions, 8 added); both additional four-world runs passed (1,112,378 and 1,115,028). All 532 prior result/diagnostic lines identical; armed 48-finisher comparison unchanged at zero tolerance. Source checks and 13 Python tests passed, including the new diagnostic line in the full-log parser.
- [ ] Next: isolate the overlap between the earlier brake/steering avoidance policy and the lift approach timing window using controlled fixtures. Check native hull/flight/landing separately. Do not remove emergency braking or spend charges solely to raise activation coverage; no new balance claim.
