# Build plan
Baseline Unreal Engine 5.9 (approved 2026-12-15), Windows x64; Visual Studio 2026 recommended or Visual Studio 2022 17.14 or newer. MSVC 14.50 recommended, minimum 14.38; Windows SDK 10.0.26100.0 recommended, minimum 10.0.22621.0. Confirm exact engine version before relying on build. Install UE via Epic, not in this repository. Open RagingRacer.uproject, generate project files and build RagingRacerEditor Development Win64. Configure local engine path outside version control.

GitHub-hosted CI initially checks project structure and reference JSON only. UE compilation/automation/package require provisioned engine and sufficient disk. Proposed dedicated runner on trusted machine: only explicitly dispatched trusted main commits, never pull_request or pull_request_target; no untrusted public PR checkout, least privilege and isolated workspace. Do not configure until owner sets up runner and reviews risks. Public standard runner minutes do not provision Unreal automatically.

## Development fixture launch (0.0.46)
On Windows x64 with the matching UE installation and C++ toolchain, run `powershell -File tools/Build-Editor.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"` from the repository. Adjust the engine path to your actual installation. The script builds only; no installation, runner configuration or packaging.
Open the project in Unreal Editor, create an Empty Level, save locally as /Game/Maps/Development, set World Settings GameMode Override to GreyboxRaceMode (or inherit project default), then Play in Editor in standalone/local mode. Do not place other geometry near the generated track. The fixture supplies lighting and attempts a pawn fallback when no pawn is possessed. If PIE creates a spectator or another pawn, stop and add a PlayerStart at (1600,0,120), with zero rotation, then retry. No binary level is committed yet; default map remains engine/editor dependent. This workflow is authored, not executed or verified.

0.0.50: after finish or abort, press R or Xbox Menu to restart the development fixture. No persistent rewards; new race ID and pickup seed. Smoke-test repeated runs and cleanup in Unreal before accepting as functional.

0.0.51: optional standalone map URL option ?CareerPrototype=1 enables P01/V01 career persistence test in Saved/CareerPrototype/profile.bin; default launch remains development. Verify option propagation, save creation, finish/abort and retry in UE. No actual engine run yet.

0.0.52: career prototype HUD shows saved balance, P01 points toward qualification and P02 unlock status; qualification does not make P02 playable yet. Finish points shown only after successful settlement. Startup save errors visible without a pawn. Engine verification pending.

0.0.54: after a saved career finish, use D-pad up/down or arrow keys to select V01 upgrade and A/Enter to purchase. F1–F4 direct shortcuts retained. Holding buttons across finish does not count as a purchase edge. Menu/R restarts. Controller handling not yet tested in engine.

0.0.55: garage fifth row offers Cryo-Fang X7 after P01 qualification for P02. D-pad/arrows and A/Enter purchase through saved career transaction. Price 100 credits provisional. Ownership persists but does not enable driving or world travel yet. UE verification pending.

0.0.58: after acquiring V02, sixth garage row switches next race vehicle between owned V01/V02. Upgrade rows apply to selected vehicle; next race validates ownership and freezes upgrades. P01 only, selection session-local. Mixed V01/V02 rivals; actual driving and input still require UE testing.

0.0.60: seventh garage row switches next race between P01 and qualified P02 (Glacies). A/Enter confirms, R/Menu starts selected course. V01 remains eligible without purchasing V02. HUD shows completed/current world points and next selected world separately. Verify geometry cleanup, repeated travel, saved P02 points and P03 qualification; no P03 track, ice physics or persistent world selection yet.

0.0.66: eighth garage row purchases V03 for 150 credits after P03 qualification. Vehicle/world switch rows cycle eligible owned/unlocked entries; R/Menu launches next race. Test P03 with V01, purchase V03, switch, return to P01 and reload save. P04 not supported; selection session-local; UE unverified.

0.0.67: save/journal schema 2 supports P04/V04; existing v1 files read without conversion on load, next successful save writes v2 and preserves previous validated bytes as backup. Older builds cannot read v2. Test legacy save and pending replay in UE before acceptance. P04 not selectable yet.

0.0.70: ninth garage row purchases V04 after P04 qualification (200 provisional credits). Cycle eligible worlds/chassis, then R/Menu. Test heat zones, V04 actions, P04 settlement and returning to previous worlds. P05 unsupported; no UE run yet.

0.0.71: schema 3 reserves twelve slots; reads v1/v2, next successful save upgrades to v3. Prior builds cannot read v3. Existing backup and revision checks retained. P05-P12 fixture launch remains blocked; later dealer offers not set. UE migration tests unrun.

0.0.74: tenth garage row purchases Hydro-Dart for provisional 250 credits after P05 qualification. Cycle eligible worlds/chassis and R/Menu. Check wet/dry HUD, EMP indicator, V05 actions and P05 settlement in UE; no engine run yet.

0.0.77: eleventh garage row purchases Gale-Phantom after P06 qualification (300 provisional credits). Cycle eligible worlds/chassis and R/Menu. Test wind, swept lift, gates, burst and P06 settlement in UE; no engine run yet.

0.0.80: twelfth garage row purchases Acid-Runner after P07 qualification (350 provisional credits). Cycle eligible worlds/chassis and R/Menu. Test pool/mist, corrosion warning, purge and P07 settlement in UE; no engine run yet.

0.0.83: thirteenth garage row purchases Gravity-Titan after P08 qualification (400 provisional credits). Cycle eligible worlds/chassis and R/Menu. Test gravity zones, mine status, anchor and P08 settlement in UE; no engine run yet.

0.0.86: fourteenth garage row purchases Spore-Stalker after P09 qualification (450 provisional credits). Test spore hazard, cloak, root protection and P09 settlement in UE; no engine run yet. Garage layout still provisional and needs viewport testing.

0.0.89: fifteenth garage row purchases Canyon-Wraith after P10 qualification (500 provisional credits). Test jump, landing, drift nails and P10 settlement in UE; no engine run yet. Garage viewport layout pending.

0.0.92: sixteenth garage row purchases Zero-G Striker after P11 qualification (550 provisional credits). Test lunar flight, return, adhesion and P11 settlement in UE; no engine run yet. Garage viewport layout pending.

0.0.95: seventeenth garage row purchases Neon-Bastion after P12 qualification (600 provisional credits). Test final world settlement and V12 combat in UE; no engine run yet. Garage viewport layout pending.

0.0.96: champion requires 50 points on each of 12 worlds; title is derived from saved points without a schema migration. No cash reward or required vehicle purchases. Replay remains available. Verify failed-save suppression, reload and final threshold in UE.

## Local build and automated regression (0.0.103)
Run on the trusted Windows x64 host with UE 5.9 and the compatible C++ toolchain:

```powershell
powershell -NoProfile -File tools/Test-Editor.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"
```
The script validates the installed version, builds the editor, invokes UnrealEditor-Cmd with NullRHI and runs the RagingRacer automation namespace. Each run writes an isolated report and log under Saved/AutomationRuns. Missing/empty reports and any selected test state other than Success fail the command. -SkipBuild is for an already built matching checkout only. NullRHI does not verify graphics, controller input or real-world frame timing. No self-hosted runner configured; existing public hosted source CI remains separate. Runner inventory could not be verified using available API permissions. Do not execute public PRs on a personal host. Actual engine execution pending.

0.0.105: garage row 18 cycles driver for next race, D01 default in career, development player neutral. Choice is session-local only; no save schema change. Forward/rear cooldowns divide by offense multiplier; rounded health capacity uses defense once, upgrades retain their independent damage reduction. Test all six modifiers and respawn in UE.

0.0.106: schema 4 adds driver slot; schemas 1–3 load with D01 and migrate on next successful write. Older builds cannot read schema 4. Journal stays schema 3. Garage driver choice is saved atomically, no fee. Initial selection screen pending; UE tests unrun.

0.0.107: career entry now previews the saved driver (or D01 for new/legacy profile). Left/right or D-pad cycles, A/Enter confirms and saves before first race; release held input first. Restart within session retains confirmed driver. Default development fixture unchanged. Portraits and actual visual/input verification pending.

0.0.108: AI driver tactics are provisional decision thresholds only; canonical driver percentages unchanged. Verify straight pace, corner braking, rear reserve behavior and low-health attacks in UE. Active overtaking and pickup targeting pending.

0.0.109: rivals may aim toward available repair pickups below 75% health or recharge below 55% combined weapon ammunition; only bounded ahead-of-car straight-line detours, with obstacle and gate checks. Actual pickup consumption remains race-motion based. Verify no missed gates, collection success and CPU cost in UE.

0.0.110: rivals attempt passes on long straights when closing at least 150 cm/s, with 350–1400 cm initial gap, safe side sweep, at most two-second side commitment and .6-second retry cooldown. Passing takes precedence over pickup steering; emergency braking retained. Provisional thresholds and actual success unverified in UE.

0.0.111: AI pace requests, braking, pickup and passing thresholds adapt to checkpoint rank and remaining laps. Critical health overrides final-lap chase. No physical speed/acceleration bonus or teleportation. Checkpoint ties still use grid order; continuous rank refinement pending. UE untested.

0.0.112: live rank uses current ordered sector fraction only for equal validated checkpoint counts. Invalid/off-route samples retain prior fraction; discontinuous/ineligible motion ignored. Exact finish event ordering unchanged. Rectangular greybox projection is provisional; verify overtakes and respawn behavior in UE.

0.0.113: leading AI may make one early defensive line move (180 cm target offset, .65 s duration, 2 s cooldown) when a closing pursuer approaches from a side. Abort if alongside traffic, blocked geometry, gate diversion or higher-priority pickup/pass. Normal obstacle braking retained. Verify collision avoidance and actual passing/defending interactions in UE; provisional thresholds.

0.0.114: AI full pickup target scans limited to roughly 10 Hz; cached target revalidated every fixed step. Race-owned weak references replace repeated global pickup discovery. Rear probes conditional on stuck/recovery; maneuver state cleared while ineligible. Actual CPU savings and runtime correctness require Unreal profiling/testing.

0.0.115: rivals target the next validated gate using current ring leg, return behind missed gates and suppress optional maneuvers while recovering. Recovery is physical driving, no relocation or checkpoint credit. Corner transitions and recovery success need UE validation.

0.0.116: corner lookahead 400–750 cm, sampled road clearance; missed-gate recovery stays active until 400 cm behind gate. Generic polyline helper is a foundation, not a complete custom track system. Actual driving tests pending.

0.0.117: shared track definition supports closed planar polylines, per-segment half-widths and ordered gate distances. Existing rectangular fixtures derive original gate positions and rank fractions from it. Nonrectangular mesh, collision, self-intersection checks and AI routing are not integrated yet; actual UE execution pending.

0.0.118: ProceduralMeshComponent engine plugin enabled. AGreyboxTrack::BuildDefinedRoad generates a triangulated road section with complex collision, mitred boundaries, wall boxes and gate markers. Not yet called by career or development fixture. Width changes taper to narrower adjacent width at vertices; gate/road alignment must be audited before activation. UE compilation and collision validation pending.

0.0.119: use ?DesertPrototype=1 on the development map URL to select the six-segment Desert prototype. CareerPrototype=1 takes priority and retains legacy tracks. Basic centerline AI and five gates are integrated; invalid sector samples stop the rival until recovery is implemented. No arbitrary-track tactical diversions. Actual engine build and driving validation pending.

0.0.120: Desert AI attempts physical ring recovery toward the next gate approach using nearest centerline arc-length, conservative road triangle and boundary clearance, and shorter lookahead chords. Invalid targets brake; no automatic relocation or gate credit. Legacy career unaffected. Arbitrary-track tactics and UE execution pending.

0.0.121: Desert optional tactics use up to 3000 cm straight horizon capped by next gate or heading change, road clearance 150 cm, and existing collision sweeps. Tactical maneuvers suppressed during recovery. Legacy career unchanged. Practical AI and UE tests pending.

0.0.122: defined road gate widths use actual mitred boundary intersections, with 50 cm margin; road plans reject nonadjacent centreline crossing and gate samples outside road. Segment width remains nominal; actual geometry may be narrower due to transition rules. UE collision and visual checks pending.

0.0.123: Desert nominal road widths 17 m and 9 m; actual transitions taper. Defined-road pickup layout uses 12 stratified randomized samples, 240 cm boundary clearance, 500 cm separation, 400 cm gate exclusion, protected grid and randomized kind order. Bounded retries fail closed. Authored 256-seed UE regression, not executed. Career unchanged.

0.0.124: development URL ?DefinedWorld=P01 or ?DefinedWorld=P02 selects Desert or Glacies defined road; ?DesertPrototype=1 remains an alias. Conflicting choices fall back to default, career overrides. Glacies uses existing whole-world ice handling; no localized ice patches or final art. UE build and driving verification pending.

0.0.125: Glacies defined road has ice intervals at 120–150 m and 300–335 m along centreline. Nonblocking overlay sections generated; vertex colors require suitable material, not guaranteed visible. Zone membership query implemented, localized handling not yet applied; existing world-wide P02 physics unchanged. UE execution pending.

0.0.126: defined Glacies ice zones multiply base grip/brake by .90/.95 for V02 and .70/.80 otherwise; outside zones base values restored. Both player and rivals sampled at step start, no stacking. Career and other tracks unchanged. Coefficients provisional, overlay material and UE tests pending.

0.0.127: ?DefinedWorld=P03 selects Bog-Prime defined course. Mud intervals 115–145 m, 275–305 m, 375–400 m; additional grip/acceleration/speed/coast factors V03 .90/.90/.95/1.05, others .75/.70/.80/1.25. Existing MudResistance applies afterward. Whole-world base unchanged; overlay colors require material. UE execution pending.

UE 5.9 platform requirements: https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-9-release-notes

### Development Race Setup
In FirstPlayableGenerated's normal main menu select RACE SETUP (D-pad/arrow keys up/down, A/Enter). Change planet, vehicle or driver independently with left/right or A/Enter; select START TEST RACE. ESC/B returns to main. Choices persist in this session, not in the settings or career save. All twelve authored circuits are selectable; direct smoke launches retain the baseline P01/V01 behavior. Career routing is unchanged. Native build, viewport and controller validation pending.

### Defined career circuits
Launch with `?CareerPrototype=1` on the generated or development map. Confirm the saved driver, race P01 and use the existing post-race garage to change among qualified worlds and owned vehicles. All career starts now use the same defined geometry as development mode. URL `DefinedWorld` is ignored in career. Existing profile.bin schema and rewards are unchanged. Test qualification, world change, replay, restart, saved driver/upgrades and reload in UE 5.9; no native run yet.

## Native multi-world race smoke (optional, unexecuted)
After building the current RagingRacerEditor and generating FirstPlayableGenerated, run `powershell -File tools/Test-FullRaceSmoke.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -World P12` to test one circuit, or `powershell -File tools/Test-AllWorldRaceSmoke.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"` to test all twelve sequentially. The default single-world command remains P01; no career save or player input is used. Each test checks the actual autonomous player finish, three lap times, rival progress and ledger accounting (not all four finishers). Non-P01 simulated limit 1800 s, process limit configurable per world; CSV records pass/fail and failed log paths. No Unreal engine execution here. Portable CI now compiles with optimization and has a 15-minute bounded timeout to accommodate the larger suite.

The generated main menu now offers CAREER after RACE SETUP. A/Enter loads a fresh instance of FirstPlayableGenerated with CareerPrototype=1; the development selection and ledger are not carried over. ESC/Xbox View returns to the ordinary menu from driver selection or after a finished/aborted career race, and from an unavailable profile screen. It does not leave a running race. Career save schema remains unchanged; the native travel and persistence checks are pending. Existing career resumes still begin with the starter selection; changing qualified worlds/owned vehicles is available through the post-race garage.

Career driver confirmation now opens a pre-race selection screen instead of immediately starting. Defaults to latest unlocked planet and V01; navigate rows with Up/Down, change using Left/Right or A, then confirm START CAREER RACE. B/Backspace returns to driver selection; ESC/View returns to main on generated map. Unowned/locked entries are skipped; selection is session-only and does not change saves, credits or points. Post-race garage remains available. This supersedes the earlier starter-world-only resume behavior.

From CAREER | RACE SELECTION choose GARAGE / DEALER. Browse all chassis with left/right on first row; A/Enter buys the displayed chassis if qualified and affordable. Up/down selects one of four upgrade categories, A/Enter buys for the displayed owned chassis. B/Backspace returns to the unchanged race selection, where any purchased chassis is now available. Existing prices, qualification, transaction storage and post-race garage unchanged. Native execution pending.

After a career finish, the new result panel shows rank, lap times, race rewards, world progress, account balance and save status. R/Xbox Menu continues to the same race-selection and garage interface, preserving the previous authorized pair. ESC/View returns to main only when there is no in-memory pending finish; if a finish save failed, R retries first. The legacy post-race purchase controls are no longer polled. Native execution pending.

A newly qualified world is highlighted on the saved career result and selected automatically on continuing; the driver and vehicle remain independent. Other race completions retain the last pair. Back to driver selection and confirm retains the existing authorized pair. No unlock notification on failed save, and the final world completion does not expose a thirteenth world. Native execution pending.

CAREER | RACE SELECTION now offers GALACTIC PROGRESS. The read-only screen lists all 12 planet qualification states, actual points, progress bars and home vehicle ownership, as well as overall counts and balance. A/Enter or B/Backspace returns without changing the race selection; ESC/View still returns to main on the generated map. Native viewport checks pending.

During a local career race on FirstPlayableGenerated, ESC/Xbox View opens pause. Resume preserves the simulation; Restart and Main Menu ask for a separate confirmation and discard only uncommitted current-race rewards. B/ESC/View cancels confirmation. Restart keeps the same authorized pair and creates a fresh race. Shared settings apply to career; action buttons are synchronized on resume. This is a fixed-step simulation pause, not global engine time pause (cosmetic timers may continue). Native execution pending.

## Next local career validation
Run `powershell -File tools/Test-Editor.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"` to compile and execute all declared RagingRacer native automation tests. The new FullCampaignPersistence test uses a unique Saved/Automation directory, never Saved/CareerPrototype/profile.bin, and removes only its own test directory. It simulates confirmed race events and durable settlement across 60 wins, not actual driven laps. For actual local play, verify main menu CAREER travel, driver selection, authorized setup, garage, overview, race pause/resume/cancel, finish result and next race selection. Verify genuine credits and points after reload; do not modify or erase the real profile to force progression. Native automation and interactive play still need execution.

## Local GameBlamer soundtrack (prototype)
Copy only audio you own or may use into `Saved/Music/` below the UE project (in packaged builds, use the actual project Saved directory). The folder is ignored by Git. Supported: RIFF/WAVE PCM signed 16-bit mono/stereo, 22,050–48,000 Hz, 0.1–600 seconds, max 128 MiB per track, up to 64 alphabetically sorted WAV filenames. MP3/OGG are not decoded by this prototype; convert your own source tracks locally, e.g. with an installed FFmpeg: `ffmpeg -i "input.mp3" -c:a pcm_s16le -ar 44100 -ac 2 "Saved/Music/01-title.wav"`. Create the folder first. No audio files are distributed. Tracks loop alphabetically, corrupt/unsupported files skipped, absent folder is silent. The Music channel and master level control playback; pause freezes the current track, restarting a race restarts the playlist. Native playback and packaging still need validation.

### Saved career track records
CAREER > GALACTIC PROGRESS displays each planet's saved best race and best lap (seconds to three decimals) and number of recorded timed finishes. The career result panel also shows saved personal bests and counts (F = finishes, W = wins, P = podiums) only after a confirmed save. Dashes indicate no stored timing; older profile versions do not retroactively count old races. Free Race Setup never updates these career records. Verify with two completed career races on the same planet, reload, and confirm the lower independent best times and exact counts are retained; aborted races and free races must leave records unchanged. Native layout and save validation remain pending.

### Persistent checkpoint comparison
Career save v7 retains a fixed-width split reference for the fastest captured complete lap on each current track layout. Older profiles retain aggregate PBs but have no checkpoint history until a timed career finish is saved. The setup menu distinguishes the aggregate LAP PB from the STORED SPLIT LAP; they may differ. During a race, each valid checkpoint is compared with the compatible saved reference, otherwise the fastest completed lap of the current race. Geometry is identified by a quantized fingerprint; nongeometry physics/balance changes do not invalidate it automatically. Verify by completing two races, restarting the game, checking reference times and confirming interrupted settlement never duplicates rewards or timing. Native execution pending.

### Start and finish presentation
The HUD uses the existing three-second simulation countdown for sequential red lights and green GO. At confirmed player finish, the career/free result frame shows a rank-specific badge with a short real-time checkered reveal. Input, settlement and the complete results remain accessible during animation. Verify all four placements, restart, save-blocked finish and 16:9/ultrawide readability in the next native batch. This is a HUD animation, not a physical podium or cinematic camera. Native execution pending.

The result classification includes a schematic confirmed podium. If the player wins before rivals finish, the remaining podium slots stay OPEN; the separate closure order still lists all four competitors. Confirmed finishers show actual elapsed times, unfinished competitors show their lap at closure. Verify names and status in all four result ranks; no physical podium sequence is implemented.

After a successful player finish, the local overhead camera smoothly pulls back over 2.5 seconds and holds its final pose behind the existing result interface. The race clock and vehicles stay frozen; R/Menu and ESC/View keep their existing behavior. A blocked career save skips the camera movement. Check both north-up and heading-up camera modes, immediate restart/next race, save retry and viewport readability. This is a cosmetic camera pullback, not a replay or 3D ceremony. Native integration pending.

Defined tracks now add low-profile cyan brackets around the start/finish checkerboard and amber brackets around other checkpoint lines. All corners must fit the physical road; the shared instanced mesh factory disables collision. Check readability on all planet materials and ensure the existing gate markers, arrows and grid remain clear. Native appearance pending.

Start/finish lighting on defined tracks uses two shadow-free point lights: red during countdown, green for the first 1.25 race seconds, neutral cyan while racing, brighter cyan at finish, off on idle/abort. Pause freezes the simulation-driven signal. Verify visibility, frame time, restart and abort on the twelve world palettes. Native rendering pending; no collision or driving changes.

The next required checkpoint on a defined track is highlighted with green surface brackets. Only accepted forward player crossings advance this overlay; missed gates, ineligible movement and rivals do not. It wraps to the start/finish line and disappears when the race closes. Native rendering and readability pending.

Wrong-way guidance displays WRONG WAY - TURN AROUND after 1.25 continuous simulation seconds of moving against the local track tangent above 250 cm/s. Short reversing, stationary motion, off-road and ambiguous sharp-corner samples suppress the warning. No penalty or control change; verify cornering, drifting, reverse maneuvers, pause, respawn and restart in native play. Thresholds provisional.

The next-checkpoint panel now prefers TRACK DISTANCE along the expected centreline sector on defined tracks; when projection is unavailable, off-road, outside the expected sector or unsupported, it explicitly displays DIRECT DISTANCE instead. Centreline distance is an estimate, not the exact distance driven. Verify lap wrap and missed-checkpoint fallback in native play.

When a valid on-road position is outside the expected checkpoint sector by more than the grace band, RETURN TO CHECKPOINT appears with an orange RETURN marker on the minimap at a validated approach-side point. This does not calculate an obstacle-avoiding route or move the car. Wrong-way warnings are suppressed during this recovery state. Verify missed gates, deliberate backtracking, re-entry and lap wrap. Native HUD behavior pending.

The minimap highlights the remaining expected checkpoint sector in green, using the actual centreline vertices and projected player position. It is not a racing line or obstacle-avoidance planner. The route is suppressed when projection is invalid or during recovery, and the orange return marker remains distinct. Verify map legibility, lap wrap, missed checkpoints and respawn in native play.

The minimap header previews the next meaningful left/right corner and its estimated distance, with an orange exclamation mark for sharp bends. Preview distance is speed dependent, 10–65 m subject to circuit length. It is suppressed during recovery, reverse movement, respawn, or invalid projection. Verify both camera orientations and high-speed cornering; thresholds provisional, native layout pending.

Navigation HUD consumers share one per-frame track projection. The minimap, checkpoint distance and warning banner consume the same recovery state; countdown retains distance only and disabled/finished states suppress live cues. Native appearance and frame-time measurement remain pending.

Action cards now show ON with the actual remaining timed-effect seconds and an effect-duration bar, then cooldown or empty status. Contextual special abilities show NEED MUD/WATER/GROUND/AIRBORNE or NO IMPAIRMENT when otherwise ready. Context checks are shared with the existing self-action request path; forward/rear placement and aiming constraints are not predicted. Verify all four slots, one-hit guard consumption, EMP, last charge, respawn and different chassis contexts in the next native batch.

Action cards now show brief per-slot feedback after a local button press: ACTIVATED, BLOCKED: EMP, NO CHARGES, STILL COOLING, ALREADY ACTIVE, REQUIREMENT NOT MET, PLACEMENT BLOCKED or ACTION REJECTED. The last label is an honest fallback for other failures. This is presentation only; verify simultaneous button edges, blocked rear placement, last charge, destruction and reset. Native HUD layout pending.

Local rejected-action presses play short original synthesized empty-resource or blocked-action cues through the existing effects channel. A shared 250 ms cadence limits overlapping warning sounds; each action card still reports its own outcome. Successful action audio is unchanged. Check mute/effects volume, simultaneous presses and audibility under engine/music in native play. No new soundtrack assets.

During active races the credits panel briefly shows confirmed KO and PICKUP credit increments, grouped by source within 1.8 simulation seconds. Notifications use accepted ledger transactions only; no extra credits, no reward on rejected duplicate events, and no implication of a saved career balance before settlement. Verify simultaneous rewards, pause, restart and career/free HUD legibility. Native integration pending.

The live credits panel shows confirmed KO and value-pickup counts. Career and free-race result screens read the same reward summary from the appropriate ledger, including source-specific amounts. These are current-race totals, not lifetime statistics, and the career save confirmation remains separate. Verify result layout and save-retry state in native play.

Career profile schema v8 appends 36 bytes per world for captured combat statistics; legacy v1–v7 have zero captured races (unknown history). Pending journal v6 stores reward source breakdown in a fixed 360-byte record including CRC, with optional timing and split fields; older 60/68/332-byte records remain readable. Verify v7 migration, both timed/untimed v6 journals, write failure, retry and replay, and backup recovery before native release. Combat stats are only for captured settled races, not inferred lifetime totals; existing points, credits and ownership unchanged. UI display pending.

Career overview has a second page reached with Left/Right or D-pad Left/Right. It shows captured settled races, KOs, KO credits, value pickups and pickup credits for each planet. -- means no captured history, not zero lifetime activity. Return with A/Enter or B/Backspace. Native viewport and profile migration remain pending; portable aggregate tests and native profile tests are separated.

Native persistence regression coverage now includes captured combat data after stale writes, replay on startup, duplicate journal cleanup, conflicting source breakdown with identical total credits and v6 timed/untimed records. Load may replay a staged result before the pending finish is explicitly acknowledged. These tests are authored, not executed in UE; verify them on a native validation candidate. No guarantee of power-loss atomicity.

The combat overview reports captured races versus all settled career races, represented worlds, and totals for captured KOs, pickups and earned credits. These earnings are not the current spendable balance. Unknown older statistics remain excluded, and malformed or overflowing aggregates are not displayed. Native layout and migration remain pending.

AI may prioritize a validated repair pickup over optional passing at <=40% health. Significant lateral pickup approaches cap requested AI speed according to alignment and grip, while normal route/collision/recovery controls remain active. Recharge does not override passing by this rule. Native pickup frequency, pace and balance are provisional and pending; portable mixed-race simulation uses the same policy.

AI V01/V04/V12 acceleration ability use now requires a speed-dependent 16–28 m clear straight horizon and no competing route recovery, passing, pickup or defensive line maneuver. Existing throttle/steering/clearance checks are retained. The horizon is a heuristic, not a guarantee of clear road for the entire effect duration. Other specials and player controls unchanged. Native balance pending.

AI rear attacks now require forward travel of at least 100 cm/s and no checkpoint or blocked-motion recovery. Ground-deployed hazards require nonairborne near-deck placement; V06 rear projectile retains airborne eligibility. Player requests, defense, forward weapons, cooldowns and charges are unchanged. Verify AI trap frequency and recovery behavior in native play; the speed threshold is provisional.

AI threat prediction now excludes EMP-disabled attackers and vertical separation over 180 cm. For predicted weapon threats, the last defense charge is reserved for an opponent within 9 m or strongly aligned and nearly ready to fire. This is a heuristic for potential new forward attacks, not detection of already launched projectiles. Existing damage-triggered defense and player action rules unchanged. Verify native combat frequency and balance.

Checkpoint navigation now maps periodic centreline coordinates to the nearest representation of the expected sector. The existing strict distance tolerance and recovery warning grace are unchanged; actual checkpoint acceptance, race position and AI route logic are not changed. Native visual verification pending.

AI straight maneuver and bend preview calculations now use the same expected-sector projection as rank interpolation. A tolerated coordinate just past an unconfirmed required gate has zero remaining straight horizon, not almost one lap. Checkpoint acceptance and rank interpolation bounds remain unchanged. Native behavior pending.

Defined-course AI route recovery uses the same expected-sector projection as rank and tactical planning when valid; outside the sector it still follows the physical ring toward the required gate approach. A tolerated coordinate just beyond a gate is clamped for normal lookahead. Existing recovery release, obstacle checks, actual checkpoint acceptance and race scoring remain unchanged. Native behavior pending.

AI near a still-required gate now distinguishes the physical approach side from positions on or beyond the gate plane, even within the sector projection tolerance. The latter must reapproach for a valid directed crossing. Existing gate scoring, player controls and obstacle clearance remain unchanged. Native behavior pending.

V01/V04/V12 rival land boosts now use a target-speed deficit instead of a fixed throttle threshold. The 150 cm/s deficit and minimum 100 cm/s forward speed are provisional AI decisions; existing route and resource checks stay in force. At the next batched native playtest, verify meaningful activation on clear straights, no activation during braking/recovery, actual charge spending and later-lap availability. The player's four actions and physical boost multipliers are unchanged.

### Repeat selected armed races

Build the portable executable with the same C++20 flags as CI. Running it without arguments still runs the entire suite. For a quick local comparison, use a signed 32-bit pickup seed and one or more distinct planet IDs.

```sh
./rr-portable-logic --mixed 173 P01 P04 P07 P10
./rr-portable-logic --mixed 42 P03 P06 P09 P12
```

Compare the same worlds and seeds on both revisions. Each Loadout line includes driver, vehicle, placement, elapsed seconds, successful special charges on each lap, ground traps suffered and the number of 20 ms simulation steps spent detouring. Each race checks the four finishers, contact totals and charge accounting. The targeted run omits cross-world coverage checks. The portable random stream differs from Unreal, so compare seeds within the same harness and toolchain. It is a simulation with planar traffic and cannot establish native performance or final balance.

### Fixed course obstacle markers

Pre-race maps and the live circuit map show static collision obstacles with outlined red crosses (P09: 2 roots, P10: 3 rocks, P11: 4 meteors, P12: 4 barriers). The pre-race count includes closely spaced obstacles even if their glyphs overlap at small sizes. These are point markers, not footprint boundaries. Random pickups, rival cars and deployed traps are not included. Test a switch from P12 to P01 (no markers), then P09, and check the map, portrait and route overlay at 720p and 1080p. Native visual verification remains pending.

### AI RCS return safety

V11 AI evaluates the whole sampled rapid descent against timed ground hazards, including zero planar speed, before spending its special charge. Native collision sweeps remain in place. In a native batch verify armed, arming and expiring traps near low-gravity landings, including stationary descent and an interrupted flight. A rejected voluntary return does not cancel gravity or promise a safe natural landing. Portable comparisons use constant planar velocity and do not simulate UE hull sweeps.

### AI passing commitment

The AI retains the original opponent ID and side through the alongside phase instead of reacquiring a new lead as soon as the opponent leaves the narrow forward detection band. The 350 cm rear release, 650 cm tracking band and existing two-second commitment are provisional. All existing safety gates remain; the committed lead also participates in the moving-traffic safety forecast. In UE, check straight passes, a third car entering the lane, a trap, a corner, a destroyed lead, and recovery. Review P09 separately before tuning balance.

The portable traffic solver now tests nonzero planar displacement even below 1e-12 squared cm and uses a cancellation-resistant quadratic root. No native collision code was changed. On seed 173 P10 this corrects a sub-micrometre overlap accumulation without weakening the assertion. With the corrected solver on both revisions, four seed-42 mixed races (P01/P03/P09/P12) finished all 16 cars: baseline vs new total race-clock seconds 5632.035 vs 5611.112, block steps 697 vs 785, passing steps 1847 vs 517. P09 block steps rose 97 to 674; P01 fell 365 to 99 and P12 fell 224 to 1. Committed-step counts do not measure completed overtakes. Native validation and more targeted balance diagnostics remain necessary.

#### Passing diagnostic output

The mixed-grid portable runner records one terminal reason for every committed pass start and verifies the totals balance. `cleared` is only an observation of the original opponent at least 350 cm behind in the same plausible local road envelope, not a confirmed race-position overtake. The other categories are timeout, route, missing/out-of-envelope lead, guard (repair/health/forward clearance), side clearance, road/static obstacle, hazard, hull sweep, moving traffic forecast, detour override, external reset and finish. The observed first cancellation reason is not necessarily the root cause of a subsequently blocked physics step. The counters do not affect native or portable decisions.

#### Compare portable race runs without hiding per-world regressions

For each revision, run the exact same `--mixed` selection with the same compiler/toolchain and save the complete stdout. The comparator accepts only completed targeted runs, checks seed, world list, roster, four unique ranks per race and matching result/loadout information, and reports summed race-clock seconds, blocked steps and committed pass ticks for each world plus the total. No native success or overtaking success is inferred. Example:

```sh
python3 tools/compare_portable_races.py baseline.log candidate.log \
  --max-block-increase 100 --max-seconds-increase 10
```

Thresholds are optional, per-world diagnostic limits chosen for the experiment, not final balance requirements. Exit 0 means comparable (and any supplied limits satisfied), 1 invalid/incomplete or mismatched logs, 2 limits exceeded (or argument error). The Python unit tests run in portable CI. The rejected `experiment/committed-lead-forecast-20261230` branch demonstrates why per-world gates matter: seed 42 P09 improved, but seed 173 armed P10 worsened from 758 to 1,598 blocked steps and +47.341 summed finish seconds. Main keeps the prior forecast.

### Off-map player marker

The live minimap normally uses exact world-aligned projections. If a visible local racer leaves that map's extent, its hollow cyan marker is clamped along the true center-to-racer bearing to a seven-design-pixel inset. The legend changes to `YOU OUT`, and the ordinary heading line is suppressed until the racer re-enters. This is an edge bearing, not a position estimate or automatic route recovery. Other racer markers and static geometry are never clamped. Test at 720p and 1080p with a racer forced outside each map edge, re-entering, and respawning; check the header/footer, cloak/body-visibility behavior and world switching. Native visual verification remains pending.

### Live whole-lap gap label

The standings compare race-clock times at the last shared accepted gate when the timestamp history is comparable. When two started racers are separated by a whole lap or more of validated checkpoint progress, use an integer lap-count gap instead (`+1L` or `-1L`, relative to the player). Fractional lap position and estimated time are not inferred. The time label returns automatically when the gap shrinks enough to compare a shared passage. Unstarted racers, malformed participants, inactive/closed races and unavailable data keep `--`. Native check: lap a rival and be lapped, verify sign against rank, close the gap, and restart without stale labels; verify `GAP s/L` header and longest driver name at 720p. Actual balance and gameplay are unchanged.

### Lap checkpoint progress strip

The lap counter has a slim strip showing confirmed checkpoint sectors in the current lap, not a physical-distance percentage. Initial start/finish crossing starts an empty strip, each subsequent accepted checkpoint fills a segment, reverse/offline/missed gates do not advance it, and the next valid start/finish crossing resets it for the next lap. A confirmed finish returns a full value. Tracks with up to 16 gates show separate segments; larger gate counts use a proportional strip. This is read-only and does not change player or rival progress. Verify layout below the lap number and above the race clock at 720p/1080p, including countdown, missed gates, restart, and finish transition.

### Native full-race pass diagnostics

When the existing `-RRFullRaceSmoke` mode is active, `RR_AI_PASS_EVENT` log lines report actual observed commitment transitions inside AI command construction, rather than a log per fixed step. `RacerSlot=0` is the automated smoke player, 1–3 are rivals; `LeadSlot` is the selected participant (negative if unavailable); `Side` is the committed left/right side. `START` records acceptance, `END` a stopped or expired commitment, `CHANGED` an unexpected in-place identity/side transition. Reasons include route/timeout, observed clearance, missing lead, repair/guard, side/road/hazard/traffic/sweep, detour and drive recovery. These are first observed command-stage reasons, not proven root causes or successful overtakes. Lifecycle or race-close resets outside command construction may not produce an END; don't require accounting equality or invent an outcome. Interactive races do not emit these lines, and the smoke acceptance marker remains unchanged. Native log delivery is authored but unverified here; collect P09/P10/P11 logs with the next UE 5.9 batch.

#### Compare full default portable logs

Use `--from-full-suite` when both files are stdout from complete default portable test invocations (no `--mixed` arguments):

```sh
python3 tools/compare_portable_races.py baseline-full.log candidate-full.log \
  --from-full-suite --max-block-increase 100 --max-seconds-increase 10
```

This mode requires the full completion marker, one complete unarmed 12-world matrix and one separately paired armed matrix (48 finishers with a shared seed and matching loadouts). It reports only the armed matrix metrics, never mixes the two grids or other test scenarios. The original targeted mode remains the default. Portable CI stores stdout using a failure-preserving pipeline, runs parser unit tests and compares that same completed output to itself as a format-compatibility check; the self-comparison is not a cross-revision balance gate. The actual recorded rejected forecast full-log comparison correctly reports P10 +840 blocks/+47.341 seconds and P08 +20.836 seconds. The latest two verified main gameplay logs compared with zero tolerance give identical per-world metrics.
