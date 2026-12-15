# Source audit
## 0.0.97 — movement and lifecycle
Confirmed by reading source, not executing Unreal:
- SpawnPickups resolved P01 regardless of the active course. Now uses ActiveWorld, frozen before spawning.
- Destroyed airborne V10/V11 cleared flight state then respawned at exact altitude without restarting descent. RestoreAtHeight resumes bounded descent without relocating the respawn.
- DiscardPendingCollisionDamage left landing damage behind. Both pending values now clear together; resolution snapshots both first.
- EndCombat could retain an invisible mesh after destruction. Visibility restored at end.
- V03 collision guard AI was not activated before braking early return. Added condition before that return.
Remaining: engine compilation and tests, actual collision geometry and elevated respawn integration, combat dispatch, save/journal compatibility, HUD viewport scaling. No assertion of engine readiness.

## 0.0.98 — combat dispatch
- Positional boolean arguments were fragile; typed projectile and hazard identities now prevent accidental flag shifts.
- Ground traps inherited the airborne source altitude; now deployed at continuous deck height.
- Contact traps lacked the obstruction check used by proximity mines; all now check blocking geometry.
- Projectiles discarded the final partial lifetime step; now sweep the remaining lifetime before expiry.
- Read action state/effect state: charge validation precedes activation, no change to capacities/cooldowns. Runtime integration remains unverified.

## 0.0.99 — geometry and pickup clearance
- Fixed pickup candidates near side obstacles by checking expanded obstacle boxes and using clear centreline fallback.
- Sampling now stops safely if candidate list is exhausted; race initialization rejects incomplete layouts.
- Increased fixture walls from 300 to 600 cm to contain elevated vehicles; final track design remains separate.
- Corner fill lights previously used fixed 5000 cm coordinates; now scale to course dimensions.
- Negative corner indices normalized. Authored 12-world, 32-seed regression (384 layouts); not executed in UE.

## 0.0.100 — persistence
- Backup recovery previously marked ready without replaying an existing pending settlement; now replays before returning success.
- Equivalent journal records from old schemas previously conflicted on byte comparison; now compare decoded fields.
- Settled race IDs sorted before encoding to make equivalent snapshots deterministic.
- CRC verified before decoding variable race count. Existing schema and single-process assumption unchanged.
- Authored combined backup/journal regression; no UE execution.

## 0.0.101 — HUD layout
- Fixed pixel coordinates previously placed the lower garage rows and finish message beyond 720p. Scaled logical viewport and a selection-following window now keep selected row visible.
- Shared garage row count avoids navigation/display drift; health display reads actual capacity.
- Authored seven-resolution by seventeen-selection layout checks. Text rendering and controller behavior still require UE visual tests.

## 0.0.102 — compile-readiness pass
- HUD row budget was 28 logical pixels too generous for the existing panel bound assertion; reserve corrected to 483.
- Explicit double-precision longitudinal approach avoids narrowing via interpolation APIs; behavior remains bounded.
- Component collection uses type deduction; V06 rear kinetic projectile catalog classification now matches dispatch.
- Source CI validates local quoted includes and generated-header ordering; no claim of C++ or UHT compilation.

## 0.0.103 — build harness
- Source CI passed previous revision. Added local engine version guard and automation report validation (nonzero exit, missing report, empty suite or non-success test states fail).
- Runner inventory endpoint unavailable; no runner registration or workflow changes. No installed Unreal host available to this session. Script authored, not executed.

## 0.0.114 — AI planning
- Repeated actor discovery for pickup AI and contact handling replaced by race-owned weak references.
- Full pickup candidate evaluation throttled; cached targets remain subject to availability, route and collision checks each step.
- Frozen course reused for ranking/pass/defense; rear probes gated by stuck/recovery state.
- Passing/defense state cleared during ineligibility and stopped when recovery takes priority. Route corner retained across exact-position respawn.
- No runtime performance measurement or UE compile.
