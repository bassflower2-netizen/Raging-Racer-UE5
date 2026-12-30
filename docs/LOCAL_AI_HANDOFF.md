# Local AI developer handoff — Raging Racer UE5

Prepared 2026-12-18 for Dennis (GameBlamer). **This is documentation, not activation.** The owner decides when to start a local agent. No cloud API or unattended job is required or enabled by this document.

## Start here (every new agent session)

1. Read the root AGENTS.md first, then SKILL.md, docs/ROADMAP.md, docs/BUILD.md and the relevant pinned Reference/Godot documents. For combat/input/AI/upgrades also read docs/VEHICLE_ACTIONS.md. Read the latest sections as well as binding rules; older README/roadmap statements are historical. The actual checked-out source and latest commits determine implementation status.
2. Run `git status --short --branch`, `git log -10 --oneline`, `git remote -v`, and `git fetch origin` if network access is authorized. Do not lose existing local edits. Compare the current branch to origin/main. Do not assume the initial checkpoint below is still HEAD.
3. Inspect the latest substantive diffs, relevant files and current CI. Choose one small, testable next step from real gaps, not already finished work. If the owner just says "Mach weiter", propose the narrow step and carry it out in the current task; stop after its verification and handoff report.
4. Keep source, portable C++ and native Unreal verification separate. Never report a test as passed unless it actually ran successfully for the relevant revision. Preserve a safe baseline and report unavailable tools explicitly.

## Checkpoint at preparation (not a frozen target)

- Repository: https://github.com/bassflower2-netizen/Raging-Racer-UE5 (main).
- Code checkpoint: [bef8313](https://github.com/bassflower2-netizen/Raging-Racer-UE5/commit/bef8313f0f3e6c463c277df5743b0b43407d8cbb), “Exercise two-waypoint trap avoidance, side fallback, expiry and steering in portable race simulation”.
- Both push workflows for that commit were observed successful: [source checks](https://github.com/bassflower2-netizen/Raging-Racer-UE5/actions/runs/50098592469), [portable C++](https://github.com/bassflower2-netizen/Raging-Racer-UE5/actions/runs/50098592465). Neither proves a real UE build.
- Recent AI commits 339081a, c8c8cef, c077333 and bef8313 introduce, steer, validate and test a two-stage trap detour. The previous expected-sector, hazard corridor and acceleration work is not a blank slate. Inspect current source and the actual latest test coverage before proposing another detour implementation.
- Owner-reported working native baseline recorded in the roadmap: c2af20d. Keep that build and personal save backups. The newest source and all expanded content must still be independently validated natively.
- Sensible first follow-up: audit trap detour entry/exit, expiry, blocked routes and interaction with checkpoint recovery against existing tests; if covered, choose the next genuinely open roadmap item (e.g. V06 HoverLift opportunity or lap-aware charge conservation), using controlled scenarios before tuning. This is a suggestion, not a new approved design.

## Non-negotiable project constraints

- Unreal Engine 5.9 baseline; C++ first; original game and original assets. Do not alter the historic Godot repository or copy protected assets.
- Preserve the exact canonical 12 worlds, 12 vehicles, 12 drivers and 72 driver values. Independent driver choice; career access and free-race selection are separate. Career rank points 10/9/8/0, credits from confirmed destruction/value pickups only; one-second enemy respawn at destruction location; randomized repair/ammo/value items. Preserve existing save compatibility, reward deduplication and transaction protections.
- X = forward weapon, B = rear weapon, Y = special, A = vehicle-specific active defense; preserve independent action availability/resources and keyboard parity.
- Current repository implements five upgrade tiers per owned chassis/category (engine, traction, offense, defense); do not change it based on older notes. Confirm against current code and binding documentation. Preserve current approved values and mark provisional tuning.
- Do not silently change physics, balance, controls, career rules, saves or music ownership. No personal saves in Git; use separate temporary test profiles. No secrets, engine binaries, copied commercial assets, destructive commands, history rewrites, untrusted PR execution or public releases without authorization.

## Local setup for the Spark notebook (Windows ARM64)

Prerequisites: installed LM Studio with a local Qwen model supporting tool calls, Git for Windows and a compatible Codex CLI install. Use the local model's exact ID, not a guessed Qwen family name. Native tool compatibility on this specific ARM64 machine has not been tested.

1. In LM Studio load Qwen, set an initial context around 32k tokens if supported and memory permits, enable the Developer local server at 127.0.0.1:1234. Keep it loopback-only unless deliberately configuring protected LAN access.
2. Install Codex CLI using the official instructions at https://developers.openai.com/codex/ (choose the supported Windows architecture; alternative local agent OpenCode if necessary). Verify `git --version` and `codex --version` in PowerShell.
3. Locate the exact model ID using the LM Studio Developer tab or `(Invoke-RestMethod http://127.0.0.1:1234/v1/models).data.id`.
4. Use the existing clean clone, or in your chosen development parent folder run:

   ```powershell
   git clone https://github.com/bassflower2-netizen/Raging-Racer-UE5.git
   cd Raging-Racer-UE5
   git status --short --branch
   git switch -c qwen-local-dev
   codex --oss -m "EXACT_LM_STUDIO_MODEL_ID"
   ```

   If the branch already exists, inspect it and switch to it instead; do not overwrite it. Check the agent's startup provider/model and LM Studio server log. If it chooses a cloud provider or asks you to purchase API credits, stop and correct the configuration. Local integration reference: https://lmstudio.ai/docs/integrations/codex. OpenCode local discovery reference: https://opencode.ai/docs/models/.
5. First read-only test: ask the agent to read the project rules, identify the latest commit, describe the last three changes and propose one next task, without editing. Compare its answer to Git. Then authorize a small real task on the local development branch. Keep command approval and workspace restrictions enabled.

## The owner's starter prompts

Initial: "Lies AGENTS.md und docs/LOCAL_AI_HANDOFF.md sowie die darin genannten Projektregeln. Prüfe den tatsächlichen aktuellen Git-Stand, die letzten Änderungen und verfügbaren Tests. Gib mir zuerst einen kurzen Plan für den nächsten sinnvollen kleinen Entwicklungsschritt. Ändere noch nichts."

Ongoing: "Mach weiter an unserem Racer. Halte die Projektregeln ein, implementiere genau einen sinnvollen, testbaren Entwicklungsschritt, prüfe ihn automatisiert und dokumentiere ehrlich, was nicht geprüft werden konnte. Erstelle einen kleinen lokalen Commit. Kein Push oder Merge ohne meine Freigabe."

## Test and integration workflow

- Inspect the applicable .github/workflows files for the exact current source and portable build/test commands. Run their local equivalents if prerequisites are installed; do not substitute a superficial search for a real test. Add meaningful regression coverage for new logic. Inspect the diff and run `git diff --check`.
- On the first local development branch, make a small atomic commit only after available checks pass; stop on unresolved failures. Record the precise commands and results. Do not remove tests, loosen guards or edit CI simply to obtain a green result.
- Once the owner authorizes a push, authenticate Git with normal Git Credential Manager or another owner-approved method outside the model chat; never paste tokens into prompts. Push the development branch, inspect actual source/portable workflow results, and review before integrating into main. Never force-push. If remote and local changes diverge, stop and resolve without discarding either.
- The Spark may be used for model inference and source edits; do not assume UE 5.9 Windows x64 builds work on ARM64. Use the known compatible Ryzen/RTX 4090 x64 host for native validation as appropriate, with the exact same commit, engine version and separate save backup.
- Native suite on the x64 host: `powershell -NoProfile -File tools/Test-Editor.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9"`. Adjust the engine path to the real installation. See docs/BUILD.md and docs/FIRST_PLAYABLE.md for map generation, startup, all-world smoke and packaging.
- Batch meaningful native changes; do not request the owner to playtest every small edit. Request a substantial milestone test, a native-only blocker or a release-critical verification. Preserve actual build/test reports. Do not equate simulated/portable races with playable native races.

## End-of-task handoff

Write a short report of the starting/ending commit and branch, chosen issue, files changed, tests run and outcomes, remaining native checks and the next suggested task. Keep roadmap/changelog and relevant documentation current for substantial changes; do not invent version numbers or bump gameplay version for documentation-only changes. This makes the work transferable among Qwen, Codex and ChatGPT without depending on prior conversation memory.

## Continuation checkpoint · 2026-12-30 (supersedes the older checkpoint only as a progress note)

- Read the actual current `main` and rule files first; don't reset to this dated checkpoint. Latest tested gameplay source for this note: `aefde13`. Local strict complete portable suite: 10,905,752 assertions, 532 pre-existing result/diagnostic lines unchanged from the prior HUD milestone. Source checks passed. Native UE 5.9 is not installed in the cloud executor; the owner still needs the batched Windows x64 check. [Current checklist](NEXT_NATIVE_PLAYTEST.md) includes the exact safe build and smoke commands.
- Recent main work: fixed obstacle markers on maps, check timed hazards before optional V11 AI descent, pin passing lead identity, diagnose portable pass outcome reasons, add matched-log comparison, edge player locator, whole-lap gap and checkpoint progress HUD, opt-in native smoke pass trace. All are source/portable verified only.
- **Do not merge** `experiment/committed-lead-forecast-20261230` (`a0ac333`): despite a P09 seed-42 improvement and green tests, the default armed P10 grid regressed substantially (+840 blocked steps, +47.341 summed finish seconds). Main retains the conservative forecast. Use `tools/compare_portable_races.py` for matched seeds, or `--from-full-suite` for the separately paired armed 48-car matrix; set per-world limits explicitly and compare real results rather than pass-tick counts.
- Useful next step: use the actual native build and P09/P10/P11 log evidence when available; meanwhile prefer a controlled, testable gameplay or readability increment rather than tuning the rejected lead policy to one seed. Preserve the last working checkout, private profile and native verification boundary. Every approved increment gets a small commit and actual verification report; unverified experiments stay separate.

### HoverLift follow-up and resume point
- The final diagnostic-only increment after `200466a` adds per-V06 ready-tick rejection accounting, with no change to UE runtime or portable race outcomes. Complete strict portable suite: 10,905,760 assertions; all 532 prior output lines identical. Seed 17 and 42 four-world tests: 1,112,378 and 1,115,028 assertions. Thirteen Python tests passed. The full-suite comparison explicitly accepts the added `Lift diagnostic` line and matches all armed 48 finishers at zero regression tolerance.
- Across P03/P06/P09/P12 for seeds 173/17/42 only one of 240,481 ready decision ticks made it to route validation; 240,469 approach rejections, 11 competing-maneuver rejections, one route rejection, zero uses. This is diagnostic evidence, not distinct encounters or native behavior. Investigate the overlap between proactive braking/avoidance and the lift timing/command requirements under controlled conditions; keep existing safety decisions unless a matched multi-seed test and native evidence justify a change.
- Native UE 5.9 is still the next major acceptance gate on the Windows x64 host. Do not reset to an older checkpoint or merge the failed forecast experiment. Resume from the actual current trusted `main` and verify CI status separately; remote CI may be queued even when the local checks passed.
