# Race reward ledger
0.0.10 implements isolated per-race, per-recipient rewards. Only confirmed opponent destruction and value pickups grant credits. Rank points 10/9/8/0 remain separate. Test values 20/15 are provisional and supplied by caller, not final balance. The ledger rejects duplicate target/life and pickup IDs, wrong race, invalid recipient, self destruction and late events. Career finish produces a single reward; development and network do not transfer rewards to career. Abort yields no settlement (provisional). Trusted combat attribution, globally atomic pickup claims, durable race-ID settlement, save integration and engine verification remain open. No automatic reward just for damage.

0.0.11: FCareerProgress accepts trusted finished career rewards once per race ID in memory, separates world points and credits, and implements provisional P01→P02→P03 qualification at 50 points on each predecessor. No surplus transfer. Session must bind world and race ID before settlement, and persistence must atomically save reward and settled IDs. No final campaign order or prices.

0.0.12: career begins with V01, offers V02 on P02 for 100 and V03 on P03 for 150 provisional credits. Purchase validates offer and available balance; points unaffected, existing owned vehicles remain eligible on unlocked test worlds. In-memory only; no final pricing, UI or atomic disk transaction.

0.0.13: owned chassis can buy one level each of engine, traction, offense and defense for provisional 40/30/50/45 credits. Purchases require unlocked test world, owned vehicle and sufficient funds; duplicate/invalid upgrades rejected. 1.1 multiplier helper only, not applied to physical vehicles. No changes to driver values or points; persistent transaction and additional special/rear-specific upgrade design remain open.

0.0.14: validated single-use career session freezes world, vehicle and upgrades, generates a unique race ID and rejects mismatched events. Finish prepares ledger and progress copies and commits both in memory only if settlement succeeds; abort produces no career reward. Caller must supply the same career profile and trusted confirmed events/rank; profile identity, driver, race director, persistent transaction and engine verification remain open.

0.0.15: profile GUID bound at race start and preserved through snapshots; mismatched profile settlement rejected. Snapshot schema 1 validates balances, provisional world progression, ownership, upgrades and settled IDs before mutation. Snapshot is not a disk save; encoding, stale-write protection and recovery remain pending. No legacy Godot save compatibility claimed.

0.0.16: binary codec with magic, schema 1, exact integer balances, fixed three test-car slots, maximum 200000 settled races and 8 MiB payload, CRC32 corruption detection (not tamper resistance). Reject malformed data and preserve live progress. Disk operations and migration remain open; UE tests authored only.

0.0.17: local file store stages and verifies saves, preserves previous primary as backup and detects stale writes using exact loaded bytes. Existing corrupt primary and missing primary with backup are not silently replaced. Single-process serialized calls assumed; platform move crash atomicity and multi-process locking not guaranteed. Recovery and autosave remain open; UE tests unrun.

0.0.18: explicit backup recovery requires matching inspected bytes, rejects valid primary, archives corrupt original and preserves backup. Restored data is published only after validation. Single-process access assumed; external concurrent edits and power-loss atomicity not guaranteed. Autosave/transaction integration and UE tests remain open.

0.0.19: FCareerTransactions stages race settlement and purchases before saving, commits live progress and session only after verified persistence. Failure blocks mutation until explicit reload; ambiguous post-write failures require pending-result reconciliation before public use. Single-process assumption, no UI or actual race director yet. No Unreal execution verified.

0.0.20: career owner integrates explicit backup inspection and recovery, preserving preview/live-state separation. Recovery requires prior inspection, publishes verified revision and progress together and unblocks purchases. Valid primary protected; UI and pending-result reconciliation remain open. No UE execution verified.

0.0.21: failed finish retains race/profile/rank, seals new reward events and blocks further mutations until explicit retry. Reloaded settled ID closes session without duplicate reward; otherwise retry on matching profile. Pending result lives only in memory; no crash-safe journal or UI yet. UE tests unrun.

0.0.22: retain sealed internal session copy; retry uses that copy and clears pending markers only after validated write or already-settled confirmation. Caller-side abort cannot erase confirmed reward. Failure remains blocked. In-memory only; journal and UE execution pending.

0.0.23: pending result record captures profile/race/world/vehicle/rank/credits, fixed 60-byte encoding including CRC and schema. Replay checks profile, race ID and career access; already settled ID is a no-op. No journal file or startup replay yet; no crash-safety claim.

0.0.24: separate pending file with verified staging and non-replacing move; identical stage is idempotent, conflicting/corrupt journal is preserved. Cleanup requires persisted matching profile and settled ID. Caller must serialize access; no guaranteed power-loss atomicity. Transaction/startup integration and engine verification remain open.

0.0.25: stage result before primary write; replay on load and validated backup recovery, reject foreign/corrupt journal, clear only after persisted settled ID. Single-process assumption. Failed staging may retain result only in memory. Power-loss durability and UE tests unverified.
