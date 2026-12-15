# Arcade drive
Provisional greybox model in UE centimetres/seconds. Bounded step up to 0.05 s, signed throttle, separate brake, coast, speed-dependent yaw, lateral exponential damping and velocity cap. Reverse steering flips at negative longitudinal velocity. Wall response removes inward planar velocity against verified hit normal. Caller must perform swept actor movement and supply collisions, subdivide time and freeze during countdown/finish. No actual pawn, pair impulse, vehicle/world/driver stats or camera yet. All tuning provisional and independent of canonical driver data. UE regression authored but not executed.

0.0.31: ARacerPawn owns spherical blocking hull, noncolliding engine cube, fixed overhead camera and combat/action components. W/S throttle, A/D steering, space brake; controller triggers signed throttle, left stick steering (provisional). Explicit StepDrive reports swept endpoints and collision fraction; coordinator must handle timing and phase/lifecycle. No independent tick, action binding, pair collision or real scene yet. Camera is overhead placeholder, not final isometric view. No engine execution.

0.0.32: AGreyboxRaceMode waits for a possessed ARacerPawn, places it on provisional four-gate square fixture, initializes heading and runs 120 Hz bounded catch-up steps. Countdown split at green; finish freezes movement. Collision fraction scales gate crossing time. Development only, no map configured, no visible course, opponents or combat execution. Actual physics, timing and engine compilation unverified.

0.0.33: procedural square-ring fixture, 50 m centerline sides, 13 m corridor, floor and blocking primitive walls. Four visible flat markers align with logical gates on straights. Game mode spawns track before starting. Dimensions and primitive appearance provisional; requires an empty map with lighting and proper game mode. Collision and runtime remain unverified.

0.0.34: three rival pawns share player drive and swept checkpoint processing. Provisional corner-following controller uses lane offsets, speed target and steering error. Finished rivals stop being stepped. Sequential collision sweeps remain order-dependent; no obstacle avoidance, recovery, combat or verified lap completion. UE tests authored only.

0.0.35: each rival samples forward and +/-35 degree sphere sweeps against static/dynamic world and pawn objects, excludes itself, reduces throttle and brakes near obstacles, steers toward clearer diagonal. Sustained near-zero speed with frontal obstacle triggers brief reverse recovery. Rear sensing not yet implemented; no claim of collision-free navigation or successful laps. Provisional values, UE tests unrun.

0.0.36: rear and rear-diagonal probes at 180 and +/-155 degrees; minimum clearance gates reverse recovery at 300 cm and cancels it with braking below 200 cm. Provisional thresholds, no collision-free guarantee. UE regression authored but not executed.

0.0.45: native Canvas HUD wired to greybox game mode displays rank, lap, time, speed, health, test credits, four action charges/cooldowns and phase status. Fixed three-lap/100-health fixture and provisional layout, standalone authority only. Not visually tested or compiled in UE.

0.0.61: provisional grip/brake/acceleration/coast multipliers relative to base: P01 V01 1/1/1/1, P01 V02 .85/.9/.9/1, P02 V01 .35/.55/.75/.6, P02 V02 .8/.85/.95/.8. Freeze profile at pawn initialization, compose upgrades once per step, then temporary effects. Shared player/rival physics; AI path speed not yet surface-aware. No driver values changed, no actual ice material or UE runtime verification.

0.0.62: rival planner reads current composed drive tuning (including active modifiers), estimates braking distance and grip-dependent corner speed, corrects lateral drift, probes to 3000 cm. Rear recovery gates remain. AI special actions use normal resource validation; boost on clear straight, IceAnchor during slip on reduced grip. Provisional heuristics, no UE execution.

0.0.63: Bog-Prime provisional 60x80 m course. Mud increases coast deceleration and lowers speed/acceleration/grip. V03 has relative advantage, with surface speed factor .90 versus V01 .65 and V02 .60. MudResistance temporarily restores mobility penalties only on mud, without mutating base or bypassing other effects. All coefficients provisional; no local mud patches, V03/P03 launch or engine execution yet.

0.0.68: Vulcanis provisional 85x55 m course, ash surface, two full-width nonblocking heat strips on straights. Heat exposure factors V01 .65, V02 1.2, V03 .9, V04 .25, base zone damage 12 per active second before upgrades/defense. Shared endpoint sampling after motion, no environmental credits. No actual lava rendering or engine test; P04 launch blocked.

0.0.72: Pelagia 90x65 m provisional course with shallow and deep water strips. Sample position each step against frozen course; compose water grip/brake/acceleration/speed/coast on a copy before upgrades and timed effects. Hydro-Dart V05 has relative advantage. Planar arcade approximation, no buoyancy or real depth geometry, no engine test.

0.0.75: Aeolus 100x75 m floating-ring greybox with continuous deck. Two crosswind strips apply deterministic acceleration (500+350*sin(2*t)) cm/s², exposure V01 1, V02 .8, V03 .65, V04 .55, V05 1.15, V06 .25. Shared race clock, fixed-step velocity integration before sweep. No actual height dynamics, gaps or final visuals; P06 blocked.

0.0.78: Corrosia 80x95 m planar greybox. Pool rate 16/s, mist 6/s, exposure V01 1, V02 1.1, V03 .75, V04 .65, V05 .85, V06 .9, V07 .2. Typed post-motion environmental damage, no opponent credits. Shared zone markers, no final visuals or lingering effects. P07 blocked, engine untested.

0.0.81: Baryon 110x80 m greybox, high 2.5g and low .35g strips, neutral elsewhere. Effective gravity interpolates from 1 by chassis exposure (V08 .2). Grip/brake/coast scale by sqrt(g), acceleration inversely, speed by inverse fourth root. Provisional planar arcade approximation, no global gravity change or vertical free fall. P08 blocked.

0.0.84: Mycelia 95x105 m greybox, two root side blockers, organic floor grip/acceleration penalties and spore cloud refresh of 1.5 s impairment. Exposure V09 .2, standard 1; PurgeDrive clears lingering spores but cloud reapplies. Provisional geometry and coefficients, no final visuals or UE execution.

0.0.87: Rubicon 120x70 m continuous greybox; two gravel strips, two side rocks. Gravel grip/brake/acceleration penalties scaled by chassis exposure (V10 .2). Standalone jump integrates constant vertical acceleration, caps height 250 cm, reports landing speed; not yet connected to pawn sweep. Provisional values.

0.0.90: Selene-V 125x90 m continuous deck, .35g base, .16g and 0g strips, two meteor side blockers. Lunar exposure V11 .15; surface response reduces grip/brake/acceleration/coast. Jump gravity scale uses minimum .12g deck attraction, return thrust 1800 cm/s², height cap 250 cm. V11 flight initiation and return activation not wired yet; no true free flight or engine run.

0.0.93: Aethelgard 115x115 m continuous greybox; expressway grip +10%, slick pavement grip/brake/acceleration penalties scaled by chassis exposure (V12 .2); paired barriers leave 860 cm centre corridor. All 144 pair profiles defined, not balanced or engine tested.
