# Source audit
## 0.0.97 — movement and lifecycle
Confirmed by reading source, not executing Unreal:
- SpawnPickups resolved P01 regardless of the active course. Now uses ActiveWorld, frozen before spawning.
- Destroyed airborne V10/V11 cleared flight state then respawned at exact altitude without restarting descent. RestoreAtHeight resumes bounded descent without relocating the respawn.
- DiscardPendingCollisionDamage left landing damage behind. Both pending values now clear together; resolution snapshots both first.
- EndCombat could retain an invisible mesh after destruction. Visibility restored at end.
- V03 collision guard AI was not activated before braking early return. Added condition before that return.
Remaining: engine compilation and tests, actual collision geometry and elevated respawn integration, combat dispatch, save/journal compatibility, HUD viewport scaling. No assertion of engine readiness.
