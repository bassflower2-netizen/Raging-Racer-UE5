# Changelog
## 0.0.1
Initial UE5 source scaffold, pinned design reference, portable career scoring rule and UE automation test. No Unreal build executed. Public repo source checks only.

## Developer Skill v0.1.1
Recorded mandatory vehicle-specific forward weapon, rear weapon, active special and four face-button action slots. Fourth role and final assignments open. Documentation only; no gameplay version bump.

## Developer Skill v0.1.2
User confirmed X forward weapon, B rear weapon, Y special ability, A vehicle-specific active defense. All twelve vehicles require four active actions. Individual ability designs and gameplay implementation remain open.

## 0.0.2
- Previous source CI 49516466161 passed. Define 48 action identities and provisional special/defense effects, add lookup and source/UE automation regression. No effects implemented; UE compile unavailable.

## 0.0.3
Independent action charges, cooldowns, capped refill and inactive gating in C++; UE automation regression authored. Previous CI status could not be fetched (connector error); no UE compilation executed. Prototype settings shared across chassis, no effects yet.

## 0.0.4
- Source CI 0.0.2 and 0.0.3 passed (49517229697, 49517496358).
- Central Xbox/keyboard action mapping and authority-gated UE actor component with dispatch delegate. Input mapping automation test authored; actual pawn/input binding and effects not integrated. UE compilation remains unavailable.

## 0.0.5
- Source CI 0.0.4 passed (49518026476).
- Typed effect catalog covers all 48 actions; context validation for movement-dependent abilities and provisional effect durations. Source check and Unreal automation test authored. Actual effect execution and UE compilation pending.

## 0.0.6
- Source CI 0.0.5 passed (49518579217).
- Timed self-effect state integrated with action resource component, independent special/defense timers, context validation and one-use guard. UE regression authored; engine build and actual physics/effect consumers pending.

## 0.0.7
- Source CI 0.0.6 passed (49519744226).
- Implemented isolated typed active-defense damage rules and authoritative adapter; authored regression for every chassis, expiry, direction, one-use guard and non-immunity of targeting defense. Damage/health integration, targeting consumer and UE compilation pending.

## 0.0.8
- Source CI 0.0.7 passed (49520325407).
- Isolated vehicle health, capped repair, destruction, life ID and one-second respawn state preserving exact transform. Authored lifecycle regression. Provisional full-health respawn; player policy, actor movement, action gating, reward attribution, collision handling and UE build remain open.

## 0.0.9
- Source CI 0.0.8 passed (49520836990).
- Added authoritative combat lifecycle adapter; destruction disables actions, repair and damage; respawn emits stored transform for consumer and requires explicit re-enable. Source presence checks only; component integration test, actual pawn and Unreal build pending.

## 0.0.10
- Source CI 0.0.9 passed (49521389518).
- Isolated race reward ledger with target/life and pickup deduplication, separate rank points and credits, mode separation and single finish. Authored UE regression. No actual kill attribution, pickup actors, persistent settlement or UE build yet.

## 0.0.11
- Source CI 0.0.10 passed (49521923090).
- In-memory career progress: separate credits and per-world points, duplicate settlement protection, provisional P01–P03 qualification at 50 points. Authored UE regression for unlocks and invalid rewards. Session binding, vehicle ownership, persistence and Unreal compilation pending.

## 0.0.12
- Source CI 0.0.11 passed (49522454049).
- In-memory starter ownership, dealer offers and validated purchases for V02/V03, credit debit and career race eligibility. Authored garage regression. Prices and starter are provisional Godot reference values; save, UI, upgrades, session binding and UE compilation pending.

## 0.0.13
- Source CI 0.0.12 passed (49522996462).
- Per-vehicle workshop upgrades, four categories, validated purchases, independent levels and provisional multiplier helper. Authored UE regression for ownership, funds, category, duplicate purchases and chassis separation. No runtime stat application, persistence or UE compilation yet.

## 0.0.14
- Source CI 0.0.13 passed (49523517478).
- Career race session binds eligible world/vehicle, upgrade snapshot and unique race ID; routes ledger events and atomically settles in-memory copies on valid finish. Authored UE session regression. Profile identity, driver binding, physical race director, durable save and UE compilation pending.

## 0.0.15
- Source CI 0.0.14 passed (49524051375).
- Added stable profile identity, cross-profile settlement guard and validated versioned in-memory career snapshot with regression tests. No disk save, migration or Unreal compilation yet.

## 0.0.16
- Source CI 0.0.15 passed (49524619349).
- Bounded binary career snapshot encoding and decoding with CRC, exact integer preservation and authored corruption/roundtrip regression. No actual disk writes, recovery, legacy migration or UE compilation yet.

## 0.0.17
- Source CI 0.0.16 passed (49525123110).
- Local file save/load adapter with validated temporary writes, previous-save backup, exact revision conflict checks and corrupt-primary protection. File automation regression authored; engine execution, crash guarantees, multi-process locking, recovery and autosave integration pending.

## 0.0.18
- Source CI 0.0.17 passed (49525689327).
- Explicit backup inspection/recovery for corrupt or missing primary; valid primary protected, corrupt bytes archived, backup preserved and revision checked. Authored UE file regression; autosave and UI integration, engine execution and platform crash guarantees remain pending.

## 0.0.19
- Source CI 0.0.18 passed (49526225628).
- Persistent transaction adapter connects race finish, vehicle and upgrade purchases to validated save writes. Stale or failed write blocks further mutations until explicit reload; live state published only after success. Authored UE regression. UI, pending-result reconciliation, actual race director and engine compilation pending.

## 0.0.20
- Source CI 0.0.19 passed (49526765536).
- Integrated explicit backup inspection and recovery into persistent career transactions, with preview separated from active state and purchase continuation after validated recovery. Authored UE regression. UI, pending-result reconciliation and engine execution pending.

## 0.0.21
- Source CI 0.0.20 passed (49527299697).
- Pending race finish reconciliation, sealed reward events and explicit retry after reload. Authored stale-write regression. Pending result retained in memory only; UI, crash persistence and UE execution pending.

## 0.0.22
- Source CI 0.0.21 passed (49527840167).
- Hardened pending finish retry: internal sealed session copy and pending marker preserved on failed validation/write. Regression covers caller abort before retry. No crash-persistent journal or Unreal execution yet.

## 0.0.23
- Source CI 0.0.22 passed (49528339916).
- Added minimal pending race record, fixed-width binary codec and idempotent replay logic, with authored regression for corruption and duplicate settlement. Journal file creation/recovery and transaction integration not yet implemented; no UE compilation.

## 0.0.24
- Source CI 0.0.23 passed (49528867828).
- Pending result journal file adapter, verified staging, non-overwrite and settled-only cleanup; authored disk regression. Transaction and startup integration, power-loss guarantees and UE compilation pending.

## 0.0.25
- Source CI 0.0.24 passed (49529408888).
- Journal-backed race settlement and automatic replay on career load; duplicate payout prevention after interrupted cleanup. Authored simulated restart regression. No engine execution or power-loss guarantee.

## 0.0.26
- Source CI 0.0.25 passed (49529922969).
- Added ordered directed checkpoint and lap state, monotonic gate progress and finish freeze; authored three-lap regression. Direction and eligibility are trusted inputs, not physical gate detection. Race director, actual track geometry and UE execution pending.

## 0.0.27
- Source CI 0.0.26 passed (49530471090).
- Race director state with countdown, clock, independent racer progress, finish ordering, provisional live rank, restart/abort and player-finish freeze. Authored UE regression. Physical event producers and engine verification remain pending.

## 0.0.28
- Source CI 0.0.27 passed (49531010425).
- Added directed bounded checkpoint geometry and continuous segment intersection with substep fraction. Authored reverse, bounds, teleport and rotated-gate tests. Actor integration and UE execution pending.

## 0.0.29
- Source CI 0.0.28 passed (49531468008).
- Integrated checkpoint sweeps with race director via chronological motion batch, fractional finish times and discontinuity filtering. Authored two-racer regression. Actor integration, exact tie policy, real collision segments and UE execution pending.

## 0.0.30
- Source CI 0.0.29 passed (49531999841).
- Added planar arcade drive model with acceleration, reverse, brake, coast, steering, grip and wall normal response. Authored regression tests. Tuning provisional, no pawn or actual collision sweep yet; Unreal execution pending.

## 0.0.31
- Source CI 0.0.30 passed (49532501076).
- Initial APawn with sphere hull, engine primitive visual, overhead camera, local keyboard/gamepad driving input, swept world movement and wall response, action/combat component ownership. No autonomous tick; coordinator must explicitly step and initialize pawn. No action dispatch, pair impulses, track or engine compilation yet.

## 0.0.32
- Source CI 0.0.31 passed (49532995325).
- Initial single-player greybox game mode connects possessed pawn, fixed-step drive, countdown, four logical gates and three laps. Corrected gate timing for blocking sweeps and authored regression. No map/default mode configuration, visible track, opponents, combat integration or UE compilation yet.

## 0.0.33
- Source CI 0.0.32 passed (49533556355).
- Procedural square ring test track with floor, blocking outer walls, central island and four nonblocking visible checkpoint markers. Aligned gates and start grid to straight sections. No map asset or lighting setup yet; runtime collision and engine compilation unverified.

## 0.0.34
- Source CI 0.0.33 passed (49534040083).
- Added three provisional AI rivals with waypoint steering, individual lane/cruise settings and shared drive, collision sweep and race director. Authored controller regression. No verified full laps, obstacle avoidance, AI combat or Unreal execution yet.

## 0.0.35
- Source CI 0.0.34 passed (49534571763).
- Added rival forward/diagonal obstacle probes, clearance-based braking and steering, timed reverse recovery. Authored controller regression. Reverse clearance, collision avoidance effectiveness, full laps and engine execution remain unverified.

## 0.0.36
- Source CI 0.0.35 passed (49535083031).
- Added rear and rear-diagonal obstacle probes and clearance guards for AI reverse recovery, including cancellation when rear becomes obstructed. Authored regression cases. Engine execution and practical collision testing remain pending.

## 0.0.37
- Source CI 0.0.36 passed (49535583999).
- Connected pawn combat initialization, countdown activation, destruction and exact-transform respawn callbacks to greybox coordinator. Offline participants do not produce gate motion. No actual weapon damage producer, overlap resolution or UE runtime verification yet.

## 0.0.38
- Source CI 0.0.37 passed (49536139657).
- Connected local face-button/keyboard action polling and V01 boost/defense requests to existing resource and effect state. Boost applies provisional temporary drive modifiers; defense uses existing rear damage resolver. X/B not consumed until weapon consumers exist. No damage producer or UE execution yet.

## 0.0.39
- Source CI 0.0.38 passed (49536652799).
- Connected X/1 to V01 provisional forward hit trace, with obstruction, directional damage and debug feedback. Uses existing action charge/cooldown and damage/respawn rules. Actual guided rockets, rear weapon, AI firing and engine verification pending.

## 0.0.40
- Source CI 0.0.39 passed (49537175433).
- Shared prototype target query and AI front attack/rear guard decisions with existing charge and cooldown rules, after motion batch at provisional 0.2 s cadence. Sequential resolution, actual guided projectiles and rear hazards pending. UE execution unverified.

## 0.0.41
- Source CI 0.0.40 passed (49537719257).
- Added V01 B/2 rear hazard proxy with placement guard, visible marker, active-time arming and expiry, single contact damage and owner exclusion. AI uses the same request when rear target detected. Discrete contact, no final visuals or Unreal execution yet.

## 0.0.42
- Source CI 0.0.41 passed (49538264400).
- Replaced instantaneous V01 forward damage proxy with visible moving projectile, initial line-trace target lock, planar guided steering, swept collision and expiry. Shared player/AI resource validation. Runtime, attribution and balance pending.

## 0.0.43
- Source CI 0.0.42 passed (49538816269).
- Connected confirmed projectile/hazard destruction attribution to development race ledger, deduplicated target life IDs, 20 provisional test credits per player-caused rival destruction. Added common finish/abort cleanup. No career payout, pickup rewards or engine verification yet.

## 0.0.44
- Source CI 0.0.43 passed (49539349833).
- Added 12 randomized pickups (four each value, repair, weapon recharge), seeded unique slots, visible primitive markers, shared swept collection and capped restoration. Development value pickups grant 15 credits only to player; rivals can consume them. Authored layout regression. No career payout, chronological contact arbitration or UE execution yet.

## 0.0.45
- Source CI 0.0.44 passed (49539908305).
- Added native development HUD with read-only pawn/race accessors, position, lap, time, speed, health, test credits, four action resources, countdown, respawn and finish status. Wired HUD class to greybox mode. Local development only; no visual or Unreal compilation verification.

## 0.0.46
- Source CI 0.0.45 passed (49540417300).
- Configured default greybox game mode, added fixture lighting, missing-pawn fallback and local Windows editor build helper. Documented empty-level PIE setup. No committed map, engine compilation or launch verification.

## 0.0.47
- Source CI 0.0.46 passed (49540934509).
- Added provisional occupied-respawn collision handling: exact position retained, pawn blocking deferred until hull clearance, world collision and damage rules retained. Explicit static mesh include. Unreal overlap behavior and compilation unverified.

## 0.0.48
- Source CI 0.0.47 passed (49541500613).
- Replaced player-first pickup arbitration with chronological swept entry across pickup contacts; deterministic exact-tie fallback and one-time consumption. Added geometry regression cases. Gate/finish processing still precedes pickups, engine tests unrun.

## 0.0.49
- Source CI 0.0.48 passed (49542030293).
- Merged pickup and checkpoint events in the race motion timeline; pre-finish pickups count, simultaneous or later player-finish contacts do not. Disable finished rivals before post-motion combat. Regression authored, engine execution pending.

## 0.0.50
- Source CI 0.0.49 passed (49542554039).
- Added development race restart after finish/abort via R or Xbox Menu, with fresh ledger, rival grid, race IDs, timers and randomized pickups. HUD restart hint. Runtime verification pending.

## 0.0.51
- Source CI 0.0.50 passed (49543109447).
- Opt-in P01/V01 career fixture routes confirmed credits and finish rank into existing transactional career persistence with separate profile; no payout on abort, blocked restart on failed save, pending retry. Development remains default. No planet progression UI, shop, final world assets or UE runtime verification.

## 0.0.52
- Source CI 0.0.51 passed (49543678385).
- Career HUD now displays saved credit balance, P01 qualification progress, P02 unlock status and successful finish points. Blocked profile startup is visible even without a pawn. P02 track unavailable; visual and runtime tests pending.

## 0.0.53
- Source CI 0.0.52 passed (49544211450).
- Added post-finish V01 career garage F1–F4 purchases and HUD. Apply saved upgrades to next race: engine acceleration/speed, grip, deployed weapon damage and incoming damage divisor. Development and rivals remain baseline. Provisional costs and effects; controller garage, later worlds and Unreal execution pending.

## 0.0.54
- Source CI 0.0.53 passed (49544810682).
- Added controller and keyboard garage navigation, selection highlight and explicit purchase confirmation. Preserved transaction safeguards and in-race action mapping. Actual input and visuals unverified in UE.

## 0.0.55
- Source CI 0.0.54 passed (49545330895).
- Added qualification-gated Cryo-Fang X7 dealer entry to garage navigation, transactional purchase and saved ownership feedback. Existing provisional 100 credit price retained. V02 driving and P02 track not implemented; UE execution pending.

## 0.0.56
- Source CI 0.0.55 passed (49545954950).
- Added V02 CryoPulse energy beam, IceAnchor grip modifier and ReactiveArmor activation via existing single-hit defense resolver. Provisional 30 damage and 1.5 grip multiplier. Freeze mine, vehicle selection and runtime verification pending; V02 remains unavailable for race launch.

## 0.0.57
- Source CI 0.0.56 passed (49546465480).
- Added V02 nitrogen mine with distinct marker, non-damaging freeze effect and bounded active-time expiry; clear impairment at lifecycle transitions. V02 AI weapon requests enabled. Authored freeze-state regression. Vehicle selection, world P02 and UE execution pending.

## 0.0.58
- Source CI 0.0.57 passed (49547066910).
- Added owned V01/V02 selection for next P01 career race, chassis-specific garage upgrades and action HUD; mixed V01/V02 rivals. Selection remains session-local. No P02 track or final chassis geometry, engine execution pending.

## 0.0.59
- Source CI 0.0.58 passed (49547631501). Shared rectangular course profile for track geometry, checkpoint positions, rival corners and randomized pickup slots. P01 remains active; provisional P02 Glacies layout defined but not selectable. Authored UE regression; no engine compilation or ice handling yet.

## 0.0.60
- Source CI 0.0.59 passed (49557623480). Added qualification-gated P01/P02 career travel, active/next world separation, track replacement, per-world settlement and HUD. Authored two-world progression regression. Session-local selection, provisional geometry, no ice handling or UE runtime verification.

## 0.0.61
- Source CI 0.0.60 passed (49558472916). Added shared P01/P02 surface tuning for V01/V02 with reduced ice grip/braking/acceleration and Cryo-Fang relative advantage. Composed base, surface and upgrades without accumulation; all pawns receive selected world at initialization. Authored regression; no UE execution or final balance.

## 0.0.62
- Source CI 0.0.61 passed (49559082312). Surface-aware rival braking, corner speed, lateral correction, expanded obstacle probes and conditional V01/V02 special requests using shared action validation. Authored regression cases. Heuristics provisional, actual driving and engine tests pending.

## 0.0.63
- Source CI 0.0.62 passed (49559690742). Added provisional Bog-Prime 60x80 m centerline geometry and nine P01-P03/V01-V03 surface combinations, mud drag and speed cap, MudResistance tuning consumer. P03 and V03 remain launch-blocked pending weapon and career integration. Regression cases authored, UE tests unrun.

## 0.0.64
- Source CI 0.0.63 passed (49560278779). V03 prototype plasma projectile, oil grip impairment, MudSurge activation and SplitterGuard request paths, shared AI requests. Authored effect regression. No collision/debris producer, final visuals, career routing or UE execution yet.

## 0.0.65
- Source CI 0.0.64 passed (49560958907). Added deferred moving-pawn collision damage from swept closing speed, directional classification, per-pawn cooldown and lifecycle cleanup. SplitterGuard now has a collision event producer; AI can request guard near imminent impact. No collision credits, symmetric collision physics, debris producer or UE execution yet.

## 0.0.66
- Source CI 0.0.65 passed (49561535720). Integrated Bog-Prime career travel, Mire-Crusher transactional dealer and selection, three-chassis rivals on P03, V03 HUD labels and eligibility cycling. Regression expanded. Selection session-local; P04 unsupported; UE tests unrun.

## 0.0.67
- Source CI 0.0.66 passed (49562181235). Extend progression to P04 and V04 dealer contract, schema 2 snapshot and pending journal with legacy schema 1 decoding. Added legacy byte fixture and P04 replay tests. Existing transaction/backup paths unchanged. P04 gameplay remains blocked; UE tests unrun.

## 0.0.68
- Source CI 0.0.67 passed (49562881354). Added P04 85x55 m geometry, four-world/chassis surface profiles, two shared heat zones and post-motion environmental damage. Authored heat/defense regression. P04 access explicitly blocked; no lava visuals, V04 action activation or UE execution yet.

## 0.0.69
- Source CI 0.0.68 passed (49563479457). V04 three-shot unguided salvo, magnetic proximity mine, distinct acceleration ability and ceramic heat/energy defense integrated in shared pawn requests. Added regression cases. Career routing and UE execution pending.

## 0.0.70
- Source CI 0.0.69 passed (49564090588). Integrated Vulcanis and Magma-Breaker in career eligibility, dealer, garage cycling, HUD and P04 rival grid. Expanded progression regression. UE compilation and execution pending.

## 0.0.71
- Source CI 0.0.70 passed (49564711121). Twelve-slot career snapshot and journal schema 3, backward decoding of v1/v2, canonical ID validation and sequential qualification. Future dealers remain closed, fixture unchanged. Added historical v2 and twelve-slot regression. UE tests unrun.

## 0.0.72
- Source CI 0.0.71 passed (49565361122). Added Pelagia 90x65 m course, shallow/deep water boxes and 25 world/chassis profiles. Local water modifiers feed shared effective drive tuning; dry exit restores baseline. Regression authored; no buoyancy, final visuals, P05 launch or UE execution.

## 0.0.73
- Source CI 0.0.72 passed (49566011841). Added V05 twin pulse, EMP mine and action lockout, water propulsion and guided-lock disruption. Shared AI requests and regression authored. Career routing, visual effects and UE execution pending.

## 0.0.74
- Source CI 0.0.73 passed (49566668030). Pelagia career routing, Hydro-Dart dealer/garage/HUD, water depth and EMP status, P05 rival grid and expanded regression. No UE execution yet.

## 0.0.75
- Source CI 0.0.74 passed (49567314227). Aeolus 100x75 m floating-ring fixture, two dynamic wind zones, shared active-race gust sampling and 36 world/chassis profiles. Added wind regression. Vertical lift, actual gaps, V06 actions, career routing and UE execution pending.

## 0.0.76
- Source CI 0.0.75 passed (49567996609). Implemented V06 timed rotary plasma burst, backward kinetic nail projectile, bounded swept HoverLift and WingShield requests with side-threat AI. Added regression for burst, lift, gate and shield. No actual gaps, general gravity or UE execution; P06 routing pending.

## 0.0.77
- Source CI 0.0.76 passed (49568621027). Integrated Aeolus and Gale-Phantom in eligibility, dealer, garage cycling, HUD and P06 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.78
- Source CI 0.0.77 passed (49569231171). Corrosia 80x95 m fixture, pool/mist zones, typed environmental corrosion, 49 world/chassis profiles and resistance regression. V07 action consumers, lingering corrosion, routing and UE execution pending.

## 0.0.79
- Source CI 0.0.78 passed (49569892161). Added V07 acid projectile, acid trap, bounded lingering damage with weak source attribution, PurgeDrive and armor action requests. Regression authored; P07 routing and UE execution pending.

## 0.0.80
- Source CI 0.0.79 passed (49570562021). Integrated Corrosia and Acid-Runner in eligibility, dealer, garage cycling, HUD and P07 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.81
- Source CI 0.0.80 passed (49571214192). Baryon 110x80 m fixture, 2.5g/0.35g strips, shared gravity-dependent traction/acceleration/braking/speed and 64 profiles. Added regression. Actual vertical gravity, V08 actions, routing and UE execution pending.

## 0.0.82
- Source CI 0.0.81 passed (49571902239). V08 heavy guided rocket, gravity mine, GravityAnchor and ReactiveTiles consumers; AI requests and regression authored. P08 routing and UE execution pending.

## 0.0.83
- Source CI 0.0.82 passed (49572564271). Integrated Baryon and Gravity-Titan in eligibility, dealer, garage cycling, HUD and P08 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.84
- Source CI 0.0.83 passed (49573267461). Mycelia 95x105 m fixture, organic floor, spore cloud and side root obstacles; lingering nonstacking grip/acceleration impairment, PurgeDrive integration, 81 profiles and regression. V09 actions and routing pending.

## 0.0.85
- Source CI 0.0.84 passed (49573968726). V09 cutting laser, spore trap, timed cloak and VineGuard; tagged root obstacle damage and AI targeting changes. Regression authored; P09 routing and UE execution pending.

## 0.0.86
- Source CI 0.0.85 passed (49574586077). Fixed V08 projectile call arity and V09 rear hazard flag. Integrated Mycelia and Spore-Stalker in eligibility, dealer, garage cycling, HUD and P09 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.87
- Source CI 0.0.86 passed (49575238606). Rubicon 120x70 m fixture, gravel, side rocks, 100 profiles, pure bounded jump and landing rules and regression. Jump action/sweep integration, V10 combat and career pending.

## 0.0.88
- Source CI 0.0.87 passed (49575950707). Canyon-Wraith rapid salvo, drift nail trap, swept suspension jump, deferred landing damage and RollCageBrace. Regression authored; P10 routing and engine verification pending.

## 0.0.89
- Source CI 0.0.88 passed (49576644721). Integrated Rubicon and Canyon-Wraith in eligibility, dealer, garage cycling, HUD and P10 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.90
- Source CI 0.0.89 passed (49577271155). Selene-V 125x90 m fixture, low/zero gravity zones, meteor blockers, lunar surface tuning, 121 profiles and extended bounded jump/return rules. V11 action and career integration pending.

## 0.0.91
- Source CI 0.0.90 passed (49578196279). Zero-G Striker vacuum plasma, magnetic adhesion mine, automatic low-g lift, RCS return and MeteorShield. Regression authored; P11 routing and engine verification pending.

## 0.0.92
- Source CI 0.0.91 passed (49578671130). Integrated Selene-V and Zero-G Striker into eligibility, dealer, garage cycling, HUD and P11 rival grid. Extended career regression. UE compilation and execution pending.

## 0.0.93
- Source CI 0.0.92 passed (49579251527). Aethelgard 115x115 m fixture, urban surface zones and narrowed street corridors, complete 144 vehicle-world profiles and authored regressions. V12 action consumers and career integration pending.

## 0.0.94
- Source CI 0.0.93 passed (49579979549). Neon-Bastion pulse battery, fire oil trap, urban dash and ram plates; AI activation and regression authored. P12 career integration and engine verification pending.

## 0.0.95
- Source CI 0.0.94 passed (49580629980). Integrated Aethelgard and Neon-Bastion into career eligibility, dealer, garage cycling, HUD and P12 rival grid. Extended regression through final world. Engine compilation and execution pending.

## 0.0.96
- Source CI 0.0.95 passed (49581317812). Persistent career completion derived from existing points; champion HUD, qualification counter and threshold/reload/duplicate regressions. No save schema change. UE execution pending.

## 0.0.97
- Source CI 0.0.96 passed (49581902466). Fixed P01-only pickup layout, elevated V10/V11 respawn descent, pending landing damage discard, body visibility on race end and V03 AI collision guard activation. Added respawn regression. Engine validation pending.

## 0.0.98
- Source CI 0.0.97 passed (49582591707). Replaced projectile/hazard boolean dispatch with explicit profiles, fixed airborne trap deployment altitude and non-proximity trap wall bypass, preserved final projectile lifetime movement. Added rear dispatch regression. UE untested.

## 0.0.99
- Source CI 0.0.98 passed (49583276649). Added obstacle-aware pickup placement and bounded sampling, full-layout validation, taller containment walls, scaled corner lighting and safe negative corner indexing. Authored all-world geometry and pickup regression cases. Engine validation pending.

## 0.0.100
- Source CI 0.0.99 passed (49583954537). Backup recovery now replays journal, legacy-equivalent journal staging is idempotent, save serialization deterministic, checksum checked before parsing. Added backup+journal recovery regression. Engine validation pending.

## 0.0.101
- Source CI 0.0.100 passed (49584661488). Adaptive Canvas HUD, selection-following garage scroll window, shared row count and health capacity display. Added 119 viewport/selection layout checks; engine verification pending.

## 0.0.102
- Source CI 0.0.101 passed (49585352366). Corrected HUD footer overlap arithmetic, removed reliance on float interpolation overload, simplified component collection call, corrected V06 rear effect family. Added source include/UHT ordering checks. Actual engine build pending.

## 0.0.103
- Source CI 0.0.102 passed (49586072497). Added version-checked local editor build and headless automation harness with unique log/report paths and fail-closed report validation. No runner registration or actual engine run.

## 0.0.104
- Source CI 0.0.103 passed (49586802634). Added canonical driver catalog, independent rival assignment and five modifier consumers, offense cadence helper, 1728 combination regression and exact source data parity check. Player driver and actual UE execution pending.

## 0.0.105
- Source CI 0.0.104 passed (49587346878). Added shared weapon cooldown multiplier, capacity-based driver defense, independent session-local garage driver selection and rival exclusion, authored regressions. All six numeric attributes now wired. Persistent selection and initial choice pending; UE not executed.

## 0.0.106
- Source CI 0.0.105 passed (49588105289). Persistent driver selection with schema 4, backwards reads 1–3, unchanged journal format, atomic selection and stale writer regression. UE tests not executed.

## 0.0.107
- Source CI 0.0.106 passed (49588720516). Pre-race driver selection, canonical descriptions and attributes, input edge gating and atomic confirmation before race launch. Added selection regression. UE execution pending.

## 0.0.108
- Source CI 0.0.107 passed (49589331984). Added twelve driver-specific AI decision profiles, pace/braking integration, health-aware forward attacks and closing-pursuer rear reserve logic. Authored tactics regressions; UE execution pending.

## 0.0.109
- Source CI 0.0.108 passed (49589994223). Added need-aware repair/recharge targeting, bounded route scoring, obstruction sweep and steering integration. Added policy regression. UE execution and performance profiling pending.

## 0.0.110
- Source CI 0.0.109 passed (49590646437). Added active passing policy with side choice, route clearance, swept target validation, bounded side commitment and emergency fallback; authored regression. UE execution pending.

## 0.0.111
- Source CI 0.0.110 passed (49591305469). Added rank/lap/health-aware rival strategy, integrated decision thresholds and authored regression. Rank still checkpoint based; no engine execution.

## 0.0.112
- Source CI 0.0.111 passed (49591995259). Added bounded sector projection and ranking tiebreaker, post-motion integration and authored regression for corner order, wraparound, shortcut rejection and respawn gating. UE untested.

## 0.0.113
- Source CI 0.0.112 passed (49592656782). Added bounded defensive line policy, rear approach detection, alongside veto, geometry and hull validation, side commitment and cooldown. Added regression. Actual gameplay unverified.

## 0.0.114
- Source CI 0.0.113 passed (49593296649). Added race-owned pickup registry, bounded AI target scans and per-step cached target safety checks, frozen course reuse, conditional rear probes, transient maneuver reset on ineligibility and recovery. Authored planning regression. CPU cost not measured, UE untested.

## 0.0.115
- Source CI 0.0.114 passed (49594001577). Added checkpoint-aware rival navigation, missed-gate approach recovery, wrong-leg corner routing, tactical suppression and bounded recovery speed. Authored route regression. UE execution pending.

## 0.0.116
- Source CI 0.0.115 passed (49594658467). Added polyline lookahead, clearance-checked corner targets and missed-gate approach hysteresis. Authored regression across all twelve greybox courses. No engine execution.

## 0.0.117
- Source CI 0.0.116 passed (49595267624). Added shared planar track definition, derived gates and cached sector projection, migrated all twelve fixtures, authored rectangular parity and diagonal prototype regression. Nonrectangular road mesh/collision and navigation not integrated; UE untested.

## 0.0.118
- Source CI 0.0.117 passed (49595989336). Added road geometry plan, boundary checks, procedural mesh builder with collision and wall/marker components, engine plugin dependency, authored twelve-rectangle and diagonal regression. Legacy race fixture unchanged; UE execution pending.

## 0.0.119
- Source CI 0.0.118 passed (49596620734). Added opt-in Desert prototype with six segments, five gates, randomized centerline pickups and basic generalized AI aim. Career and default development track unchanged. Arbitrary-track tactics/recovery and UE execution pending.

## 0.0.120
- Source CI 0.0.119 passed (49597282557). Added defined-road clearance, nearest arc-length projection, missed-gate recovery and bounded safe lookahead, integrated in Desert navigation and ranking. Authored regression; UE untested.

## 0.0.121
- Source CI 0.0.120 passed (49598073369). Added defined-road tactical horizon and clearance-scored pickup, pass and defense targets, integrated with existing maneuver priority and live sweeps. Authored regression; UE untested.

## 0.0.122
- Source CI 0.0.121 passed (49598627825). Added physical gate half-width calculation, centreline crossing rejection and gate cross-section validation. Authored variable-width and legacy parity regression. UE untested.

## 0.0.123
- Source CI 0.0.122 passed (49599296047). Added variable-width Desert prototype and reusable seeded defined-road pickup layout with lateral variation, four of each kind, gate/grid exclusion and clearance. Authored 256-seed regression. UE untested.

## 0.0.124
- Source CI 0.0.123 passed (49599953535). Added Glacies planar prototype and reusable defined-world selection, shared AI/road/pickup pipeline, existing P02 surface profiles, and selection/geometry/64-seed regression. Career unchanged, UE untested.

## 0.0.125
- Source CI 0.0.124 passed (49600594590). Added generic environment-zone kinds and interval validation, physical membership queries, nonblocking procedural overlay sections and Glacies ice intervals. Authored regression. Localized effects/materials not integrated; UE untested.

## 0.0.126
- Source CI 0.0.125 passed (49601282394). Connected defined ice membership to player and rival effective handling, preserved base world profiles and reset local state on initialization/end. Authored localized surface regression. Provisional coefficients; UE untested.

## 0.0.127
- Source CI 0.0.126 passed (49601834643). Added Bog-Prime defined prototype, local mud zone handling for player and rivals, V03 reduced penalties and existing MudSurge compatibility, provisional overlay vertex colors and regression tests. UE untested.

## Five-tier career upgrade candidate — 2026-12-16
- Owner reported corrected second candidate working; one-level limit confirmed as intentional legacy behavior.
- Approved tier prices and additive 10% increments, five levels per category per chassis; garage current/next bonus and cost, maximum gating.
- Schema 5 supports tiers 0–5, retaining schema 1–4 reads; authored price, cap, isolation, migration and save/reload regression tests. Native build and tests not yet executed.

## Garage portfolio and batched validation — 2026-12-16
- Previous tier candidate source and portable checks passed (49779262425 / 49779262462). Native verification pending.
- Added garage tier bars, affordability, installed value/remaining cost and campaign-wide upgrade completion, with pure portfolio calculations and portable regression assertions. No changed approved prices, rewards or schema.
- Updated development policy: batch substantial changes before next owner test; keep automated checks per change. No owner playtest requested for this revision.

## Chassis visual detail pass — 2026-12-16
- Previous garage portfolio source and portable C++ checks passed (49779754293 / 49779754214).
- Added chassis-specific lamp geometry, metallic wheel hubs and track side plates to all appropriate prototypes; shared menu preview and race palette. Component pool capped at 40, no added collision or actual light sources. Extended portable and native-value regression coverage; native appearance/performance not verified.

## Steering and braking presentation — 2026-12-16
- Chassis detail source and portable checks passed (49780258118 / 49780258200).
- Front wheel/hub/stripe transforms now use common steering pivots and eased input, outside tire markings rotate with signed swept travel; rear lamp geometry expands with braking. No new components, lights, physics or save data. Extended portable regressions; native rendering not yet verified.

## Damage presentation and destruction debris — 2026-12-16
- Steering/braking source and portable CI passed (49780724754 / 49780724752).
- Added threshold-driven paint darkening and smoke using existing effect pool, health bars on visible racer tags and deterministic projected destruction debris. Paint restores on repair band change and respawn; no changed gameplay health, rewards or collision. Portable regression coverage added; no native visual/performance verification.

## Twelve-world landmark layer — 2026-12-16
- Damage presentation source and portable checks passed (49781358321 / 49781358494).
- Added sparse, individually themed landmark clusters with deterministic scale/spacing, existing instanced mesh groups and conservative road clearance. No changed track layout, physics, obstacles, rewards or collision. Primitive prototype art, not final landscape assets. Extended scenery regression assertions; CI/native verification pending.

## Track guidance and landmark portability fix — 2026-12-16
- Corrected three unary FVector negations that failed portable compilation (49781842231); equivalent signed scalar multiplication, unchanged intended positions.
- Added wall-top reflectors, orange corner approach markers and road-validated starting-grid strips using the existing nonblocking instance factory. Added twelve-world deterministic placement and bounds tests. No collision, physics, layout or progression changes. CI and native verification pending.

## Rival combat resource decisions — 2026-12-16
- Corrected landscape and track guidance CI passed (49782431670 / 49782431223).
- AI conserves scarce forward ammunition and chooses active defense based on credible visible weapon threat, attack direction and existing damage family. Existing action validation, driver percentages, track rules and player resources unchanged. Added portable and UE policy checks; native race behavior remains unverified.

## Rival passing traffic prediction — 2026-12-16
- Rival combat policy source and portable checks passed (49782986186 / 49782986232).
- Added short-horizon lane occupancy prediction, clearance/lateral-shift preference, and health/clearance/horizon abort rules. Existing geometry validation and passing cooldown remain. Portable traffic harness uses the new policy and regression cases; native race behavior not yet verified.

## Rival pickup resource strategy — 2026-12-16
- Passing prediction source and portable checks passed (49783485447 / 49783485904).
- AI separately assesses front and rear ammunition, prioritizes critical repairs and keeps a modest preference for a still-valid selected pickup to avoid target oscillation. Existing race strategy, route and collision gates preserved. Added portable and UE policy checks; no player/economy changes. CI/native verification pending.

## Predictive rival corner speed — 2026-12-16
- Rival resource decisions passed source and portable CI (49783998244 / 49783998305).
- Added a defined-track bend speed advisory based on actual upcoming segment directions, widths, current grip, braking capacity and driver/race margins. Existing route recovery and emergency braking remain authoritative; no physical or driver-stat changes. Added policy checks and portable simulation integration. Native race behavior and balancing remain unverified.

## Individual AI driver race preferences — 2026-12-16
- Predictive corner advisory source and portable checks passed (49784605435 / 49784605494).
- Added twelve driver-specific provisional decision profiles for overtaking and resource preference, based on the canonical biographies. All hard safety gates and critical repair priority retained. No modifications to driver stats, vehicle physics, player actions or rewards. Updated portable traffic and native policy tests; native behavior unverified.

## Live race timing and position feedback — 2026-12-16
- Individual AI race preferences source and portable checks passed (49785117079 / 49785117113).
- Added live current/last/best lap timing and signed delta versus previous best, using authoritative lap records. Two-second signed position change cue resets per race, follows simulation time. Existing condition area relocated to preserve action cards. Added layout and timing regressions, no changes to race rules. CI/native verification pending.

## Live standings and race signals — 2026-12-16
- Timing HUD source/portable CI passed (49785693898 / 49785693944).
- Added four-driver live standings with authoritative rank, short name, lap/finish state and player highlight. Added visual countdown lights, GO and final-lap announcements from simulation state. Existing finish results, rules, cloak world visibility and scoring unchanged. Extended portable and native-value layout checks; native rendering pending.

## Race result classification — 2026-12-16
- Added four-driver classification to both result screens, displaying actual finish times only for confirmed finishers and clearly labelled last order/lap for unfinished rivals. Victory heading, two-column layout, no changes to race termination, rewards or persistence. Portable and Unreal-value tests added. Native rendering pending.

## Race announcement audio — 2026-12-16
- Result classification source and portable checks passed (49786708201 / 49786708417).
- Added five original synthesized cues for gained/lost positions, final lap, finish and victory. Stable rank changes and cooldown limit repeated tones, final lap only once, finish after cleanup. Existing start signals and effects/master mixer respected. No imported music or altered race mechanics; native playback unverified.

## Surface and dynamic engine audio — 2026-12-16
- Fixed portable announcement test mixed integer/double Max compile failure (49787279992).
- Added seven original contact/impact sounds, player-only bounded surface feedback, and smoothed throttle/brake engine pitch and gain for audible racers. No changes to physics, damage or resource rules. Surface sounds remain provisional synthesized effects. Added regression checks; CI/native playback pending.

## Adaptive camera and collision feedback — 2026-12-16
- Corrected announcement and driving audio source and portable checks passed (49787835477 / 49787835489).
- Added bounded speed-dependent camera FOV, brake-dependent lookahead and a brief local screen-edge accent after actual collision, obstacle or landing damage. Existing height interpolation, camera modes, physics and input unchanged. Added portable and UE value tests; native visual behavior pending.

## Chassis finish profiles — 2026-12-16
- Adaptive camera source and portable checks passed (49788275448 / 49788275317).
- Shared twelve vehicle finish profiles for garage schematic and race meshes; individualized metal/glass/dark tints, optional roughness/metallic parameters on existing dynamic instances. Color-only fallback if unsupported. Existing chassis geometry, main/accent colors, race markers, damage and driving unchanged. No imported assets or runtime shader creation. Added finish-value regressions; native rendering pending.

## World-specific track finish — 2026-12-16
- Chassis finish profiles source and portable checks passed (49788811660 / 49788811495).
- Added twelve road finish/marking palettes, optional existing-material scalar overrides and bounded decorative road accents. One additional instanced noncolliding group, avoids gates and environment zones. No changes to tracks, physics or scenery lighting. Added deterministic placement and clearance tests; native rendering pending.

## World-specific ambient light accents — 2026-12-16
- Track finish source and portable checks passed (49789327912 / 49789327822).
- Added twelve ambient fill-light profiles using the existing four lights. Alternating local color accents and bounded slow modulation, static lunar lighting, no additional lights or changes to fog/sun/physics. Visual updates limited to 10 Hz and disabled in smoke/dedicated runs. Added deterministic light-value tests; native appearance unverified.

## Animated weather detail — 2026-12-16
- World light accents source and portable checks passed (49789816326 / 49789816291).
- Added type-specific weather sway, size variation and boundary taper, velocity-aligned rain streaks and animated directional particle poses. Existing instance count and update budget unchanged; Selene-V remains without weather. Presentation-only, no new assets or effects on driving. Added deterministic pose regressions; native rendering pending.

## Animated planetary scenery — 2026-12-16
- Weather motion source and portable checks passed (49790349217 / 49790349121).
- Added limited procedural vertical animation for existing reeds, lava/acid pools, low ocean shapes and fungal caps on five worlds. Fixed horizontal footprint and base height, at most 12 existing instances per track, 10 Hz, no new mesh groups. Static geological and lunar formations unchanged. Added clearance and deterministic pose regressions; native rendering pending.

## Animated pickup presentation — 2026-12-16
- Animated scenery source and portable checks passed (49790894698 / 49790894735).
- Added distinct animated pickup silhouettes using two existing mesh components and a confirmed collection HUD notice. Cosmetic transforms only, original pickup root and contact arbitration unchanged; no changes to credits, repair/ammunition quantities or spawns. Added portable and UE value tests; native rendering pending.

## Animated vehicle action visuals — 2026-12-16
- Pickup presentation source and portable checks passed (49791462998 / 49791463023).
- Added bounded time-dependent poses for all 48 action profiles, with distinct front/rear/special/defense envelopes and additional guard silhouettes. Existing four visual components and effect/visibility authority retained; no new gameplay effects, damage, collision or resource changes. Added regression checks for all loadouts, expiration and hidden body visibility. Native rendering pending.

## Projectile and destruction presentation — 2026-12-16
- Animated vehicle action visuals source and portable checks passed (49791954214 / 49791954095).
- Added distinct bounded core and trail animation envelopes for nine projectile profiles, two delayed world-projected destruction shockwaves and a HUD local-name shadowing fix. No changes to projectile sweeps, hit damage, action values, or respawn timing. Existing mesh count and combat cue lifecycle retained; native appearance pending.

## Rear hazard visual profiles — 2026-12-16
- Projectile/destruction source and portable checks passed (49792549751 / 49792549122).
- Added eleven distinct basic-shape/color profiles for rear hazards and a bounded arming accent. Cosmetic components only; original gameplay distances, timing and damage unchanged. Added portable and UE value tests; native rendering pending.

## Vehicle and world catalog navigation — 2026-12-16
- Rear hazard source and portable checks passed (49793027393 / 49793027044).
- Added twelve-cell read-only catalog status strips to free setup, career selection and garage. Actual progression/ownership state drives labels; test mode remains separate. No input, ownership, balance or access-gate changes. Added regression checks; native visual verification pending.

## Vehicle performance and upgrade preview — 2026-12-16
- Catalog status strip source and portable checks passed (49793557598 / 49793557503).
- Added calculated performance comparison to free setup, career selection and garage; stock home chassis reference or read-only next-tier preview. Reuses drive and upgrade formulas and driver multipliers, no arbitrary rating or change to gameplay/economy. Base surface only, no temporary effects. Added all-combination portable tests and native value checks; native display pending.

## Qualification goals and result presentation — 2026-12-16
- Corrected portable performance regression test's ambiguous logical grouping warning (failed run 49794166550); gameplay formula unchanged.
- Added remaining qualification points and podium-race counts, saved-result progress bar, confirmed unlock panel with home chassis purchase note. No new save fields or progression changes. Added boundary tests; CI/native layout pending.

## Track record data contract — 2026-12-16
- Qualification goals and corrected performance tests passed source/portable CI (49794686939 / 49794686841).
- Added validated three-lap timing and bounded per-track record aggregate (finishes, wins, podiums, independent best times, total race duration), plus portable/native-value regressions. Integer millisecond storage, no mutation on invalid input. Deliberately no live settlement, schema or journal change in this commit; next step is atomic versioned persistence/recovery integration.

## Versioned career record persistence — 2026-12-16
- Track record foundation passed source/portable CI (49795307845 / 49795307561).
- Implemented career profile v6 and timed journal v4, backward decoding and atomic record settlement. Preserve prior credits, points, upgrades and settled IDs; old statistics remain unknown. Retry and replay retain confirmed timing. Added native codec/transaction/replay tests; no local Unreal execution yet.

## Saved track records presentation — 2026-12-16
- Versioned record persistence passed source and portable CI (49796097486 / 49796097578); native codec, replay and transaction execution pending.
- Galactic Progress now shows saved best race, best lap and timed finishes per planet. Career results show saved personal bests and recorded finishes/wins/podiums only after confirmed save. Empty or legacy history is explicitly unknown; free races do not write career data. No new save schema, reward or input changes. Native viewport validation pending.

## Live personal-best comparison — 2026-12-16
- Saved records presentation passed source/portable CI (49812288011 / 49812287945).
- Freeze confirmed per-planet records at each career race start. The live timing panel shows the saved lap target before the first completed lap, then the last completed lap's signed millisecond delta against that target. Free races and careers without saved timing retain session-relative comparisons. Result accolades distinguish first saved record, strictly improved race and lap times, and ties. Require the exact confirmed aggregate transition, suppress blocked or conflicting saves. No sector ghost or estimated in-progress delta; no new persistence or rewards. Portable/native-value tests authored; CI and native viewport pending.

## Checkpoint split timing — 2026-12-16
- Live personal-best comparison passed source/portable CI (49813206666 / 49813206883).
- Player-only cumulative split timing reads accepted chronological gate events, excluding the initial grid approach. The HUD compares each checkpoint to the same checkpoint in the fastest completed lap of this race; the first lap shows actual splits. Reference replacement requires a strictly faster completed lap. Reset at new race, max 64 gates; no ranking, rewards, physics or save schema changes. Portable/native regressions authored; CI/native layout pending. Persistent split records are not yet implemented.

## Persistent split reference contract — 2026-12-16
- Checkpoint split source CI passed (49813756510); portable CI (49813756659) failed because the portable TArray adapter lacks Reset(). Replaced the three new calls with empty-array assignment supported by both environments. Retest pending.
- Added validated bounded fixed-width cumulative millisecond split reference with mandatory layout revision, gate count, complete-lap agreement and signed comparison. No persistence or live integration in this commit. Portable and native-value tests authored. Existing profile and journal unchanged.

## Persistent checkpoint references — 2026-12-16
- Split correction/reference foundation passed source/portable CI (49814288927 / 49814288994).
- Career profile v7 appends fixed 264-byte split references per world; journal v5 appends one such reference to the timed record, preserving v1–6 profile and older journal reads. Existing atomic settlement, sealed retry and replay carry the optional reference. Saved split references track the fastest captured complete lap on the current geometry fingerprint; old aggregate PBs remain independent and may be faster. Live checkpoint delta uses compatible saved reference, otherwise session fallback. Fingerprint is quantized 31-bit noncryptographic geometry identity, not a guarantee against collisions or nongeometry physics changes. Native codec/replay/retry and portable value regressions authored; CI/native pending.

## Split compatibility and reference presentation — 2026-12-16
- Persistent split integration source CI passed (49815055855); portable CI failed (49815055888) because the adapter does not define uint32. Use explicit standard fixed-width unsigned type in geometry hashing; unchanged hash algorithm. Retest pending.
- Career setup and confirmed result show the stored split lap separately from aggregate lap PB. Added native journal v4/v5 size, round-trip, idempotent application and valid-CRC invalid-field regression checks; portable invalid timing, historical PB and layout fallback checks. Native compilation and execution pending.

## Start presentation — 2026-12-16
- Split compatibility/reference presentation source and portable CI passed (49815529089 / 49815529056).
- Replaced decreasing square countdown lamps with three sequential circular red lights and green GO, pulse envelope, remaining countdown numeral and progress strip driven by the existing race clock. GO cue expires after the existing 1.25-second window. No timing, audio, pause, controls or physics changes. Portable and native-value tests authored; CI/native layout pending.

## Finish result presentation — 2026-12-16
- Start presentation source/portable CI passed (49816163415 / 49816163610).
- Add rank-specific winner/podium/finished badge and animated checkered reveal to existing career/free result screens. Visual cue uses world real time, keyed by race identity, resets on nonfinish or clock regression; rewards, save status, navigation and standings remain immediately accessible. No camera takeover, no fake finish times or physical podium scene. Native and portable presentation tests authored; CI/native layout pending.

## Confirmed podium presentation — 2026-12-16
- Finish animation source/portable CI passed (49816805672 / 49816805918).
- Result classification panel now includes a schematic three-step podium (2/1/3) with confirmed driver names, player highlight and explicit open slots. Compact four-row closure classification retains every actual finish time and unfinished lap status. No synthetic results, physical podium scene, changes to race closure, rewards or controls. Native and portable regression checks authored for all four player ranks and incomplete finishes; CI/native layout pending.

## Finish camera pullback — 2026-12-16
- Confirmed podium source/portable CI passed (49817472129 / 49817472233).
- Add 2.5-second smooth overhead pullback from frozen driving camera framing, bounded +650 cm lift, reduced lookahead and FOV interpolation to 88 degrees. Local player only, successful career/free finish only, real-time clock, hold final pose; restore original driving camera before fixture disposal. No rotation change, pawn movement, replay, reward delay or input changes. Blocked save does not initiate camera motion. Result panels remain readable with slightly reduced opacity. Portable/native-value tests authored; CI/native camera integration and appearance pending.

## Track gate accents — 2026-12-16
- Finish camera source/portable CI passed (49818139145 / 49818139117); native camera unverified.
- Added low-profile cyan start/finish and amber checkpoint brackets derived from actual gate geometry, all corners checked against the road polygon. Maximum four marks per gate, two shared noncolliding instanced groups on defined tracks, original checkerboard and arrows retained. No gate, collision, physics or save changes. Portable and native geometry tests authored for all twelve worlds; CI/native material and viewport pending.

## Start zone lighting — 2026-12-16
- Gate decoration source/portable CI passed (49822002077 / 49822004434).
- Add two optional local shadow-free point lights at defined start/finish gate. Red countdown, green for first 1.25 simulation seconds, neutral cyan during racing, brighter cyan at finish, off on idle/abort. Update only on phase/color transitions, after simulation advance and on close/reset; excluded from ambient fill animation and smoke/dedicated runs. No new collision, race mechanics or save state. Twelve-world geometry and phase tests authored; CI/native lighting and performance pending.

## Active checkpoint guidance — 2026-12-16
- Start zone lighting source/portable CI passed (49822560060 / 49822560073).
- Add one optional noncolliding instanced overlay for the next accepted player gate, using cached geometry-validated gate accent footprints with a 3 cm vertical offset. Green marks change only on checkpoint-state transitions, clear on finish/abort/reset, skip smoke/dedicated rendering. No changes to crossing, rules, AI or saves. Tests cover invalid direction, skipped gate, ineligible crossing, rival progress and wraparound. CI/native visibility pending.

## Wrong-way guidance — 2026-12-16
- Active checkpoint highlight source/portable CI passed (49823183921 / 49823183890).
- Add read-only wrong-way warning based on actual velocity relative to nearest track tangent; suppress stationary, off-road, ambiguous sharp corners and short reversing. Require 1.25 continuous simulation seconds with bounded sample gaps, reset on eligibility/identity/time changes, prioritize start/respawn/save status. No penalty, physics, checkpoint or reward changes. Twelve-world portable/native value tests authored; CI/native HUD behavior pending. Thresholds provisional.

## Checkpoint route distance — 2026-12-16
- Wrong-way guidance source/portable CI passed (49823872611 / 49823872374).
- Next-checkpoint HUD now shows centreline distance along the expected sector on defined tracks, including lap wrap. Reject invalid, off-road, out-of-sector or finished projections and retain explicitly labeled direct-distance fallback. No racing or save changes. Twelve-world portable/native tests authored; CI/native layout pending.

## Checkpoint recovery guidance — 2026-12-16
- Checkpoint distance source/portable CI passed (49824439596 / 49824439686).
- Add read-only return-to-checkpoint hint for valid on-road positions outside the expected sector, 100 cm grace band, geometry-checked approach point on the correct side of the directed gate. Orange minimap return marker and HUD message; suppress contradictory wrong-way warning during recovery. No steering, teleport, route guarantee, checkpoint acceptance or economy changes. Twelve-world portable/native tests authored; CI/native HUD behavior pending.

## Active sector route line — 2026-12-16
- Checkpoint recovery source/portable CI passed (49825108109 / 49825107996).
- Minimap highlights the remaining expected sector in green, from centreline projection through every actual circuit vertex to the next required gate, including wraparound. Hidden outside the expected sector, during recovery, after finish or while respawning. Distinct return marker remains. Not an obstacle-avoiding racing line or autopilot. Portable/native tests authored for all twelve circuits; CI/native layout pending.

## Speed-sensitive corner preview — 2026-12-16
- Active route line source/portable CI passed (49825736961 / 49825737006).
- Minimap header previews next centreline bend of at least 30 degrees, marks sharp turns (75 degrees or more), direction and estimated metres. Speed-dependent 10–65 m horizon capped to half a circuit; suppress stopped/reversing/off-road/recovery/respawn/finished states. Pure HUD readout, not a brake recommendation or racing line. Portable/native square, mirrored direction and wrap regressions authored; CI/native layout and threshold tuning pending.

## Unified navigation frame — 2026-12-16
- Corner preview source/portable CI passed (49826425490 / 49826425532).
- Consolidate navigation consumers into a single per-HUD-frame projection and shared distance, route, recovery, direction and corner state. Retain standalone helper entry points for tests; recovery suppresses competing cues; countdown retains distance only, unsupported/disabled/finished states return empty. No changes to driving, crossing or rewards. Portable/native consistency tests authored; CI/native performance pending.

## Action availability and active-effect HUD — 2026-12-16
- Unified navigation source/portable CI passed (49830482814 / 49830482943).
- Action cards distinguish timed active self-effects from cooldown and contextual prerequisites; show real remaining effect seconds and duration bar, including last charge and consumed single-hit guard. EMP/inactive priority retained. Shared self-action context check for mud, water, impairment, ground/airborne conditions; no changes to slot mapping, resource costs, duration or approved vehicle identities. Instantaneous effects are not presented as timed buffs. Portable/native tests authored; CI/native UI pending.

## Local action attempt feedback — 2026-12-16
- Active-effect HUD source/portable CI passed (49831231922 / 49831231937).
- Add independent one-second local input-edge feedback for each action card, accepted or rejected based on actual request return. Snapshot readiness before request; report EMP, empty, cooldown, active effect, context, confirmed rear-placement overlap, or generic rejection. Clear on initialization, destruction and finish. AI requests do not create notices; preserve resource accounting, effects and controls. Portable/native value tests authored; CI/native UI pending.

## Local rejected-action audio — 2026-12-16
- Local action attempt feedback source/portable CI passed (49859760083 / 49859760077).
- Add two original short procedural cues for empty resources and other rejected actions. Only actual local rejected input edges, shared 250 ms cadence, existing effects/master mix and one-shot budget, reset with action notices. Existing successful action audio retained, no AI rejection audio or gameplay/resource changes. Extend sound bounds safely so new cues do not index surface noise tables. Portable/native tests authored; CI/native audio balance pending.

## Confirmed credit feedback — 2026-12-16
- Local rejection audio source/portable CI passed (49860385844 / 49860385714).
- Add independent short-lived destruction and value-pickup credit notices, using positive actual ledger deltas only after accepted transactions. Group consecutive events of the same kind within 1.8 simulation seconds; career and free-race HUD display KO and PICKUP separately. No new credit sources, reward amounts or persistence changes. Hide outside active race and reset on fixture changes. Portable/native tests authored; CI/native layout pending.

## Shared race reward statistics — 2026-12-16
- Confirmed credit feedback source/portable CI passed (49861068918 / 49861068844).
- Expose read-only reward summary directly from both ledgers; add live KO/value counts and career finish source breakdown, reuse same summary for free-race results. Confirmed race totals remain distinct from saved profile balance. No schema, reward or settlement change. Portable/native tests cover duplicates, totals and post-finish retention; CI/native layout pending.

## Persistent career combat statistics — 2026-12-16
- Shared reward statistics source/portable CI passed (49861631286 / 49861631326).
- Add optional per-world captured-race counts, confirmed destruction/value-pickup counts and source credit totals to profile v8. Capture only within existing unique career settlement; old profiles remain unknown history. Journal v6 carries fixed-width reward breakdown with optional timing/splits; stage/retry/replay use sealed session summary. Keep older formats readable, verify exact journal identity, no new reward sources or balance changes. Optional statistics do not block valid points/credit settlement on aggregate overflow. Portable domain/native codec tests authored; CI/native migration and disk retry validation pending. UI display follows separately.

## Career combat overview — 2026-12-16
- Profile v8 source CI passed (49862437959); portable failed (49862437664) because FCareerProgress was used outside the portable header scope. Move full snapshot checks to native automation and retain portable aggregate/validation checks.
- Add read-only second career overview page for all twelve worlds with captured races, confirmed KOs, value pickups and source credits. Left/right or D-pad changes page with release gating; unknown history shown as --, captured zero shown as zero. No new save mutation. CI rerun and native migration/layout pending.

## Combat-stat settlement and journal regression coverage — 2026-12-16
- Career combat overview and portable scope correction source/portable CI passed (49863015251 / 49863015274).
- Extend native transaction, journal store, replay and codec tests to verify exact combat totals, same-credit/different-source conflicts, v6 timed and untimed roundtrips, CRC-valid malformed summary rejection, reload-before-retry and duplicate replay. Correct stale test expectation: Load replays staged results before explicit pending-finish acknowledgement. Reject ranks outside the four-racer grid before settlement or journal application. Native disk tests authored, not executed; CI rerun pending.

## Career-wide combat totals and coverage — 2026-12-16
- Combat-stat persistence regression commit source/portable CI passed (49863584178 / 49863584316); native disk tests still unexecuted.
- Add read-only aggregate across twelve worlds: captured versus all settled races, represented worlds, total confirmed KOs/value pickups and earned credits. Unknown legacy data stays unknown; invalid/overflow aggregate rejected without changing saves. New portable/native tests authored; CI/native UI pending.

## AI urgent repairs and lateral pickup pacing — 2026-12-16
- Career combat totals source/portable CI passed (49864196824 / 49864196809).
- A validated repair target takes precedence over optional overtaking at health <=40%; no priority for recharge or rejected pickup. Lateral pickup diversion limits requested AI speed using alignment and grip; no player controls, actual vehicle stats, collision checks or checkpoint changes. Keep emergency recovery and brake logic. Mirror priority in portable mixed-race simulation, add policy regression checks. CI/native behavior pending; tuning provisional.

## AI route-aware acceleration ability decisions — 2026-12-16
- Critical repair priority and pickup pacing source/portable CI passed (49864890704 / 49864890733).
- V01/V04/V12 AI acceleration abilities require both sufficient forward collision clearance and validated straight-route horizon, speed-dependent 16–28 m, no recovery/passing/defensive line/pickup diversion. Existing steering, throttle and context checks remain. Remove duplicate V03 braking defense request in race mode. Portable mixed-race simulation uses shared acceleration policy; portable/native tests authored. No player/resource or effect duration changes; provisional tuning and native checks pending.

## AI rear-action recovery context — 2026-12-16
- Route-aware AI acceleration source/portable CI passed (49865451871 / 49865452168).
- AI rear action requires forward speed >=100 cm/s and no route or blocked-motion recovery; ground hazards also require near-deck, nonairborne state, while V06 rear projectile is exempt from the ground requirement. Existing target visibility, driver reserve, cooldown, resource and overlap checks remain authoritative. Defensive and forward combat unchanged. Pass current brain recovery flags through the existing combat schedule; mirror policy in portable combat simulation and add regressions. CI/native behavior pending; threshold provisional.

## AI defensive threat refinement — 2026-12-16
- AI rear action context source/portable CI passed (49866097071 / 49866097819).
- Predict new forward attacks only when opponent is not EMP-disabled and vertical separation is within 180 cm. Preserve existing line-of-sight, weapon family, charge, cooldown and facing checks. Reserve final defensive charge for close or well-aligned ready threats; successful activation determines whether side-threat scanning stops. V09 cloak also benefits from corrected threat eligibility, without final-defense-reserve restriction. Existing damage-event defenses, in-flight projectile behavior and player actions unchanged. Provisional thresholds; portable/native policy tests authored, CI/native behavior pending.

## Checkpoint navigation periodic sector correction — 2026-12-16
- AI defensive threat refinement source/portable CI passed (49866793006 / 49866792957).
- Share nearest periodic sector projection between distance and recovery guidance, rather than shifting all positions below the last accepted gate forward a full lap. Preserve strict 1 cm distance tolerance and 100 cm recovery grace, reject invalid projection, keep actual gate order and scoring unchanged. Portable/native regressions cover closing-sector boundaries and initial seam. CI/native UI pending.

## Shared expected-sector projection for AI tactics — 2026-12-16
- Checkpoint navigation correction source/portable CI passed (49867330692 / 49867330856).
- Extract existing rank interpolation's expected-sector projection as exact clamped arc coordinate; use it for straight maneuver horizon and upcoming bend prediction. No change to rank interpolation bounds, gate order or scoring. Avoid full-lap modulo when a projection is tolerated just past the required gate; optional passing/boost/pickup horizon becomes zero instead. Portable regression across twelve worlds at initial/closing gate and native test authored. CI/native pending.

## AI route recovery sector consistency — 2026-12-16
- Shared expected-sector tactical projection source/portable CI passed (49868027535 / 49868027654).
- Use the exact clamped expected-sector coordinate for normal route guidance and recovery hysteresis. Out-of-sector recovery still uses nearest road and signed periodic approach direction. Avoid treating a tolerated position just past a required gate as an entire lap away; no checkpoint credit, teleport or collision bypass. Portable regression for first and closing gate across twelve worlds plus native test authored. CI/native pending.

## AI unconfirmed gate-plane reapproach — 2026-12-16
- AI route recovery sector consistency source/portable CI passed (49868667861 / 49868667440).
- Correct remaining near-gate case: when an expected-sector projection is within the 1 cm tolerance and the pawn is physically on or beyond the unconfirmed directed gate plane, enter recovery immediately, without requiring the previous recovery flag. Strict negative-to-nonnegative gate sweep remains authoritative. Near-side approach continues forward, return-side target retains existing clearance validation. Update initial/closing gate tests across twelve worlds and native regression. CI/native pending.

## Vehicle condition timers — 2026-12-17
- Fixed the portable caltrops profile spelling in 8a37ecd. Source and portable CI passed in runs 50026847194 and 50026847491.
- Show remaining race time for EMP, corrosion, gravity mines, spores, adhesion, freezing and oil slip. The V07 purge prompt uses the ready state of the existing special action card. Shared impairment state keeps movement, HUD and purge eligibility in sync. No save or balance changes. Native HUD verification pending.

## Mixed combat regression across twelve worlds — 2026-12-17
- Vehicle condition timers passed source and portable CI in runs 50027657214 and 50027657264. The UE 5.9 HUD still needs a rendered check.
- The previous armed traffic tests used V01 on P01 exclusively. Keep these tests and the unarmed traffic matrix. Add one armed four-car, three-lap simulation on each defined circuit with independently rotated drivers, their health and fire rate, seeded pickups and AI attack decisions every 0.2 s.
- Resolve all eleven ground hazards once at deployment using the same profile, damage multiplier and impairment rules in the game and portable tests. V06 still fires a rear projectile. Keep actor contact, geometry obstruction, authority, damage attribution and charge validation in the UE adapter. Preserve the existing radii, damage and durations.
- Count actual front and rear hits per chassis. Check separate shot, burst, beam and charge accounting, EMP, movement effects, delayed acid damage, exact one-second respawn with unchanged checkpoint progress, individual rewards, and all four finishes. The test uses sampled geometry and planar vehicle contacts. Environmental heat and corrosion damage remain separate scenarios. This does not establish native performance, balance or UE actor behavior.

## Hydro-Dart rival water propulsion — 2026-12-17
- On P05, the short steering target kept V05 below the previous 40% throttle requirement. Request HydroJet on a clear wet straight with at least 150 cm/s between forward speed and requested speed. Retain the clearance, steering, braking, freeze, EMP, cooldown and charge checks. This threshold is provisional.
- Use the existing 1.3 speed multiplier in the AI target while propulsion is active on a clear wet straight, bounded by cruise speed and the upcoming bend limit. Physical thrust, player input and the two-second effect are unchanged.
- The portable P05 test now requires actual V05 activation. In local three-lap comparisons using pickup seeds 173, 17 and 42, activation counts rose from zero to three. Finish times improved by 3.76, 3.72 and 3.74 seconds respectively. All charges were used in lap one. Native UE behavior and final balance remain unverified.

## Rival land-boost activation — 2026-12-17
- Hydro-Dart source and portable CI passed in runs 50030050892 and 50030050833.
- V01 DuneBoost, V04 ThermalOverdrive and V12 UrbanDash now share a speed-deficit policy in the runtime and portable race harness. Require forward travel above 100 cm/s and at least 150 cm/s between forward speed and the normalized command's current target speed; retain the individual clearance floors (22/24 m), steering, no braking, route horizon and existing action validation. Suppress acceleration requests during blocked-motion recovery, including HydroJet. These AI thresholds are provisional; player actions, ability physics, resource capacities and cooldowns are unchanged.
- Add portable and native policy regressions for equivalent targets at different speed caps, deficit boundary, braking, turning, reverse, clear route and invalid inputs. Require all three land-boost chassis to activate in the seeded mixed combat matrix. Compare race completion and actual charge spend; this is not final balance or native testing.

## Rival detour timing — 2026-12-19
- Evaluate the second leg at the estimated arrival time at the entry waypoint. Refresh this estimate from the current vehicle position on every step. Revalidate the retained path against the upcoming gate or bend, traffic and live traps.
- The runtime and portable races now use the same detour state update. Regression cases cover mines arming or expiring on approach, a newly blocked exit, timeout on the exit leg and checkpoint recovery. Only planning changed. Actual hazard contact, ownership, scoring and vehicle stats are unchanged.

## Rival lift and jump exits — 2026-12-19
- Gale-Phantom now needs room for ascent, the timed hold, descent and the existing five-metre exit beyond the obstruction before the next bend or gate. Check this before spending sweeps or requesting HoverLift.
- Share the planned lift and suspension-jump paths with the portable harness. Check live ground traps on every leg, including descent, while retaining native hull sweeps. No extra charges, changes to player flight, or relaxation of braking and steering checks.

## Rival boost pace — 2026-12-19
- Carry active DuneBoost and ThermalOverdrive into the target speed on clear straights. Share the existing physical multipliers and keep cruise, bend, traffic and diversion limits. Preserve wet-only HydroJet behavior.
- Compared with the flight revision across P01/P04/P07/P10 and pickup seeds 173, 17, 42, V01 finished sooner in 11 of 12 starts (mean 6.24 s faster) and V04 in 10 of 12 (4.43 s). These are armed portable races. V12 keeps its original pace after trials on P03/P06/P09/P12 lost time. No changes to player tuning or charge rules.

## Player ground hazard warning — 2026-12-19
- A world-space marker singles out the first hostile ground trap likely to trigger within one second on the current course. At 0.35 s a second chevron appears and the color changes. Include non-damaging oil and EMP traps.
- Use the existing post-motion hazard pass, real trigger areas, arming and expiry, deck position and obstacle traces. Skip consumed and owned traps, flight, dedicated servers and smoke runs. The separate 0.30 s defense and projectile prediction windows, damage and scoring remain unchanged.

## Fixed-step hazard collection — 2026-12-19
- Gather live traps once per running physics step for driving decisions and post-motion contact. Reuse array capacity only within a frame. Preserve owner exclusion, check validity on use and keep autonomous weapon deployment after contact.
- Cull each potential obstacle against the current leg with its trigger radius and safety margin. Remove the fixed 36 m search radius that could hide a far landing. Compare the fast test with exact chord timing over 840 combinations.

## Speed-dependent boost safety — 2026-12-19
- Before requesting acceleration or raising the active target, check live traps over the same straight distance as braking and traffic clearance. A distant trap can cancel extra throttle without causing an early swerve. Reuse the short scan at lower speeds and skip extended scans when already blocked.

## Repeatable mixed-race diagnostics — 2026-12-19
- Add an optional seed and world selection to the portable test executable. Report special use per lap, detour ticks and trap contacts alongside rank and race time. Cross-check totals. Default CI still runs the full suite.
- Use the active obstacle zones when generating pickups in the armed harness. Match the live MudSurge eligibility rule on Bog-Prime. Local mud zones modify grip in addition to the world profile. Leave gameplay unchanged after two more aggressive variants both lost time on average in six seeded trials.

## Incoming projectile direction — 2026-12-19
- Draw an inward marker on the expected impact side for the earliest unobstructed projectile within 0.30 seconds. Add a second chevron when the projectile is actively guided to the player. Project the approach direction in the current camera without displaying the attacker.
- Reuse the opponent defense forecast and pawn hull radius. Preserve the existing guided path sweeps against track geometry and intervening racers. Sample once per rendered physics frame. No automatic player action, hit resolution or balance change.

## 2026-12-28 · Pippo
- D01 now appears as Pippo „Sandfuchs“ Vance in both selectors, with the short name Pippo in race standings and results. The saved ID, six attributes, world, chassis and pinned reference remain unchanged.
- Added an original comic portrait with a propeller cap, based on the creator's character art. The HUD loads it once on demand. Only the game-ready JPEG is staged with the project.

## 2026-12-28 · Crossfire warnings
- The player can see the two soonest incoming projectiles from distinct screen directions. Each retains its own guidance cue. The forecast keeps one unobstructed threat per 45-degree world sector and suppresses overlapping markers after camera projection.
- Preserved the 0.30 s window and single-attack defense logic. Reset all sectors when the race closes or restarts. Added portable and Unreal automation cases for simultaneous threats.

## 2026-12-28 · Race intervals
- Show signed race-clock gaps to the player at the last shared checkpoint in live standings. Compare actual time at the same passage, including across lap boundaries.
- Show confirmed finishers' deficits to the winner in free and career results. Preserve absolute times, open podium slots and unfinished status.

## 2026-12-28 · Circuit preview
- Free and career race selection now preview each course directly from its centerline, first gate and environment intervals. Green marks the start direction. Amber marks special road sections, split at bends. The caption shows lap length in metres and the terrain theme.
- Cache only the selected circuit. Reuse the live minimap projection and keep driver art, owned vehicle controls and planet permissions independent.

## 2026-12-30 · Fixed course obstacles on maps
- Show fixed, authored collision obstacles in both race selectors and the live circuit map as outlined crosses. The selection preview derives its obstacle list from the same road/obstacle builder as gameplay and fits the full road. The live map uses the active race's existing obstacle data.
- Show the number of fixed blockers in pre-race previews and a legend in the live map on affected worlds. No change to collisions, random pickups, AI, career progression or deployed weapon hazards.

## 2026-12-30 · AI RCS return hazard checks
- Zero-G Striker rivals now check the sampled rapid-descent trajectory against the current fixed-step ground-trap registry as well as native collision sweeps. Actual sample arrival times cover stationary and moving descents; no change to the player action or damage rules.
- Portable regressions cover traps arming mid-flight, expiry, lateral clearance, substep continuity and invalid plans. The default complete race suite and seed 17 on the four V11 grids retain identical simulation logs.

## 2026-12-30 · AI passing commitment
- Bind a committed pass to one participant ID; keep the selected side while alongside and until the opponent is at least 350 cm behind, subject to the existing timer, road, clearance, health, traffic and hazard checks. Clear the identity on cancellation, expiry and recovery. No player or career changes.
- Fix numerical cancellation and skipped tiny movements in the portable sphere sweep (test harness only; Unreal uses its native sweep). The existing separation assertion is unchanged.
- Full portable regression: 10,900,068 assertions; all tests passed. Seed 42 matched-harness comparison is mixed: P01/P12 fewer blocks, P09 more; no claim of improved overtaking success or native balance.

## 2026-12-30 · Portable pass diagnostics
- Add per-car pass start and terminal-reason counters to mixed-grid diagnostic logs, with start/end accounting regression. Distinguish observed opponent clearance from a confirmed race-position overtake. No gameplay or native collision code changed.

## 2026-12-30 · Portable race comparison tool
- Add a matched-seed, matched-loadout portable log comparator with per-world elapsed/block/pass-tick totals and optional diagnostic regression limits. Invalid, incomplete or incompatible logs fail rather than silently compare; unit tests run in portable CI.
- Preserve the rejected lead-forecast experiment separately; no game code change or native validation in this tooling increment.

## 2026-12-30 · Off-map player marker
- Keep a visible local player's bearing when the actual position lies outside the live minimap's authored road extents. A hollow cyan marker on the inset map edge and `YOU OUT` distinguish this approximation from its exact on-map position; normal marker and heading return on re-entry. Opponent visibility, checkpoints, recovery, physics and pre-race previews remain unchanged.

## 2026-12-30 · Whole-lap standings gaps
- If the live standings have no same-passage time comparison because two started racers differ by at least one full lap of accepted checkpoint progress, show the signed integer lap gap (`+1L` trailing, `-1L` leading). Return to the time gap within one lap; leave unstarted/invalid/closed race cases unavailable. The gap column identifies seconds/laps. No change to checkpoint acceptance, rank, finish, scoring or persistence.

## 2026-12-30 · Lap checkpoint progress strip
- Add a small gold segmented checkpoint progress strip below the live lap number. It starts empty, advances only for accepted local player checkpoint sectors, resets at the next valid lap start, and fills at confirmed race finish. It does not infer sector distance or award progression. Use a proportional strip for unusually large gate counts. No physics, checkpoint, rank or save changes.

## 2026-12-30 · Native smoke passing trace
- Add opt-in `RR_AI_PASS_EVENT` lines during full native race smoke only, recording world, elapsed time, stable racer/lead grid slots, side, and observed commitment start/end/change reason. Preserve the existing forecast, safety sweeps and action decisions. Ordinary interactive races do not emit these event lines.

## 2026-12-30 · Compare complete portable suites
- Add an explicit `--from-full-suite` comparison mode. Validate the full-suite completion marker and separate unarmed/armed twelve-world grids, then compare only the paired armed 48 finishers. Preserve the existing targeted-log mode and per-world thresholds. CI now also checks the parser on its own actual completed default output while preserving a failing C++ pipeline exit.

## 2026-12-30 · Portable HoverLift decision diagnostics
- Record per-V06 ready decision ticks, mutually exclusive approach/maneuver/route/activation rejection counts and actual activations in armed mixed races. Availability includes mobility, action resources and effect context; the approach count includes the existing command and clearance windows. A tick is not a distinct encounter.
- Check every ready tick is accounted for and the successful activations match the charges spent. Keep existing flight checks, brake/steering decisions and runtime code unchanged. Portable flight collision is still not native 3D validation.
