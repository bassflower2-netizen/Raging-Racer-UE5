# Raging Racer — Unreal Engine 5
Independent combat-racing game, UE5 C++ reimplementation.

Godot reference: https://github.com/bassflower2-netizen/Raging-Racer/tree/5e8176bc9831eafa02a15da21eeec2256b8b450e (0.0.71; previous CI 0.0.70 passed). Original repository remains untouched.

UE version 0.0.127: source scaffold, Bog-Prime defined course and mud zones, not compiled or playable yet. Provisional UE 5.7 baseline; verify installed engine before build. Engine binaries and third-party marketplace assets are not included.

Development: GitHub-first, C++ gameplay, data-driven catalog, automated tests. See AGENTS.md, SKILL.md, docs/ROADMAP.md and docs/BUILD.md. No public game release or project license implied.

**Current milestone: First Playable v0.1.0 (not yet verified).** See [acceptance gates](docs/FIRST_PLAYABLE.md) and [local launcher](tools/Start-FirstPlayable.ps1). New planet geometry is deferred until the initial real Unreal build and completed Desert race. Existing gameplay source baseline remains 0.0.127.

Local Windows Development packaging: [Package-FirstPlayable.ps1](tools/Package-FirstPlayable.ps1). Requires UE 5.7 on Windows x64; generated map and packaged binaries remain local. No Windows package or runtime pass has been verified yet.

**Windows quick start:** double-click `FirstPlayable.cmd` from the extracted or cloned trusted project. Start with option 1 (environment check), then option 6 (C++ compilation only). Option 3 adds generated map and automation; option 2 opens the standalone race. Options 4–5 package the candidate. A failed compilation produces a filtered BuildFailureSummary.txt alongside BuildConsole.log. See [first-playable instructions](docs/FIRST_PLAYABLE.md). The script regression suite has passed on GitHub-hosted Windows without Unreal; the actual UE build and launch remain unverified.
