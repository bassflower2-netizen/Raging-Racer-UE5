# Next native UE 5.9 validation session · 2026-12-30

**Candidate:** `aefde13` gameplay source (or a newer explicitly recorded, trusted `main` commit). The last local complete portable result at this candidate was 10,905,752 assertions; all 532 prior result/diagnostic output lines for the latest smoke-trace/HUD-only increments were unchanged. This is not a native test. The last owner-reported interactive baseline was 2026-12-16; no current native editor build, native automation report, Windows package or visual test is verified by this document. The experimental lead forecast on `experiment/committed-lead-forecast-20261230` was not merged.

## 1. Prepare safely

- Use the trusted Windows **x64** development PC and its installed UE 5.9 plus compatible Visual Studio C++ toolchain/SDK. Do not execute public pull-request code or install a public self-hosted runner.
- Prefer a fresh checkout for this session, leaving the known working checkout, build and personal career profile intact. If using the existing checkout, close Unreal, make an independent backup of `Saved` and local generated maps/builds; do not overwrite or migrate the only copy of a real career profile. Keep backups private and outside Git.
- Record `git rev-parse HEAD`, `git status --short`, UE version, hardware and display resolution. If there are local modifications, do not reset or overwrite them blindly. Update a clean checkout via `git pull --ff-only origin main` or clone a separate copy. Use only `main` unless intentionally investigating an experiment.

## 2. Build and automated gates

Double-click `FirstPlayable.cmd` and choose **7** (build, map, automation, startup smoke and local menu). Or run the equivalent PowerShell command from the repo root, adjusting the path to the actual installed engine:

```powershell
$EngineRoot = 'D:\Unreal\UE_5.9' # example only; replace with actual path
& .\tools\Start-FirstPlayable.ps1 -EngineRoot $EngineRoot -RunTests
```

Stop on compilation or automation failure, retain the first actionable compiler error and isolated logs, and do not call the build playable on the strength of a readiness marker. Normal menu startup does not prove a race. A NullRHI test cannot verify the visible interface, gamepad or frame time.

After the build and generated map are ready, close the interactive session before running the targeted sequential headless matrix. From the same PowerShell prompt:

```powershell
& .\tools\Test-AllWorldRaceSmoke.ps1 -EngineRoot $EngineRoot -Worlds @('P01','P09','P10','P11','P12')
```

If these targeted worlds pass, run again without `-Worlds` for the full twelve-world matrix. Allow sufficient time per world; the default is 30 minutes per world. The native smoke checks player completion of three laps, rival advancement and accounting; it does not prove every rival completed all laps before closure or final balance.

In builds with the native passing trace, retain `RR_AI_PASS_EVENT` lines from the P09/P10/P11 logs. They record command-stage transitions and first observed reasons, not confirmed rank overtakes. They may omit endings caused by resets outside the command path; absence of an END is not evidence of success or failure.

## 3. Interactive acceptance — free race first

Record **PASS / FAIL / NOT RUN** separately for each item. Use free Race Setup to avoid persistent career changes; start with P01. Check at 1280×720 and, if available, 1920×1080.

| Area | Acceptance check |
| --- | --- |
| Menu and controller | Navigate with D-pad/stick/keyboard, cycle all three selectors. D12 → D01 (Pippo) → D02 and back; Pippo name/portrait correct with no stale image on other drivers. Confirm selection then return/restart without accidental input. |
| Four actions | X/front, B/rear, Y/special, A/active defense (keyboard 1/2/3/4). Verify charges and feedback, braking, pause and restart. Test at least V01 plus an alternate loadout. |
| Race | Complete three laps, missed checkpoint/recovery, reverse warning, valid rank and timer, actual results. Confirm restart cleans hazards and creates a new grid. Free mode must not pay career rewards. |
| Circuit maps | Sweep P01 → P09 → P10 → P11 → P12 → P01. Obstacle counts 0/2/3/4/4/0, preview route/start/zone symbols and portrait do not overlap. On live map no stale markers after world switch. |
| Player locator | If a visible racer moves beyond the authored map bounds, hollow cyan `YOU OUT` edge bearing, not an exact position; re-entry restores filled marker and heading. Do not force a gameplay change merely to reproduce an off-map condition; mark NOT RUN if inaccessible. |
| Combat HUD | Single and opposite incoming projectiles, guide-lock cue, ground-trap warning, confirmed pickup/credit feedback. Test body visibility/cloak and no stale warnings on respawn or restart. |
| Race intervals and lap progress | Pass a shared checkpoint, let another racer pass it, verify interval updates from the same crossing only. Lap a rival and verify the signed whole-lap label, then close the gap. The segmented lap strip advances only after accepted checkpoints and resets at the next lap. Confirm winner deficits for finished racers; do not fabricate times for unfinished slots. |
| Rival tactics | P09/P10: observe a committed pass alongside, other traffic cutting in, trap/obstacle avoidance and recovery. No safety claims from the portable forecast. P11/V11: RCS return near an arming/armed trap; rejection of optional AI descent must not cancel natural gravity. P06/V06: observe approach speed, clearance, braking and actual rise/landing; do not force a charge spend merely to exercise HoverLift. |
| Visual quality | Check map legend, longest driver names, action readouts and result layout at both resolutions, and capture any clipping or overlap. Record actual observed frame time if available. |

## 4. Career only in the isolated test profile

After successful free-race checks, choose career in the separate checkout with a disposable profile. Verify saved driver ID, qualification/planet selection, vehicle ownership/upgrades, credits, and settlement replay (no duplicate rewards after restart). Do not use a real personal profile for migration experiments. Keep the prior playable checkout intact until native compilation and manual checks pass.

## 5. Evidence and handoff

Keep build and report files private. The local collector creates an archive, does not upload it, and deliberately avoids career and user music/config files:

```powershell
& .\tools\Collect-PlaytestDiagnostics.ps1
```

Review logs for machine paths or personal details before sharing. Send the exact commit, PASS/FAIL/NOT RUN matrix, first compiler/automation error (if any), hardware/resolution and screenshots or short local recordings for visual defects. Keep the last working package and saves backed up; a new package or public release is a separate acceptance decision.
