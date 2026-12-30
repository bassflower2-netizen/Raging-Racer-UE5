# Raging Racer — Unreal Engine 5
Independent combat-racing game, UE5 C++ reimplementation.

Godot reference: https://github.com/bassflower2-netizen/Raging-Racer/tree/5e8176bc9831eafa02a15da21eeec2256b8b450e (0.0.71; previous CI 0.0.70 passed). Original repository remains untouched.

**Development baseline:** Unreal Engine 5.9, Windows x64, C++ arcade combat racing. Engine binaries and third-party marketplace assets are not included. Development is GitHub-first; see [agent rules](AGENTS.md), [roadmap](docs/ROADMAP.md) and [build notes](docs/BUILD.md). No public game release or project license is implied.

**Current milestone (2026-12-30):** Twelve authored greybox circuits, twelve selectable vehicles and drivers, distinct four-button action loadouts, development/free racing, career progression and persistence, race HUD/navigation and rival tactics are implemented in source. Visual assets and balance are provisional. The owner previously reported an interactive UE 5.9 session with working controller input, all four action buttons and lap counting (2026-12-16). That does not establish that the current source builds or runs in Unreal.

**Verification boundary:** Gameplay source at `aefde13` passed a strict local portable suite of 10,905,752 assertions and source checks, plus independent Python tooling tests. These are not a native Unreal build, package, graphics or controller test. The next batched native validation is documented in [Next native playtest](docs/NEXT_NATIVE_PLAYTEST.md). The rejected lead-forecast experiment is separate from main.

**Windows quick start:** on a trusted Windows x64 machine with UE 5.9 and the compatible C++ toolchain, extract or clone main and double-click `FirstPlayable.cmd`. Option 7 runs the editor build, map generation, native automation and startup smoke, then opens the local menu. Option 8 runs the optional automated three-lap race instead. Option 1 checks the environment and option 6 compiles only. Options 4–5 package the candidate. A failed compilation produces a filtered `BuildFailureSummary.txt` alongside `BuildConsole.log` under `Saved/EditorBuilds/<run>`. See [first-playable instructions](docs/FIRST_PLAYABLE.md) for the original Desert acceptance baseline and [packaging script](tools/Package-FirstPlayable.ps1). No Windows package has been verified for the current candidate.

## Historical development notes (starting 2026-12-16)
The owner reports a successful local UE 5.9 launch and multiple driven laps, with the controller, all buttons and lap counter working. This is manual feedback, not a captured native automation log or verified packaged build. The original first-playable acceptance document describes the earlier Desert baseline. The next opt-in prototype is Vulcanis (P04) with a new planar circuit and three marked heat zones. The default generated demo remains Desert (P01). New source changes require independent CI and native testing.

Pelagia (P05) is also authored as an opt-in defined prototype (`?DefinedWorld=P05`): shallow turquoise and deep blue road sections, existing vehicle-dependent planar water handling, and Hydro-Dart water-propulsion context. No true water mesh simulation or final balance is claimed. Vulcanis source and portable CI passed; native testing of the new worlds remains open.

Aeolus (P06) is authored as an opt-in defined prototype (`?DefinedWorld=P06`): four marked crosswind sections, alternating directions relative to the course, gusts based on active race time, and chassis-specific exposure (including the existing Gale-Phantom advantage). No final floating-island artwork or aerodynamic simulation is claimed. Pelagia source and portable C++ CI passed; native tests of the new worlds remain open.

Corrosia (P07) is authored as an opt-in defined prototype (`?DefinedWorld=P07`): two bright green acid-pool and two yellow-green mist sections, distinct damage rates, existing Acid-Runner passive/active corrosion protection, and legacy vertical limits. Flat prototype markings rather than rendered fluid or volumetric fog. Aeolus source and portable C++ CI passed; native tests of the new worlds remain open.

Baryon (P08) is authored as an opt-in defined prototype (`?DefinedWorld=P08`): two purple 2.5g zones and two light-blue 0.35g zones, existing gravity-sensitive chassis tuning and Gravity-Titan stabilization. These are provisional local planar driving modifiers, not global UE gravity or final planetary balance. Corrosia source and portable C++ CI passed; native tests of the new worlds remain open.

Mycelia (P09) is authored as an opt-in defined prototype (`?DefinedWorld=P09`): two organic floor and two spore sections, two small blocking roots, pickup clearance, lingering spore impairment and existing Spore-Stalker resistance. Prototype markings and boxes only, not final jungle artwork. Baryon source and portable C++ CI passed; native tests of the new worlds remain open.

Rubicon (P10) is authored as an opt-in defined prototype (`?DefinedWorld=P10`): three gravel sections, three small blocking canyon rocks and shared obstacle-safe pickups, existing Canyon-Wraith jump, landing and brace rules, and collision-aware AI probes. Flat greybox geometry, not final canyon artwork or a verified jump-over-obstacle course. Mycelia source and portable C++ CI passed; native tests of the new worlds remain open.

Selene-V (P11) is authored as an opt-in defined prototype (`?DefinedWorld=P11`): two .16g and two zero-g sections, four small blocking meteor obstacles, obstacle-safe pickups, existing Zero-G Striker launch and RCS return logic. Ambient .35g and bounded deck attraction remain provisional arcade rules; no real zero-gravity simulation or final lunar artwork is claimed. Rubicon source and portable C++ CI passed; native tests of the new worlds remain open.

Aethelgard (P12) is authored as an opt-in defined prototype (`?DefinedWorld=P12`): two expressway and two slick sections, four blocking roadside barriers, obstacle-safe pickups and existing Neon-Bastion handling/actions. All twelve individual greybox circuits are now authored, not final visual assets or native playtest-certified. Default demo and career routing remain unchanged. Selene-V source and portable C++ CI passed; native tests of the new worlds remain open.

Development Race Setup is available from the generated demo's main menu: choose among all 12 planets, 12 vehicles and 12 drivers independently; 1,728 combinations are selectable, not all playtested. The next race uses the selected defined geometry and driver. No career rewards or unlock bypass. Direct automated launches are unchanged. UE execution and menu layout pending.

CareerPrototype now routes authorized world selections through the same twelve defined circuits as Race Setup. Existing career profile schema, ownership, points and credit rules are unchanged; development URL selections cannot override career access. The new native Career.DefinedTracks regression covers sequential qualification and matching geometry. Native execution remains pending.

Defined AI route planning now uses the same authored obstacle plan as track collision/pickups; missing-route recovery no longer gets overwritten by a forced brake. Portable closed-loop tests now target all twelve circuits for three laps each with planar obstacle and wall checks. Results pending; no full Unreal physics, multi-car or environmental simulation claim for this expanded test.

Portable run 49686020141 confirmed all twelve single-car three-lap trials (36 laps, zero blocked motions). The traffic harness now targets four AI cars on each circuit (144 total car-laps across 12 races), with authored obstacle avoidance and contact response. Identical V01 chassis/driver and varying cruise settings isolate route/traffic behavior; environmental statuses, full combat and UE physics across all worlds are not yet covered. Existing P01 combat cases remain. New matrix results pending.

Portable run 49686467096 confirmed 12 four-car traffic races (48 finishers, 144 car-laps). Rubicon showed 497 blocked motion ticks across two cars but both finished. The local ground-surface composition is now shared by the runtime pawn and portable profile matrix, checking every chassis/driver at grid and zone samples; results pending. Full mixed-car environmental race integration remains separate.

A separate mixed-chassis traffic matrix now runs four different vehicles/drivers per circuit, including each home-world specialist. It applies shared local ground tuning, deterministic wind and timed spore penalties per simulation step. The previous identical-car suite and P01 combat regressions remain intact. Mixed-race completion is not yet verified; heat/corrosion damage, active abilities and 3D flight are not simulated by this matrix.

The local profile matrix passed 7,344 samples. Defined volcanic heat now respects the legacy 300 cm upper boundary. New portable controlled tests cover heat/corrosion rates, specialist guards, environmental destruction without kill credits, exact respawn, and twelve special-action scenarios. These are isolated rules/consumer checks rather than full mixed combat or 3D races; CI and UE execution pending.

The mixed planar environment traffic matrix passed all 12 races (48 finishers, 144 car-laps). Home specialists won from first grid position; this does not establish final balance. Two additional mixed races now apply actual heat/corrosion rules after motion, finite specialist defense resources, and environmental death/respawn without awarding kill credits. Results pending; no mixed 3D or projectile simulation claim.

Career and free Race Setup now select three different rival chassis and drivers independently of the player's selection. The home chassis is included if not chosen by the player and starts at the back; direct smoke fixtures are unchanged. The portable roster regression covers all 1,728 player/world combinations, and does not change player ownership or unlocks. New CI pending.

Career pause navigation passed portable checks. A new native full-campaign persistence test covers sixty simulated wins across all twelve worlds, purchases, upgrades, aborts, progression and reload using a separate test profile. The existing Test-Editor script requires all declared native tests to succeed; no native execution is claimed yet.

All twelve chassis now have distinct original primitive visual layouts derived from the textual catalog, including wheel/track/skid/thruster counts and chassis-specific equipment. Physics and weapon origin are unchanged; these are greybox silhouettes, not final approved assets. Native rendering and CI pending.

The twelve defined worlds now include catalog-inspired original primitive roadside scenery and individual ground/road/wall palettes. Scenery is deterministic, instanced and noncolliding, and checked against the entire road boundary. The original gameplay geometry is unchanged; final materials, landscape assets and native visual/performance validation remain open.

Each defined planet now has an individual provisional lighting palette and four distributed fill lights, with low-opacity distance fog on atmospheric worlds and none on Selene-V. These are art-direction parameters rather than final weather/VFX. Native visual and performance verification remains pending.

Prototype ambient weather now uses a bounded noncolliding instanced particle field: dust, snow, mist, embers, rain, gusts, grit or spores depending on world, with none on the airless moon. Runtime updates are skipped during pause and headless race smoke. Native visuals and performance remain unverified.

Vehicle greybox drivetrain markers now animate from actual signed swept movement. Wheel markings rotate, track markers scroll, and thruster nozzle scale pulses with motion. Cosmetic only; no physics or action changes, native visualization pending.

Prototype action visuals now accompany the existing validated four-slot action activations, including short weapon cues and duration-linked special/defense markers. Effects do not change damage, cooldowns or resource use; expired markers are removed and reset on death. Native appearance pending.

Projectile prototypes now have profile-specific tint and bounded three-segment flight trails; confirmed hit/destruction/respawn cues are also drawn in career. No new gameplay collision or damage. Native rendering and performance remain unverified.

Ground effects now use a bounded pool of short-lived marks generated by actual moving ground vehicles, with braking marks and surface-specific dust/snow/mud/spray prototypes. Fixed the projectile trail history indexing after the portable compiler warning; retest pending. Native graphics remain unverified.

Vehicle audio now has twelve original synthesized engine profiles and 48 action sound variants based on validated action/effect identity. Speed controls pitch, chassis changes invalidate the engine loop cache, and the existing local audio settings/lifecycle are retained. Native listening and performance pending; no external samples or music added.

World ambience now adds eleven original procedural ambient loops, with no atmospheric sound layer on Selene-V. A separate local stream follows the existing audio settings and is cleaned up on pause or race end. These are provisional textures, not real weather recordings; native listening and performance checks remain open.

Rivals now use attached spatialized engine and action audio with a provisional 35 m planar falloff. One-shot counts are bounded and pause stops all racer streams. Hidden rivals are suppressed. Native sound positioning, mixing and performance need verification.

Settings now include an audio mixer with independent engine, effects, ambience and reserved music levels. Legacy settings migrate with neutral channel levels; master volume remains global. Music playback is not installed yet. Native verification pending.

The Music mixer channel now controls a local soundtrack playlist. Place your own authorized PCM16 WAV files in the Git-ignored `Saved/Music/` folder; tracks play alphabetically and repeat, with invalid files skipped. See docs/BUILD.md for format and conversion instructions. No songs are committed or bundled; native playback is not yet verified.

Main menu, race setup and career garage now show original schematic previews derived from the twelve chassis prototypes and planet palettes. The career overview includes planet color discs. Selection rules remain unchanged. Native presentation validation pending.

Driver selection now shows signed attribute bars and signature vehicle/home world schematics. Garage and race setup include all four selected-chassis action identities, base charges, cooldown and timed-effect duration, using the existing catalogs. Gameplay values and selection rules are unchanged; native UI test pending.

Career and free races now share a compact race HUD with live rank/lap/speed/hull, four action cards, minimap, checkpoint guidance and condition/credit readouts. Layout uses the existing virtual canvas; native screen and gameplay tests remain pending.

### Five-tier career upgrades (2026-12-16)
Owner reports the corrected second interactive candidate works. Engine, traction, offense and defense now have five individually priced tiers per owned chassis (10–50% additive multiplier bonus). Garage previews the current and next bonus, next price and max level. Existing schema 1–4 profiles are accepted; schema 5 persists levels 0–5. Defense remains a resistance multiplier (incoming damage divided by the factor). Native compile and gameplay verification pending.
