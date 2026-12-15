# GameBlamer UE5 Developer Skill v0.1.0
Port from Godot reference skill v0.1.75, not a claim of equivalent functionality.
- C++ first; Blueprint/asset integration only where valuable. Separate pure gameplay rules, UObject integration, UI, rendering and network authority.
- Read frozen reference documentation and source at pinned SHA before each subsystem port; keep testable behavioral equivalence, not line-by-line translation.
- User canon: twelve vehicles, worlds, drivers; exact 72 driver values; independent driver choice; career access restricted, points 10/9/8/0, credits only destruction/value pickups, one-second enemy respawn at destruction location; randomized repair/ammo/value items. Preserve vehicle-specific upgrade ownership.
- UE server-authoritative gameplay when multiplayer is implemented; no network capability claimed yet.
- Use versioned save data and explicit recovery; no destructive migration. Keep test/dev mode separate from career.
- Verify compiler, automation tests, Windows packaging, practical controller and performance independently. Source checks are not UE builds.
- Public repo: never commit engine code, credentials or restricted assets; no untrusted workflows on self-hosted runner.
