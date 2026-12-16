# GameBlamer UE5 Developer Skill v0.1.128
Port from Godot reference skill v0.1.75, not a claim of equivalent functionality.
- C++ first; Blueprint/asset integration only where valuable. Separate pure gameplay rules, UObject integration, UI, rendering and network authority.
- Read frozen reference documentation and source at pinned SHA before each subsystem port; keep testable behavioral equivalence, not line-by-line translation.
- User canon: twelve vehicles, worlds, drivers; exact 72 driver values; independent driver choice; career access restricted, points 10/9/8/0, credits only destruction/value pickups, one-second enemy respawn at destruction location; randomized repair/ammo/value items. Preserve vehicle-specific upgrade ownership.
- UE server-authoritative gameplay when multiplayer is implemented; no network capability claimed yet.
- Use versioned save data and explicit recovery; no destructive migration. Keep test/dev mode separate from career.
- Verify compiler, automation tests, Windows packaging, practical controller and performance independently. Source checks are not UE builds.
- Public repo: never commit engine code, credentials or restricted assets; no untrusted workflows on self-hosted runner.

- Mandatory per-vehicle action loadout: distinct forward weapon, rear-deployed weapon, and active special ability. Four mandatory active vehicle actions with user-approved mapping: Xbox X = forward weapon, B = rear weapon, Y = special ability, A = vehicle-specific active defense. Passive armor is separate; all four roles have independent availability and upgrade rules. Preserve canon, separate passive defense and active effects, support independent action resources and controller/keyboard parity. Read docs/VEHICLE_ACTIONS.md before combat, input, upgrades or AI changes.

- Maintain a single C++ loadout identity catalog with four distinct actions per chassis; reject unknown vehicles/slots. Provisional active effects documented separately from executed gameplay. Verify 12 chassis and 48 unique IDs in source and UE automation tests.

- Four action slots own independent charge and cooldown state. Consume only after context validation; inactive vehicles cannot activate or collect refills. Advance cooldown by active race time only. Temporary capacities and cooldowns are prototype values, not final balance.

- Map Xbox face keys centrally, keyboard parity 1/2/3/4 provisionally. Actor component may mutate resources only on authoritative owner, with valid effect context and bound consumer; no charge consumption for absent effect dispatcher. Explicit race-time advance, no unconditional component tick. Network RPC/replication and actual input binding remain separate tasks.

- Maintain a complete typed effect catalog for all 48 action identities. Validate contextual prerequisites before resource consumption (grounded jump, airborne return, water propulsion, impairment purge). Shared effect families do not erase chassis-specific identities. Provisional durations are not executed effects; no physics or damage claims until integration and tests.

- Integrate context validation into the authoritative action component before charge consumption; track timed self-effects independently, prevent same-slot stacking, expire with active race time and clear on disable/reset. Single-hit guard consumed once. State tracking is not physical effect execution.

- Resolve active defense against typed damage and explicit hit direction; reject invalid amounts before consuming one-hit protection. No directional protection for unknown direction. Apply provisional modifier once, not cumulatively. Lock disruption is targeting, not damage immunity. Authority adapter is not full health or hit integration.

- Vehicle lifecycle must issue destruction and respawn transitions once per life. Store exact destruction transform, advance only active race seconds, respawn enemies after 1.0 second without altering checkpoint progress. Block damage and repairs while destroyed; stop timers on finish. Full health restoration and symmetric player lifecycle are provisional, not approved balance. Actor integration and overlap policy remain separate.

- Combat adapter connects validated defense-adjusted damage to life state. Disable actions and effects on destruction before notifications. Respawn world consumer must restore the exact transform before explicit combat re-enable. No actor integration claim without tests; no timer advancement during inactive race.

- Keep career placement points separate from destruction/value-pickup credits. Bind reward ledger to race and recipient IDs, deduplicate confirmed destruction by target/life and pickups by ID. Reject self/environment rewards, closed races and cross-race events. Only career finish produces career reward; persistent atomic settlement and authoritative event integration remain required.

- Career progress tracks nonspendable world points and credits separately. Provisional P01/P02/P03 chain follows Godot reference; no unlock by numeric ID beyond defined test worlds. Reject invalid or repeated settlements before mutation, check overflow and world access. Trusted session binding and persistent atomic save required before public career use.

- Career owns V01 initially in provisional test campaign; dealer purchase validates unlocked world, offer, nonownership and credits before mutation. V02/P02 100 and V03/P03 150 are inherited test prices only. Race access checks owned chassis and unlocked world; do not require new purchases to advance. No persistent transaction claim before save integration.

- Store upgrades per owned chassis, independently across engine, traction, offense and defense. Validate category, world access, ownership, price and funds before debit; five sequential tiers per category with approved tier prices in CareerUpgrades.h and additive +10% per level (max +50%); reject sixth purchase; apply to corresponding resolved base stat once after driver modifiers, never mutate canonical driver data. Actual stat application, save and UI remain separate.

- Freeze career world, owned vehicle and upgrade snapshot at validated race start; allocate unique race ID and route confirmed events only to that session. Finish settles copied ledger and career together in memory; failure leaves both unchanged, abort does not award credits. Persistent profile identity, driver selection, trusted director and durable atomic save remain required.

- Bind sessions to persistent profile identity; reject cross-profile settlement. Versioned career snapshots preserve profile ID, balances, world points, ownership, upgrades and settled race IDs; validate all fields before mutation. Unknown schema fails closed. Disk serialization, backup, conflict detection and atomic recovery remain separate.

- Encode career snapshots with explicit magic/schema, bounded counts and byte size, exact int64 balances, fixed canonical test vehicle slots and CRC corruption detection. Reject malformed/trailing data before mutating live state; CRC is not authentication. File replacement, backup and recovery remain separate.

- Local save store validates primary and temporary bytes, uses exact loaded bytes for stale-write detection, preserves previous valid primary as backup before replacement, refuses corrupt primary or profile mismatch. Single-process serialized access only; file move crash-atomicity is not guaranteed. Explicit recovery and transaction/UI integration remain required.

- Explicit backup recovery requires inspected matching backup bytes, refuses valid primary, archives corrupt original before replacement, preserves backup, validates restored bytes before publishing state. Single-process access only; no crash-atomicity or cross-process locking guarantee.

- Career transaction owner stages purchases and finish in copies, saves against exact loaded revision, publishes only on success. Failed disk commit blocks mutations until explicit reload; no automatic retry against uncertain disk state. Recovery/UI, pending-result reconciliation and engine execution remain separate.

- Career transaction owner exposes explicit backup inspection and confirmation; retain exact inspected revision only until recovery attempt or reload. Inspection does not mutate live career; successful recovery publishes progress and revision together and unblocks mutations. Valid primary remains protected. UI confirmation and physical engine execution remain required.

- Failed race settlement retains pending race/profile/rank in memory, seals late reward events, blocks purchases even after reload and requires explicit retry. If reloaded profile already contains the settled ID, close session without duplicate reward. Never retry against another profile. Pending data is not crash-persistent; recovery during pending settlement remains blocked.

- Retain an internal sealed copy of pending race events. Never clear pending identity before a retry has been verified on disk or found already settled. Caller-side abort or mutation must not alter a confirmed pending result. Pending results remain memory-only until journal integration.

- Pending result journal record must bind race/profile/world/vehicle, rank and earned credits; fixed-width bounded schema with CRC, reject invalid records before publication. Replay is idempotent by settled race ID. Only trusted confirmed results may produce records; journal disk lifecycle and transaction integration remain open.

- Pending race journal stages verified bytes before non-replacing move; identical record is idempotent, different or corrupt record blocks staging. Clear only when validated persisted profile contains settled race ID. Single-process access, no power-loss guarantee; transaction/startup integration required.

- Stage confirmed race result before primary save, replay matching journal on load and after backup recovery, clear only after verified settled ID. Foreign/corrupt journal blocks purchases. Journal staging failures retain in-memory result; power-loss guarantees and UE execution remain unverified.

- Race progress accepts only the expected directed checkpoint for an eligible active racer. Initial start crossing does not count as a lap; finish only after configured full circuits. Destroyed/respawning racers cannot advance via teleport; physical gate crossing verification and director integration required. Three laps and four gates are test fixtures, not final track geometry.

- Race director owns countdown, active race clock, independent participant checkpoint state and immutable finish order. Gate events require running phase and trusted chronological ordering. Live rank uses completed gate progress, grid order breaks ties provisionally. Player finish freezes the test race. Physical crossing, continuous sector ranking and actor integration remain required.

- Checkpoint geometry uses continuous center-segment sweep across a directed bounded vertical gate, with finite normalized planar normal and centimetre units. Return crossing fraction for chronological sorting. Reverse, out-of-bounds, duplicate and explicitly discontinuous movement rejected. World actor and trusted sweep integration remain required.

- Batch collision-resolved racer motion segments, validate all inputs before changing race state, sort gate crossings by fractional step time and advance clock between events. Exact ties use submitted order provisionally. Split motion at collisions, countdown end and eligibility transitions; never interpolate teleport/respawn segments. World actor integration pending.

- Planar arcade driving uses centimetres/seconds, bounded substeps (<=0.05 s), signed throttle, brake, speed-dependent steering, lateral grip and verified wall normals. Initial tuning is provisional greybox only; vehicle/world/driver modifiers, pair collisions and actor/input integration remain required.

- Greybox pawn owns spherical blocking hull, separate non-colliding primitive mesh, overhead camera, combat/action components and explicitly stepped drive model. Read local keyboard/gamepad input without ticking independently. Report actual swept displacement and collision fraction; coordinator must initialize heading, gate simulation by phase, handle collision timing and lifecycle. Prototype input/tuning and camera provisional; no engine verification.

- Greybox race coordinator explicitly steps local pawn at 120 Hz, splits countdown at green, passes swept motion to gate director and freezes on finish. Collision-truncated segments multiply crossing fraction by actual motion fraction. Hitch catch-up capped provisionally; fixture is development-only, not career, no opponents/geometry/combat yet. Engine verification required.

- Build original greybox geometry from engine primitives at runtime; physical boundaries and visible markers align with logical gates on straight sections. No external assets or copied tracks. Test dimensions provisional. Require empty map, verified collision and actual engine execution before claiming playability.

- Greybox rivals use the same explicitly stepped pawn and gate system as the player, with provisional lane offsets, speed control and waypoint steering. No teleport or fabricated progress. Spawn failures clean up partial grid. Real lap completion, collision avoidance, recovery and combat require runtime verification.

- Rival obstacle avoidance uses self-excluding sphere sweeps, speed-scaled clearance, braking and clearer-side steering; timed reverse recovery uses actual drive input, never teleport. Probe ranges and recovery timing provisional; no guarantee of successful full laps until engine tests.

- Reverse recovery must check rear and rear-diagonal clearance before activation and throughout recovery; obstructed rear cancels reverse and commands braking. Thresholds provisional, no collision-free guarantee. Keep four-action mapping unchanged.

- Bind combat lifecycle to pawn: destruction disables movement/collision and hides body; respawn restores stored transform, resets drive, restores body/collision and enables combat. Skip motion for any participant offline at substep start so respawn never advances checkpoints. Prototype full-health 100 and V01 fixture only; exact-position overlap handling and runtime verification remain open.

- Poll approved X/B/Y/A and keyboard 1/2/3/4 with combined rising-edge detection once per frame. Only implemented effect consumers may spend charges. V01 boost modifies copied drive tuning provisionally (1.5 acceleration, 1.2 max speed); defense uses existing damage resolver. Other chassis and weapons remain blocked until implemented.

- V01 forward action uses an explicitly temporary instantaneous trace proxy to validate action consumption, obstruction and damage lifecycle. It is not the canonical guided projectile. Preserve final equipment identity; reject unsupported chassis and rear actions, and replace proxy before final gameplay.

- Prototype AI combat decisions use shared obstruction-aware target queries and the same validated action API as player. Evaluate after motion batch, skip finished/destroyed rivals. Provisional 0.2 s cadence and sequential decisions; actual projectile and hazard implementation pending.

- Prototype rear hazard spawns only when world placement and resource validation succeed, uses active race time, excludes its owner, expires or disappears after one contact, and uses typed damage. Discrete contact checks and provisional tuning require runtime verification. Canonical V01 spike/nail identity unchanged.

- V01 forward proxy replaced by visible simulated guided projectile. Spawn before charge commit, use fixed race-time steps and swept collision, limited yaw steering toward initial valid target, expire on contact or lifetime. No final balance, target cone acquisition, multi-rocket salvo or engine verification yet.

- Confirmed destruction rewards originate exclusively from damage-induced alive-to-destroyed transitions, carrying source, target and pre-destruction life ID. Race coordinator validates participants and running phase, ledger deduplicates. Development credits never settle to career. Close ledger and weapon actors on finish/abort. Provisional kill value 20; no runtime verification.

- Greybox pickups use seeded random selection without replacement from authored corridor slots, excluding grid and corners. Three categories, shared player/AI swept contact; one consumption, no repair/recharge wasted at full capacity. Test credits only, provisional values and player-first contact order. Engine verification required.

- Development HUD reads authoritative local fixture state without mutating gameplay: rank, lap, time, speed, health, test credits, four action charges/cooldowns and race phase. Explicitly label development credits. Layout and fixed fixture capacities provisional; no multiplayer HUD claim or engine verification.

- Development fixture uses explicit default game mode, local empty-level launch documentation and build script with user-provided engine path. Never imply successful engine compilation or playable status from source checks. Fixture lighting and fallback pawn are provisional; no binary map or personal runner setup.

- Exact-position respawn never relocates for occupied spawn. Temporarily ignore pawn blocking while overlapping other pawn hulls, retain world collision, and restore blocking after clearance. No extra damage immunity or fixed grace time. Object-query behavior and overlap release must be tested in engine.

- Pickup contention uses earliest swept sphere entry scaled by actual motion fraction, sorted across all contacts before consumption; exact ties retain input order. Revalidate eligibility and availability at application, leave full-resource pickups for later eligible contacts. Gate/finish events still precede pickup processing; no claim of fully unified event chronology or runtime verification.

- Merge pickup and checkpoint events on the same normalized race-time timeline. Gate events win exact ties; stop processing at player finish. Revalidate pickup eligibility after each gate. Disable finished rivals before post-motion combat. Projectile/hazard timing still separate; runtime unverified.

- Development restart is allowed only after finish/abort and requires a fresh input edge. Close old ledger and transient weapon/pickup actors, destroy old rivals, reset identities, clocks and director. Reuse track and player pawn, initialize new resources and random layout. Never transfer development rewards to career. Engine verification required.

- Career prototype requires explicit launch option and separate Saved profile. P01/V01 only, no free world selection. Confirmed race rewards route exclusively to career session or development ledger. Settle once on finish, abort without payout, block restart on failed persistence and retry pending finish explicitly. No final career UI or engine verification.

- Career HUD distinguishes current race earnings from saved balance, reads persisted planet points and qualification, displays finish points only after successful settlement, and reports blocked startup even without a pawn. Qualification is not a claim that the next world is playable. UE verification required.

- Prototype V01 post-finish garage buys upgrades only through transactional persistence; no mid-race purchases or development mutations. Freeze upgrade snapshot at next race start. Provisional +10% engine speed/acceleration, grip, weapon damage (captured at deployment), defense divisor. Keyboard-only test garage; engine compilation and balance unverified.

- Post-finish garage supports D-pad/arrows and explicit A/Enter purchase edge, retains F1-F4 shortcuts. Track held input even outside garage; navigation and confirmation in same frame cannot buy unexpectedly. One purchase per frame, transactional checks preserved. No change to in-race action mapping. Runtime verification pending.

- Next vehicle dealer offer uses persisted qualification, ownership and transactional purchase checks. V02 Cryo-Fang X7 purchase at P02 qualification, provisional 100 credits. Ownership does not imply drivable implementation; prevent launching unsupported chassis. Keep P01/V01 race unchanged. Runtime verification pending.

- V02 CryoPulse uses obstruction-aware instantaneous energy trace and temporary cyan beam, IceAnchor applies grip multiplier, ReactiveArmor consumes one eligible weapon hit via existing resolver. Provisional effects only; V02 must remain unavailable for racing until freeze mine and integration are ready. No shared V01 identity substitution.

- V02 NitrogenMine uses single-contact non-damaging temporary movement impairment; owner excluded, active race time only, no stacking of speed multipliers, reset on destruction/end/init. Provisional 2 s and 0.55 speed/acceleration multiplier. AI uses shared V02 request paths. Race selection still pending and UE tests unrun.

- Career garage selects only implemented owned V01/V02 chassis for the next P01 race, validates entry again at launch, applies selected chassis upgrade snapshot and displays actual action identities. Selection is session-local, not persisted; development player stays V01, mixed V01/V02 rivals use shared combat APIs. P02 track and engine verification remain pending.

- Use one course geometry profile for physical track dimensions, logical gates, rival corners and pickup slots. P01 square preserved; P02 rectangular fixture is provisional, not accessible until career world routing is integrated. Planet-specific traction and visuals remain separate.

- Gate career fixture world and chassis selection through both implemented course/consumer support and saved progression. Freeze active world independently of next selection; bind gates, pickups, track rebuild and career settlement to that world. Allow owned starter on Glacies without forced purchase. Selection remains session-local; P03 qualification does not imply playable P03.

- Freeze a validated vehicle/world surface profile at race initialization for every pawn. Compose from immutable base tuning each step: surface grip/brake/acceleration/coast, owned upgrades once, then timed action and freeze modifiers. Preserve P01/V01 baseline; ice coefficients provisional, no final 144-pair balance or driver integration claim. Same rules for player and rivals.

- Rival driving consumes the same effective tuning as pawn physics, computes braking distance from current speed and brake coefficient, limits approach speed by corner grip and corrects signed lateral slip. Maintain rear clearance recovery. AI special requests use existing validated action resources; provisional safe straight boost and slip-dependent IceAnchor heuristics, no guarantee of completed laps until engine tests.

- Bog-Prime fixture uses explicit mud profiles with speed, reverse speed, acceleration, grip and coasting resistance; Mire-Crusher has relative mobility advantage. MudResistance restores surface penalties only on mud in a copied profile. V03 and P03 remain launch-blocked until consumers and routing are integrated. Values and geometry provisional.

- V03 prototype forward plasma is unguided swept energy projectile; rear oil patch applies independent nonstacking timed grip impairment, owner excluded, cleared on life/race transitions. MudSurge only spends on mud, SplitterGuard uses typed collision/debris resolver. No physical collision damage producer or final dual cannon/spray visuals yet; V03 remains career-blocked until routing and HUD integration.

- Derive provisional collision damage from closing planar velocity before wall response, reject initial penetration, cap damage and rate-limit repeated contacts per pawn. Defer application until motion/gate/pickup processing completes and only while race is running. Moving pawn only, no collision credits or symmetric impulse claim. Clear pending impacts on life/race transitions. SplitterGuard consumes typed collision damage through shared resolver; debris producer remains separate.

- Career fixture now supports P01-P03 and V01-V03, cycles only eligible selections, preserves starter eligibility, offers V03 at P03 qualification for provisional 150 credits. P03 rivals include three chassis. Preserve save schema and transaction gates; P04 remains unsupported.

- Career snapshot schema 2 supports four fixed world/chassis slots; read schema 1 with three slots and initialize new slot to zero/unowned, write schema 2 only. Pending journal schema 2 preserves fixed width and accepts legacy schema 1 with original bounds. Preserve exact revision bytes and backup behavior; P04 progression does not enable fixture travel. Provisional V04 price 200.

- Vulcanis provisional geometry includes two shared nonblocking heat-strip boxes. Use the same zone data for markers and authoritative active-race heat events, no environmental kill credits. Heat exposure is chassis-specific and existing typed defense applies once. P04 and V04 remain launch-blocked until action consumers and routing are ready.

- V04 uses transactional three-projectile unguided salvo, one charge only after all spawns succeed; magnetic proximity mine checks track obstruction, single eligible target blast. ThermalOverdrive differs from DuneBoost; CeramicBarrier uses existing heat/energy resolver. AI heat guard uses normal resources. P04/V04 career still blocked; visuals and runtime unverified.

- Career fixture now exposes qualified P04 and owned V04 via existing transactional dealer and cycling; V04 price 200 provisional. P04 rivals V02/V03/V04, four participants total. P05 remains unsupported. Keep active world frozen and existing schema 2.

- Career schema 3 reserves all twelve canonical world/chassis slots, reads schema 1 (3 slots) and 2 (4 slots), validates exact IDs and qualification, writes only schema 3. Journal width unchanged; version-specific slot limits. Later dealer prices remain undefined; fixture access independently limited to P01-P04. Sequential qualification provisional.

- Pelagia uses shared shallow/deep planar water zones, frozen race course and location-dependent surface composition for both player and AI. No physical buoyancy or water rendering yet. Hydro-Dart has relative water advantage; P05/V05 launch remains blocked pending actions and routing.

- V05 twin offset energy traces aggregate same-target simultaneous hits, EMP mine disables new action requests without consuming charges or stopping steering; clear impairment on life/race transitions. HydroJet requires water and applies only while wet. WaterCurtain drops existing guided target and prevents acquisition, never direct-hit immunity. P05 launch still blocked pending career routing; engine tests pending.

- Career fixture now exposes qualified P05 and owned V05, provisional dealer 250 credits, P05 rivals V03/V04/V05. HUD shows wet depth and EMP lockout. Preserve schema 3 and eligibility gates; P06 remains blocked.

- Aeolus P06 uses continuous floating-ring deck and two shared planar crosswind zones. Deterministic gusts sample active race time for all racers and chassis exposure. External acceleration is bounded, enters drive velocity before sweep, and retains planar collision handling. V06 hover represented only by provisional surface coefficients; no real vertical lift or gap traversal yet. P06/V06 launch blocked.

- V06 rotary plasma burst consumes one charge, queues three timed followups, clears on life/race transitions; rear kinetic nail is a distinct unguided backward projectile. HoverLift moves the swept pawn vertically up to 200 cm above deck, returns smoothly, remains within gate height and uses continuous deck; no gap traversal or general gravity simulation. WingShield halves side weapon hits only. P06/V06 career blocked; UE tests pending.

- Career fixture now exposes qualified P06 and owned V06 via dealer (300 provisional credits), P06 rivals V04/V05/V06. HUD displays lift height relative to deck. P07 remains blocked; schema 3 unchanged. Continuous deck only, runtime unverified.

- P07 shared pool/mist zone geometry, post-motion typed corrosion damage without kill attribution, chassis exposure coefficients. Pool altitude limit 180 cm, mist 450 cm. P07/V07 launch blocked until action consumers and routing. No final acid rendering or lingering debuff yet; UE tests pending.

- V07 acid impact and rear trap apply bounded latest-source corrosion and slow, no stacking; delayed damage resolves after motion while eligible, clears on life/race transitions. Purge clears freeze/oil/acid only after successful action request, not EMP. SacrificialArmor uses typed damage resolver; P07 career still blocked. Engine tests pending.

- Career fixture now exposes qualified P07 and owned V07 via dealer (350 provisional credits), P07 rivals V05/V06/V07. HUD displays lingering corrosion status. P08 remains blocked; schema 3 unchanged. Runtime unverified.

- Baryon P08 shared high/low gravity zones, per-chassis exposure and pure gravity surface composition before upgrades, 64 pair profiles. Neutral gravity preserves existing worlds. GravityAnchor neutralization helper exists but action not yet connected. No global physics gravity change or free flight. P08/V08 career blocked.

- V08 heavy guided rocket uses typed blast; rear gravity mine applies bounded nonstacking gravity impairment. Anchor neutralizes zone and mine gravity modifiers without changing global physics; PurgeDrive clears mine impairment. ReactiveTiles halves blast damage only. P08 career blocked pending routing; UE untested.

- Career fixture now exposes qualified P08 and owned V08 via dealer (400 provisional credits), P08 rivals V06/V07/V08. HUD distinguishes zone gravity from mine status. P09 remains blocked; schema 3 unchanged. Runtime unverified.

- P09 organic floor and spore cloud zones, two side root blockers, bounded spore impairment with chassis exposure and PurgeDrive/life reset. 81 pair profiles. P09/V09 blocked until action consumers and routing. Root collision uses existing generic collision damage, no dedicated obstacle damage yet. UE untested.

- V09 cutting laser direct trace, single-use spore trap, timed cloak hides rival mesh but not collision and blocks guidance/AI target selection; local player mesh stays visible. VineGuard protects typed root obstacle damage; ordinary walls remain collision. P09 launch blocked pending routing. UE untested.

- Career exposes qualified P09 and owned V09 (450 provisional credits), rivals V07/V08/V09. HUD spore/cloak status. Corrected accidental extra projectile argument and wired V09 flag to rear hazard. P10 blocked; schema 3 unchanged. UE runtime unverified.

- P10 Rubicon gravel zones and side rocks, 100 pair profiles. Bounded standalone ballistic jump and landing damage rules authored; not yet connected to pawn movement or action. P10/V10 remain career blocked. No actual ramps/gaps or UE verification.

- V10 two-shot rapid salvo, drift nail trap, grounded jump and landing brace connected. Jump reconciles swept actual height; landing damage deferred with collision settlement. P10 blocked pending career routing. Continuous deck only; elevated respawn and collision edge cases require UE testing.

- Career exposes qualified P10 and owned V10 (500 provisional credits), rivals V08/V09/V10. HUD grounded/airborne height. P11 remains blocked; schema 3 unchanged. Continuous deck and engine unverified.

- P11 lunar zones (.35/.16/0g), meteor side blockers, per-chassis planar grip/acceleration/braking exposure; 121 pair profiles. Bounded flight supports gravity scale and return thrust, with minimum deck attraction even at zero-g. V10 jump consumes local gravity; V11 action and lift initiation not yet wired. P11/V11 career blocked. Engine unverified.

- V11 vacuum plasma, adhesion proximity mine, bounded automatic lunar launch once per low-g passage, airborne RCS return and frontal shield connected. RCS suppresses own landing damage; adhesion cleared by PurgeDrive/life reset. P11 career blocked. Continuous deck and engine unverified.

- Career exposes qualified P11 and owned V11 (550 provisional credits), rivals V09/V10/V11. HUD lunar gravity, flight/RCS and adhesion status. P12 remains blocked; schema 3 unchanged. Continuous deck and engine unverified.

- P12 urban expressway and slick pavement, paired street barriers and complete 144 pair surface profile matrix. P12/V12 remain blocked until action consumers and career routing. Provisional greybox and coefficients, engine unverified.

- V12 pulse battery three simultaneous traces, single-contact heat/oil trap, distinct urban dash and side collision guard. All 48 action consumers authored; P12 career routing remains blocked. No runtime verification.

- Career exposes qualified P12 and owned V12 (600 provisional credits), rivals V10/V11/V12. All 12 worlds and chassis now routed; HUD urban surface and V12 action labels. Schema 3 unchanged. Career completion milestone and viewport layout pending. UE unverified.

- Career champion derived from all 12 worlds individually meeting the existing 50-point threshold. No new save schema, no extra credits, no forced chassis purchase. HUD completion gated on ready, unblocked career; previous worlds remain replayable. Engine unverified.

- Audit pass: pickup generation must use frozen ActiveWorld; V10/V11 respawn resumes descent from exact destruction altitude; pending collision discard includes landing damage; V03 AI defense before brake early return. UE unverified.

- Combat audit: typed projectile/hazard dispatch replaces positional boolean lists; ground-deployed traps use deck altitude and all trap effects require unobstructed line of sight. Projectile final lifetime step is integrated. UE verification pending.

- Geometry audit: all pickup candidates check hull/obstacle clearance, centreline fallback, bounded sampling and explicit twelve-slot validation. Track perimeter and centre walls extend above bounded flight; corner fills scale with course. Authored 384 layout cases, UE unverified.

- Persistence audit: explicit backup recovery replays pending journal before readiness; journal staging compares decoded identity across schema versions; deterministic settled-race serialization and early CRC validation. Single-process assumption retained; UE tests unrun.

- HUD uses viewport-scaled logical coordinates and selection-following garage window; row count shared with navigation. Authored layout regression for seven viewport sizes and all 17 selections. No visual engine verification.

- Compile-readiness pass: explicit double approach interpolation, component collection type deduction, correct V06 rear effect classification and HUD footer reserve. Source checks expanded to local includes and UHT generated-header ordering. Actual UE build pending.

- Local Windows x64 UE 5.9 test harness validates engine version, builds editor, runs RagingRacer automation namespace headlessly, rejects empty/missing or non-success reports. No self-hosted runner configured; actual execution pending.

- Exact 72 driver percentages copied from pinned canonical JSON and checked by source CI. Independent rival driver assignment; acceleration/top speed/handling/weapon strength/defense consumers, offense cadence helper not yet wired. Player driver selection and persistence pending. Provisional interpretation, UE unverified.

- All six driver attributes now have consumers: forward/rear cooldown divided by offense factor, defense applied once to rounded health capacity (not damage reduction), drive and weapon strength retained. Session-local career driver selection D01 default, 18 garage rows, rivals exclude player's driver. Persisted choice and initial character selection pending; UE unverified.

- Career schema 4 adds one validated driver byte, reads schemas 1–3 with D01 default. Driver changes commit atomically before UI publication; race session freezes driver. Journal remains schema 3. Initial pre-race selection pending; UE unverified.

- Career entry opens driver preview with canonical name, six attributes and qualitative strengths/weaknesses. Left/right and deliberate A/Enter confirmation save selection before race initialization. Existing world/chassis gates unchanged; development mode unaffected. No portraits or engine execution yet.

- Rival tactics use separate provisional decision preferences (pace, braking margin, low-health attack threshold, rear range and reserve), not changes to 72 canonical attributes. Shared action validation remains mandatory. No pickup targeting or active overtaking yet; UE unverified.

- Rival pickup policy prioritizes missing health/ammunition, bounded current-straight diversions, rejects gate crossings and near corners, checks course clearance and live hull sweep. Existing pickup consumption unchanged. Provisional thresholds; active overtaking and UE verification pending.

- Rival passing uses slower-racer recognition, closing speed, straight distance, bounded lateral target, geometry and live hull sweep, short side lock/cooldown and emergency braking. Existing physics and driver percentages unchanged; no claim of successful runtime passes.

- Rival race strategy adapts requested pace, braking margin, pickup threshold and pass health threshold to checkpoint rank, lap and health. No rubber-banding or physical stat changes. Continuous within-sector rank and runtime verification pending.

- Continuous live ranking projects eligible swept endpoints onto the current ordered rectangular sector, including wraparound. Fraction only breaks equal checkpoint counts; gates reset it, respawns cannot update it and finish order remains chronological. Runtime validation pending.

- Leading rival may choose a bounded early defensive line against a closing lateral pursuer, only with clearance, no alongside racer, no gate diversion, no pass or pickup target. One .65s side commitment and 2s cooldown; normal obstacle braking stays active. Provisional and UE unverified.

- AI planning audit: race-owned weak pickup registry replaces repeated global pickup discovery; full target search limited to ~10 Hz with cached target revalidation each fixed step. Frozen course reused; rear probes only during stuck/recovery, maneuvers reset when ineligible. No measured performance or UE run yet.

- Rival route synchronization now uses the next validated checkpoint and rectangular leg projection. Missed gates target the approach side; wrong-leg recovery uses ring corners. Recovery suppresses tactical diversions and reduces requested speed, never teleports or awards gates. UE unverified; corner transition behavior requires practical tuning.

- Planar polyline lookahead primitive and bounded corner aiming added; sampled road clearance protects corner transitions. Missed-gate recovery remains latched until at least 400 cm behind the required gate. Existing rectangular tracks unchanged; arbitrary track integration and UE tests pending.

- Shared planar closed-polyline track definition validates bounded nodes, segment widths and ordered gate distances, derives gate geometry and sector fractions. All twelve rectangular fixtures adapted without changing gate positions; active ranking caches definition. Nonrectangular geometry, self-intersection validation and AI integration remain pending. UE unverified.

- Defined-road builder generates continuous triangulated planar road, shared mitred edges, blocking wall segments and gate markers from a track definition. Rejects extreme mitres and boundary intersections. ProceduralMeshComponent engine plugin enabled. Existing runtime fixtures still use legacy geometry; new builder not executed or wired to career. Width transitions taper at nodes; gate/road parity at transitions needs integration audit. UE unverified.

- Optional development-only ?DesertPrototype=1 selects a six-segment planar Desert course, five gates, procedural road and centerline pickup layout, generic sector ranking and basic lookahead navigation. Career unchanged. Rectangular tactical diversions disabled in this mode; missed-gate recovery and arbitrary-track clearance pending. UE unverified.

- Defined-road navigation uses nearest arc-length projection, validated sector bounds, shortest ring return toward required gate approach and clearance-checked shortening of lookahead chords. Physical road triangle/boundary checks also constrain Desert live ranking. Invalid targets brake; tactical diversions still disabled. UE unverified.

- Defined-track tactics use separate straight horizon bounded by next gate and heading change, physical road clearance and existing live sweeps. Pickup, pass and defensive targets enabled on opt-in Desert mode; recovery suppresses them. Legacy career unchanged; UE unverified.

- Gate widths derive from conservative symmetric intersection with actual mitred boundaries, not nominal segment width alone. Road plans reject nonadjacent centreline intersections and invalid gate cross-sections. Legacy constant-width fixtures retained; varying-width projection still uses nominal width with physical road check in defined mode. UE unverified.

- Desert prototype nominal half-widths 850/450 cm create wide straights and a narrow leg with tapered transitions. Generic defined-road pickups use bounded seeded sampling, randomized lateral position and kind order, actual road clearance, gate/grid exclusion and minimum separation. Exactly four of each kind or fail the layout. UE unverified.

- Shared defined-world catalog selects P01/P02 via exact development URL option; legacy Desert alias retained, conflicting options fall back to default and career excludes defined tracks. Glacies eight-leg/seven-gate planar course uses existing P02 ice handling and generic defined road, ranking, tactics and pickup layout. No localized ice visuals or new physics values; UE unverified.

- Defined-world environment zone intervals in centreline centimetres, sorted/non-overlap validation, physical road membership query and noncolliding overlay geometry. Glacies two ice intervals; existing whole-world surface coefficients unchanged. Overlay color needs vertex-color material; no localized handling effect yet. UE unverified.

- Defined Glacies ice intervals apply additional grip/brake multipliers to a copy of the base world profile, sampled for player and rivals each simulation step before drive tuning. V02 native penalty .90/.95 versus other chassis .70/.80. No cumulative degradation or speed bonus. Legacy career unaffected; UE unverified.

- Bog-Prime P03 defined prototype uses nine segments, eight gates and three local mud intervals. Extra mud penalties apply to copied world profile; V03 reduced penalties and existing MudResistance effect applied afterward. Both player and rivals sample zones; career unchanged. Provisional geometry and coefficients, UE unverified.

- Batch owner playtests at substantial milestones or when a native-only blocker prevents meaningful progress. Run available CI each change, keep a known-working revision and record pending native checks. Garage portfolio is read-only and derived from installed tiers and approved prices; no extra rewards or save fields.
