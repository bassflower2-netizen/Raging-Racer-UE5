# Next local UE 5.9 playtest — integration gate
The owner confirmed the previous playable build drove laps and accepted Xbox controls. That does not verify subsequent commits. Source and portable CI do not compile Unreal UObject/Canvas/audio integration.

## Preparation
Use the existing Windows x64 UE 5.9 installation and project checkout. Close the running game/editor. Keep the existing Saved folder (career/settings/music). Update main with a fast-forward only; do not reset or delete saves.
From project root, run:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/FirstPlayable.ps1 -Mode ValidateAndPlay
```
If multiple engines are found, specify -EngineRoot with the actual UE 5.9 installation. This existing workflow builds, generates/validates the map, runs the native automation suite and startup smoke, then opens the game. Stop if a gate fails. Attach BuildConsole.log and BuildFailureSummary.txt for build failures, or the named editor/smoke log for test failures. Do not claim a packaged release.

## Manual test matrix (not yet executed)
1. Main menu and all four action cards; check 960x540 and 1920x1080, controller navigation and no clipped text.
2. Free race P01: acceleration/reverse/steering/brake; X forward, B rear, Y special, A defense. Confirm charges/cooldowns, ordered checkpoints, lap counter and finish rank.
3. Weather, chassis movement, surface effects, projectiles, destruction/respawn, visual livery in P02/P04/P05/P06/P07/P11/P12.
4. Career: driver independent of chassis; locked worlds and unowned vehicles inaccessible; earn credits only from confirmed destruction or value pickups; buy/upgrade and reload; abort without settlement. Back up any personal career profile before testing. Native isolated campaign regression covers the 60-win progression.
5. Mixer: master, engine, effects, ambience independently mute; pause/resume with nearby rivals; local authorized WAV playlist in Saved/Music, track transitions and invalid-file skip. P11 has silent atmosphere.
6. Performance: observe real frame rate and hitching; check audio stream and effect counts. Prototype visuals not final assets.
7. For all worlds' automated race completion after build/map preparation:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/Test-AllWorldRaceSmoke.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"
```
Adjust engine path; headless tests do not establish rendered gameplay, audio quality or balance.

## Interpreting interactive launch evidence
The menu can be opened and closed without starting a race. This is a valid menu-only session, not a race pass. The launcher writes `LaunchEvidence.json` with observed menu and defined four-racer fixture markers and world IDs. A packaged launch records the same fields in PackageManifest.json. A fixture readiness marker is not a full race completion or a visual/audio pass. Both scripts reject subsequent fixture/runtime failure markers. Headless startup and full-race smoke requirements remain unchanged.

## Collect diagnostics locally
If a build, automation test or race launch fails, run from the project root:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/Collect-PlaytestDiagnostics.ps1
``
The script creates a local ZIP in `Saved/Diagnostics/` with the latest allowlisted logs and evidence per stage (which may be from different sessions), plus a manifest. It excludes music, career saves and unrelated files; logs above 64 MiB are listed but not copied. Review the archive before sharing because logs can include machine and local path information. Nothing is uploaded automatically. The gameplay source for the previous candidate 0063a89 is unchanged by this diagnostic-only revision.

## Frozen second playtest candidate
**Source revision:** `efa1f1eb6cb2955bc50a9baf5f5ab98cbf7d86b9` (2026-12-16).
- Source checks: [passed](https://github.com/bassflower2-netizen/Raging-Racer-UE5/actions/runs/49702344567).
- Portable C++: [passed](https://github.com/bassflower2-netizen/Raging-Racer-UE5/actions/runs/49702344670), 7,570,700 assertions.
- Windows script checks: [passed](https://github.com/bassflower2-netizen/Raging-Racer-UE5/actions/runs/49702344894), including diagnostic archive mock tests and validation of reports against 93 declared native tests.
- Native Unreal build, 93 native tests, startup smoke and manual acceptance: **not yet run on this revision**.
- [Exact source ZIP](https://github.com/bassflower2-netizen/Raging-Racer-UE5/archive/efa1f1eb6cb2955bc50a9baf5f5ab98cbf7d86b9.zip). This is not a packaged executable or public release.

Do not change gameplay source until native feedback identifies the next needed work. If the combined validation fails, collect diagnostics; if it succeeds, record the tested world, vehicle, driver, control inputs, race result, visual/audio issues and any measured performance observations. Preserve the previous working build and Saved folder independently. A docs-only follow-up does not change this frozen candidate's source or CI evidence.

## Current cadence and working baseline (2026-12-16)
The frozen second candidate failed native compilation; corrected revision c2af20d4140bcce069dd7b83dfc2f6e5f5753533 was subsequently reported working by the owner. This is manual feedback, not a complete native test report. Continue development; the owner explicitly requests no repetitive small playtests. Collect the next substantial milestone into one candidate and run available CI in the meantime. Next native matrix must include tier 1–5 purchases, exact debits, locked/unaffordable/max states, portfolio UI, schema 1–4 migration and schema 5 reload. Keep the prior working build and independent save backup. Do not request a local test for this individual change.
