# Race progress
Initial grid before gate 0. Only expected gate, forward direction and eligible racer accepted. First gate 0 starts lap one; each subsequent gate 0 after a full ordered circuit increments completed laps. Finish freezes progress. Integer gate progress for ranking, continuous sector projection later. Three laps/four gates in test fixture are provisional. Physical gate sweep, trusted eligibility, countdown, clock, finish ordering and race actor integration are not implemented. Respawn must never synthesize gate crossings. UE regression authored, not executed.

0.0.27: race director implements countdown, running clock, separate progress for up to 64 participants, finish order and player finish freeze. Live rank uses gate progress with provisional grid-order ties. Trusted events must arrive chronologically; same-frame physical crossing order and sector projection remain unresolved. No physical track integration or UE execution yet.

0.0.28: rectangular vertical gate with planar unit normal, width and height in UE centimetres. Center motion segment must cross from negative to nonnegative side within bounds. Returns fractional crossing time for later sorting. Caller must mark teleports/respawns discontinuous and supply actual collision-resolved movement. No world actor or engine execution yet.

0.0.29: motion batch validates participant IDs, geometry and unique segments, sorts crossing fractions across racers and advances race clock to each event. Exact ties use input order provisionally. Countdown movement ignored; caller splits at green, collisions and eligibility changes. No real actor motion or engine execution yet.

0.0.49: motion batch merges validated timed pickup callbacks and gate crossings, gate priority on exact ties, stops at player finish. Finished rival combat disabled before subsequent hazards/projectiles. Combat remains post-motion, no full continuous event simulation. UE regression authored but not executed.

## Timing gaps

The standings show the rival's crossing time minus the player's crossing time in seconds. A negative time means the rival reached the last shared checkpoint first. A positive time means the player reached it first. Live positions can change between gates. The timing column updates when both racers have crossed the same numbered gate on the same lap.

Each car keeps one accepted timestamp per gate on courses with up to 64 gates. The HUD shows a dash before both racers start, for a full lap of gate separation, on larger routes and outside running play. A reset discards every stamp. Time gaps never affect scoring or persistent records. At race closure the results use actual finish times relative to the winner and leave unfinished cars unclassified for timing.

## Map replay

Tab or Xbox X on either result screen toggles the overhead replay. Enter or A pauses, resumes or restarts at the end. Left and Right seek five seconds and pause. Up and Down change the rate between 0.5x and 16x, starting at 4x. Use the arrow keys or D-pad. Existing result commands such as restarting the fixture still leave the result screen. A pending career finish takes priority.

The map uses the original grid identities and rank at each sample. Cars disappear when offline, hidden or finished. The right column retains their status. The history starts at green, excludes paused time and ends when the player finishes. It is an approximate visual record sampled at 10 Hz. Only positions between nearby visible samples are interpolated. The recorded order can miss very short passes. The classification at closure comes directly from the race director.

History stays in memory for the current result only. When the 8,192-frame limit is reached, every other frame is retained and the period doubles. The last sample is forced at closure. Aborting, retrying or starting another race cannot load or restore game state from a replay. Smoke tests and dedicated servers skip capture.

Use Q/E or the left/right bumpers to pause at the previous or next highlighted moment. Gold marks the start, lap changes and finish, red a player knockout, mint a position gain and grey a position loss. The header reports the most recent mark and its time. Changes of rank must hold for at least half a second. At most one optional highlight per 1/48th of the race appears, with an outage taking priority over a rank change. Marks are computed once at closure from the retained samples, so they are not a complete log of every incident. The leaderboard always shows the sampled rank, even between highlights.
