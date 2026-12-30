# First Playable v0.1.0 — acceptance gate

Historical first-playable acceptance gate, starting source baseline 0.0.127
(one Desert development race). The owner reported a playable interactive
UE 5.9 session on 2026-12-16; later development expanded the source to all
12 worlds. This original checklist is retained as a foundational regression,
not current release status or a feature freeze. For the current candidate,
see [Next native playtest](NEXT_NATIVE_PLAYTEST.md). Preserve all career canon.

## Quick start on the Windows development host

Extract or clone the trusted repository, install UE 5.9 and the compatible
Visual Studio C++ toolchain, then double-click FirstPlayable.cmd. The menu
checks the environment (1), starts a standalone race (2), runs regressions (3),
packages Windows (4), or packages and launches the exact new EXE (5).
If more than one matching engine is found, pass -EngineRoot explicitly.
The assistant does not install software, change PowerShell execution policy,
terminate processes, or publish builds. If script execution is blocked, review
the trusted source and your local policy; do not disable security globally.
Environment checks are advisory; UBT remains the compiler/SDK authority.
Each assistant run records a transcript in Saved/FirstPlayableAssistant.
Option 5 requires a clean Desert fixture readiness marker in PackagedGame.log;
manual acceptance remains mandatory even if the marker is present.

## A. Local build and setup (Windows x64, UE 5.9)
- [ ] Install the matching Unreal Engine and compatible VS C++ toolchain.
- [ ] Clone trusted main; record the exact commit via git rev-parse HEAD.
- [ ] Close any open Unreal Editor instance for this checkout.
- [ ] Run: powershell -NoProfile -File tools/Start-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -RunTests
- [ ] Preserve automation report and Saved/DemoRuns/<run>/PrepareMap.log and FirstPlayable.log.

The launcher builds first, then uses editor-only Python to create or load
/Game/Maps/FirstPlayableGenerated with a PlayerStart at (1600,0,120).
Existing maps are not overwritten. If a partial generated map remains after
failure, inspect it and move it aside manually before retrying. Map creation
is authored, not yet tested on UE. The launcher does not install Unreal,
configure a runner or package the game. It uses
the non-career DefinedWorld=P01 development fixture. No persistent career
reward may be awarded in this mode.

## B. Interactive acceptance
Record PASS/FAIL/NOT RUN for each item; retain a screenshot or video and log
for failures. A normal process exit is not evidence that these passed.
The standalone launcher now requires RAGING_RACER_FIXTURE_READY in the
session log and rejects RAGING_RACER_FIXTURE_FAILED. Initialization failures
show the failing stage in the HUD and are logged with world and vehicle IDs.
Readiness means the fixture initialized, not that driving or finishing works.

- [ ] Window opens, track and HUD visible; one player, three distinct rival actors.
- [ ] Countdown transitions to a running race; keyboard throttle/steering/brake work.
- [ ] Controller triggers and left stick respond; X/B/Y/A activate front/rear/special/active defense, independent resource use and HUD feedback.
- [ ] Road collision and camera behave; no falling through track or invisible blockers.
- [ ] Rivals move, navigate all ordered gates, recover from missed gates, and complete laps.
- [ ] Forward weapon and rear hazard produce visible effects and valid combat feedback.
- [ ] Destroyed rival returns after one second at recorded destruction transform; no duplicate reward or checkpoint progress.
- [ ] Repair, ammunition and value pickups appear; valid collection changes only the intended state.
- [ ] Finish three laps; countdown, timer, ranking and result agree. Race ends without a crash.
- [ ] Restart with R/Menu; clean grid, reset clock, fresh pickups, no orphaned weapon actors.
- [ ] Repeat at least three races, including deliberate collision, destruction and restart.
- [ ] Capture actual frame time and hardware configuration; no invented performance target.

## C. Before calling the build a Windows demo
- [ ] Resolve all blockers from A/B. Re-run after fixes.
- [ ] Create and verify a reproducible project-owned startup map for cooking.
- [ ] Run packaging command below; confirm package manifest and root launcher.
- [ ] Launch the generated executable outside the editor on the test host with no map arguments; verify Desert loads and repeat section B.
- [ ] Document exact build commit, known limitations, controls and tested hardware.
- [ ] Keep unlicensed art, credentials and engine binaries out of public Git. Public distribution is a separate decision.

### Packaging command

```powershell
powershell -NoProfile -File tools/Package-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -RunTests
```

The package script builds the editor, prepares the generated map, optionally
runs Unreal regressions, and invokes UAT BuildCookRun for Win64 Development
with that map explicitly cooked. Default game map points to the generated
map; only that map defaults to Desert without launch options. Career and
other map options retain their previous behavior. The output is a fresh
Saved/FirstPlayablePackages/<run>/Archive directory. The manifest records
the launcher checksum and runtimeVerified=false. Retain the whole packaged
directory, not only the EXE. UAT output is not proof of playability.
No packaging has been executed in Unreal yet.

Career points, dealer, saves, twelve-world progression and final assets are
not acceptance requirements for this first isolated race. They must be
validated separately before a career demo. The initial prototype uses
primitive visuals and provisional balance. No item above is marked passed
until observed on an actual Unreal host.

## Script-only regression checks

The Windows GitHub-hosted workflow `first-playable-scripts.yml` parses the
PowerShell scripts, checks engine-root detection against temporary fake
installations, checks Python syntax, and runs bootstrap unit tests with a
simulated Unreal module. Run locally with:

```powershell
powershell -NoProfile -File tools/Test-FirstPlayableScripts.ps1
python -m unittest discover -s tools -p test_first_playable_map.py -v
```

These checks do not install or launch Unreal and do not establish that the
real Unreal Python API, compiler, cooker or packaged game works. Retain the
actual engine and runtime checks in sections A–C as the release gate.

## Build failure evidence

The editor build now saves stdout and stderr plus the native exit status in
`Saved/EditorBuilds/<run>/BuildConsole.log`. Packaging saves the corresponding
`PackageConsole.log` next to the package manifest (or partial archive on failure).
Nonzero native exit codes fail the operation; no package is certified on failure.
The script-only Windows suite checks successful and failing native commands.
For troubleshooting, share the relevant console log, PrepareMap.log or runtime
log as applicable after reviewing it for private paths or other sensitive data.
No automatic log upload is performed.

## Real-engine startup smoke gate

Test-enabled launches now execute `Test-StartupSmoke.ps1` after the editor
build, map bootstrap and automation suite. This starts the actual Unreal
world with NullRHI, explicit P01 development mode and -RRStartupSmoke.
It checks four racers, five gates, twelve initial pickups, transition from
countdown into running, at least two active race seconds, actual player
acceleration across the first gate, subsequent braking below 100 cm/s,
and at least one rival moving and one advancing through a gate. The check
fails if these conditions are not observed within twelve race seconds.
The smoke-only pickup seed is fixed at 173; normal races remain randomized. It exits via a unique success or failure log marker. The runner
requires both a clean exit and a success marker and stops only its own
process on the 180-second timeout. Logs remain in Saved/StartupSmoke.
This mode refuses career and non-Desert launches and does not operate in
Shipping builds. It injects test-only driving commands into the normal
motion consumer, not keyboard or gamepad events. It does not check
rendering, human input, complete laps,
combat balance or packaged execution. Actual UE execution remains pending.

Defined-course starting grids now derive all four vehicle positions from the
first gate and its forward direction. The pre-spawn guard verifies 200 cm
road-edge clearance, 260 cm pairwise spacing and sampled straight approaches
through the first gate. P01/P02/P03 retain their original initial positions;
legacy career grids are unchanged. Automation cases cover all three defined
tracks and an empty-road rejection. These are geometric preconditions, not
proof of physics collision behavior on the actual Unreal host.

## Prototype presentation

The vehicle shell now includes primitive cabin, nose, rear wing and four
wheel meshes using existing engine geometry. The collision sphere, vehicle
statistics and action consumers are unchanged. Visibility propagates to all
body parts during destruction, respawn and cloaking. The development HUD
labels visible vehicles YOU / AI 1 / AI 2 / AI 3 in distinct colors.
Press C or click the right gamepad stick to toggle between the original
world-aligned overhead view and a higher, vehicle-heading-aligned overhead
view. The four combat buttons remain unchanged. These are provisional
presentation choices, not final authored vehicle models. Manually verify
camera orientation, visibility, labels and action mapping in the real demo.

Development pickups now have distinct nonblocking primitive silhouettes:
repair cross, twin ammunition blocks and credit sphere. Their existing
collection rules and random placement are unchanged. The local development
HUD labels available pickups FIX / AMMO / CR with green, blue and gold text.
It highlights the next required checkpoint with a gold projected line when
both endpoints are visible, a checkpoint number and direct distance in metres.
The target advances using the real ordered gate state; consumed pickups are
not labelled. Verify readability, correct ordering, collection and camera
changes in the actual UE session. These are provisional visuals, not final art.

The local development HUD now includes a fixed world-aligned minimap (+X up,
+Y right), with a uniform scale derived from the current circuit geometry.
Defined tracks include their actual road boundaries; legacy development
tracks use their centreline. The map shows ordered gates, a gold next-gate
marker, player direction and the same visible rival colors as the race HUD.
Destroyed or cloaked rivals are not marked. Positions outside the map bounds
are omitted rather than clamped to misleading locations. Projection regression
cases cover scale, orientation, bounds and P01/P02/P03 road geometry.
Verify readability and correct updating while driving and changing cameras.
The map is a prototype display, not a navigation or collision authority.

The development combat HUD displays bounded health, four color-coded action
cards, actual charge capacity, and cooldown recovery using the action state's
fire-rate-adjusted duration. Resource availability distinguishes countdown or
respawn inactivity, EMP, empty resources and cooling. AVAILABLE indicates
resources only: contextual ability restrictions can still prevent activation.
Career HUD and action bindings remain unchanged. Automation covers bounded
fractions, state precedence and adjusted cooldown progress. Manually check
readability at different window sizes and with live damage, recharge, EMP,
respawn and abilities. No real Unreal render has been verified yet.

Combat presentation now uses short world-projected HUD rings for confirmed
nonlethal damage, destruction and respawn; destruction adds radial sparks.
Per-pawn cues are bounded and continuous damage cannot repeatedly refresh a
live cue. Hidden opponents do not generate hit cues, and race reset clears
all cues. Rockets/nails use elongated primitive silhouettes while energy
projectiles retain round shapes. These are placeholder HUD/mesh effects,
not Niagara particles, audio or final explosions. Damage, credit accounting,
collision sweeps and the one-second respawn rule are unchanged. Automation
covers cue timing, priority and reset; verify actual visuals in the UE demo.

## Placeholder audio

Original mono 24 kHz PCM synthesis supplies eleven short sound profiles.
The locally controlled player's engine uses a replenished half-second buffer
with speed-dependent pitch and volume; action, damage, destruction, respawn,
accepted pickup and countdown/GO events trigger short local cues. Engine
playback stops on destruction, end of race and actor teardown. Sound is
suppressed for -nosound, dedicated servers and startup smoke runs. No external
assets or imported music, no spatialized rival engine or weapon audio yet.
Synthesis automation covers deterministic buffers, length and peak bounds;
actual procedural playback, audio-device compatibility, timing and mix must
be verified in the Windows Unreal session. Audio is presentation only.

## Demo main menu

The generated Desert startup map opens a local keyboard/gamepad menu:
Start Race, Controls, Settings (session audio on/off), Quit Game. Navigate
with arrows or D-pad, confirm with Enter/A and return from subpages with
Esc/B. Esc or Xbox View during a race opens the pause menu; after finish it
returns to the main menu. R/Menu still restarts after finish.
The original X/B/Y/A action roles remain reserved during racing. Space or
right shoulder (RB) brakes; this is a provisional controller binding.
The menu does not offer unrestricted vehicle or planet selection, modify
career data, persist settings, or appear in career or other development maps.
-RRDirectRace and -RRStartupSmoke bypass the menu. A successful manual
package launch requires selecting Start Race before checking fixture readiness.
Verify menu rendering, actual controller input, audio mute, return/restart,
and quit on the installed Unreal host; pure menu-state tests are authored.

## Race results

Completed development races show actual finish rank and time, three recorded
lap times (best highlighted), confirmed enemy destructions and collected value
items with separate credit totals. Timing starts at each accepted start/finish
crossing; total race time also includes the approach from the grid after GO.
The reward ledger counts only accepted, deduplicated events, so the results
do not award new credits or persist development rewards. Aborted races do
not show completed results. The career garage and settlement are unchanged.
R/Menu restarts; Esc/View returns to the main menu where available. Regression
cases cover timing, duplicate events, late events and reset. Actual engine
compilation, race completion and screen rendering remain pending.

## Local race pause

Esc/Xbox View opens pause during countdown or running in the generated demo.
Resume, Restart Race, Settings and Main Menu are available. The game-mode
returns before accumulating time or advancing the race director, movement,
AI, hazards, projectiles, action cooldowns and respawn timers. This is a local
simulation pause, not global Unreal world pause: cosmetic cue timers and
already-playing short sounds may finish. The engine loop is stopped and the
session audio preference restored on resume. Held action buttons are latched
on resume so menu confirmation cannot trigger defense. Restart and return
abort and close the old development fixture; no career settlement occurs.
No pause is introduced into career or automated direct-race mode. Manual
acceptance: pause during countdown, active fire cooldown and destroyed-car
respawn; verify times and positions are unchanged until resume, then verify
restart, audio setting and return. Unreal runtime tests remain pending.

## Persistent demo settings

The main and pause menus provide audio on/off, volume 0–100% in 20% steps,
default camera orientation, three window sizes (960x540, 1280x720, 1920x1080),
and windowed or borderless desktop fullscreen. Confirm cycles the selected
value; Up/Down selects rows. Changes are saved independently to
Saved/FirstPlayableSettings.txt, using a versioned validated format and a
temporary file. Invalid data falls back to safe defaults at startup. Display
changes are applied only in standalone game worlds, not PIE; window size is
limited to desktop dimensions. Audio and default camera are applied at
race start and resume. Camera changes with C/right stick are temporary;
the saved default is changed in Settings. No career save is modified.
Tests cover settings encoding, validation and navigation. Actual monitor,
audio and persistence behavior still require the installed UE host.

## Next acceptance gate

Feature expansion for the first playable is now secondary to a real UE 5.9
Windows x64 editor build, automation, startup smoke and hands-on race. Use
FirstPlayable.cmd option 3 for the automated gate; option 2 for manual race.
Source-only CI is not evidence that the game compiles or plays.

### Isolating the first native build

FirstPlayable.cmd option 6 (or tools/FirstPlayable.ps1 -Mode Build) now runs
only the editor C++ compilation, without map generation or automation. On
success, run option 3 for map generation, automation and the startup smoke.
Map generation is bounded to 15 minutes and reports the log on failure;
inspect any partial map before retrying. The spawn consumer now validates the
actual player transform instead of requiring a movement return value when the
pawn already occupies its generated PlayerStart. These are preparation fixes,
not an executed Unreal build. Attach the current BuildConsole.log if the
compiler fails, or the relevant PrepareMap/StartupSmoke log if later stages fail.

### Automation acceptance hardening

Test-Editor.ps1 now limits the launched Unreal automation process to 30 minutes
by default (configurable via -TimeoutMinutes) and retains its log on failure.
The report must contain successful RagingRacer results, including the seven
explicit demo regressions for world geometry, minimap, combat HUD, combat
cues, race results, menu/settings and original PCM audio. Missing or unfinished
required tests fail the gate; this minimum list does not claim exhaustive
coverage. Simulated report-validation tests run on GitHub-hosted Windows
without Unreal. A real compiled-engine automation pass is still mandatory.

### Native portable logic regression (without Unreal)

The hosted portable-logic workflow compiles the original DemoMenuState,
VehicleActionState, VehicleLoadouts, RaceCheckpointState and CombatHUDReadout
headers with GCC C++20, strict warnings and a small independent test-only
value-type adapter. The adapter lives outside Source; never add it to the
Unreal include path. Tests exercise all 48 action identities and resource
cycles, ordered checkpoint and lap sequences, menu navigation, all 144
supported settings combinations and invalid settings, plus HUD status bounds.
A green result means these selected logic cases passed against the adapter;
it does not validate real Unreal types, UHT, actor code, rendering, audio,
engine ABI, packaging or a complete race. Native UE remains the next gate.

Portable regression expansion: actual damage/effect, vehicle lifecycle, race
 director and reward ledger headers now compile with the independent test
adapter. The matrix exercises 12 defenses against 9 damage categories and 4
impact directions, 8 step partitions of the one-second respawn, repeated life
identities, rank and lap timing, duplicate credit rejection and career-only
settlement (10/9/8/0 points, 50 threshold). The first expanded run exposed a
fixed-step floating-point boundary: ten 0.1-second steps could sum below 1.0.
A 1e-12-second rounding tolerance corrects that boundary without changing the
one-second rule; a matching Unreal regression is authored. The portable
transform is a test value, not verification of the actual Unreal world pose.
Real engine build, runtime and packaging remain required.

Portable driving and geometry regression: GCC now compiles the original
ArcadeDriveState, TrackDefinition, TrackRoadGeometry, DefinedWorldCatalog,
DefinedStartGrid and pickup layout headers through the isolated adapter.
Checks cover four simulation step sizes, acceleration and braking, forward
and reverse speed limits, steering, wall-normal velocity response, all three
defined tracks, directed gate sweeps, four-car grid clearance, 128 centreline
samples per course and 64 pickup seeds per course. All 30,247 assertions
passed in hosted portable run 6 (49641365473); source run 279 also passed.
The adapter uses its own vector math and deterministic random generator;
these checks are not validation of Unreal collision, rendering, random
sequences or actual driving. No production tuning changed in this iteration.

### Portable rival decisions and world/driver matrix

Portable C++ run 8 (49642004171) passed 39,302 assertions. The selected
production headers now cover the rival brain, driver tactics, world drive
profiles, rectangular checkpoint recovery, pickup/pass/defense target
policies and race strategy. All 1,728 combinations of 12 worlds, 12 vehicles
and 12 drivers were exercised for valid tuning, straight launch decisions
and emergency braking. Further cases check missed-gate recovery on every
rectangular fixture, overtaking target clearance, defensive line eligibility,
pickup desirability, final-lap pace, low-health caution and blocked-rear
recovery. No production tuning changed. These isolated decision checks do
not prove an entire lap, multi-car overtaking, Unreal collision probes,
actual combat or completion of a race. A complete closed-loop simulation
and the real Unreal build/run remain separate acceptance gates.

### Closed-loop three-lap driving regression

Portable run 10 (49642559213) passed 39,332 assertions including three
complete single-car trials with production ResolveDefinedRoute,
FGreyboxRivalBrain, FArcadeDriveState, FRaceMotionBatch and FRaceDirectorState.
Each trial used V01/D01, the first grid position, world-specific baseline
drive tuning, a 0.02-second step, and sampled planar road-clearance probes.
Results (simulated active race seconds): P01 136.209, P02 280.916,
P03 247.557. All completed three laps, with zero rejected movement steps
and zero route-recovery ticks. The test stops after at most 900 simulated
seconds per course. This is a closed-loop integration of pure C++ rules,
not an Unreal race: no other cars, combat, pickup contacts, local surface
zones, actor collision sweeps or rendering. No production tuning changed.
Next gate: multi-car traffic/finish ordering and the actual UE editor build.

### Four-car closed-loop traffic regression

Desert P01, four V01/D01 cars from the actual defined start grid, three
laps each, cruise requests .62/.78/.70/.55, fixed step .02 seconds.
The first traffic run (49643221496) failed: two cars finished, two became
blocked by the harness's symmetric all-or-nothing collision rejection.
After inspecting RacerPawn::StepDrive, the test-only collision adapter was
changed to sequential swept contact clipping with normal-based velocity
response, rather than stopping both cars. Portable run 13 (49643520381)
then passed all 160,579 assertions: ranks 1/2/3/4 at 172.344, 173.188,
173.658 and 174.559 simulated seconds, respectively; 12 total laps,
46 clipped movement steps, 914 ticks with an accepted passing target.
No car is teleported. Active cars maintain at least 220 cm separation
within numerical tolerance. Separate director observers follow each car
until its own finish, because actual local races end at player finish.
Finished cars leave the portable traffic set. This validates an approximate
planar traffic harness, not actual Unreal collisions or completed physical
overtakes. No production AI, tuning or collision code changed in this
iteration. Combat, pickup contacts and local environment zones remain
outside this scenario. Actual UE build and in-engine race remain pending.

### Four-car controlled combat and pickup regression

Portable run 15 (49644526184) passed 281,680 assertions. In a separate
P01 traffic trial, a controlled confirmed-hit event destroys one car at
step 100; it respawns after exactly 50 steps of 0.02 seconds with its stored
position, heading and checkpoint progress preserved. Action resources
are disabled while destroyed and restored to eligibility without free
refills. Three controlled pickup placements exercise the actual
FindPickupContact and FRaceMotionBatch chronological contact processing.
Observed: one repair, one recharge, one value pickup, one respawn, 35
credits (20 destruction + 15 value), duplicate rewards rejected, no
persistent development reward. All four cars completed all three laps
with ranks 1–4. This is a deliberately injected damage event, not an
executed projectile/hazard trajectory or autonomous combat decision.
Pickup placement is controlled in this scenario, not randomized; earlier
portable layout tests separately cover randomized placement. Collision
and respawn overlap handling use the approximate test harness. No actual
Unreal build, actor execution or packaged game is claimed.

### Autonomous armed traffic regression

Portable run 17 (49645212780) passed 401,521 assertions. One V01/D01
AI independently selected targets and activated its front and rear
resources in a four-car P01 race. Twelve micro-projectiles and six
caltrop hazards registered contacts, five destructions and respawns
occurred, and 100 development credits were recorded. All cars completed
three laps. The original guided yaw, impact direction, projectile
parameters and hazard timing/range are shared with the actor consumers
through PrototypeCombatGeometry.h; weapon balance is unchanged. The
portable adapter samples road visibility and uses geometric sphere
contacts, not Unreal sweeps. The 100% hit rate is scenario-specific, not
a general AI accuracy measurement. No autonomous special/defense action
was exercised in that run. A subsequent four-armed-car regression adds
rear-guard activation, mitigated-hit checks, ammunition accounting and
wall-radius priority; its result must be verified separately. Actual
Unreal build, actor execution and package remain unverified.

Portable run 18 (49645569000) passed 521,145 assertions including the
prior one-armed trial and the new four-armed trial. All four V01/D01
racers finished three laps. Finish order car 1/2/4/3 at 174.304,
175.139, 175.557 and 176.490 simulated seconds. Observed 41 shots/41
hits, 24 deployed traps/21 contacts, 12 active defense uses, 24
mitigated hits and 13 confirmed destructions with 13 exact-position
respawns. The sum of development credits was 260; each ledger's
settlement returned zero persistent credits and points. Resource
accounting matched every consumed activation. These metrics describe
one deterministic portable scenario with shared rule code and approximate
contacts, not expected balance or live Unreal performance. No special
ability or randomized pickup contact was exercised in this trial. Source
checks run 299 and portable run 18 passed; Unreal compilation remains open.

### Full combat, boost and randomized pickup trial — open regression

Portable run 19 (49646152318) compiled, but the full seed-173 trial
failed: two cars finished and two remained at two laps, in near-contact
on the final straight after more than 36,000 clipped movement steps.
The earlier scenarios still completed. A plausible production blind
spot is that recovery previously required low speed and a short forward
probe; swept motion can be blocked laterally despite a clear probe.
FGreyboxRivalBrain now receives the preceding swept motion fraction and
actual displacement from GreyboxRaceMode; persistent near-zero clipped
motion also requests a rear probe and qualifies for the existing
reverse recovery. Rear safety checks remain intact. The portable
traffic harness consumes the same feedback, and both portable and
Unreal automation cases were added for a clear forward probe with
blocked motion. This is a candidate correction, not yet evidence of a
successful full race or actual UE collision behavior. Run 21
(49646829516) is the verification run; do not remove or weaken the
seed-173 all-finisher gate. Additional seed coverage follows only once
this regression is resolved. No vehicle or reward balance changed.

Run 21 (49646829516) subsequently passed 643,053 portable assertions.
All four cars completed seed-173's three laps at 179.552, 180.393,
180.806 and 181.749 simulated seconds. Observed: 62 shots/59 hits,
36 traps/32 hits, 22 destructions/respawns, 12 defenses, 26 mitigated
hits, 3 repairs, 4 recharges, 3 value pickups, 21 front and 12 rear
charges refilled, 8 boosts, 796 boost ticks, 331 pickup-aim ticks and
485 total development credits. The motion-feedback change resolves this
reproduced portable deadlock. Unreal execution remains unverified.

### Three-seed regression completed; next gate is native Unreal

Portable run 22 (49647094076) passed 883,335 assertions, including all
three full P01 combat races (seeds 173, 17, 42): 12/12 cars finished,
36/36 laps, 69 destructions and exact-position respawns, 205 shots/197
hits, 108 traps/96 contacts, 24 boosts, 10 repairs, 12 recharge pickups,
9 value pickups and 1,515 development credits. The tests use a fixed
portable RNG and approximate contacts; these are not Unreal results.
Source run 309 also passed. All seven default required UE automation
paths were checked against their actual C++ declarations. A Windows
script regression now exercises the default report validator with
synthetic results generated from source names, to detect stale paths.

Do not treat additional portable assertion counts as progress toward
native engine compatibility. The next acceptance gate is a real UE 5.9
C++ build on the owner's Windows x64 machine: FirstPlayable.cmd, option
6. If it succeeds, option 3 runs actual automation and startup smoke,
then option 2 opens the first playable race. If compilation fails, use
Saved/EditorBuilds/<run>/BuildFailureSummary.txt and BuildConsole.log.
No executable or in-engine gameplay is verified yet.

### Native automation coverage gate

The Windows script regression on run 22 (49647351452) verified that the
seven minimum required test paths match the 87 simple automation tests
currently declared in the C++ test source. Test-Editor.ps1 now requires
all declared simple test paths in addition to the minimum gate, and
rejects duplicate report entries. New script regressions use synthetic
reports to exercise full coverage, missing tests and duplicate results.
This does not execute any Unreal tests. The native compiler and editor
remain the next acceptance gate; do not increase portable test counts
as a substitute for the real build.

### Native startup action gate

The actual engine startup smoke now calls all four public V01 pawn action
requests after the existing player acceleration, checkpoint and braking
checks. It requires each request to consume exactly one charge, start a
cooldown, and reject an immediate repeated request without additional
consumption. It compares effective acceleration and max speed before and
after the boost (1.5x and 1.2x), then calls the production recharge pickup
consumer twice: the first must refill front and rear, the second must
reject an already full loadout, and special/defense charges must remain
spent. The script requires the extended pass marker Actions=4 Cooldown=1
Boost=1 Recharge=1. These checks are authored for actual engine execution,
not yet executed in UE. They verify activation and refill consumers, not
projectile impact, defense effectiveness, physical pickup contact, manual
controller input or a complete race. No vehicle balance changed.

### Combined native validation and play

FirstPlayable.cmd option 7 (or `FirstPlayable.cmd -Mode ValidateAndPlay`)
now runs the editor build, map generation, full declared Unreal automation
suite, extended startup smoke and interactive race in one invocation.
It stops at the first failed gate. Startup smoke suppresses autonomous
rival weapon requests so hostile fire does not confound the deterministic
player movement and resource checks; normal races retain their combat
schedule. Each smoke action logs its slot, charges, capacity and cooldown.
This is a convenience and diagnostic improvement, not a passed native
build or a packaged executable.

### Native build evidence

The combined launch mode passed Windows script run 28 (49649211559).
Build-Editor.ps1 now requires the expected nonempty Development Win64
editor module after UBT exits successfully. It writes EditorBuildResult.json
in the same Saved/EditorBuilds run directory as BuildConsole.log. The
record includes engine version, target, configuration, DLL size and SHA256.
It is local evidence of UBT success and module presence, not proof of a
fresh rebuild, loadability, completed automation or playable gameplay.
The automationVerified and runtimeVerified flags remain false. If the
build fails, retain BuildFailureSummary.txt and BuildConsole.log instead.
The Windows regression uses mock files to check evidence generation.
A real UE installation is still required; no self-hosted runner has
been configured by these changes.

### Initialization failure recovery

Windows script run 31 (49650026369) passed the mock editor DLL evidence
checks. During source review, the runtime fixture initialization path
was found to retry every frame after an idle-stage failure. The game
now latches the failure, displays the failing stage and waits for R or
Xbox Menu to retry. Escape/View returns a failed demo fixture to the
main menu instead of opening the pause menu. Explicit retry aborts and
resets an already-started partial fixture; idle-stage failure paths
retain their existing cleanup and reuse behavior. The launch acceptance
check still rejects a session that logged a fixture failure. These
changes have not been executed in Unreal. No new gameplay or balance
changes; the actual native build remains the next acceptance gate.

### Native restart smoke gate

The authored engine startup test now performs two complete startup/action
cycles in the same game world. After the first it aborts and calls the
normal ResetFixture path, checks cleared participant/pickup arrays and
invalidated IDs, and rejects surviving live projectile/hazard actors.
The second fixture must use fresh race and player IDs and pass the same
drive, checkpoint, action, cooldown, boost and recharge checks. The
runner requires the restart marker and final Cycles=2 Restart=1 marker.
The race is deliberately aborted after the action checks; this is not a
completed three-lap race or actual projectile-hit test. Actual UE execution
remains pending. The startup failure latch and return/retry paths also
remain unverified in-engine.

### Finished rival retirement

Windows script run 32 (49651002316) passed. Source review found that
EndCombat stopped movement but retained the actor's collision, unlike
the portable traffic trial which removes finished cars from traffic.
EndCombat now disables actor collision and hides non-player bodies,
while preserving the pawn reference and race director's finish result.
InitializeCombat restores actor collision for the next race. Destruction
and one-second respawn use their separate existing hull collision path.
The native two-cycle smoke now calls the same retirement consumer on a
rival before aborting, checks inactive/hidden/noncolliding state and
requires collision restored on the next grid; Retire=1 is required in
the final marker. This directly tests the consumer when run in UE, not
an actual rival completing three laps. Unreal execution remains open.

### Native destruction and respawn gate

Windows script run 33 (49651794401) passed. The two-cycle native smoke
now injects a controlled lethal damage event into a real rival pawn
through ReceiveRaceDamage before the first teardown. It checks hidden
body, disabled hull, zero health, disabled actions and exactly one
20-credit destruction reward. A repeated hit must be ignored. It
advances that pawn's combat clock in 119 fixed 1/120-second steps,
requires it to remain destroyed, then advances the final step and
requires restored health, visibility, eligibility, hull collision and
exact destruction transform, unchanged checkpoint progress and no extra
credits. The runner requires the dedicated respawn marker and Respawn=1
in the final smoke result. This is a controlled actor-consumer check,
not a projectile flight test or a measurement of wall-clock respawn
latency under normal gameplay. Actual Unreal execution is still required.

### Native pickup contact gate

Windows script run 34 (49652092702) passed. The native startup smoke now
checks all three pickup types using real pawn StepDrive displacement,
FindPickupContact and AdvanceWithPickups. After validating the regular
12-item startup layout, the smoke replaces it with three controlled
actors positioned at the entry boundary of the observed sweep, before
settling the motion events. Repair must add up to 35 health, recharge
must restore front/rear charges only, and the value actor must award
exactly 15 credits once. A stationary second dispatch must leave a
full-ammo pickup available and must not credit the consumed value again.
The script requires the pickup marker and Pickups=3 in the final result.
This deliberately places fixtures after the motion step but before
contact settlement, and does not establish random-layout gameplay,
actual controller input, or a full completed race in Unreal. The new
native test is authored, not executed. No normal race balance changed.

### Native weapon contact gate

The first native smoke cycle now also places the existing player and one
respawned rival on a controlled straight section of P01, retires the other
rivals, clears prior projectile/hazard actors and advances the player's
existing cooldowns. It calls the normal forward request and steps the
spawned rocket actor through actual UE sweep queries, requiring exact
shared-profile damage and no damage to its owner. It then places the rival
at the normal rear deployment position, calls the rear request and checks
that the caltrop cannot damage before arming, then triggers once with the
expected damage and no extra kill credit. The runner requires the dedicated
weapon-contact marker and WeaponContacts=2 in the final result. This is a
controlled, stationary-target fixture; it does not demonstrate autonomous
weapon accuracy, a complete live race or all chassis-specific weapons.
No weapon balance changed. Unreal compilation and execution remain pending.

### Optional complete native race regression

Windows script run 36 (49653439824) passed. The existing rival driving
command builder has been extracted into a shared coordinator function.
An opt-in non-shipping `-RRFullRaceSmoke` mode uses that same function
for the player pawn, with production movement, opponent tactics, weapons,
randomized pickups (seed 173), checkpoints and reward settlement. It does
not alter normal human input or the existing short startup smoke mode.
The full-race result requires the player to complete three timed laps,
a valid rank, progress by all three rivals, clean fixture closure and
consistent credit accounting. Normal race rules end the race when the
player finishes; the test does not require all rivals to finish. It
fails after 900 active simulated seconds or a runner wall-clock timeout.

Run after native build and map preparation with:

```powershell
powershell -NoProfile -File tools/Start-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -PrepareOnly -RunTests -RunFullRace
```

This mode is authored but has not been compiled or run in Unreal. It is
optional and does not add a gate to the ordinary first-playable launch.
Do not confuse the portable test successes with a successful full UE race.

### Full race assistant and diagnostics

Windows script run 38 (49654218514) passed. The optional native full
race test is now exposed as FirstPlayable.cmd option 8 (or `-Mode
FullRace`). It builds, prepares the map, runs the native automation and
startup gates, then launches the headless three-lap test. Option 7
remains the faster interactive launch path, without the full race test.
The full-race test logs each participant's rank, completed laps, gate
progress, eligibility, speed, health, position and heading every ten
simulated seconds and on failure. This permits diagnosis of actual UE
traffic stalls from the local FullRaceSmoke.log. No normal race behavior
or balance changed. New script wiring is covered by source assertions;
actual native compilation and gameplay remain unverified.

### Prototype visual readability

Windows script run 40 (49654571418) passed. The first-playable candidate
now assigns grid-slot colors (cyan player, red/orange/purple rivals),
dark wheel/cabin accents, green repair, blue recharge and gold value
pickup materials. Defined tracks receive a dark brown road, contrasting
walls, distinct zone colors and white start/gold checkpoint markers.
The runtime helper discovers supported vector color parameters on the
existing engine shape material before creating dynamic material instances;
if unavailable, the original material remains. Colors are provisional
UI/readability decisions, not approved final chassis liveries. No external
assets or engine content are committed; collision, track geometry and
balance are unchanged. Material support, shading, actual appearance,
compilation and frame rate must still be verified in the installed engine.

### Defined track surroundings

The defined-course renderer adds a nonblocking backdrop below the road
and one instanced mesh component for dashed centerline markings. Dashes
avoid gates and are checked against the road plan; spacing is bounded to
approximately 256 instances. The additional geometry is visual-only,
with collision, overlaps, navigation contribution and shadows disabled.
Existing dynamic livery materials are reused on restart rather than
nesting new instances. This provisional visual layer uses engine basic
shapes only. No race geometry, combat values or steering parameters
changed. Actual rendering and performance have not been verified in UE.

### Start line and checkpoint readability

Defined tracks now generate a two-row checkerboard over the existing
start/finish strip using its physical gate width (4–64 columns), and
paired forward-facing chevrons before each later checkpoint. Chevron
arm corners are validated against the existing road plan. The shared
instanced marking constructor disables collision, overlaps, shadows
and navigation contribution. Decoration failure is not a race failure.
The track definition, blocking geometry, checkpoints and vehicle tuning
are unchanged. Colors and mark dimensions are provisional design choices;
actual rendering, compilation and performance remain unverified in UE.

### Dynamic overhead camera framing

Source check run 368 (49656287231) passed for the preceding markings.
Both overhead camera modes now use a camera-only smoothed velocity lead
(up to 450 cm) and elevation increase (up to 600 cm), reaching their
maximum targets at 2500 cm/s. Exponential smoothing uses simulation
seconds and the post-collision velocity. The offset is world-aligned to
actual motion, including reverse, and is reset on drive reset, respawn,
restart and camera-mode switching. Existing camera orientation and
control bindings remain unchanged. The portable suite exercises the
actual new framing header with four step sizes, bounds, stopping,
reverse, invalid input and reset. Actual engine camera behavior and
rendered visibility still require the local UE build. Framing constants
are provisional design choices, not changes to vehicle physics.

### Camera mode continuity

Portable C++ run 29 (49657057274) passed 884,202 assertions, including
867 additional camera checks. Source review found that the live C/right
stick camera toggle was not reflected in the saved demo settings and
could revert when resuming from pause. Live camera changes now update
and persist the demo setting once per change; applying an unchanged
camera mode no longer resets the framing. Both automated smoke modes
remain excluded from live input/settings writes. This is a source-level
integration fix; real pause/resume, controller input and rendered camera
motion remain unverified in UE.

### Local controller input normalization

The existing local drive input consumer now uses a shared pure resolver.
Trigger inputs are finite and clamped to 0–1, steering to -1–1. Existing
12% throttle and 15% steering dead zones are retained, but the remaining
range is rescaled continuously to full input instead of jumping at the
threshold. Opposite keyboard keys cancel without falling back to an
active analog axis. Keyboard axis ownership is independent for steering
and throttle. Four action bindings and brake mapping are unchanged.
The portable regression checks all 16 keyboard combinations, both
analog dead-zone curves, neutral triggers, invalid values and reverse.
Source review also confirmed that held action buttons are synchronized
at fixture startup and pause resume; no change to these rules was needed.
This is provisional control calibration, not a change to vehicle balance.
Actual Xbox input and native engine compilation remain unverified.

### Native build handoff — 2026-12-15

Portable C++ run 31 (49658029387) passed 892,803 assertions (+8,601
input checks); source run 380 (49658029353) passed. This verifies the
portable logic, not the UE integration. Hold new feature additions at
this candidate until the first native compile and race can be attempted.
On the trusted Windows x64 development machine with UE 5.9 and the
compatible C++ toolchain, download or update main and launch
FirstPlayable.cmd. Option 7 builds, prepares the map, runs automation
and the short smoke, and launches the interactive race. Option 8 adds
the optional full-race regression instead of the interactive session.
If the build fails, retain BuildFailureSummary.txt and BuildConsole.log
under Saved/EditorBuilds/<run>. If a native test fails, retain its log
and report. No native build or executable has been verified as of this
handoff. Further portable test counts are not a substitute for this gate.

### Native runtime failure reporting

The race coordinator now emits RAGING_RACER_RUNTIME_FAILED with a stage,
rival index (if applicable) and elapsed race time for internal aborts
caused by pawn loss, combat activation, missing race progress, invalid
motion or motion/pickup settlement. Deliberate user cancellation remains
separate. All four launch/test paths reject this marker even after an
initial fixture-ready marker and a normal process exit. Source assertions
check the four script gates. Native compilation and execution remain
pending; no race balance or new game feature has been added.

Windows script run 45 (49661040140) and source run 390 (49661040246)
passed, including all four runtime-marker gates. Follow-up review moved
the terminal-phase guard ahead of pawn validation: a lost player pawn
now aborts an active race once, instead of logging the same failure on
every subsequent tick. Normal restart/menu handling remains before this
guard. This fix has not been run in Unreal.

### Partial startup recovery

Source review found that an explicit retry after a setup failure before
Director.Begin could clear the error while bypassing ResetFixture cleanup:
Director.Abort does not transition an idle director. The coordinator now
tracks the possessed pawn as soon as possession is validated and permits
ResetFixture for an idle director only when a latched startup error exists.
This allows the normal teardown to run for partial starts while preserving
the existing active-race and career-save guards. Native execution remains
unverified; no new gameplay features were added.

### Isolated startup action checks

After the live player acceleration/braking and rival checkpoint checks,
the startup smoke now places the eligible cars at validated, separated
P01 straight-section poses. The controlled action/pickup sequence no
longer depends on incidental traffic positions from the movement test.
The subsequent pickup sweep still uses the real pawn collision and
chronological pickup dispatcher. Relocations do not generate gate or
reward events; normal races and the full-race smoke are unchanged.
The positions are test-only fixtures, not a balance change. Native
execution is still required to validate the controlled checks.

### Participant validation at countdown

Source run 396 (49663280276) passed. The coordinator now validates all
four parallel rival arrays and the three rival actors/progress records
before countdown activation or indexed simulation. Lost actors and
inconsistent roster state use the existing runtime failure/teardown
path instead of unchecked dereferences or array accesses. The expected
three-rival fixture size is unchanged. Native UE verification remains
pending.

### Build failure handoff

The compiler summary now treats the native exit status separately from
recognized diagnostics. An exit-only failure includes the final 40 log
lines as unclassified context rather than hiding the underlying message.
When more than 100 diagnostics occur, the summary indicates truncation
and still preserves the final exit code. The complete original log is
retained unchanged. Share the local summary after reviewing paths and
private information; no automatic upload is performed. Mock regression
cases cover exit-only failures and diagnostic truncation. Native UE
build remains pending.

### Native source identity

Windows script run 48 (49664855362) passed after repairing the syntax
regression from run 47. Editor builds and Windows packages now record a
SHA-256 fingerprint of relative paths and raw file hashes for the local
project descriptor, Source and Config directories. ZIP checkouts do not
need Git. The fingerprint is written before the native command and checked
again afterward; changed inputs reject the evidence. Saved output is
excluded. This is a scoped source identity, not proof of a clean build,
engine identity, generated map identity or identical asset contents.
Regression tests cover relocation, edits, renames and ignored output.
Native build and packaging remain unverified.

### UE 5.9 migration and Windows script policy

Use a freshly extracted trusted project archive. If PowerShell blocks the CMD launcher, open cmd.exe in the project directory and run:

```cmd
powershell.exe -NoProfile -ExecutionPolicy Bypass -File ".\tools\FirstPlayable.ps1"
```

This policy applies only to the launched process; the normal launcher does not change policy. Select 7 to build, test and open the race. UE 5.9 is the current required engine baseline. The previous UE 5.7 portable/script results are historical; the first real native build is still required.

## Owner test report — 2026-12-16
Owner reports successful local UE 5.9 gameplay, multiple driven laps, working controller and all buttons, and working lap counter. Preserve this baseline (last repository commit before report: c4c64bad6bd0f8dffb12c3b52e4aa7f5c37d00e6; exact local source fingerprint not supplied). Full three-lap finish, AI/combat outcomes, native automation logs and packaged build are not independently confirmed. Resume opt-in prototype work without changing default Desert launch. Next regression: complete a race, restart, verify combat/pickups and repeat on the new Vulcanis prototype.
