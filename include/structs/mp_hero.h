#ifndef STRUCTS_MP_HERO_H
#define STRUCTS_MP_HERO_H

/* A hero of the multiplayer levels (39 to 53). The single-player hero is the global struct Hero;
   here each player has his own record, passed to the *_mp functions. The two layouts differ.

   hero_local_get returns the records of the local players, 0x4500 bytes each: they end after
   unk_44F2. The fields from 0x4D20 on exist only in the record of a remote player, which
   hero_remote_input_mp fills from the network packets.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

struct MpHero {
    /* 0x0000 */ s32 collector_uid;
    /* 0x0004 */ f32 unk_04;
    /* 0x0008 */ f32 unk_08;
    /* 0x000C */ u8 unk_0C[0x8];
    /* 0x0014 */ void *vtable; /* mp_local_hero_vtable or hero_remote_mp_vtable */
    /* 0x0018 */ u8 unk_18[8];
    /* 0x0020 */ vu0_v4 matrix_x; /* Rows of his matrix */
    /* 0x0030 */ vu0_v4 matrix_y;
    /* 0x0040 */ vu0_v4 matrix_z;
    /* 0x0050 */ vu0_v4 unk_50;
    /* 0x0060 */ vu0_v4 inverse_matrix; /* Turns world vectors into his own axes */
    /* 0x0070 */ u8 unk_70[0x30];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ vu0_v4 direction_C0;
    /* 0x00D0 */ vu0_v4 unk_D0;
    /* 0x00E0 */ vu0_v4 body_center; /* Middle of the body; the camera and line tests start here */
    /* 0x00F0 */ vu0_v4 unk_F0;
    /* 0x0100 */ vu0_v4 unk_100;
    /* 0x0110 */ vu0_v4 stick; /* Left stick turned with the camera */
    /* 0x0120 */ vu0_v4 velocity; /* Velocity the state code asks for */
    /* 0x0130 */ vu0_v4 push;
    /* 0x0140 */ vu0_v4 outside_push; /* What pushes him: other players, vehicles, blasts */
    /* 0x0150 */ vu0_v4 resolved_velocity; /* What he moved in this frame, after collision, without the platform */
    /* 0x0160 */ vu0_v4 vertical_velocity;
    /* 0x0170 */ vu0_v4 level_velocity;
    /* 0x0180 */ vu0_v4 carried; /* What the platform carry moved him this frame after collision */
    /* 0x0190 */ vu0_v4 momentum; /* Velocity he had when the state began */
    /* 0x01A0 */ f32 full_speed;
    /* 0x01A4 */ f32 flat_speed;
    /* 0x01A8 */ f32 unk_1A8;
    /* 0x01AC */ f32 unk_1AC;
    /* 0x01B0 */ u8 unk_1B0[4];
    /* 0x01B4 */ f32 unk_1B4;
    /* 0x01B8 */ u8 unk_1B8[8];
    /* 0x01C0 */ vu0_v4 wall_contact_normal; /* Of the wall that stopped him */
    /* 0x01D0 */ vu0_v4 wall_contact_point; /* Where he touched it */
    /* 0x01E0 */ f32 capsule_top; /* Height above pos of the upper ball of the collision capsule */
    /* 0x01E4 */ f32 capsule_bottom; /* Height of its lower ball */
    /* 0x01E8 */ f32 capsule_top_target; /* 0.8, and 0.35 while he crouches */
    /* 0x01EC */ f32 capsule_bottom_target; /* 0.7; a jump takes it from jump_capsule_bottom */
    /* 0x01F0 */ f32 radius_target; /* Radius goes to it with a spring */
    /* 0x01F4 */ f32 radius; /* Collision radius (0.45); the move caps motion at it less 0.02 */
    /* 0x01F8 */ u8 unk_1F8[4];
    /* 0x01FC */ struct Moby *ground_moby;
    /* 0x0200 */ s32 unk_200;
    /* 0x0204 */ f32 wall_push_speed;
    /* 0x0208 */ f32 wall_probe_distance;
    /* 0x020C */ u8 unk_20C[4];
    /* 0x0210 */ f32 wall_normal_pitch;
    /* 0x0214 */ u8 wall_is_crate;
    /* 0x0215 */ u8 wall_is_moby;
    /* 0x0216 */ u8 wall_hit; /* A wall stops him */
    /* 0x0217 */ u8 unk_217[0x19];
    /* 0x0230 */ vu0_v4 ground_normal; /* Normal of the ground under him */
    /* 0x0240 */ vu0_v4 water_surface_normal;
    /* 0x0250 */ vu0_v4 gravity_dir;
    /* 0x0260 */ vu0_v4 ground_point; /* Where the ground probe hit */
    /* 0x0270 */ vu0_v4 last_ground; /* Ground point last stood on; the flip looks for ground near its z */
    /* 0x0280 */ vu0_v4 gravity_dir_override;
    /* 0x0290 */ f32 foot_height_left; /* Height of the ground under each foot */
    /* 0x0294 */ f32 foot_height_right;
    /* 0x0298 */ f32 foot_pitch_left;
    /* 0x029C */ f32 foot_pitch_right;
    /* 0x02A0 */ f32 foot_roll_left;
    /* 0x02A4 */ f32 foot_roll_right;
    /* 0x02A8 */ f32 ground_z; /* ground_point.z */
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ f32 ground_slope; /* Ground's angle from the horizontal, radians */
    /* 0x02B4 */ f32 ground_pitch; /* Slope along his facing */
    /* 0x02B8 */ f32 ground_roll; /* Slope across it */
    /* 0x02BC */ f32 move_yaw2;
    /* 0x02C0 */ f32 water_height; /* Water surface height under him (ground probe) */
    /* 0x02C4 */ f32 quicksand_height; /* Quicksand's surface height, kept apart from water's */
    /* 0x02C8 */ s32 in_water_frames; /* Frames below the water surface */
    /* 0x02CC */ s32 unk_2CC;
    /* 0x02D0 */ s32 ground_frames; /* Frames on the ground (0 in the air); crouch and early flip need it */
    /* 0x02D4 */ s32 ground_spring_velocity; /* A float; kept as a word */
    /* 0x02D8 */ s16 magnet_mode; /* Not 0 while the Gravity Boots hold him */
    /* 0x02DA */ s16 on_no_walk_moby; /* He stands on a crate, or a moby that is no floor */
    /* 0x02DC */ s16 frames_off_ground;
    /* 0x02DE */ s16 air_frames; /* Frames off the ground, 0 standing */
    /* 0x02E0 */ s32 unk_2E0;
    /* 0x02E4 */ f32 high_z;
    /* 0x02E8 */ f32 current_z;
    /* 0x02EC */ u8 unk_2EC[4];
    /* 0x02F0 */ s32 state_timer; /* Frames since the current state began */
    /* 0x02F4 */ s32 state_type_frames; /* Frames since state_type changed */
    /* 0x02F8 */ s32 substate_frames; /* Frames since substate changed */
    /* 0x02FC */ s32 anim_frames_played; /* Frames since another animation began */
    /* 0x0300 */ s32 stick_held_frames; /* 0 with the stick centred */
    /* 0x0304 */ s32 stick_idle_frames; /* 0 while the stick is held */
    /* 0x0308 */ s16 timer_308;
    /* 0x030A */ s16 timer_30A;
    /* 0x030C */ s32 unk_30C;
    /* 0x0310 */ u8 unk_310[1];
    /* 0x0311 */ u8 unk_311[1];
    /* 0x0312 */ u8 unk_312[1];
    /* 0x0313 */ u8 unk_313[1];
    /* 0x0314 */ u8 unk_314[2];
    /* 0x0316 */ u8 unk_316[2];
    /* 0x0318 */ u8 unk_318[2];
    /* 0x031A */ u8 unk_31A[1];
    /* 0x031B */ u8 unk_31B[1];
    /* 0x031C */ u8 unk_31C[2];
    /* 0x031E */ u16 unk_31E;
    /* 0x0320 */ s16 timer_320;
    /* 0x0322 */ u8 unk_322[2];
    /* 0x0324 */ s32 unk_324;
    /* 0x0328 */ f32 timer_328;
    /* 0x032C */ s16 timer_32C;
    /* 0x032E */ s16 timer_32E;
    /* 0x0330 */ u16 stuck_frames;
    /* 0x0332 */ s16 timer_332;
    /* 0x0334 */ s16 timer_334;
    /* 0x0336 */ s16 timer_336;
    /* 0x0338 */ s16 unk_338;
    /* 0x033A */ u8 unk_33A[4];
    /* 0x033E */ s16 timer_33E;
    /* 0x0340 */ s16 timer_340;
    /* 0x0342 */ s16 timer_342;
    /* 0x0344 */ s16 timer_344;
    /* 0x0346 */ u8 unk_346[2];
    /* 0x0348 */ s16 timer_348;
    /* 0x034A */ u8 unk_34A[6];
    /* 0x0350 */ s32 counter;
    /* 0x0354 */ s32 ticks_354;
    /* 0x0358 */ s32 ticks_358;
    /* 0x035C */ s32 timer_35C;
    /* 0x0360 */ s32 timer_360;
    /* 0x0364 */ u8 unk_364[0xc];
    /* 0x0370 */ s16 ground_type; /* Material of the ground */
    /* 0x0372 */ u8 on_ice_ground;
    /* 0x0373 */ u8 unk_373[1];
    /* 0x0374 */ u8 unk_374;
    /* 0x0375 */ u8 unk_375;
    /* 0x0376 */ u8 unk_376;
    /* 0x0377 */ u8 on_magnet_ground;
    /* 0x0378 */ u8 unk_378;
    /* 0x0379 */ u8 unk_379;
    /* 0x037A */ u8 unk_37A;
    /* 0x037B */ u8 ground_sound_class; /* What the steps sound like */
    /* 0x037C */ u8 unk_37C[4];
    /* 0x0380 */ vu0_v4 unk_380;
    /* 0x0390 */ vu0_v4 unk_390;
    /* 0x03A0 */ u8 unk_3A0[0x10];
    /* 0x03B0 */ vu0_v4 aim_dir;
    /* 0x03C0 */ vu0_v4 unk_3C0;
    /* 0x03D0 */ vu0_v4 flip_move_dir2;
    /* 0x03E0 */ s32 lockon_target; /* The moby locked on to, or 0 */
    /* 0x03E4 */ s16 lockon_strafing; /* 1 while L2/R2 held */
    /* 0x03E6 */ u8 lockon_strafe_back; /* Strafing backwards with the stick past 0.15 */
    /* 0x03E7 */ u8 lockon_strafe_dir; /* Stick sector vs the camera: left 0, right 1, forward 2, back 3 */
    /* 0x03E8 */ f32 lockon_strafe_heading; /* Yaw the strafe moves along (the move angle) */
    /* 0x03EC */ f32 lockon_strafe_turn_rate; /* hero_strafe_turn's own yaw rate */
    /* 0x03F0 */ u8 unk_3F0[0xc];
    /* 0x03FC */ s32 unk_3FC;
    /* 0x0400 */ u8 unk_400[0x1c];
    /* 0x041C */ f32 turn_error_41C;
    /* 0x0420 */ u8 unk_420[4];
    /* 0x0424 */ void *unk_424;
    /* 0x0428 */ u8 unk_428[0x8];
    /* 0x0430 */ u8 unk_430[0x20];
    /* 0x0450 */ struct Moby *item_moby;
    /* 0x0454 */ void *unk_454;
    /* 0x0458 */ u8 unk_458;
    /* 0x0459 */ u8 unk_459[7];
    /* 0x0460 */ s32 fire_button;
    /* 0x0464 */ s32 unk_464;
    /* 0x0468 */ u8 unk_468;
    /* 0x0469 */ u8 unk_469;
    /* 0x046A */ u8 thrown;
    /* 0x046B */ u8 unk_46B[1];
    /* 0x046C */ u8 unk_46C;
    /* 0x046D */ u8 unk_46D[7];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 item_in_hand; /* Item number */
    /* 0x047C */ u8 unk_47C[0x24];
    /* 0x04A0 */ s32 item_moby_4A0;
    /* 0x04A4 */ void *item_moby_4A4;
    /* 0x04A8 */ u8 unk_4A8[0x1c];
    /* 0x04C4 */ s32 unk_4C4;
    /* 0x04C8 */ s32 item_on_feet; /* 14: Gravity Boots */
    /* 0x04CC */ u8 unk_4CC[0x24];
    /* 0x04F0 */ void *unk_4F0;
    /* 0x04F4 */ u8 unk_4F4[0x50];
    /* 0x0544 */ s32 unk_544;
    /* 0x0548 */ u8 unk_548[0x20];
    /* 0x0568 */ s32 unk_568;
    /* 0x056C */ u8 unk_56C[0xa4];
    /* 0x0610 */ f32 anim_speed;
    /* 0x0614 */ f32 anim_key_rate; /* 1 / current keyframe's ticks (0.5); 1 / blend ticks during a blend */
    /* 0x0618 */ s32 anim_flags; /* Animation flags: & 2 on the frame the sequence wraps */
    /* 0x061C */ s32 anim_changing; /* The old animation still blends into the new one */
    /* 0x0620 */ s32 anim_blend_curve; /* Row of hero_anim_blend_curves */
    /* 0x0624 */ s32 anim_blend_step; /* Next entry of that row */
    /* 0x0628 */ f32 anim_frame;
    /* 0x062C */ f32 anim_step; /* Last tick's step */
    /* 0x0630 */ s32 anim_loop_frame; /* -1 when off */
    /* 0x0634 */ s32 queued_anim_frame;
    /* 0x0638 */ s32 queued_frame_request;
    /* 0x063C */ u8 unk_63C[0xf4];
    /* 0x0730 */ vu0_v4 unk_730;
    /* 0x0740 */ u8 unk_740[8];
    /* 0x0748 */ s32 fire_layers; /* Two arm layers of the arms-only firing animation */
    /* 0x074C */ u8 unk_74C[8];
    /* 0x0754 */ s32 fire_layers_fade; /* 0 while the firing layers are in, 1 or 2 as they fade out */
    /* 0x0758 */ u8 unk_758[0x8];
    /* 0x0760 */ u8 unk_760[0x60];
    /* 0x07C0 */ f32 lean;
    /* 0x07C4 */ f32 unk_7C4;
    /* 0x07C8 */ f32 unk_7C8;
    /* 0x07CC */ u8 unk_7CC[0x38];
    /* 0x0804 */ f32 unk_804;
    /* 0x0808 */ f32 unk_808;
    /* 0x080C */ u8 unk_80C[0x34];
    /* 0x0840 */ u8 unk_840[0x34];
    /* 0x0874 */ f32 unk_874;
    /* 0x0878 */ f32 unk_878;
    /* 0x087C */ u8 unk_87C[0x38];
    /* 0x08B4 */ f32 unk_8B4;
    /* 0x08B8 */ f32 unk_8B8;
    /* 0x08BC */ u8 unk_8BC[0x64];
    /* 0x0920 */ f32 twist;
    /* 0x0924 */ u8 unk_924[4];
    /* 0x0928 */ f32 yaw;
    /* 0x092C */ u8 unk_92C[0x38];
    /* 0x0964 */ f32 unk_964;
    /* 0x0968 */ f32 unk_968;
    /* 0x096C */ u8 unk_96C[0x64];
    /* 0x09D0 */ f32 unk_9D0;
    /* 0x09D4 */ f32 unk_9D4;
    /* 0x09D8 */ f32 unk_9D8;
    /* 0x09DC */ u8 unk_9DC[0x38];
    /* 0x0A14 */ f32 unk_A14;
    /* 0x0A18 */ f32 unk_A18;
    /* 0x0A1C */ u8 unk_A1C[0x24];
    /* 0x0A40 */ u8 unk_A40[0x40];
    /* 0x0A80 */ f32 unk_A80;
    /* 0x0A84 */ f32 unk_A84;
    /* 0x0A88 */ u8 unk_A88[0x44];
    /* 0x0ACC */ f32 unk_ACC;
    /* 0x0AD0 */ u8 unk_AD0[0x20];
    /* 0x0AF0 */ u8 unk_AF0[0x40];
    /* 0x0B30 */ f32 unk_B30;
    /* 0x0B34 */ f32 unk_B34;
    /* 0x0B38 */ u8 unk_B38[0x44];
    /* 0x0B7C */ f32 unk_B7C;
    /* 0x0B80 */ u8 unk_B80[0x60];
    /* 0x0BE0 */ f32 unk_BE0;
    /* 0x0BE4 */ u8 unk_BE4[0xac];
    /* 0x0C90 */ f32 unk_C90;
    /* 0x0C94 */ u8 unk_C94[0xac];
    /* 0x0D40 */ f32 unk_D40;
    /* 0x0D44 */ f32 unk_D44;
    /* 0x0D48 */ f32 unk_D48;
    /* 0x0D4C */ u8 unk_D4C[0x38];
    /* 0x0D84 */ f32 unk_D84;
    /* 0x0D88 */ f32 unk_D88;
    /* 0x0D8C */ u8 unk_D8C[0x64];
    /* 0x0DF0 */ f32 fall_tilt;
    /* 0x0DF4 */ f32 unk_DF4;
    /* 0x0DF8 */ f32 unk_DF8;
    /* 0x0DFC */ u8 unk_DFC[0x38];
    /* 0x0E34 */ f32 unk_E34;
    /* 0x0E38 */ f32 unk_E38;
    /* 0x0E3C */ u8 unk_E3C[0xd4];
    /* 0x0F10 */ u8 unk_F10[0x8c];
    /* 0x0F9C */ f32 unk_F9C;
    /* 0x0FA0 */ f32 unk_FA0;
    /* 0x0FA4 */ u8 unk_FA4[0xc];
    /* 0x0FB0 */ f32 target_speed;
    /* 0x0FB4 */ f32 ground_speed;
    /* 0x0FB8 */ u8 unk_FB8[8];
    /* 0x0FC0 */ vu0_v4 move_dir; /* Unit vector of the way he moves */
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ f32 yaw_rate; /* Yaw change per frame from the turn spring */
    /* 0x0FD8 */ f32 yaw_error;
    /* 0x0FDC */ u8 unk_FDC[0x4];
    /* 0x0FE0 */ u8 wrench_line_hand[0x10];
    /* 0x0FF0 */ f32 unk_FF0;
    /* 0x0FF4 */ f32 unk_FF4;
    /* 0x0FF8 */ u8 unk_FF8[0x8];
    /* 0x1000 */ u8 unk_1000[0x10];
    /* 0x1010 */ u8 unk_1010[0x30];
    /* 0x1040 */ vu0_v4 attack_dir; /* attack_target_yaw as a vector */
    /* 0x1050 */ vu0_v4 unk_1050;
    /* 0x1060 */ u8 unk_1060[4];
    /* 0x1064 */ s32 melee_target; /* Moby the wrench goes for */
    /* 0x1068 */ s32 heading_locked; /* He keeps attack_target_yaw during a hit */
    /* 0x106C */ f32 attack_target_yaw;
    /* 0x1070 */ f32 pushback_yaw; /* The way a hit throws him */
    /* 0x1074 */ f32 attack_speed_scale; /* Factor on the speed of an attack; 1.0 normally */
    /* 0x1078 */ s32 hand_gun_target;
    /* 0x107C */ s16 attack_record; /* Attack table row: 0-2 combo, 3 throw, 4 jump attack (grind: 0, 1) */
    /* 0x107E */ s16 wrench_hit_latch; /* Set by a clank or first hit; a new attack clears it */
    /* 0x1080 */ f32 unk_1080;
    /* 0x1084 */ f32 aim_yaw;
    /* 0x1088 */ f32 aim_pitch;
    /* 0x108C */ s32 wrench_throw_flip;
    /* 0x1090 */ u8 unk_1090[4];
    /* 0x1094 */ f32 idle_look_pitch; /* A float; where he looks while he stands still */
    /* 0x1098 */ f32 idle_look_yaw;
    /* 0x109C */ u8 unk_109C[4];
    /* 0x10A0 */ s32 idle_look_timer;
    /* 0x10A4 */ f32 idle_look_rate;
    /* 0x10A8 */ f32 idle_look_damping;
    /* 0x10AC */ u8 unk_10AC[0x54];
    /* 0x1100 */ vu0_v4 aim_matrix_x;
    /* 0x1110 */ vu0_v4 aim_matrix_y;
    /* 0x1120 */ vu0_v4 aim_matrix_z;
    /* 0x1130 */ u8 unk_1130[0x30];
    /* 0x1160 */ u8 unk_1160[0x10];
    /* 0x1170 */ vu0_v4 outside_push2;
    /* 0x1180 */ vu0_v4 look_eye; /* The eye point */
    /* 0x1190 */ vu0_v4 look_cam_fwd_copy; /* Camera's forward copied here by hero_camera_set(1) and (2) */
    /* 0x11A0 */ vu0_v4 look_cam_matrix; /* Matrix rows forward, left, up */
    /* 0x11B0 */ u8 unk_11B0[0x20];
    /* 0x11D0 */ vu0_v4 unk_11D0;
    /* 0x11E0 */ f32 look_cam_yaw; /* Yaw */
    /* 0x11E4 */ u8 unk_11E4[0x1c];
    /* 0x1200 */ f32 look_cam_pitch; /* Pitch, positive looks down; lock-strafe gun arm follows it */
    /* 0x1204 */ u8 unk_1204[0x28];
    /* 0x122C */ s32 look_cam_target; /* The free-look camera's target */
    /* 0x1230 */ u8 unk_1230[0x20];
    /* 0x1250 */ f32 look_cam_weight; /* Target weight, 1 for a ray hit, else */
    /* 0x1254 */ f32 look_cam_limit_down; /* Pitch limit down */
    /* 0x1258 */ f32 look_cam_limit_up; /* Pitch limit up */
    /* 0x125C */ struct Moby *look_cam_hero_moby; /* The hero's moby (hero struct + 0x161C), inside the free-look block */
    /* 0x1260 */ vu0_v4 look_cam_offset; /* Offset in the camera's axes, (-6, 0, 0) lock-strafe */
    /* 0x1270 */ vu0_v4 unk_1270;
    /* 0x1280 */ u16 look_cam_flags; /* Flags; bit 0 the look in third person (both sticks, d-pad) */
    /* 0x1282 */ u16 team2;
    /* 0x1284 */ void *unk_1284;
    /* 0x1288 */ s32 unk_1288;
    /* 0x128C */ void *unk_128C;
    /* 0x1290 */ vu0_v4 look_cam_facing; /* Facing */
    /* 0x12A0 */ u8 unk_12A0[0x10];
    /* 0x12B0 */ vu0_v4 look_cam_aim_pos; /* The point the free look aims at (30 u ray hit or end) */
    /* 0x12C0 */ f32 look_cam_range; /* Range, 30 */
    /* 0x12C4 */ f32 look_cam_offset_len; /* Lock-strafe camera's current distance behind the eye */
    /* 0x12C8 */ f32 look_cam_offset_len_spd; /* Its speed */
    /* 0x12CC */ s32 unk_12CC;
    /* 0x12D0 */ void *unk_12D0;
    /* 0x12D4 */ u8 unk_12D4[4];
    /* 0x12D8 */ s32 unk_12D8;
    /* 0x12DC */ u8 unk_12DC[0x28];
    /* 0x1304 */ f32 scale;
    /* 0x1308 */ s32 unk_1308;
    /* 0x130C */ s32 unk_130C;
    /* 0x1310 */ s32 look_cam_mode; /* 0 follow, 1 lock-strafe, 2 first person */
    /* 0x1314 */ u8 unk_1314[4];
    /* 0x1318 */ f32 unk_1318;
    /* 0x131C */ f32 pull_back;
    /* 0x1320 */ f32 unk_1320;
    /* 0x1324 */ f32 unk_1324;
    /* 0x1328 */ u8 unk_1328[4];
    /* 0x132C */ f32 look_eye_height; /* Eye height above the hero; 2.0 lock-strafe, 1.75 first person */
    /* 0x1330 */ u8 unk_1330[4];
    /* 0x1334 */ s32 unk_1334;
    /* 0x1338 */ u8 unk_1338[4];
    /* 0x133C */ u8 unk_133C[4];
    /* 0x1340 */ u8 unk_1340[0x30];
    /* 0x1370 */ vu0_v4 unk_1370;
    /* 0x1380 */ u8 unk_1380[0x30];
    /* 0x13B0 */ vu0_v4 unk_13B0;
    /* 0x13C0 */ vu0_v4 target_pose; /* Where he is moved to; w is the yaw to stand with */
    /* 0x13D0 */ s32 unk_13D0;
    /* 0x13D4 */ s32 unk_13D4;
    /* 0x13D8 */ s32 unk_13D8;
    /* 0x13DC */ void *unk_13DC;
    /* 0x13E0 */ f32 unk_13E0;
    /* 0x13E4 */ f32 unk_13E4;
    /* 0x13E8 */ u8 unk_13E8[4];
    /* 0x13EC */ f32 unk_13EC;
    /* 0x13F0 */ s32 unk_13F0;
    /* 0x13F4 */ s32 unk_13F4;
    /* 0x13F8 */ u8 unk_13F8[4];
    /* 0x13FC */ u8 unk_13FC[4];
    /* 0x1400 */ u8 unk_1400[4];
    /* 0x1404 */ u8 unk_1404[0xc];
    /* 0x1410 */ vu0_v4 run_dir;
    /* 0x1420 */ u8 unk_1420[0x4];
    /* 0x1424 */ f32 last_slope;
    /* 0x1428 */ f32 run_yaw;
    /* 0x142C */ u8 run_turning; /* Starts to run from standing and still turns */
    /* 0x142D */ u8 unk_142D[1];
    /* 0x142E */ u8 run_start_blending; /* The first steps still blend in */
    /* 0x142F */ u8 skid; /* Skid flag of the walk state */
    /* 0x1430 */ s32 release_flag; /* Walk's release flag: never set with a gun */
    /* 0x1434 */ u8 unk_1434[0xc];
    /* 0x1440 */ s32 velocity_keys_start_frame;
    /* 0x1444 */ s32 velocity_keys_end_frame;
    /* 0x1448 */ f32 keyed_move_target_frame;
    /* 0x144C */ f32 keyed_apex_anim_frame;
    /* 0x1450 */ s32 keyed_anim_target_frame;
    /* 0x1454 */ struct Moby *velocity_keys; /* Keys that drive the velocity during a set move */
    /* 0x1458 */ s32 velocity_key; /* Current key, -1 before the first */
    /* 0x145C */ u8 unk_145C[0x4];
    /* 0x1460 */ u8 key_velocity;
    /* 0x1461 */ u8 unk_1461[0x3];
    /* 0x1464 */ f32 speed_target2;
    /* 0x1468 */ f32 jump_apex_gravity; /* Gravity after the apex: jump_gravity * 1.17 for a standing jump */
    /* 0x146C */ u8 unk_146C[4];
    /* 0x1470 */ vu0_v4 takeoff_pos; /* Where the jump began */
    /* 0x1480 */ vu0_v4 flip_move_dir; /* move_dir at the start of the flip */
    /* 0x1490 */ vu0_v4 flip_facing_vec; /* flip_facing as a vector */
    /* 0x14A0 */ f32 smoothed_ground_z; /* Follows the ground height during a jump */
    /* 0x14A4 */ f32 jump_air_turn_cap; /* Turn-rate cap in the air */
    /* 0x14A8 */ f32 boost_jump_speed;
    /* 0x14AC */ u8 landed_frames; /* Counts up from 1 once a jump lands */
    /* 0x14AD */ u8 velocity_keys_active; /* velocity_keys drive him now */
    /* 0x14AE */ u8 past_jump_apex; /* Set once the vertical speed drops below 0.001 after push-off */
    /* 0x14AF */ u8 unk_14AF;
    /* 0x14B0 */ f32 jump_max_fall; /* Fall speed cap per frame (1.0000001, i.e. 50 units/s) */
    /* 0x14B4 */ f32 jump_air_max; /* Horizontal speed cap for air control */
    /* 0x14B8 */ f32 jump_height; /* Target jump height: starts at jump_min_height and grows while X is held */
    /* 0x14BC */ s16 jump_push_frames; /* Push-off frames before the jump impulse applies */
    /* 0x14BE */ s16 frames_to_land; /* hero_ticks_to_land's answer past the apex; camera copies it */
    /* 0x14C0 */ s32 jump_pending; /* Upward speed still to add */
    /* 0x14C4 */ s32 jump_given; /* Upward speed added so far */
    /* 0x14C8 */ f32 jump_capsule_bottom; /* capsule_bottom_target on the way up */
    /* 0x14CC */ s32 jump_forward_step;
    /* 0x14D0 */ f32 flip_drift_yaw; /* The flip's way: the move angle when it started */
    /* 0x14D4 */ f32 flip_yaw; /* Yaw the flip turns back to (10 frames back), spring 0.04/0.2 */
    /* 0x14D8 */ f32 jump_peak_frame; /* Animation frame to reach at the apex, set per jump state */
    /* 0x14DC */ f32 jump_land_frame; /* Landing frame */
    /* 0x14E0 */ f32 jump_land_key; /* Landing keyframe; the landing replays from it + 2 */
    /* 0x14E4 */ s32 flip_direction; /* hero_strafe_side at the start: left 0, right 1, forward 2, back 3 */
    /* 0x14E8 */ f32 flip_target_speed; /* Start ground speed if over 0.025 u a frame, else 0 */
    /* 0x14EC */ s32 flip_drift_speed; /* The flip's own speed along flip_move_angle */
    /* 0x14F0 */ vu0_v4 wall_normal;
    /* 0x1500 */ vu0_v4 wall_jump_normal; /* A wall jump's copy of the normal, compared with the next wall */
    /* 0x1510 */ f32 jump_air_accel; /* Acceleration of the ground speed towards the air cap during push-off */
    /* 0x1514 */ f32 jump_air_decel; /* Braking of the ground speed during push-off */
    /* 0x1518 */ f32 jump_min_height; /* Height of a tapped jump (1.42 for a standing jump) */
    /* 0x151C */ f32 jump_max_height; /* Height of a fully held jump (2.7 for a standing jump) */
    /* 0x1520 */ f32 fall_start_distance; /* A jump past its top becomes a fall when so far above the ground */
    /* 0x1524 */ f32 jump_anim_retime_scale; /* hero_anim_rate_to_frame's factor: 0.5 (keyframe = 2 frames) */
    /* 0x1528 */ s16 jump_up_frames; /* Frames X can extend the jump (14 for a standing jump on PAL) */
    /* 0x152A */ s16 jump_max_frames; /* A longer jump is ended */
    /* 0x152C */ s16 foot_smoke_timer;
    /* 0x152E */ s16 foot_spark_timer;
    /* 0x1530 */ f32 air_gravity; /* Gravity per frame: 0.01188 for a standing jump */
    /* 0x1534 */ s16 jump_blocked_ahead; /* A wall ahead stops the jump */
    /* 0x1536 */ s16 glide_min_frames; /* A jump becomes a glide only after this many frames */
    /* 0x1538 */ s16 strafe_flag_wade2;
    /* 0x153A */ s16 fall_delay_frames; /* A jump does not become a fall before this frame */
    /* 0x153C */ u8 jump_allows_items; /* Items can be used during this jump */
    /* 0x153D */ u8 is_strafe_flip; /* Moves as the strafe flip */
    /* 0x153E */ u8 can_chain_flip; /* Set entering standing, run, long, heli jumps */
    /* 0x153F */ u8 can_double_jump; /* The second jump is still free */
    /* 0x1540 */ vu0_v4 ledge_hang; /* The hang point (hero_detect_ledge's result) */
    /* 0x1550 */ vu0_v4 ledge_lip; /* The lip point */
    /* 0x1560 */ u8 unk_1560[4];
    /* 0x1564 */ f32 ledge_wall_yaw; /* The wall's yaw */
    /* 0x1568 */ s32 ledge_found; /* Found flag */
    /* 0x156C */ f32 ledge_pull_gravity;
    /* 0x1570 */ f32 ledge_smoothed_z; /* smoothed_ground_z when he took the ledge */
    /* 0x1574 */ u8 unk_1574[0xc];
    /* 0x1580 */ u8 unk_1580[0x10];
    /* 0x1590 */ u8 unk_1590[0x10];
    /* 0x15A0 */ vu0_v4 unk_15A0;
    /* 0x15B0 */ u8 unk_15B0[0x10];
    /* 0x15C0 */ f32 gravity_15C0;
    /* 0x15C4 */ f32 unk_15C4;
    /* 0x15C8 */ f32 unk_15C8;
    /* 0x15CC */ f32 unk_15CC;
    /* 0x15D0 */ f32 unk_15D0;
    /* 0x15D4 */ f32 unk_15D4;
    /* 0x15D8 */ u8 unk_15D8[8];
    /* 0x15E0 */ void *best_target;
    /* 0x15E4 */ void *swing_target_moby; /* What he swings from now */
    /* 0x15E8 */ f32 best_score;
    /* 0x15EC */ s16 swing_hooked; /* The hook holds */
    /* 0x15EE */ u8 swing_target_in_sight;
    /* 0x15EF */ u8 unk_15EF[1];
    /* 0x15F0 */ f32 swing_rest_length; /* swing_length goes to it */
    /* 0x15F4 */ f32 swing_length;
    /* 0x15F8 */ s32 swing_length_vel;
    /* 0x15FC */ f32 swing_yaw;
    /* 0x1600 */ f32 swing_gravity;
    /* 0x1604 */ s32 swing_push_speed;
    /* 0x1608 */ s32 swing_yaw_vel;
    /* 0x160C */ s16 swing_anim_dir;
    /* 0x160E */ s16 swing_entry_push;
    /* 0x1610 */ u8 unk_1610[4];
    /* 0x1614 */ f32 swing_rope_spring_k;
    /* 0x1618 */ f32 swing_rope_damping;
    /* 0x161C */ f32 damage;
    /* 0x1620 */ u8 unk_1620[0x10];
    /* 0x1630 */ u8 hero_trail[0x150]; /* Trail of copies behind him */
    /* 0x1780 */ u8 item_trail[0x150]; /* And behind the item */
    /* 0x18D0 */ s32 unk_18D0;
    /* 0x18D4 */ s32 unk_18D4;
    /* 0x18D8 */ s32 unk_18D8;
    /* 0x18DC */ u8 unk_18DC[0x14];
    /* 0x18F0 */ vu0_v4 unk_18F0;
    /* 0x1900 */ u8 unk_1900[0xe0];
    /* 0x19E0 */ s16 unk_19E0;
    /* 0x19E2 */ s16 unk_19E2;
    /* 0x19E4 */ u8 state; /* The protected copy of the state; read it with the Dec helpers */
    /* 0x19E5 */ u8 substate[1]; /* Protected */
    /* 0x19E6 */ u8 state_type[1]; /* Protected */
    /* 0x19E7 */ u8 prev_state[1]; /* Protected */
    /* 0x19E8 */ u8 prev_state_type[1]; /* Protected */
    /* 0x19E9 */ u8 prev_state_timer[1]; /* Protected */
    /* 0x19EA */ u8 prev_state2[1]; /* Protected */
    /* 0x19EB */ u8 prev_state_type2[1]; /* Protected */
    /* 0x19EC */ u8 unk_19EC[8];
    /* 0x19F4 */ u8 unk_19F4[8];
    /* 0x19FC */ u8 unk_19FC[8];
    /* 0x1A04 */ u8 unk_1A04[1];
    /* 0x1A05 */ u8 unk_1A05;
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 firing; /* Set by hero_fire_anim, cleared when the firing animation ends */
    /* 0x1A08 */ u8 wading; /* Set in water 0.25-0.85 u deep (not a puddle); walk runs as 117 */
    /* 0x1A09 */ u8 firing_held;
    /* 0x1A0A */ u8 can_look;
    /* 0x1A0B */ u8 no_firing; /* Guns refuse to fire while set; set for ledge states and others */
    /* 0x1A0C */ u8 tilt_disabled; /* He is not drawn */
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 no_hold; /* Set for states 23-27 (ledges): hold layers leave, none starts */
    /* 0x1A0F */ u8 anim_done; /* The state may end before its animation */
    /* 0x1A10 */ u8 fall_fade_pending; /* The screen is black and the level starts again, after any death */
    /* 0x1A11 */ u8 pickup_instant; /* Set: ammo pickups are taken at once */
    /* 0x1A12 */ u8 unk_1A12[1];
    /* 0x1A13 */ u8 unk_1A13;
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15;
    /* 0x1A16 */ u8 unk_1A16;
    /* 0x1A17 */ u8 unk_1A17[1];
    /* 0x1A18 */ u8 unk_1A18[1];
    /* 0x1A19 */ u8 unk_1A19[1];
    /* 0x1A1A */ u8 unk_1A1A[5];
    /* 0x1A1F */ u8 unk_1A1F[6];
    /* 0x1A25 */ u8 unk_1A25[1];
    /* 0x1A26 */ u8 unk_1A26[5];
    /* 0x1A2B */ u8 unk_1A2B[1];
    /* 0x1A2C */ u8 unk_1A2C[0x14];
    /* 0x1A40 */ u8 owned_items[1]; /* Protected bits, one for each item */
    /* 0x1A41 */ u8 unk_1A41;
    /* 0x1A42 */ u8 unk_1A42[0x36a];
    /* 0x1DAC */ s16 unk_1DAC;
    /* 0x1DAE */ u8 unk_1DAE[4];
    /* 0x1DB2 */ s16 shot_id;
    /* 0x1DB4 */ u8 unk_1DB4[0x58c];
    /* 0x2340 */ s32 unk_2340;
    /* 0x2344 */ s32 unk_2344;
    /* 0x2348 */ s32 pos_history_next;
    /* 0x234C */ s32 pos_history_count;
    /* 0x2350 */ s32 item_history_next;
    /* 0x2354 */ s32 unk_2354;
    /* 0x2358 */ u8 unk_2358[0x48];
    /* 0x23A0 */ vu0_v4 camera_pos;
    /* 0x23B0 */ vu0_v4 look_angles;
    /* 0x23C0 */ vu0_v4 forward_23C0;
    /* 0x23D0 */ u8 unk_23D0[0x34];
    /* 0x2404 */ s32 thrown_wrench_sound;
    /* 0x2408 */ u8 unk_2408[0x40];
    /* 0x2448 */ s32 unk_2448;
    /* 0x244C */ s32 unk_244C;
    /* 0x2450 */ s32 camera_request; /* As in struct Hero */
    /* 0x2454 */ void *best;
    /* 0x2458 */ s32 unk_2458;
    /* 0x245C */ void *attacker;
    /* 0x2460 */ void *unk_2460;
    /* 0x2464 */ u8 unk_2464;
    /* 0x2465 */ u8 unk_2465[3];
    /* 0x2468 */ f32 stick_mag; /* (max(|x|,|y|) + length) / 2 of the stick, clamped to 1 */
    /* 0x246C */ f32 stick_yaw;
    /* 0x2470 */ u8 unk_2470[6];
    /* 0x2476 */ u8 health[2]; /* Protected */
    /* 0x2478 */ f32 unk_2478;
    /* 0x247C */ f32 unk_247C;
    /* 0x2480 */ s16 unk_2480;
    /* 0x2482 */ u8 unk_2482[2];
    /* 0x2484 */ f32 deceleration;
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[2];
    /* 0x248C */ f32 unk_248C;
    /* 0x2490 */ s16 unk_2490;
    /* 0x2492 */ s16 unk_2492;
    /* 0x2494 */ u8 unk_2494;
    /* 0x2495 */ u8 unk_2495[3];
    /* 0x2498 */ f32 jump_height_override; /* Height of a jump from a pad */
    /* 0x249C */ f32 pull_length;
    /* 0x24A0 */ s16 unk_24A0;
    /* 0x24A2 */ s16 unk_24A2;
    /* 0x24A4 */ s16 unk_24A4;
    /* 0x24A6 */ s16 timer_24A6;
    /* 0x24A8 */ s16 timer_24A8;
    /* 0x24AA */ u8 unk_24AA;
    /* 0x24AB */ u8 unk_24AB[1];
    /* 0x24AC */ s32 unk_24AC;
    /* 0x24B0 */ s32 unk_24B0;
    /* 0x24B4 */ s32 unk_24B4;
    /* 0x24B8 */ u8 unk_24B8[0x11];
    /* 0x24C9 */ u8 local_player; /* Which player of this machine he is */
    /* 0x24CA */ u8 unk_24CA[2];
    /* 0x24CC */ s32 killer_uid; /* uid of the guber that killed him */
    /* 0x24D0 */ s32 unk_24D0;
    /* 0x24D4 */ s32 unk_24D4;
    /* 0x24D8 */ s8 unk_24D8;
    /* 0x24D9 */ u8 unk_24D9[3];
    /* 0x24DC */ s32 unk_24DC;
    /* 0x24E0 */ s32 unk_24E0;
    /* 0x24E4 */ s32 unk_24E4;
    /* 0x24E8 */ u8 unk_24E8[4];
    /* 0x24EC */ f32 unk_24EC;
    /* 0x24F0 */ f32 unk_24F0;
    /* 0x24F4 */ f32 unk_24F4;
    /* 0x24F8 */ u8 unk_24F8[1];
    /* 0x24F9 */ s8 unk_24F9;
    /* 0x24FA */ u8 unk_24FA;
    /* 0x24FB */ u8 unk_24FB[1];
    /* 0x24FC */ u8 unk_24FC;
    /* 0x24FD */ u8 unk_24FD;
    /* 0x24FE */ u8 unk_24FE;
    /* 0x24FF */ u8 unk_24FF;
    /* 0x2500 */ u8 unk_2500;
    /* 0x2501 */ u8 unk_2501;
    /* 0x2502 */ s8 team_2502;
    /* 0x2503 */ u8 unk_2503[1];
    /* 0x2504 */ s16 unk_2504;
    /* 0x2506 */ u8 unk_2506[5];
    /* 0x250B */ u8 unk_250B;
    /* 0x250C */ u8 unk_250C[4];
    /* 0x2510 */ s16 unk_2510;
    /* 0x2512 */ s16 unk_2512;
    /* 0x2514 */ s32 unk_2514;
    /* 0x2518 */ u8 unk_2518;
    /* 0x2519 */ u8 unk_2519;
    /* 0x251A */ u8 unk_251A[2];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ void *unk_2520;
    /* 0x2524 */ struct Moby *body_moby;
    /* 0x2528 */ void *vehicle; /* 0 on foot */
    /* 0x252C */ u8 unk_252C[4];
    /* 0x2530 */ void *own_camera;
    /* 0x2534 */ void *pad;
    /* 0x2538 */ u8 unk_2538[0xc];
    /* 0x2544 */ s32 player_index; /* local player, 0 to 3 */
    /* 0x2548 */ s32 team;
    /* 0x254C */ s32 vehicle_mode;
    /* 0x2550 */ u8 unk_2550[4];
    /* 0x2554 */ u8 scrambled[4];
    /* 0x2558 */ u8 *net_data; /* record of the network client */
    /* 0x255C */ u8 unk_255C[1];
    /* 0x255D */ u8 unk_255D;
    /* 0x255E */ u8 unk_255E;
    /* 0x255F */ u8 unk_255F;
    /* 0x2560 */ u8 unk_2560[0xc];
    /* 0x256C */ u8 unk_256C[0xc];
    /* 0x2578 */ void *unk_2578;
    /* 0x257C */ u8 unk_257C[0x1f71];
    /* 0x44ED */ u8 unk_44ED;
    /* 0x44EE */ u8 base_flag;
    /* 0x44EF */ u8 unk_44EF;
    /* 0x44F0 */ u8 unk_44F0[2];
    /* 0x44F2 */ s16 unk_44F2;
    /* 0x44F4 */ u8 unk_44F4[0x82c];
    /* 0x4D20 */ u8 unk_4D20;
    /* 0x4D21 */ u8 unk_4D21;
    /* 0x4D22 */ u8 unk_4D22;
    /* 0x4D23 */ u8 unk_4D23;
    /* 0x4D24 */ u8 recorded_state;
    /* 0x4D25 */ u8 unk_4D25[0xb];
    /* 0x4D30 */ vu0_v4 received_position; /* from the last network packet */
    /* 0x4D40 */ vu0_v4 unk_4D40;
    /* 0x4D50 */ vu0_v4 unk_4D50;
    /* 0x4D60 */ vu0_v4 received_rotation; /* from the last network packet */
    /* 0x4D70 */ vu0_v4 unk_4D70;
    /* 0x4D80 */ f32 unk_4D80;
    /* 0x4D84 */ s32 unk_4D84;
    /* 0x4D88 */ s32 unk_4D88;
    /* 0x4D8C */ s32 unk_4D8C;
    /* 0x4D90 */ vu0_v4 unk_4D90;
};

#endif
