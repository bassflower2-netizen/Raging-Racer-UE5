# Vehicle actions — user requirement, 2026-12-15
Every one of the twelve vehicles has a distinct chassis-specific forward weapon, rear-deployed weapon (mines, spikes, nails, oil, wire or other appropriate fictional hazards), and active special ability (e.g. boost, jump, invisibility, short shield). Preserve the frozen reference vehicle identities and their existing forward/rear equipment. A forward weapon means its gameplay firing role, not necessarily a front-mounted model. Passive armor does not replace an active ability.

Four Xbox face buttons X/Y/B/A are reserved for vehicle actions. Confirmed by the user: X forward weapon, B rear weapon, Y special ability, A vehicle-specific active defensive ability. Every vehicle has four distinct active actions. Active defense is separate from passive armor and from the special ability, even when both involve protection. Keep acceleration, steering, braking and menu navigation separate from race action bindings. Use configurable action IDs, independent cooldown/ammunition/availability per role, and controller/keyboard parity. Upgrades may modify performance but must not erase the identity of each vehicle's equipment. AI should eventually use the same validated action rules. No action implementation or final ability assignment claimed yet.

## Existing weapon canon and active ability status
| Vehicle | Forward weapon | Rear weapon | Active special | Active defense |
|---|---|---|---|---|
| V01 Dune-Viper | Homing micro-rockets | Titanium caltrops/nails | TBD | TBD |
| V02 Cryo-Fang | Cryogenic twin pulse laser | Liquid nitrogen/mines | TBD | TBD |
| V03 Mire-Crusher | Heavy plasma balls | Tar/oil spray | TBD | TBD |
| V04 Magma-Breaker | Unguided rocket salvo | Magnetic proximity mines | TBD | TBD |
| V05 Hydro-Dart | Twin pulse lasers | EMP mines | TBD | TBD |
| V06 Gale-Phantom | Rotary plasma cannon | Kinetic nail dispenser | TBD | TBD |
| V07 Acid-Runner | Acid plasma | Corrosive oil trail | TBD | TBD |
| V08 Gravity-Titan | Guided heavy rockets | Gravity mines | TBD | TBD |
| V09 Spore-Stalker | Cutting laser | Adhesive oil/spores | TBD | TBD |
| V10 Canyon-Wraith | Rapid-fire rockets | Shrapnel/nail dispenser | TBD | TBD |
| V11 Zero-G Striker | Vacuum plasma blaster | Adhesive magnetic mines | TBD | TBD |
| V12 Neon-Bastion | Pulse laser batteries | Oil/fire mines | TBD | TBD |

The table is a concise reference to existing canon, not a balance specification. Define twelve distinct special abilities, twelve vehicle-specific active defenses and gameplay differences in overlapping weapon families before implementing final loadouts. User examples are not yet individual assignments.

## Proposed individual active effects (0.0.2; design only)
| Vehicle | Y Special | A Defense |
|---|---|---|
| V01 | DuneBoost: Short straight acceleration burst | HeatDiffuser: Temporary rear damage reduction |
| V02 | IceAnchor: Temporary grip increase on slippery ground | ReactiveArmor: Absorb one incoming hit |
| V03 | MudSurge: Temporarily resist bog slowdown | SplitterGuard: Reduce debris and collision damage |
| V04 | ThermalOverdrive: Temporary engine acceleration increase | CeramicBarrier: Reduce heat and energy damage |
| V05 | HydroJet: Short water propulsion burst | WaterCurtain: Briefly disrupt enemy target lock |
| V06 | HoverLift: Controlled vertical lift | WingShield: Temporary lateral shield |
| V07 | PurgeDrive: Clear movement impairment | SacrificialArmor: Temporary corrosion and projectile resistance |
| V08 | GravityAnchor: Temporary high-gravity traction and stability | ReactiveTiles: Reduce incoming explosive game damage |
| V09 | SporeCloak: Brief target-lock invisibility, not collision immunity | VineGuard: Temporary environmental obstacle resistance |
| V10 | SuspensionJump: Short grounded jump | RollCageBrace: Reduce landing and side collision damage |
| V11 | RCSReturn: Controlled downward return impulse while airborne | MeteorShield: Brief frontal projectile shield |
| V12 | UrbanDash: Brief steering-assisted acceleration | RamPlates: Temporary side impact resistance |

These are provisional original game-design decisions, not approved final balance. Effects require implementation and tests. The 48 unique action IDs are now defined in the C++ catalog; no weapon or ability can yet be fired in UE.

0.0.3: isolated C++ action resource state with provisional capacities X/B/Y/A = 12/6/3/3 and cooldowns 0.4/1/5/6 seconds. No effects, input integration or pickup integration yet. Caller must validate effect context before consuming. Inactive state freezes timers and rejects actions/refills; initialize resets for new race. Per-chassis tuning and respawn resource policy remain open.

0.0.4: central FKey mapping X/B/Y/A, provisional keyboard 1/2/3/4. Actor component adapts independent state to authority-checked activation delegate; no action consumed when effect context is invalid or no consumer bound. Race director must explicitly advance time. No pawn binding, effect consumer, network replication or hardware test yet.

0.0.5: typed C++ effect profiles for all 48 actions, provisional active durations and pure context checks for grounded jump, airborne return, water propulsion and impairment purge. Hazard lifetime and damage remain unspecified; no effect execution, projectiles, movement modifiers or component integration yet. Unreal tests authored but unrun.

0.0.6: timed self-effect state and component integration, context checked before charge consumption, same-slot stacking prevented, single-hit defense consumption, expiry and clear on race disable. Caller still supplies authoritative context and consumer readiness. No physical damage/drive/projectile effects or UE compilation yet.

0.0.7: typed incoming-damage resolver implements matching directional/type-specific active defense modifiers (provisional 50% reduction), V02 one valid weapon hit absorbed, V05 targeting disruption left for targeting consumer. Authority adapter validates amount and race enablement. No health pool, collision/hit dispatch, effects visuals or actual UE runtime tested yet.

0.0.8: isolated health and destruction lifecycle stores exact transform, rejects duplicate destruction and offline repairs, emits respawn transition once after one active race second. Full-health restore provisional. Must connect damage resolver, disable actions on destruction, preserve checkpoint progress and handle overlap at same position in actor integration. No physical respawn verified.

0.0.9: authoritative vehicle combat actor component connects action state, defense resolution, health, capped repair and destruction callbacks. Explicit combat enable after initialization/respawn; owner must bind respawn delegate before ticking destroyed state and restore transform before enable. Existing charges retained provisionally across respawn, cooldowns frozen while destroyed. No physical pawn, transform application, overlap resolution, kill attribution or actor automation tests yet.

0.0.37: greybox pawns initialize V01/100 health provisionally, activate at green, receive typed damage via pawn adapter, hide/disable hull on destruction and restore exact saved transform after one active race second (fixed-step precision). Offline-at-step-start racers skip movement and gate events. No weapon producer yet, no overlap resolution guarantee or engine execution. Four-action canon unchanged.

0.0.38: local combined keyboard/gamepad rising edges use canonical X/B/Y/A mapping. V01 Y boost applies temporary 1.5x acceleration and 1.2x speed cap; A rear guard uses existing damage resolver. Provisional tuning, X/B and other chassis requests intentionally rejected before charge consumption. No actual weapon damage source, HUD or engine verification yet.

0.0.39: V01 X/1 triggers a temporary instantaneous forward trace (1800 cm, 35 fictional damage), stops at first blocking object, classifies impact direction and calls pawn damage adapter. Debug line only. Not a guided rocket implementation; canonical weapon unchanged. Misses consume charge; other chassis and rear actions remain unavailable. Runtime verification, attribution and effects pending.

0.0.40: rivals use same forward proxy and rear guard action requests as player, after motion processing at 0.2 s cadence. Check existing resource availability and first obstructing object; no actions for finished or offline rivals. Rear query is defensive awareness, not rear weapon. Sequential decisions and all tuning provisional. Engine tests pending.

0.0.41: V01 B/2 deploys temporary visible rear hazard marker, placement checked before charge consumption, 0.25 s arming, 12 s expiry, 25 obstacle damage on first eligible non-owner contact. AI uses same request. Active race step only, cleanup at normal finish. Discrete overlap approximation and all balance values provisional; no final spike visual, attribution or Unreal execution.

0.0.42: moving V01 projectile replaces instantaneous trace damage. Initial visible straight-ahead target, limited planar homing, swept collision and active-time expiry; player and AI share request. Provisional single projectile, no retargeting or final micro-rocket visuals. UE execution and kill attribution pending.

0.0.43: source pawn carried through projectile/hazard damage; only confirmed destruction broadcasts source, target and life ID. Development coordinator validates player source and rival target, credits 20 provisionally via deduplicating race ledger. No self/environment reward, no career payout. Finish/abort closes ledger and cleans weapons. UE runtime unverified.

0.0.44: seeded unique corridor pickup positions, four each value/repair/recharge, new seed per fixture. Value 15 development credits, repair 35, refill X/B by 6/3 up to capacity. No Y/A refill. Swept contact in participant order, single consume, full resources leave restoration pickup. All amounts/layout provisional. No career settlement or engine verification.

0.0.47: occupied respawn keeps saved transform and restores combat after one active second; pawn blocking temporarily ignored until clearance query passes. No added immunity, world blocking retained. Provisional collision solution; actual UE overlap and projectile behavior require runtime tests.

0.0.48: pickup entry times derived from collision-resolved motion, sorted across all participants and pickups. Exact ties use participant and pickup iteration order; no preferential player collection except ties. Eligibility and availability rechecked; full repair/recharge remains available. Gate/finish still processed first. Regression authored, engine execution pending.

0.0.53: V01 career-only post-finish F1–F4 engine/traction/offense/defense upgrade purchases (40/30/50/45 credits). Persisted snapshot applied next race; engine max speed/acceleration x1.1, grip x1.1, projectile/hazard damage x1.1 at deployment, incoming damage divided by 1.1 before active defense. All provisional; no changes to action identities, rivals or development baseline. Not compiled or balanced in UE.

0.0.56: V02 X CryoPulse uses obstruction-aware forward trace, cyan debug beam and provisional 30 Energy damage; Y IceAnchor applies 1.5 grip multiplier while active; A ReactiveArmor enables existing single eligible weapon-hit cancellation. B NitrogenMine not yet implemented. V02 race selection remains blocked; all effects uncompiled and untested in engine.

0.0.57: V02 B NitrogenMine deploys a distinct non-damaging hazard, slows non-owner target speed/acceleration to 55% for 2 active seconds. Reapplication refreshes remaining time without stacking multipliers. Destruction/end/init clears impairment. V02 AI uses same request paths. Provisional tuning, discrete contact, no final visual or engine verification. V02 race selection pending.

0.0.64: V03 X unguided single plasma energy ball (45 prototype damage), B single-contact oil patch (0.4 grip for 2.5 active seconds), Y MudSurge requires mud, A SplitterGuard reduces typed collision/debris damage; collision/debris producer not yet wired. AI uses shared requests. Dual cannon/spray visuals and final balance pending, career access still blocked.

0.0.65: collision damage from blocking sweeps uses closing planar speed above 700 cm/s, capped at 30, 0.35 s per-pawn cooldown. Apply after motion events only while running, no credits or reciprocal impact damage. SplitterGuard halves typed collision damage via existing resolver. Provisional values, no debris producer or UE test execution.

0.0.69: V04 X three unguided rockets, one charge per salvo, 18 prototype damage each; B magnetic proximity mine, obstruction-checked single-target blast 40; Y ThermalOverdrive 3 s, acceleration x1.65 and speed x1.1; A CeramicBarrier 4 s, halves heat/energy. Shared AI and player validation. No final visuals or engine execution; career access still blocked.

0.0.73: V05 X twin offset pulse beams (14 damage each, same-target hits aggregated), B non-damaging EMP proximity mine (2.5 s new action lockout), Y HydroJet (2 s wet-only acceleration x1.8, speed x1.3), A WaterCurtain (3 s guided-lock disruption, no direct damage immunity). Existing effects continue through EMP. Values provisional, UE execution pending.

0.0.76: V06 X four plasma shots per charge, 9 damage each, 75 ms followup interval; B unguided rear kinetic nail, 16 damage; Y HoverLift 1 s active, bounded +200 cm swept altitude and 600 cm/s rise/return; A WingShield 3 s, side weapon damage half. Burst clears at destruction/race end, already committed followups continue through EMP. Provisional values and continuous deck only; UE unverified.

0.0.79: V07 X acid impact 18 plus 6/s for 3 s, B acid trap 8/s for 3 s, lingering slow x0.8; latest exposure replaces prior source/rate. Y PurgeDrive removes freeze/oil/acid, not EMP; A SacrificialArmor halves corrosion/projectile/energy for 4 s. Provisional values; UE untested.

0.0.82: V08 X heavy guided rocket 48 blast damage, B gravity mine 20 blast damage plus 3 s local gravity impairment (at least 2.5g before chassis exposure), Y GravityAnchor neutralizes gravity deviation for 4 s, A ReactiveTiles halves blast damage for 3 s. Purge clears mine status; all values provisional, UE untested.

0.0.85: V09 X cutting laser 26 energy damage, 24 m range; B single-use spore trap, 2.5 s movement impairment; Y SporeCloak 3 s suppresses rival mesh visibility and guided lock/AI attack selection, not direct hit or collision; A VineGuard 3 s halves obstacle damage, including tagged roots. Local player's body stays visible. Values provisional; UE untested.

0.0.88: V10 X two unguided rapid rockets (15 damage each), B drift nails (16 obstacle damage, 2 s grip impairment), Y grounded suspension jump, A brace halves landing/side collision damage for 3 s. Provisional, continuous deck only, runtime untested.

0.0.91: V11 X vacuum plasma 32 energy damage; B magnetic adhesion mine 12 blast damage and 2.5 s speed/acceleration x.6; Y RCS return only airborne, suppresses return landing damage; A MeteorShield halves frontal projectile/energy for 3 s. Low-g launch once per passage above 700 cm/s. Provisional continuous-deck model, UE untested.

0.0.94: V12 X three simultaneous energy traces (11 each, 20 m), B fire oil trap (18 heat damage and 2.5 s oil slip), Y UrbanDash acceleration x2 and top speed x1.25 for 1.5 s, A RamPlates halves side collision damage for 3 s. Provisional values and visuals; UE untested.
