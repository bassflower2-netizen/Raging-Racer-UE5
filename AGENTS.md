# Development rules
Read SKILL.md, docs/ROADMAP.md, docs/BUILD.md and relevant Reference/Godot documents before edits. Preserve all user-approved content identities and values. Original source code only; no engine source, licensed assets, secrets or copyrighted original-game assets in public Git. Separate prototype assumptions from approved design. Small atomic commits, tests, honest verification status. Keep Godot untouched. Never execute untrusted PRs on a personal runner. No public commercial release without approval and rights review.

For vehicle combat, action input, upgrades and AI, read docs/VEHICLE_ACTIONS.md as a binding user requirement; enforce the approved four-action mapping and distinct active defensive ability for each vehicle.

User-approved playtest cadence (2026-12-16): continue development between owner playtests. Run available automated source/portable checks and address failures per commit; batch significant gameplay, content and integration changes into a single native validation candidate. Request owner testing only for a substantial milestone, unresolved native-only blocker or release-critical gate. Do not equate automated CI with native UE verification. Preserve the last working revision and save backups.

## Continuation and local AI handoff

For a new coding agent (including Qwen running locally), read [docs/LOCAL_AI_HANDOFF.md](docs/LOCAL_AI_HANDOFF.md) before the first change. These instructions apply to ChatGPT, Codex, Qwen and any successor. Use the actual Git HEAD, latest substantive commits and CI; the handoff's dated checkpoint is historical, not permission to reset the repository. Treat "Mach weiter" as one coherent testable increment; keep the game canon and native verification boundary intact. After each increment leave a concise commit/test/next-step report.

For initial local-agent onboarding use a development branch, a read-only orientation task, then a small verified local commit. Keep permissions enabled; do not push, merge, or activate unattended scheduled work until the owner authorizes it. Follow the normal project workflow for later explicitly authorized integration. Never commit private credentials, personal save data, local model files or engine binaries. Do not require cloud inference for the local setup.
