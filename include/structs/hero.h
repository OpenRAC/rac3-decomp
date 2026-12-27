#ifndef STRUCTS_HERO_H
#define STRUCTS_HERO_H

/*
 * The hero (Ratchet), D_001A4BE0: the base the code uses, 0x20 into the hero's 0x2940-byte
 * region at 0x1A4BC0, at the same address on PAL and NTSC-U. The offsets below are from
 * D_001A4BE0; the [0x1A....] in a note is the field's address. Blocks inside it keep a prefix
 * (ledge_, lockon_, look_, zip_, aim_, swim_, grind_). Its state numbers are in
 * enums/hero_state.h. struct HeroAttackRow is a row of the melee attack table (0x2C bytes; on
 * NTSC-U Veldin at 0x2F6310).
 *
 * From open-rac-engine (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md) at c9306a5:
 * re/SCES-52456/hero.toml, docs/research/hero-controller.md, camera.md, weapons.md and
 * effects.md. Read in UYA NTSC-U's code and data, some of it checked in the running game; R&C3
 * and UYA are one game, so the layouts hold for PAL, but level data sits at other addresses in
 * each release and level. Only the fields it names: gaps are pad_*, and a field whose size it
 * doesn't state, or that lies inside another, is a comment at its offset. A field named like a
 * names.h macro ends in _.
 *
 * Fields tagged [PAL] are from this repository's matched C, read in the function named, and
 * some from tests in the running PAL game (PCSX2), where the note says "live". The hero
 * code drives whichever moby is its body (+0x25C0): Ratchet's own (+0xBF8), Clank, Giant Clank or
 * the Tyhrra-Guise disguise (+0xBFC). bodySet (func_L01_004ED3F8, hero_set_character) sets it and
 * +0x25E4; bodyRestore (func_L01_004ED658) puts Ratchet's moby back.
 */

#include "common.h"
#include "structs/vector.h"
#include "vu0.h"
#include "enums/hero_state.h"

struct Moby;
struct MobyAnimLayer;

/* One of the hero's two extra animations (Hero +0x1AB0), filled by hero_anim_layer_play. */
struct HeroAnimLayerSlot {
    /* 0x00 */ struct MobyAnimLayer *layer; /* 0 for none */
    /* 0x04 */ s32 owner;            /* who asked for it */
    /* 0x08 */ f32 weight;           /* set to 1 when it starts; the layer has its own */
    /* 0x0C */ f32 anim_frame;       /* the frame it is at, as Hero.anim_frame */
};
/* size 0x10 */

/* One of the hero's seven item slots (Hero +0x11E0). Slot 0 is the hand, slot 3 the back. */
struct HeroItemSlot {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ struct Moby *moby;    /* Hand: the gun or item in his hand. Back: the pack */
    /* 0x24 */ struct Moby *moby2;   /* Back: Clank */
    /* 0x28 */ struct Moby *moby3;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 fire_button;      /* Button that the item fires on: 0x80 (Square) wrench, 0x20 (Circle) guns */
    /* 0x34 */ u8 unk_34[5];
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 thrown;            /* Set while the wrench or whip is thrown; no attack until it is caught */
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D[3];
    /* 0x40 */ s32 ticks;            /* Frames that the item has been in hand; restarts at 3 on a change */
    /* 0x44 */ s32 state;            /* Hand: 2 in hand, 3 changing, 0 empty. Back: 2 once its mobys exist */
    /* 0x48 */ s32 item;             /* The item: 9 wrench, 0 while changing */
    /* 0x4C */ f32 glow_phase;       /* Phase of the glow of the item in hand */
};
/* size 0x50 */

struct Hero {
    /* 0x0000 */ vu0_v4 facing_dir; /* Unit vector of the way he faces; first row of his matrix */
    /* 0x0010 */ u8 unk_10[0x8];
    /* 0x0018 */ f32 unk_18;
    /* 0x001C */ u8 unk_1C[0x4];
    /* 0x0020 */ vu0_v4 unk_20;
    /* 0x0030 */ u8 unk_30[0x4];
    /* 0x0034 */ u16 unk_34;
    /* 0x0036 */ u8 unk_36[0x2];
    /* 0x0038 */ f32 unk_38;
    /* 0x003C */ u8 unk_3C[0x4];
    /* 0x0040 */ vu0_v4 unk_40;
    /* 0x0050 */ u8 unk_50[0x28];
    /* 0x0078 */ f32 unk_78;
    /* 0x007C */ u8 unk_7C[0x4];
    /* 0x0080 */ vu0_v4 pos; /* Hero position in world units */
    /* 0x0090 */ vu0_v4 rot; /* Roll, pitch, yaw in radians. Yaw changes as Ratchet turns */
    /* 0x00A0 */ f32 rot_spring_velocity; /* Lean speed around x; y follows at +0xA4 */
    /* 0x00A4 */ f32 unk_A4;
    /* 0x00A8 */ u8 unk_A8[8];
    /* 0x00B0 */ vu0_v4 gravity_point; /* Centre of a round world; w is not 0 while it counts */
    /* 0x00C0 */ u8 unk_C0[0x4];
    /* 0x00C4 */ f32 unk_C4;
    /* 0x00C8 */ u8 unk_C8[0x8];
    /* 0x00D0 */ vu0_v4 body_center; /* pos, 0.5 up */
    /* 0x00E0 */ vu0_v4 pickup_point; /* 0.7 u above his feet: where pickups fly to */
    /* 0x00F0 */ vu0_v4 intended_vel; /* Velocity the state code asks for */
    /* 0x0100 */ vu0_v4 carry_accum; /* The carry hero_platform_carry adds the platform's move to this frame */
    /* 0x0110 */ vu0_v4 vel; /* Actual displacement per frame */
    /* 0x0120 */ vu0_v4 resolved_velocity; /* What he moved in this frame, after collision, without the platform */
    /* 0x0130 */ vu0_v4 vertical_velocity;
    /* 0x0140 */ vu0_v4 level_velocity;
    /* 0x0150 */ vu0_v4 carried; /* What the platform carry moved him this frame after collision */
    /* 0x0160 */ vu0_v4 momentum; /* Velocity he had when the state began */
    /* 0x0170 */ f32 speed_own_a; /* One of his own speeds, which leave the carry out */
    /* 0x0174 */ f32 speed_own_b; /* Ground speed the flip starts with (carried if over 0.025) */
    /* 0x0178 */ f32 forward_speed; /* The part of it along his facing */
    /* 0x017C */ f32 move_slope; /* Rise of the move over its length */
    /* 0x0180 */ f32 up_speed;
    /* 0x0184 */ f32 carried_distance;
    /* 0x0188 */ u8 unk_188[0x8];
    /* 0x0190 */ vu0_v4 move_dir; /* Unit vector of the way he moves */
    /* 0x01A0 */ f32 move_angle; /* Yaw the hero wants to face and move towards (radians) */
    /* 0x01A4 */ f32 yaw_rate; /* Yaw change per frame from the turn spring */
    /* 0x01A8 */ f32 turn_left; /* Angle left to turn after hero_turn_to_move_angle */
    /* 0x01AC */ u8 unk_1AC[4];
    /* 0x01B0 */ f32 speed_target; /* Ground speed the stick asks for */
    /* 0x01B4 */ f32 speed; /* Current ground speed */
    /* 0x01B8 */ s32 state_timer; /* Frames since the current state began */
    /* 0x01BC */ s32 state_type_frames; /* Frames since state_type changed */
    /* 0x01C0 */ s32 substate_frames; /* Frames since substate changed */
    /* 0x01C4 */ s32 anim_frames_played; /* Frames since another animation began */
    /* 0x01C8 */ s32 stick_held_frames; /* 0 with the stick centred */
    /* 0x01CC */ s32 stick_idle_frames; /* 0 while the stick is held */
    /* 0x01D0 */ s16 no_grab_timer; /* No-grab timer */
    /* 0x01D2 */ s16 item_unlock_timer;
    /* 0x01D4 */ s32 wall_window; /* Wall-contact countdown: 6 (7 in a wall jump) while a wall is in reach */
    /* 0x01D8 */ s16 firing_count; /* Counts the frames firing has run (the Nitro Launcher waits past 20) */
    /* 0x01DA */ u8 unk_1DA[2];
    /* 0x01DC */ s16 invulnerable_frames; /* No hit counts until it is 0 */
    /* 0x01DE */ s16 unk_1DE;
    /* 0x01E0 */ s16 land_lockout; /* Lockout on landing: 7, 10 after state 44 */
    /* 0x01E2 */ s16 melee_idle_frames; /* Frames since a melee attack; early enough, the next one goes on with the combo */
    /* 0x01E4 */ s16 thruster_wait;
    /* 0x01E6 */ s16 unk_1E6;
    /* 0x01E8 */ s32 idle_time;
    /* 0x01EC */ s16 idle_anim_delay; /* Frames before the idle animation starts again */
    /* 0x01EE */ s16 walk_jump_window; /* Counts down from the start of a walk. Until 0 only a press of this frame jumps, not one of the last 6 */
    /* 0x01F0 */ s16 no_cap_timer; /* While this timer runs the 0.43 u/frame move cap is off */
    /* 0x01F2 */ s16 unk_1F2;
    /* 0x01F4 */ s16 unk_1F4;
    /* 0x01F6 */ s16 unk_1F6;
    /* 0x01F8 */ s16 jump_lockout_timer; /* An early press of Cross does not jump until it is 0 */
    /* 0x01FA */ s16 rumble_timer; /* The pad stops shaking when it is 0 */
    /* 0x01FC */ s16 unk_1FC;
    /* 0x01FE */ s16 no_dive_timer; /* Dive from the surface needs 0; held at 10 on Florana and Marcadia */
    /* 0x0200 */ s16 unk_200;
    /* 0x0202 */ s16 stuck_frames; /* airborne frames without movement; long enough and he may jump again */
    /* 0x0204 */ s16 zipline_lockout; /* Frames before a zip line can be caught; 30 when he lets go */
    /* 0x0206 */ s16 grapple_lockout_timer; /* No Hypershot until it is 0 */
    /* 0x0208 */ s16 fidget_cooldown; /* Frames before another fidget may play; 120 when one starts */
    /* 0x020A */ s16 timer;
    /* 0x020C */ s16 unk_20C;
    /* 0x020E */ s16 unk_20E;
    /* 0x0210 */ s16 unk_210;
    /* 0x0212 */ s16 unk_212;
    /* 0x0214 */ s16 unk_214;
    /* 0x0216 */ s16 unk_216;
    /* 0x0218 */ s16 unk_218;
    /* 0x021A */ s16 unk_21A;
    /* 0x021C */ s16 unk_21C;
    /* 0x021E */ s16 death_timer; /* Run out by the death state after the animation's end flag */
    /* 0x0220 */ s16 unk_220;
    /* 0x0222 */ s16 unk_222;
    /* 0x0224 */ s16 unk_224;
    /* 0x0226 */ s16 unk_226;
    /* 0x0228 */ s16 unk_228;
    /* 0x022A */ s16 unk_22A;
    /* 0x022C */ s16 unk_22C;
    /* 0x022E */ u8 unk_22E[0x2];
    /* 0x0230 */ s32 bolt_mult_timer; /* Frames; crate 0x1F7 adds 1800; beeps near the end */
    /* 0x0234 */ s32 giant_clank; /* Giant-Clank mode flag: damage x 50, stronger lunge, wider aim */
    /* 0x0238 */ s32 look_lockout; /* While above 0 the hero camera is refused and mode 0x20 can't */
    /* 0x023C */ u8 unk_23C[0x14];
    /* 0x023C: drown_counter: A drowned hero's (108) own counter in place of the death timer */
    /* 0x0250 */ vu0_v4 wall_contact_normal; /* Of the wall that stopped him */
    /* 0x0260 */ vu0_v4 wall_contact_point; /* Where he touched it */
    /* 0x0270 */ f32 capsule_top; /* Height above pos of the upper ball of the collision capsule */
    /* 0x0274 */ f32 capsule_bottom; /* Height of its lower ball */
    /* 0x0278 */ f32 capsule_top_target; /* 0.8, and 0.35 while he crouches */
    /* 0x027C */ f32 capsule_bottom_target; /* 0.7; a jump takes it from jump_capsule_bottom */
    /* 0x0280 */ f32 radius_target; /* Radius goes to it with a spring */
    /* 0x0284 */ f32 radius; /* Collision radius (0.45); the move caps motion at it less 0.02 */
    /* 0x0288 */ f32 radius_velocity; /* Speed of that spring */
    /* 0x028C */ struct Moby *moby_touched; /* A moby he runs into (crate fuse code) */
    /* 0x0290 */ struct Moby *moby_stood_on; /* The moby he stands on (crate fuse code) */
    /* 0x0294 */ f32 push_distance;
    /* 0x0298 */ f32 wall_height;
    /* 0x029C */ f32 unk_29C;
    /* 0x02A0 */ f32 wall_normal_pitch;
    /* 0x02A4 */ u8 unk_2A4[0x3];
    /* 0x02A7 */ u8 wall_hit; /* A wall stops him */
    /* 0x02A8 */ f32 wall_distance;
    /* 0x02AC */ f32 wall_clearance;
    /* 0x02B0 */ s32 wall_valid;
    /* 0x02B4 */ f32 unk_2B4;
    /* 0x02B8 */ f32 unk_2B8;
    /* 0x02BC */ u8 unk_2BC[0x4];
    /* 0x02C0 */ vu0_v4 ground_normal; /* Normal of the ground under him */
    /* 0x02D0 */ vu0_v4 water_surface_normal;
    /* 0x02E0 */ vu0_v4 down; /* The game's down, (0, 0, -1) */
    /* 0x02F0 */ vu0_v4 ground_point; /* Where the ground probe hit */
    /* 0x0300 */ vu0_v4 last_ground; /* Ground point last stood on; the flip looks for ground near its z */
    /* 0x0310 */ vu0_v4 gravity_dir_override;
    /* 0x0320 */ f32 foot_height_left; /* Height of the ground under each foot */
    /* 0x0324 */ f32 foot_height_right;
    /* 0x0328 */ f32 foot_pitch_left;
    /* 0x032C */ f32 foot_pitch_right;
    /* 0x0330 */ f32 foot_roll_left;
    /* 0x0334 */ f32 foot_roll_right;
    /* 0x0338 */ f32 ground_z; /* ground_point.z */
    /* 0x033C */ f32 ground_clearance; /* From the ground probe: distance down to the ground, 32 if none */
    /* 0x0340 */ f32 ground_slope; /* Ground's angle from the horizontal, radians */
    /* 0x0344 */ f32 ground_pitch; /* Slope along his facing */
    /* 0x0348 */ f32 ground_roll; /* Slope across it */
    /* 0x034C */ f32 downhill_yaw; /* The way down the slope */
    /* 0x0350 */ f32 water_height; /* Water surface height under him (ground probe) */
    /* 0x0354 */ f32 quicksand_height; /* Quicksand's surface height, kept apart from water's */
    /* 0x0358 */ s32 in_water_frames; /* Frames below the water surface */
    /* 0x035C */ struct Moby *ground_moby; /* Moby under him from the ground probe, 0 for level ground */
    /* 0x0360 */ s32 ground_frames; /* Frames on the ground (0 in the air); crouch and early flip need it */
    /* 0x0364 */ s32 ground_spring_velocity; /* A float; kept as a word */
    /* 0x0368 */ s16 gravity_boots_on; /* 1 on a metal floor (materials 2, 0x11, 0x12) with the gravity boots; blocks aiming */
    /* 0x036A */ s16 on_no_walk_moby; /* He stands on a crate, or a moby that is no floor */
    /* 0x036C */ s16 frames_off_any; /* Frames off any ground, copied to camera 0x1E2D30 */
    /* 0x036E */ s16 air_frames; /* Frames off the ground, 0 standing */
    /* 0x0370 */ vu0_v4 platform_pin_pos; /* His position pinned in the platform's frame */
    /* 0x0380 */ vu0_v4 platform_pin_facing; /* His facing pinned in the platform's frame (while not turning) */
    /* 0x0390 */ vu0_v4 attach_anchor_alt_pos;
    /* 0x03A0 */ vu0_v4 unk_3A0;
    /* 0x03B0 */ vu0_v4 platform_last_carry; /* The platform's last carry a frame, carried on after he leaves it */
    /* 0x03C0 */ void *platform; /* The moby carrying him (ground moby, ledge moby, or the last) */
    /* 0x03C4 */ s32 platform_flags; /* Bit 0 position pinned in its frame, bit 1 facing */
    /* 0x03C8 */ u8 unk_3C8[0x8];
    /* 0x03D0 */ vu0_v4 run_dir;
    /* 0x03E0 */ f32 unk_3E0;
    /* 0x03E4 */ f32 last_slope;
    /* 0x03E8 */ f32 run_yaw;
    /* 0x03EC */ u8 run_turning; /* Starts to run from standing and still turns */
    /* 0x03ED */ u8 unk_3ED[1];
    /* 0x03EE */ u8 run_start_blending; /* The first steps still blend in */
    /* 0x03EF */ u8 skid; /* Skid flag of the walk state */
    /* 0x03F0 */ s32 release_flag; /* Walk's release flag: never set with a gun */
    /* 0x03F4 */ u8 unk_3F4[0xC];
    /* 0x0400 */ s32 velocity_keys_start_frame;
    /* 0x0404 */ s32 velocity_keys_end_frame;
    /* 0x0404: hero_mobys: A block of the hero's mobys in an outside layout (hero + 0x424) */
    /* 0x0408 */ f32 keyed_move_target_frame;
    /* 0x040C */ f32 keyed_apex_anim_frame;
    /* 0x0410 */ s32 keyed_anim_target_frame;
    /* 0x0414 */ struct Moby *velocity_keys; /* Keys that drive the velocity during a set move */
    /* 0x0418 */ s32 velocity_key; /* Current key, -1 before the first */
    /* 0x041C */ f32 unk_41C;
    /* 0x0420 */ u8 key_velocity[0x4];
    /* 0x0424 */ f32 speed_target2;
    /* 0x0428 */ f32 jump_apex_gravity; /* Gravity after the apex: jump_gravity * 1.17 for a standing jump */
    /* 0x042C */ u8 unk_42C[0x4];
    /* 0x0430 */ vu0_v4 takeoff_pos; /* Where the jump began */
    /* 0x0440 */ vu0_v4 flip_move_dir; /* move_dir at the start of the flip */
    /* 0x0450 */ vu0_v4 flip_facing_vec; /* flip_facing as a vector */
    /* 0x0460 */ f32 smoothed_ground_z; /* Follows the ground height during a jump */
    /* 0x0464 */ f32 jump_air_turn_cap; /* Turn-rate cap in the air */
    /* 0x0468 */ f32 boost_jump_speed;
    /* 0x046C */ u8 landed_frames; /* Counts up from 1 once a jump lands */
    /* 0x046D */ u8 velocity_keys_active; /* velocity_keys drive him now */
    /* 0x046E */ u8 past_jump_apex; /* Set once the vertical speed drops below 0.001 after push-off */
    /* 0x046F */ u8 unk_46F[1];
    /* 0x0470 */ f32 jump_max_fall; /* Fall speed cap per frame (1.0000001, i.e. 50 units/s) */
    /* 0x0474 */ f32 jump_air_max; /* Horizontal speed cap for air control */
    /* 0x0478 */ f32 jump_height; /* Target jump height: starts at jump_min_height and grows while X is held */
    /* 0x047C */ s16 jump_push_frames; /* Push-off frames before the jump impulse applies */
    /* 0x047E */ s16 frames_to_land; /* hero_ticks_to_land's answer past the apex; camera copies it */
    /* 0x0480 */ f32 jump_pending; /* Upward speed still to add */
    /* 0x0484 */ f32 jump_given; /* Upward speed added so far */
    /* 0x0488 */ f32 jump_capsule_bottom; /* capsule_bottom_target on the way up */
    /* 0x048C */ f32 jump_forward_step;
    /* 0x0490 */ f32 flip_drift_yaw; /* The flip's way: the move angle when it started */
    /* 0x0494 */ f32 flip_yaw; /* Yaw the flip turns back to (10 frames back), spring 0.04/0.2 */
    /* 0x0498 */ f32 jump_peak_frame; /* Animation frame to reach at the apex, set per jump state */
    /* 0x049C */ f32 jump_land_frame; /* Landing frame */
    /* 0x04A0 */ f32 jump_land_key; /* Landing keyframe; the landing replays from it + 2 */
    /* 0x04A4 */ s32 flip_direction; /* hero_strafe_side at the start: left 0, right 1, forward 2, back 3 */
    /* 0x04A8 */ f32 flip_target_speed; /* Start ground speed if over 0.025 u a frame, else 0 */
    /* 0x04AC */ f32 flip_drift_speed; /* The flip's own speed along flip_move_angle */
    /* 0x04B0 */ vu0_v4 wall_normal; /* Wall normal from hero_detect_wall; its yaw at +0xC */
    /* 0x04BC: wall_normal_yaw: The wall normal's yaw (wall_normal +0xC) */
    /* 0x04C0 */ vu0_v4 wall_jump_normal; /* A wall jump's copy of the normal, compared with the next wall */
    /* 0x04CC: wall_jump_yaw: A wall jump's copy of the yaw */
    /* 0x04D0 */ f32 jump_air_accel; /* Acceleration of the ground speed towards the air cap during push-off */
    /* 0x04D4 */ f32 jump_air_decel; /* Braking of the ground speed during push-off */
    /* 0x04D8 */ f32 jump_min_height; /* Height of a tapped jump (1.42 for a standing jump) */
    /* 0x04DC */ f32 jump_max_height; /* Height of a fully held jump (2.7 for a standing jump) */
    /* 0x04E0 */ f32 fall_start_distance; /* A jump past its top becomes a fall when so far above the ground */
    /* 0x04E4 */ f32 jump_anim_retime_scale; /* hero_anim_rate_to_frame's factor: 0.5 (keyframe = 2 frames) */
    /* 0x04E8 */ s16 jump_up_frames; /* Frames X can extend the jump (14 for a standing jump on PAL) */
    /* 0x04EA */ s16 jump_max_frames; /* A longer jump is ended */
    /* 0x04EC */ s16 foot_smoke_timer;
    /* 0x04EE */ s16 foot_spark_timer;
    /* 0x04F0 */ f32 air_gravity; /* Gravity per frame: 0.01188 for a standing jump */
    /* 0x04F4 */ s16 jump_blocked_ahead; /* A wall ahead stops the jump */
    /* 0x04F6 */ s16 glide_min_frames; /* A jump becomes a glide only after this many frames */
    /* 0x04F8 */ s16 strafe_flag_wade2;
    /* 0x04FA */ s16 fall_delay_frames; /* A jump does not become a fall before this frame */
    /* 0x04FC */ u8 jump_allows_items; /* Items can be used during this jump */
    /* 0x04FD */ u8 is_strafe_flip; /* Moves as the strafe flip */
    /* 0x04FE */ u8 can_chain_flip; /* Set entering standing, run, long, heli jumps */
    /* 0x04FF */ u8 can_double_jump; /* The second jump is still free */
    /* 0x0500 */ vu0_v4 ledge_hang; /* The hang point (hero_detect_ledge's result) */
    /* 0x0510 */ vu0_v4 ledge_lip; /* The lip point */
    /* 0x0520 */ u8 unk_520[4];
    /* 0x0524 */ f32 ledge_wall_yaw; /* The wall's yaw */
    /* 0x0528 */ s32 ledge_found; /* Found flag */
    /* 0x052C */ f32 ledge_pull_gravity;
    /* 0x0530 */ f32 ledge_smoothed_z; /* smoothed_ground_z when he took the ledge */
    /* 0x0534 */ u8 unk_534[0x4];
    /* 0x0534: ledge_flags: flags, bit 0 room above the lip */
    /* 0x0538 */ struct Moby *ledge_moby; /* The object grabbed; the platform while hanging */
    /* 0x053C */ u8 unk_53C[0x34];
    /* 0x0570 */ vu0_v4 rail_point; /* Nearest point of the rail */
    /* 0x0580 */ u8 unk_580[0x30];
    /* 0x05B0 */ vu0_v4 prev_rail_point;
    /* 0x05C0 */ f32 jump_target_x;
    /* 0x05C4 */ f32 jump_target_y;
    /* 0x05C8 */ u8 unk_5C8[0x8];
    /* 0x05D0 */ void *rail_spline;
    /* 0x05D4 */ s32 rail_segment;
    /* 0x05D8 */ f32 rail_segment_distance; /* Distance from the start of rail_segment */
    /* 0x05DC */ s32 rail_found;
    /* 0x05E0 */ s32 rail_off_frames; /* Frames since the rail's spline ran out; falls at 6 */
    /* 0x05E4 */ f32 grind_rail_speed; /* Grind speed a frame: base + slope term */
    /* 0x05E8 */ s32 delta;
    /* 0x05EC */ f32 rail_dir_yaw; /* The way of the rail */
    /* 0x05F0 */ f32 rail_pitch;
    /* 0x05F4 */ s32 rail_spline_loops;
    /* 0x05F8 */ f32 grind_yaw_offset; /* Stance offset added to the rail's yaw: -pi/2 on getting on */
    /* 0x05FC */ s32 grind_anim_variant; /* 0 or 1; the grind plays sequence 44 + this */
    /* 0x0600 */ s32 rail_switching; /* On the way to another rail */
    /* 0x0604 */ void *transfer_from_spline; /* The rail he comes from */
    /* 0x0608 */ s32 prev_rail_segment;
    /* 0x060C */ f32 prev_rail_segment_distance;
    /* 0x0610 */ s32 transfer_from_loops;
    /* 0x0614 */ f32 grind_slope_term; /* The grind speed's slope term */
    /* 0x0618 */ s32 rail_transfer_frames; /* Of 40 */
    /* 0x061C */ s32 grind_pose;
    /* 0x0620 */ f32 grind_base_speed; /* The grind speed's base, toward 0.2 */
    /* 0x0624 */ s32 unk_624;
    /* 0x0628 */ s32 rail_gap_ahead;
    /* 0x062C */ s16 grind_auto_a; /* Flag for rails that jump him over a gap (not modelled) */
    /* 0x062E */ s16 grind_hit; /* He was hurt on the rail */
    /* 0x0630 */ s32 grind_auto_b; /* Second flag for rails that jump him over a gap */
    /* 0x0634 */ s32 grind_search_flag; /* Set: grind jumps search other rails before the rail's end */
    /* 0x0638 */ f32 rail_jump_gravity;
    /* 0x063C */ f32 grind_recoil_speed;
    /* 0x0640 */ f32 target_yaw;
    /* 0x0644 */ u8 unk_644[4];
    /* 0x0648 */ void *grind_look_moby; /* Moby the grind entry checks */
    /* 0x064C */ f32 offset_length;
    /* 0x0650 */ f32 unk_650;
    /* 0x0654 */ s32 unk_654;
    /* 0x0658 */ u8 unk_658[0x4];
    /* 0x065C */ s16 unk_65C;
    /* 0x065E */ u16 unk_65E;
    /* 0x0660 */ u8 unk_660[0x4];
    /* 0x0664 */ struct Moby *pending_hit; /* A hit that counts at the next state update */
    /* 0x0668 */ s32 grind_high_frames; /* Frames more than 1.07 u above the ground under the rail; falls at 6 */
    /* 0x066C */ u8 unk_66C[0x4];
    /* 0x0670 */ vu0_v4 zip_found_point; /* Zip line: the found point */
    /* 0x0680 */ vu0_v4 zip_last_step; /* Zip line: the last step */
    /* 0x0690 */ void *zip_spline; /* Zip line: spline */
    /* 0x0694 */ s32 zip_segment; /* Zip line: segment (per the range's order) */
    /* 0x0698 */ f32 zip_position; /* Zip line: position along the spline (per the range's order) */
    /* 0x069C */ s32 zipline_found; /* hero_find_zipline's found flag; state 118 unless a rail was found */
    /* 0x06A0 */ s32 zipline_end_frames; /* 0 while riding; counts frames from the cable's end, falls at 6 */
    /* 0x06A4 */ f32 zipline_speed; /* Speed along the cable, u a frame: +0.0025 a frame to 0.23333 */
    /* 0x06A8 */ u8 unk_6A8[0x4];
    /* 0x06AC */ s32 zip_rail_flags; /* The rail's flag word */
    /* 0x06B0 */ f32 zip_heading; /* Heading */
    /* 0x06B4 */ f32 zip_slope; /* Slope */
    /* 0x06B8 */ f32 zip_hand_dist; /* Hands' distance from the cable, settles about 0.04 u */
    /* 0x06BC */ u8 unk_6BC[4];
    /* 0x06C0 */ vu0_v4 aim_matrix[4]; /* Fire direction: matrix; guns shoot along it without a target */
    /* 0x06F0: aim_dir: Fire direction: direction (his facing) */
    /* 0x0700 */ vu0_v4 aim_angles; /* Fire direction: angles, yaw plus the upper-body twist */
    /* 0x0710 */ s32 unk_710;
    /* 0x0714 */ s32 unk_714;
    /* 0x0718 */ s32 unk_718;
    /* 0x071C */ s32 unk_71C;
    /* 0x0720 */ f32 surface_bob; /* Surface float values; the bobbing offset */
    /* 0x0724 */ f32 surface_bob_rate; /* Rate of the surface bob */
    /* 0x0728 */ s32 surface_still_timer;
    /* 0x072C */ f32 float_height;
    /* 0x0730 */ f32 float_rate;
    /* 0x0734 */ struct Moby *float_moby; /* Extra moby (class 0x52A) that fades in on him in states 0x50 and 0x81 */
    /* 0x0738 */ u8 unk_738[0x1ac];
    /* 0x08E4 */ f32 unk_8E4;
    /* 0x08E8 */ f32 unk_8E8;
    /* 0x08EC */ u8 unk_8EC[0x4];
    /* 0x08F0 */ s32 unk_8F0;
    /* 0x08F4 */ s32 unk_8F4;
    /* 0x08F8 */ u8 unk_8F8[0x14];
    /* 0x090C */ s32 unk_90C;
    /* 0x0910 */ u8 unk_910[0x20];
    /* 0x0930 */ f32 unk_930;
    /* 0x0934 */ u8 unk_934[0x8];
    /* 0x093C */ s32 unk_93C;
    /* 0x0940 */ vu0_v4 unk_940;
    /* 0x0950 */ u8 unk_950[0x10];
    /* 0x0960 */ f32 unk_960;
    /* 0x0964 */ u8 unk_964[0xC];
    /* 0x0970 */ u8 unk_970[0x10];
    /* 0x0980 */ u8 unk_980[0x4];
    /* 0x0984 */ s32 unk_984;
    /* 0x0988 */ u8 unk_988[0x18];
    /* 0x09A0 */ s32 swim_dive_time; /* Dive time; the dive lasts 40 */
    /* 0x09A4 */ f32 swim_bank_rate; /* Bank rate */
    /* 0x09A8 */ f32 swim_pitch_rate; /* Pitch rate */
    /* 0x09AC */ f32 swim_saved_yaw_rate; /* Saved yaw rate */
    /* 0x09B0 */ s32 puff_timer;
    /* 0x09B4 */ s32 swim_min_timer; /* Minimum swim timer */
    /* 0x09B8 */ s16 pack_particle_timer;
    /* 0x09BA */ u8 unk_9BA[0x2];
    /* 0x09BC */ f32 swim_bob_rate; /* The surface swim's bob spring rate */
    /* 0x09C0 */ u16 swim_hold_cross; /* Frames that Cross has been held */
    /* 0x09C2 */ u16 swim_hold_square; /* Frames that Square has been held */
    /* 0x09C4 */ s16 puff_count;
    /* 0x09C6 */ s16 spray_count;
    /* 0x09C8 */ u8 unk_9C8[0x2];
    /* 0x09CA */ s16 splash_effect_timer;
    /* 0x09CC */ u16 full_press_frames;
    /* 0x09CE */ s16 jump_button_frames;
    /* 0x09D0 */ s32 swim_cross_tap_count;
    /* 0x09D4 */ s32 last_cross_press_frame; /* frame_counter at that press */
    /* 0x09D8 */ u8 unk_9D8[0x8];
    /* 0x09E0 */ vu0_v4 move_impulse; /* A step for this frame only */
    /* 0x09F0 */ f32 impulse_speed;
    /* 0x09F4 */ f32 impulse_pitch;
    /* 0x09F8 */ f32 impulse_yaw;
    /* 0x09FC */ u8 unk_9FC[0x4];
    /* 0x0A00 */ f32 fall_gravity;
    /* 0x0A04 */ f32 fall_stickless_decel; /* How fast a fall loses speed with the stick centred */
    /* 0x0A08 */ f32 fatal_fall_roll_rate;
    /* 0x0A0C */ f32 fatal_fall_pitch_rate;
    /* 0x0A10 */ f32 fatal_fall_roll_target;
    /* 0x0A14 */ f32 fatal_fall_pitch_target;
    /* 0x0A18 */ u8 unk_A18[0x8];
    /* 0x0A20 */ f32 grapple_pull_speed;
    /* 0x0A24 */ struct Moby *grapple_target; /* What the Hypershot pulls him to */
    /* 0x0A28 */ s32 grapple_target_in_sight;
    /* 0x0A2C */ f32 target_arrival_frames; /* Frames until he is there */
    /* 0x0A30 */ f32 grapple_distance;
    /* 0x0A34 */ s32 grapple_pull_ending;
    /* 0x0A38 */ s32 grapple_hangs;
    /* 0x0A3C */ f32 tether_radius;
    /* 0x0A40 */ f32 grapple_target_radius;
    /* 0x0A44 */ f32 grapple_target_dist;
    /* 0x0A48 */ s32 swingshot_released;
    /* 0x0A4C */ u8 unk_A4C[0x4];
    /* 0x0A50 */ void *swing_target; /* What he can swing from */
    /* 0x0A54 */ struct Moby *swing_target_moby; /* What he swings from now */
    /* 0x0A58 */ f32 swing_target_dist;
    /* 0x0A5C */ s16 swing_hooked; /* The hook holds */
    /* 0x0A5E */ s16 swing_target_in_sight;
    /* 0x0A60 */ f32 swing_rest_length; /* swing_length goes to it */
    /* 0x0A64 */ f32 swing_length;
    /* 0x0A68 */ f32 swing_length_vel;
    /* 0x0A6C */ f32 swing_yaw;
    /* 0x0A70 */ f32 swing_gravity;
    /* 0x0A74 */ f32 swing_push_speed;
    /* 0x0A78 */ f32 swing_yaw_vel;
    /* 0x0A7C */ s16 swing_anim_dir;
    /* 0x0A7E */ s16 swing_entry_push;
    /* 0x0A80 */ u8 unk_A80[0x4];
    /* 0x0A84 */ f32 swing_rope_spring_k;
    /* 0x0A88 */ f32 swing_rope_damping;
    /* 0x0A8C */ f32 swing_rope_max_speed;
    /* 0x0A90 */ struct Moby *second_target;
    /* 0x0A94 */ s32 unk_A94;
    /* 0x0A98 */ u8 unk_A98[0x4];
    /* 0x0A9C */ s32 unk_A9C;
    /* 0x0AA0 */ u8 unk_AA0[0x20];
    /* 0x0AC0 */ struct Moby *arc_target; /* Where the electric arc goes */
    /* 0x0AC4 */ s32 unk_AC4;
    /* 0x0AC8 */ f32 unk_AC8;
    /* 0x0ACC */ s32 unk_ACC;
    /* 0x0AD0 */ struct Moby *unk_AD0;
    /* 0x0AD4 */ u8 unk_AD4[0x4c];
    /* 0x0B20 */ f32 move_angle2;
    /* 0x0B24 */ f32 unk_B24;
    /* 0x0B28 */ u8 unk_B28[0xC];
    /* 0x0B34 */ u8 unk_B34[0x4];
    /* 0x0B38 */ u8 unk_B38[0x8];
    /* 0x0B40 */ vu0_v4 wrench_line_hand; /* Wrench line this frame: hero point 0, the wrench hand */
    /* 0x0B50 */ vu0_v4 wrench_line_tip; /* Wrench line this frame: the wrench's joint 1, its tip */
    /* 0x0B60 */ vu0_v4 wrench_line_hand_old; /* Last frame's hand point */
    /* 0x0B70 */ vu0_v4 wrench_line_tip_old; /* Last frame's tip point */
    /* 0x0B80 */ u8 unk_B80[0x20];
    /* 0x0BA0 */ vu0_v4 attack_dir; /* attack_target_yaw as a vector */
    /* 0x0BB0 */ u8 unk_BB0[0x14];
    /* 0x0BC4 */ void *melee_target; /* Moby the wrench goes for */
    /* 0x0BC8 */ s32 heading_locked; /* He keeps attack_target_yaw during a hit */
    /* 0x0BCC */ f32 attack_target_yaw;
    /* 0x0BD0 */ f32 pushback_yaw; /* The way a hit throws him */
    /* 0x0BD4 */ f32 attack_speed_scale; /* Factor on the speed of an attack; 1.0 normally */
    /* 0x0BD8 */ void *aimed_target; /* Target the gun in hand aims at this frame; cleared by hero_head_look */
    /* 0x0BDC */ s16 attack_record; /* Attack table row: 0-2 combo, 3 throw, 4 jump attack (grind: 0, 1) */
    /* 0x0BDE */ s16 wrench_hit_latch; /* Set by a clank or first hit; a new attack clears it */
    /* 0x0BE0 */ f32 unk_BE0;
    /* 0x0BE4 */ f32 aim_yaw;
    /* 0x0BE8 */ f32 aim_pitch;
    /* 0x0BEC */ s32 wrench_throw_flip;
    /* 0x0BF0 */ void *last_landed_moby;
    /* 0x0BF4 */ struct Moby *body_set; /* The body he took over */
    /* 0x0BF8 */ struct Moby *own_moby; /* Ratchet's own moby */
    /* 0x0BFC */ struct Moby *guise_moby; /* The moby of the disguise */
    /* 0x0C00 */ f32 anim_rate; /* Animation speed */
    /* 0x0C04 */ f32 anim_key_rate; /* 1 / current keyframe's ticks (0.5); 1 / blend ticks during a blend */
    /* 0x0C08 */ s32 anim_flags; /* Animation flags: & 2 on the frame the sequence wraps */
    /* 0x0C0C */ s32 anim_changing; /* The old animation still blends into the new one */
    /* 0x0C10 */ s32 anim_blend_curve; /* Row of hero_anim_blend_curves */
    /* 0x0C14 */ s32 anim_blend_step; /* Next entry of that row */
    /* 0x0C18 */ f32 anim_frame; /* Animation frame (time stamps / 16, interpolated) */
    /* 0x0C1C */ f32 anim_step; /* Last tick's step */
    /* 0x0C20 */ s32 anim_loop_frame; /* -1 when off */
    /* 0x0C24 */ s32 queued_anim_frame;
    /* 0x0C28 */ s32 queued_frame_request;
    /* 0x0C2C */ u8 unk_C2C[0x4];
    /* 0x0C30 */ vu0_v4 attach_mats[9][4]; /* 9 x 0x40 attach matrices from his joints */
    /* 0x0E70 */ struct MobyAnimLayer *hold_layers[2]; /* The two arm layers that hold the item */
    /* 0x0E78 */ s32 fire_layers; /* Two arm layers of the arms-only firing animation */
    /* 0x0E7C */ u8 unk_E7C[0x4];
    /* 0x0E80 */ struct Moby *unk_E80;
    /* 0x0E84 */ s32 fire_layers_fade; /* 0 while the firing layers are in, 1 or 2 as they fade out */
    /* 0x0E88 */ u8 unk_E88[0x8];
    /* 0x0E90 */ f32 unk_E90;
    /* 0x0E94 */ f32 unk_E94;
    /* 0x0E98 */ f32 unk_E98;
    /* 0x0E9C */ u8 unk_E9C[0x70];
    /* 0x0F0C */ void *unk_F0C;
    /* 0x0F10 */ u8 unk_F10[0xA0];
    /* 0x0FB0 */ s32 unk_FB0;
    /* 0x0FB4 */ f32 unk_FB4;
    /* 0x0FB8 */ u8 unk_FB8[0x18];
    /* 0x0FD0 */ f32 unk_FD0;
    /* 0x0FD4 */ u8 unk_FD4[0xA4];
    /* 0x1078 */ s32 unk_1078;
    /* 0x107C */ u8 unk_107C[0xE4];
    /* 0x1160 */ s32 blink_frame; /* 0 when he does not blink */
    /* 0x1164 */ s32 next_blink_frame;
    /* 0x1168 */ s32 blink_delay_range; /* largest random delay between blinks, 0 for none */
    /* 0x116C */ s16 clank_blink_delay; /* Frames to the next blink */
    /* 0x116E */ s16 unk_116E;
    /* 0x1170 */ u8 unk_1170[0x4];
    /* 0x1174 */ s32 idle_look_pitch; /* A float; where he looks while he stands still */
    /* 0x1178 */ s32 idle_look_yaw;
    /* 0x117C */ u8 unk_117C[0x4];
    /* 0x1180 */ s32 idle_timer;
    /* 0x1184 */ f32 glance_gain;
    /* 0x1188 */ f32 glance_damping;
    /* 0x118C */ u8 unk_118C[0x54];
    /* 0x11E0 */ struct HeroItemSlot item_slots[7]; /* Slot 0 is the hand, slot 3 the back */
    /* 0x1410 */ f32 spark_speed;
    /* 0x1414 */ f32 spark_speed_jitter; /* random part */
    /* 0x1418 */ s32 spark_frames; /* frames that point sparks are still made */
    /* 0x141C */ s16 sparks_per_frame;
    /* 0x141E */ u16 spark_flags;
    /* 0x1420 */ vu0_v4 lockon_strafe_heading_vec; /* Strafe heading as a vector */
    /* 0x1430 */ void *lockon_target; /* The moby locked on to, or 0 */
    /* 0x1434 */ s16 lockon_strafing; /* 1 while L2/R2 held */
    /* 0x1436 */ u8 lockon_strafe_back; /* Strafing backwards with the stick past 0.15 */
    /* 0x1437 */ u8 lockon_strafe_dir; /* Stick sector vs the camera: left 0, right 1, forward 2, back 3 */
    /* 0x1438 */ f32 lockon_strafe_heading; /* Yaw the strafe moves along (the move angle) */
    /* 0x143C */ f32 lockon_strafe_turn_rate; /* hero_strafe_turn's own yaw rate */
    /* 0x1440 */ u8 unk_1440[0xC];
    /* 0x144C */ s16 lockon_strafe_rev_timers[2]; /* 3-frame timers, +0 strafing right, +2 strafing left */
    /* 0x1450 */ u8 unk_1450[0x10];
    /* 0x1460 */ void *reticle_target; /* Target the lock reticle shows (fades out before a change) */
    /* 0x1464 */ f32 reticle_fade; /* Reticle fade 0..1, 0.1 a frame */
    /* 0x1468 */ f32 reticle_spin; /* Reticle spin, 45 deg/s */
    /* 0x146C */ u8 unk_146C[4];
    /* 0x1470 */ s16 ground_type; /* Material of the ground */
    /* 0x1472 */ u8 unk_1472[2];
    /* 0x1474 */ u8 strafe_flag_wade; /* A strafe flag the wading entry tests */
    /* 0x1475 */ u8 on_burning_ground; /* Ground material 4 */
    /* 0x1476 */ u8 in_puddle; /* Set on material 14 (a puddle); splashes without wading */
    /* 0x1477 */ u8 on_material_1; /* Ground material 1 */
    /* 0x1478 */ u8 on_material_3; /* Ground material 3 */
    /* 0x1479 */ u8 walk_slow_flag; /* Set: the walk's target speed x 0.85 in level 21 */
    /* 0x147A */ u8 unk_147A[2];
    /* 0x147C */ u8 on_no_jump_ground; /* Ground material 8, 12 or 18: he cannot jump */
    /* 0x147D */ u8 on_material_11; /* Ground material 11 */
    /* 0x147E */ u8 on_material_13; /* Ground material 13 */
    /* 0x147F */ u8 ground_sound_class; /* What the steps sound like */
    /* 0x1480 */ u8 unk_1480[0x20];
    /* 0x14A0 */ vu0_v4 unk_14A0;
    /* 0x14B0 */ u8 unk_14B0[0x8];
    /* 0x14B8 */ f32 unk_14B8;
    /* 0x14BC */ u8 unk_14BC[0x64];
    /* 0x1520 */ vu0_v4 look_eye; /* The eye point */
    /* 0x1530 */ vu0_v4 look_cam_fwd_copy; /* Camera's forward copied here by hero_camera_set(1) and (2) */
    /* 0x1540 */ vu0_v4 look_cam_matrix[4]; /* Matrix rows forward, left, up */
    /* 0x1570: look_cam_pos: position, copied by camera modes 4 and 0x20 */
    /* 0x1580 */ f32 look_cam_yaw; /* Yaw */
    /* 0x1584 */ u8 unk_1584[0x1C];
    /* 0x1588: look_cam_yaw_speeds: +0x48-+0x5C: yaw speed, max speeds and rates */
    /* 0x1598: look_cam_k58: +0x58: a constant that is 0, so the quick turn's speed is uncut */
    /* 0x15A0 */ f32 look_cam_pitch; /* Pitch, positive looks down; lock-strafe gun arm follows it */
    /* 0x15A4 */ u8 unk_15A4[0x28];
    /* 0x15A8: look_cam_pitch_speeds: +0x68-+0x7C: pitch speed, max speed, rate and target factors */
    /* 0x15C0: look_cam_quick_turn: +0x80: quick-turn state */
    /* 0x15CC */ void *look_cam_target; /* The free-look camera's target */
    /* 0x15D0 */ u8 unk_15D0[0x1C];
    /* 0x15EC */ s16 unk_15EC;
    /* 0x15EE */ u8 unk_15EE[0x2];
    /* 0x15F0 */ f32 look_cam_weight; /* Target weight, 1 for a ray hit, else */
    /* 0x15F4 */ f32 look_cam_limit_down; /* Pitch limit down */
    /* 0x15F8 */ f32 look_cam_limit_up; /* Pitch limit up */
    /* 0x15FC */ struct Moby *look_cam_hero_moby; /* The hero's moby (hero struct + 0x161C), inside the free-look block */
    /* 0x1600 */ vu0_v4 look_cam_offset; /* Offset in the camera's axes, (-6, 0, 0) lock-strafe */
    /* 0x1610 */ vu0_v4 unk_1610;
    /* 0x1620 */ u16 look_cam_flags; /* Flags; bit 0 the look in third person (both sticks, d-pad) */
    /* 0x1622 */ u8 unk_1622[0x6];
    /* 0x1628 */ struct Moby *unk_1628;
    /* 0x162C */ struct Moby *unk_162C;
    /* 0x1630 */ vu0_v4 look_cam_facing; /* Facing */
    /* 0x1640 */ u8 unk_1640[0x10];
    /* 0x1650 */ vu0_v4 look_cam_aim_pos; /* The point the free look aims at (30 u ray hit or end) */
    /* 0x1660 */ f32 look_cam_range; /* Range, 30 */
    /* 0x1664 */ f32 look_cam_offset_len; /* Lock-strafe camera's current distance behind the eye */
    /* 0x1668 */ f32 look_cam_offset_len_spd; /* Its speed */
    /* 0x166C */ u8 unk_166C[0x1C];
    /* 0x1688 */ s32 mode;
    /* 0x168C */ u8 unk_168C[0x18];
    /* 0x16A4 */ f32 scale;
    /* 0x16A8 */ f32 unk_16A8;
    /* 0x16AC */ s32 unk_16AC;
    /* 0x16B0 */ s32 look_cam_mode; /* 0 follow, 1 lock-strafe, 2 first person */
    /* 0x16B4 */ u8 unk_16B4[4];
    /* 0x16B8 */ f32 unk_16B8;
    /* 0x16BC */ f32 pull_back;
    /* 0x16C0 */ u8 unk_16C0[0xC];
    /* 0x16CC */ f32 look_eye_height; /* Eye height above the hero; 2.0 lock-strafe, 1.75 first person */
    /* 0x16D0 */ f32 look_eye_height_speed; /* The eye height's speed (+4) */
    /* 0x16D4 */ s32 crosshair_phase; /* The crosshair's pulse phase */
    /* 0x16D8 */ s32 crosshair_alpha; /* The crosshair's fade-in count (to 20) */
    /* 0x16DC */ s32 unk_16DC;
    /* 0x16E0 */ vu0_v4 hand_history[12][4]; /* 12 frames of the hand's matrix */
    /* 0x19E0 */ struct Moby *vehicle_moby; /* The vehicle he rides, or 0 */
    /* 0x19E4 */ s16 unk_19E4;
    /* 0x19E6 */ u8 unk_19E6[0x6];
    /* 0x19EC */ f32 health2;
    /* 0x19F0 */ f32 max_health;
    /* 0x19F4 */ u8 unk_19F4[0x10];
    /* 0x1A04 */ struct Moby *prop_moby; /* What he holds in states 0x3C and 0x3D */
    /* 0x1A08 */ u8 unk_1A08[0x8];
    /* 0x1A10 */ s32 unk_1A10;
    /* 0x1A14 */ u8 unk_1A14[0xc];
    /* 0x1A20 */ struct Moby *unk_1A20;
    /* 0x1A24 */ struct Moby *unk_1A24;
    /* 0x1A28 */ f32 throw_glow_phase; /* Phase of the glow of a thrown item's landing point */
    /* 0x1A2C */ u8 unk_1A2C[0x4];
    /* 0x1A30 */ vu0_v4 throw_landing; /* Where a throw would land */
    /* 0x1A40 */ vu0_v4 throw_landing_normal;
    /* 0x1A50 */ struct Moby *charge_shot_moby; /* The shot while it charges */
    /* 0x1A54 */ s32 unk_1A54;
    /* 0x1A58 */ struct Moby *unk_1A58;
    /* 0x1A5C */ f32 throw_elevation;
    /* 0x1A60 */ s32 unk_1A60;
    /* 0x1A64 */ u8 unk_1A64[0xc];
    /* 0x1A70 */ vu0_v4 unk_1A70;
    /* 0x1A80 */ void *unk_1A80;
    /* 0x1A84 */ s32 vehicle_health;
    /* 0x1A88 */ s16 unk_1A88;
    /* 0x1A8A */ u8 unk_1A8A[0x2];
    /* 0x1A8C */ s32 unk_1A8C;
    /* 0x1A90 */ s32 unk_1A90;
    /* 0x1A94 */ s32 unk_1A94;
    /* 0x1A98 */ s32 charge_shot_timer;
    /* 0x1A9C */ u8 unk_1A9C[0x14];
    /* 0x1AB0 */ struct HeroAnimLayerSlot anim_layers[2]; /* His extra animations (hero_anim_layer_play) */
    /* 0x1AD0 */ u8 unk_1AD0[0x10];
    /* 0x1AE0 */ f32 unk_1AE0;
    /* 0x1AE4 */ f32 unk_1AE4;
    /* 0x1AE8 */ f32 unk_1AE8;
    /* 0x1AEC */ f32 unk_1AEC;
    /* 0x1AF0 */ f32 unk_1AF0;
    /* 0x1AF4 */ f32 unk_1AF4;
    /* 0x1AF8 */ s32 unavailable;
    /* 0x1AFC */ s32 unk_1AFC;
    /* 0x1B00 */ s32 unk_1B00;
    /* 0x1B04 */ s32 vidcomic_weapon;
    /* 0x1B08 */ s32 vidcomic_ammo;
    /* 0x1B0C */ f32 pos_y;
    /* 0x1B10 */ s32 vidcomic_flamethrower;
    /* 0x1B14 */ s32 unk_1B14;
    /* 0x1B18 */ s32 unk_1B18;
    /* 0x1B1C */ s32 unk_1B1C;
    /* 0x1B20 */ s16 unk_1B20;
    /* 0x1B22 */ s16 unk_1B22;
    /* 0x1B24 */ void *vidcomic_weapon_moby;
    /* 0x1B28 */ s16 vidcomic_facing;
    /* 0x1B2A */ s16 vidcomic_turn_timer;
    /* 0x1B2C */ s32 vidcomic_turn_facing;
    /* 0x1B30 */ s32 unk_1B30;
    /* 0x1B34 */ s32 vidcomic_last_shot_frame;
    /* 0x1B38 */ s32 vidcomic_flags; /* Saved with the checkpoint */
    /* 0x1B3C */ s16 unk_1B3C;
    /* 0x1B3E */ s16 unk_1B3E;
    /* 0x1B40 */ u8 vidcomic_goal[0xC]; /* Where he is walked to; three floats */
    /* 0x1B4C */ f32 pose_target_yaw;
    /* 0x1B50 */ s32 pose_target_quick;
    /* 0x1B54 */ u8 unk_1B54[0xC];
    /* 0x1B60 */ vu0_v4 pose_target_dir;
    /* 0x1B70 */ s32 sink_jump_count; /* Jumps in a row out of the ground that sinks him; at most 3 */
    /* 0x1B74 */ u8 unk_1B74[0x1C];
    /* 0x1B90 */ u8 unk_1B90[0x150];
    /* 0x1CE0 */ u8 unk_1CE0[0x580];
    /* 0x2260 */ f32 stick_x; /* Left stick x after the pad's dead zone, as the hero sees it */
    /* 0x2264 */ f32 stick_y; /* Left stick y (forward positive), as stick_x */
    /* 0x2268 */ u8 unk_2268[0x58];
    /* 0x22C0 */ vu0_v4 glow_pos;
    /* 0x22D0 */ f32 unk_22D0;
    /* 0x22D4 */ f32 hero_glow;
    /* 0x22D8 */ f32 unk_22D8;
    /* 0x22DC */ u8 unk_22DC[0x4];
    /* 0x22E0 */ vu0_v4 saved_pos;
    /* 0x22F0 */ u8 unk_22F0[0xC0];
    /* 0x23B0 */ s32 unk_23B0;
    /* 0x23B4 */ u8 unk_23B4[0x4];
    /* 0x23B8 */ f32 unk_23B8;
    /* 0x23BC */ u8 unk_23BC[0x14];
    /* 0x23D0 */ s16 draw_queue_count;
    /* 0x23D2 */ s16 glow_draw_queued; /* The glow is drawn in this frame */
    /* 0x23D4 */ u8 unk_23D4[0x10];
    /* 0x23E4 */ s32 request;
    /* 0x23E8 */ u8 unk_23E8[0x54];
    /* 0x243C */ s32 history_next;
    /* 0x2440 */ s32 history_count;
    /* 0x2444 */ u8 unk_2444[0xC];
    /* 0x2450 */ s32 unk_2450;
    /* 0x2454 */ u8 unk_2454[0x4];
    /* 0x2458 */ s32 unk_2458;
    /* 0x245C */ u8 unk_245C[0x14];
    /* 0x2470 */ s32 unk_2470;
    /* 0x2474 */ u8 unk_2474[0x14];
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[0xA];
    /* 0x2494 */ s32 unk_2494;
    /* 0x2498 */ u8 unk_2498[0x34];
    /* 0x24CC */ s32 unk_24CC;
    /* 0x24D0 */ s32 unk_24D0;
    /* 0x24D4 */ u8 unk_24D4[0x40];
    /* 0x2514 */ s32 unk_2514;
    /* 0x2518 */ u8 unk_2518[0x4];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ u8 unk_2520[0x4];
    /* 0x2524 */ struct Moby *unk_2524;
    /* 0x2528 */ struct Moby *unk_2528;
    /* 0x252C */ void *unk_252C;
    /* 0x2530 */ struct Moby *unk_2530;
    /* 0x2534 */ s32 unk_2534;
    /* 0x2538 */ f32 unk_2538;
    /* 0x253C */ f32 unk_253C;
    /* 0x2540 */ struct Moby *unk_2540;
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ s32 team;
    /* 0x254C */ s32 seat_state;
    /* 0x2550 */ s32 unk_2550;
    /* 0x2554 */ u8 unk_2554[0x4];
    /* 0x2558 */ s32 unk_2558;
    /* 0x255C */ u8 unk_255C[0x58];
    /* 0x25B4 */ s32 unk_25B4;
    /* 0x25B8 */ u8 unk_25B8[0x8];
    /* 0x25C0 */ struct Moby *body_moby; /* The hero's moby (hero struct + 0x25E0) */
    /* 0x25C4 */ s32 state; /* Hero state */
    /* 0x25C8 */ s32 substate; /* Step of the state */
    /* 0x25CC */ s32 state_type; /* State category. walk=1, crouch=12 */
    /* 0x25D0 */ s32 prev_state; /* The state before this one */
    /* 0x25D4 */ s32 prev_state_type; /* state_type of prev_state */
    /* 0x25D8 */ s32 prev_state_timer;
    /* 0x25DC */ s32 prev_state2; /* The state before prev_state */
    /* 0x25E0 */ s32 prev_state_type2; /* And its type */
    /* 0x25E4 */ u8 body_kind; /* Critter mode */
    /* 0x25E5 */ u8 look_cam_ready; /* Set by the look camera once half blended */
    /* 0x25E6 */ u8 unk_25E6;
    /* 0x25E7 */ u8 was_flag;
    /* 0x25E8 */ u8 item_select_blocked; /* No item can be taken in hand */
    /* 0x25E8: unk_71c8: Set with no_firing by the hand's update in swim states */
    /* 0x25E9 */ u8 firing; /* Set by hero_fire_anim, cleared when the firing animation ends */
    /* 0x25EA */ u8 wading; /* Set in water 0.25-0.85 u deep (not a puddle); walk runs as 117 */
    /* 0x25EB */ u8 firing_held; /* Row +0x30 copied by hero_fire_anim: 1 for hold-to-fire guns */
    /* 0x25EC */ u8 hold_type; /* Hand item's hold (row +0x18): 0 none, 1 one hand, 2 both */
    /* 0x25ED */ u8 no_firing; /* Guns refuse to fire while set; set for ledge states and others */
    /* 0x25EE */ u8 tilt_disabled; /* He does not lean with the ground */
    /* 0x25EF */ u8 unk_25EF;
    /* 0x25F0 */ u8 no_hold; /* Set for states 23-27 (ledges): hold layers leave, none starts */
    /* 0x25F1 */ u8 anim_done; /* The state may end before its animation */
    /* 0x25F2 */ u8 fall_fade_pending; /* The screen is black and the level starts again, after any death */
    /* 0x25F2: death_reported: Set to 1 when the death is reported; the level respawns him */
    /* 0x25F3 */ u8 pickup_instant; /* Set: ammo pickups are taken at once */
    /* 0x25F4 */ u8 gravity_mode; /* 0 normal, else round worlds and gravity ramps */
    /* 0x25F5 */ u8 unk_25F5[2];
    /* 0x25F7 */ u8 area; /* The area he is in, 0xFF none; checkpoints set it */
    /* 0x25F8 */ s32 pending_item_0; /* Item to switch to in each slot; 0xCC none */
    /* 0x25FC */ s32 pending_item_1;
    /* 0x2600 */ s32 pending_item_2;
    /* 0x2604 */ s32 pending_item_3;
    /* 0x2608 */ u8 unk_2608[0xC];
    /* 0x2614 */ s32 selected_item_0;
    /* 0x2618 */ u8 unk_2618[0x8];
    /* 0x2620 */ s32 selected_item_3;
    /* 0x2624 */ u8 unk_2624[0xc];
    /* 0x2630 */ s32 remembered_gun; /* Gun remembered when Square brings out the wrench */
    /* 0x2634 */ s32 saved_item_1; /* Item kept while another is forced in */
    /* 0x2638 */ u8 unk_2638[0x4];
    /* 0x263C */ s32 saved_item_3;
    /* 0x2640 */ u8 unk_2640[0xc];
    /* 0x264C */ s32 restore_item_0;
    /* 0x2650 */ s32 restore_item_1;
    /* 0x2654 */ u8 unk_2654[0x4];
    /* 0x2658 */ s32 restore_item_3;
    /* 0x265C */ u8 unk_265C[0xc];
    /* 0x2668 */ s32 unk_2668;
    /* 0x266C */ f32 yaw_history[32]; /* His yaw at the start of each of the last 32 frames */
    /* 0x26EC */ s32 yaw_history_next; /* Next slot of yaw_history */
    /* 0x26F0 */ s32 yaw_history_count; /* Count of yaw_history */
    /* 0x26F4 */ s32 pos_history_next;
    /* 0x26F8 */ s32 pos_history_count;
    /* 0x26FC */ s32 item_history_next;
    /* 0x2700 */ s32 item_history_count;
    /* 0x2704 */ s32 item_history_delay;
    /* 0x2708 */ u8 unk_2708[0x40];
    /* 0x2748 */ s32 unk_2748;
    /* 0x274C */ u8 unk_274C[0x40];
    /* 0x278C */ s32 unk_278C;
    /* 0x2790 */ s32 thrown_wrench_sound; /* sound slot of the flying wrench, -1 for none */
    /* 0x2794 */ s32 unk_2794;
    /* 0x2798 */ s32 pack_sound_slot; /* -1 none */
    /* 0x279C */ s32 effect;
    /* 0x27A0 */ s32 sound_slot;
    /* 0x27A4 */ u8 unk_27A4[0x30];
    /* 0x27D4 */ s32 unk_27D4;
    /* 0x27D8 */ s32 unk_27D8;
    /* 0x27DC */ s32 unk_27DC;
    /* 0x27E0 */ u8 unk_27E0[0x18];
    /* 0x27F8 */ s32 unk_27F8;
    /* 0x27FC */ s32 look_at_list; /* The look-at list (the head looks at the nearest every 7th frame) */
    /* 0x2800 */ void *unk_2800;
    /* 0x2804 */ s32 unk_2804;
    /* 0x2808 */ void *attacker; /* Moby that hit him last */
    /* 0x280C */ s32 camera_request; /* Camera mode he asks for: 4 look, 0x51 targeting, 7 swing */
    /* 0x2810 */ f32 unk_2810;
    /* 0x2814 */ u8 unk_2814[0x4];
    /* 0x2818 */ unsigned long saved_color;
    /* 0x2820 */ s32 flashing;
    /* 0x2824 */ f32 pickup_reach; /* How far across pickups are taken: 8.7, 17.0 Bolt Grabber V2 */
    /* 0x2828 */ f32 pickup_reach_up; /* How far up pickups are taken: 3.0, 4.5, 1.25 critter */
    /* 0x282C */ f32 decel;
    /* 0x2830 */ s32 rest_sequence; /* Animation he goes back to while firing */
    /* 0x2834 */ s32 unk_2834;
    /* 0x2838 */ f32 stick_mag; /* (max(|x|,|y|) + length) / 2 of the stick, clamped to 1 */
    /* 0x283C */ f32 stick_length;
    /* 0x2840 */ f32 stick_angle; /* left stick, 0 when it is centred */
    /* 0x2844 */ u8 unk_2844[0x4];
    /* 0x2848 */ f32 water_depth; /* Water surface less the floor; 0.25-0.85 sets wading */
    /* 0x284C */ f32 sink_override;
    /* 0x2850 */ s32 health; /* Health: below 1, idle, walk and hit recovery go to death (57) */
    /* 0x2854 */ s32 health_clank; /* Clank's health, kept here by func_L01_004ED658 when he stops */
    /* 0x2858 */ s16 health_ratchet; /* Ratchet's health, kept while he plays Clank */
    /* 0x285A */ s16 unk_285A;
    /* 0x285C */ s16 unk_285C;
    /* 0x285E */ u8 unk_285E;
    /* 0x285F */ u8 unk_285F;
    /* 0x2860 */ f32 unk_2860;
    /* 0x2864 */ f32 unk_2864;
    /* 0x2868 */ u8 unk_2868[0x4];
    /* 0x286C */ s32 clank_effect;
    /* 0x2870 */ s32 clank_fidget_delay; /* Ticks to Clank's next fidget, counted only while he could fidget */
    /* 0x2874 */ s16 gun_points_up; /* A wall close in front: the gun points up */
    /* 0x2876 */ u8 unk_2876[1];
    /* 0x2877 */ u8 unk_2877;
    /* 0x2878 */ u8 unk_2878[0x2];
    /* 0x287A */ s16 unk_287A;
    /* 0x287C */ s16 unk_287C;
    /* 0x287E */ s16 quick_select_delay; /* 27 or 15 frames after the ring opens; then pad +0x1CC = 2 */
    /* 0x2880 */ s16 quick_switch_tap; /* 20 on a Triangle press; letting go meanwhile asks for a switch */
    /* 0x2882 */ s16 quick_switch_tapped; /* 20 on a tap; the ring's input delay becomes 27 */
    /* 0x2884 */ s16 pack_moves_locked; /* No heli-pack or thruster-pack moves */
    /* 0x2886 */ s16 unk_2886;
    /* 0x2888 */ s16 unk_2888;
    /* 0x288A */ s16 scale_step; /* Next entry of hero_scale_sequence */
    /* 0x288C */ s16 guise_timer; /* Counts down; at 0 the hero puts the disguise on or takes it off (hero_timers_update); live, writing 1 put it on, on Veldin */
    /* 0x288E */ u8 unk_288E[0x1A];
    /* 0x28A8 */ s16 unk_28A8;
    /* 0x28AA */ s16 type;
    /* 0x28AC */ s32 unk_28AC;
    /* 0x28B0 */ u8 unk_28B0[0x4];
    /* 0x28B4 */ s32 xp_bar_hi; /* EXP bar bound */
    /* 0x28B8 */ s32 xp_bar_lo; /* EXP bar bound */
    /* 0x28BC */ s32 aim_fire_delay; /* 40 outside state 29; counted down there; Shock Blaster waits for it */
    /* 0x28C0 */ u8 quick_switch_pending; /* Set on a Triangle tap, taken by hero_quick_switch */
    /* 0x28C1 */ u8 unk_28C1[3];
    /* 0x28C4 */ s32 unk_28C4;
    /* 0x28C8 */ u8 bolt_mult_exp; /* Bolts and XP shift left by it; crate 0x1F7 adds 1 */
    /* 0x28C9 */ u8 unk_28C9;
    /* 0x28CA */ u8 unk_28CA[2];
    /* 0x28CC */ s32 unk_28CC;
    /* 0x28D0 */ void *pending;
    /* 0x28D4 */ u8 unk_28D4[0x4C];
};
/* size 0x2920 */

struct HeroAttackRow {
    /* 0x000 */ s32 kind; /* Kind: 0 a swing, 1 the jump attack, 2 the throw */
    /* 0x004 */ s32 step; /* The swing's number */
    /* 0x008 */ s32 chain_before; /* Frame: entering under it chains to the next swing (33, 25, 0, 99, 99) */
    /* 0x00C */ s32 buffer_from; /* Frame: presses before it never count (presses from) */
    /* 0x010 */ s32 chain_from; /* Frame: a press chains a swing from here */
    /* 0x014 */ s32 jump_from; /* Frame: jumping out allowed past it */
    /* 0x018 */ s32 end; /* Frame: past it he walks (stick over 0.8) or idles */
    /* 0x01C */ s32 hit_from; /* First frame of the hit window */
    /* 0x020 */ s32 hit_to; /* Last frame of the hit window */
    /* 0x024 */ s32 unread_0; /* Not read */
    /* 0x028 */ s32 unread_1; /* Not read */
};
/* size 0x2C */

/* A joint spring: 43 at 0x2F4580 on NTSC-U Veldin; each eases a moby joint's angles */
struct HeroJointSpring {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ Vec4f angles; /* Angles about the joint's own x, y, z (x forward, y left, z up) */
    /* 0x050 */ Vec4f rates; /* The angles' rates (spring_angle) */
    /* 0x060 */ Vec4f targets; /* Target angles x, y, z; set afresh each frame, zeroed after the step */
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ s16 point; /* The moby's point (class point list) whose joint it turns (size not proven) */
    /* 0x0A2 */ s16 which_moby; /* Which moby: 0, 2, 3, 4, 6 the hero; 1 Clank on his back; 7 another (size not proven) */
    /* 0x0A4 */ f32 gain; /* Spring gain; stays as last set */
    /* 0x0A8 */ f32 damping; /* Spring damping */
    /* 0x0AC */ f32 one; /* 1.0 */
};
/* size 0xB0 */

/* size 0x70 */

#endif /* STRUCTS_HERO_H */
