#ifndef STRUCTS_CAMERA_H
#define STRUCTS_CAMERA_H

/*
 * The cameras. struct GameCamera (0x460 bytes, one per player; on NTSC-U Veldin at 0x1E2AC0)
 * is the camera itself; struct CameraUpdate (0xB0 bytes, 48 per player; 0x1E3050) is a camera
 * mode's slot; struct CameraFollow (0x1E5590) the follow camera's point and springs; struct
 * CameraVolumeSlot (0x40 bytes, 32 per player; 0x1E5D10) a camera volume's settings. Level
 * cameras are mobys whose pvars start with struct CameraPvars (0x20 bytes); classes 0x11, 0x13
 * and 0x17 add the fields in CameraPvars11, 13 and 17, and the camera volume moby (class 2329)
 * has CameraVolumePvars. On R&C3 PAL the camera's position copy was measured at 0x1E2A40
 * +0x190, where NTSC-U has it at GameCamera +0x190: check the base on PAL before using it.
 *
 * From open-rac-engine (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md) at c9306a5:
 * docs/research/camera.md and re/SCUS-97353/symbols.toml. Read in UYA NTSC-U's code and data,
 * some of it checked in the running game; R&C3 and UYA are one game, so the layouts hold for
 * PAL, but level data sits at other addresses in each release and level. Only the fields it
 * names: gaps are pad_*, and a field whose size it doesn't state, or that lies inside another,
 * is a comment at its offset. A field named like a names.h macro ends in _.
 */

#include "common.h"
#include "vu0.h"
#include "structs/vector.h"

struct GameCamera {
    /* 0x000 */ Vec4f position; /* Camera position */
    /* 0x010 */ Vec4f angles; /* Rotation as angles: roll, pitch, yaw */
    /* 0x018: yaw (inside the field above): [0x1E2AD8] Yaw; the hero's strafe turn follows it */
    /* 0x020 */ s32 shake[3][4]; /* Shake: 3 channels 0x10 apart, each amplitude, current and frames left */
    /* 0x050 */ void *update_cur; /* Current update-camera object (0x1E2B10 points at 0x1E31B0 on Veldin) */
    /* 0x054 */ void *update_prev; /* Previous update-camera object */
    /* 0x058 */ u8 unk_58[0x8];
    /* 0x060 */ u8 unk_60[0x20];
    /* 0x080 */ vu0_q unk_80;
    /* 0x090 */ u8 unk_90[0x20];
    /* 0x0B0 */ vu0_q unk_B0;
    /* 0x0C0 */ u8 unk_C0[0x80];
    /* 0x140 */ f32 unk_140_x;
    /* 0x144 */ f32 unk_140_y;
    /* 0x148 */ f32 unk_140_z;
    /* 0x14C */ u8 unk_14C[0x4];
    /* 0x150 */ u8 hero_data[0x40]; /* Start of the camera's copy of the hero */
    /* 0x190 */ Vec4f hero_pos; /* Copy of the hero's position; tested against camera cuboids */
    /* 0x198: hero_height (inside the field above): Hero's height read by the follow code (lies inside the +0x190 vector) */
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ f32 target_yaw; /* Hero's yaw read by the follow code */
    /* 0x1AC */ u8 unk_1AC[0x8];
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ u8 unk_1B8[0x8];
    /* 0x1C0 */ Vec4f hero_carry; /* Hero data +0x70: the move that carried him this frame */
    /* 0x1D0 */ u8 unk_1D0[0x30];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 unk_204[0x48];
    /* 0x24C */ s32 req_class; /* Requested camera class, copied each frame from hero 0x1A73EC (size assumed) */
    /* 0x250 */ s32 hero_state_; /* Hero state copy (old layouts' +0x2D0) (size assumed) */
    /* 0x254 */ s32 hero_state_type_; /* Hero state type copy (size assumed) */
    /* 0x258 */ u8 unk_258[0x8];
    /* 0x260 */ s32 hero_motion; /* Read as the hero being almost still when at most 1/60 (size assumed) */
    /* 0x264 */ f32 hero_above_ground; /* Height above the ground (from hero 0x1A4F1C) */
    /* 0x268 */ u8 unk_268[0x4];
    /* 0x26C */ s32 hero_good_ground; /* On good ground; enables the look-up (size assumed) */
    /* 0x270 */ s32 hero_air_frames_; /* Frames off any ground (from hero 0x1A4F4C) (size assumed) */
    /* 0x274 */ u8 unk_274[0x4];
    /* 0x278 */ s16 hero_frames_to_land; /* Frames to land (from hero 0x1A505E) (size assumed) */
    /* 0x27A */ u8 hero_past_apex; /* Past the apex (old layouts' +0x2FA; from hero 0x1A504E) */
    /* 0x27B */ u8 hero_critter; /* Critter mode (old layouts' +0x2FB; from hero 0x1A71C4) */
    /* 0x27C */ u8 unk_27C[0xC];
    /* 0x288 */ s32 swing_target; /* Swing target; with the hero state 43 and a target set the swing distances apply (size assumed) */
    /* 0x28C */ u8 unk_28C[0x4];
    /* 0x290 */ f32 swing_radius; /* Ideal swing radius */
    /* 0x294 */ u8 unk_294[0xC];
    /* 0x2A0 */ s16 blend_state; /* Blend state: 0 none, 1 started by a switch, 2 restarted, 3 running */
    /* 0x2A2 */ u8 blend_kind_cur; /* Running blend kind */
    /* 0x2A3 */ u8 blend_kind; /* Blend kind: 0 the lerp, 2 the orbit (record type 5) */
    /* 0x2A4 */ u8 unk_2A4[0xC];
    /* 0x2B0 */ f32 blend_rot_t; /* Rotation blend progress */
    /* 0x2B4 */ f32 blend_rot_rate; /* Rotation blend rate */
    /* 0x2B8 */ f32 next_rot_rate; /* Next blend's rotation rate, staged (0.075 look, 0.018 back) */
    /* 0x2BC */ f32 next_rot_t; /* Next blend's rotation start t, staged (0.25 leaving the look) */
    /* 0x2C0 */ f32 blend_pos_t; /* Position blend progress */
    /* 0x2C4 */ f32 blend_pos_rate; /* Position blend rate */
    /* 0x2C8 */ f32 next_pos_rate; /* Next blend's position rate, staged */
    /* 0x2CC */ f32 next_pos_t; /* Next blend's position start t. Not the old layouts' camera +0x2CC */
    /* 0x2D0 */ u8 blend_old_rot[0x10]; /* Old rotation the blend starts from */
    /* 0x2E0 */ Vec4f blend_old_pos; /* Old position the blend starts from; moves with the hero's platform */
    /* 0x2F0 */ u8 unk_2F0[0x64];
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 unk_358[0x28];
    /* 0x380 */ Vec4f forward; /* Forward row; gun code calls it the camera's aim and scope line */
    /* 0x390 */ Vec4f left; /* Left row */
    /* 0x3A0 */ Vec4f up; /* Up row */
    /* 0x3B0 */ f32 view_matrix;
    /* 0x3B4 */ u8 unk_3B4[0x4];
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ u8 unk_3BC[0x54];
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ s32 fov_block; /* Field-of-view block; on PAL two of its fields hold 1.11 and the next 0.005 (size assumed) */
    /* 0x424 */ f32 fov; /* Current field of view (1.11 default) */
    /* 0x428 */ f32 live_fov; /* The view angle this frame, on its way to fov */
    /* 0x42C */ f32 fov_spring_a; /* Spring values that go to camera_angle_spring */
    /* 0x430 */ f32 fov_spring_b;
    /* 0x434 */ f32 fov_spring_c;
    /* 0x438 */ u8 fov_change_type; /* 0 jump, 1 linear, 2 cosine ease, 3 spring */
    /* 0x439 */ u8 fov_changing; /* 1 while the view angle moves */
    /* 0x43A */ s16 fov_timer; /* Frames left */
    /* 0x43C */ f32 fov_timer_scale; /* Share of the way per frame */
    /* 0x440 */ f32 fov_start; /* View angle when the change began */
    /* 0x444 */ u8 unk_444[0xC];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 frame_count;
    /* 0x458 */ s32 reset_timer; /* Reset timer whose forced cut clears the blend state (size assumed) */
    /* 0x45C */ u8 unk_45C[0x4];
};
/* size 0x460 */

struct CameraUpdate {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ Vec4f position; /* Camera position (camera 0's follow camera: 0x1E31B0 +0x30) */
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *follow_block; /* The follow block */
    /* 0x74 */ s32 activation; /* Activation type (from pvar +0x1F) (size assumed) */
    /* 0x78 */ s32 blend_rate; /* Blend rate (type 1) or frames (type 5); -1 from the loader (size assumed) */
    /* 0x7C */ u8 priority; /* Priority */
    /* 0x7D */ u8 asked_for; /* Set while something asked for this camera (activation 1, 2) */
    /* 0x7E */ u8 ending; /* Nonzero while the camera ends; the path camera sets 4 (a cut back) */
    /* 0x7F */ u8 unk_7F[0x5];
    /* 0x84 */ s16 record_index; /* Record index in the level's camera list (size assumed) */
    /* 0x86 */ s16 class; /* Camera class (size assumed) */
    /* 0x88 */ u8 unk_88[0x4];
    /* 0x8C */ s16 mode_row; /* Row in the camera mode table (size assumed) */
    /* 0x8E */ s16 active; /* Active (size assumed) */
    /* 0x90 */ u8 unk_90[0x4];
    /* 0x94 */ s32 player; /* Player. CONFLICT: camera0_update_object calls +0x94 the camera index (size assumed) */
    /* 0x98 */ f32 platform_z; /* Slow copy of the platform carry's z, moving at most 0.01/60 u a frame */
    /* 0x9C */ u8 unk_9C[0x14];
};
/* size 0xB0 */

struct CameraFollow {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ s32 flag10; /* Flag cleared by a volume's +0x18 and each frame by a class 0x17 camera (size assumed) */
    /* 0x014 */ u8 unk_14[0x10];
    /* 0x024 */ f32 view_look_h; /* l: chases the look height (+0x130) for the view's pitch, spring 0.004/0.2; ra... */
    /* 0x028 */ f32 view_h; /* h: chases the height (+0x1B0) for the view's pitch, spring 0.004/0.2; rate +0x30 */
    /* 0x02C */ f32 view_look_h_rate; /* Rate of l (+0x24) */
    /* 0x030 */ f32 view_h_rate; /* Rate of h (+0x28) */
    /* 0x034 */ f32 lookup; /* Look-up angle on good ground with the arm below level; angle spring, rate +0x38 */
    /* 0x038 */ f32 lookup_rate; /* Rate of the look-up */
    /* 0x03C */ f32 lookup_k1; /* Look-up spring constant (gain 0.005 or damping 0.2) */
    /* 0x040 */ f32 lookup_k2; /* The other look-up spring constant */
    /* 0x044 */ u8 unk_44[0x4];
    /* 0x048 */ f32 extra_yaw; /* Extra yaw added to the view; zero in every trace */
    /* 0x04C */ u8 unk_4C[0x14];
    /* 0x060 */ Vec4f follow_point; /* Follow point, horizontal part: the hero's horizontal position */
    /* 0x070 */ Vec4f follow_height; /* Follow point's height, a vector along up, set by the vertical mode */
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ Vec4f rise_target; /* The rise target of the timed vertical modes; the platform carry is added to it */
    /* 0x0A0 */ Vec4f aim; /* Aim: lerp(follow point, look point, n/90) + the look height */
    /* 0x0B0 */ Vec4f pivot; /* Pivot (clearance point) from two 20 u rays up and down */
    /* 0x0C0 */ Vec4f look_point; /* Look point: springs to the follow point (0.015/0.2 across, 0.0125/0.2 up) */
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ Vec4f third_point; /* A third point only the mode blend's timer touches */
    /* 0x120 */ u8 unk_120[0x10];
    /* 0x130 */ f32 look_height; /* Look height, springs to 1.5 (gain 0.005, damping 0.2) */
    /* 0x134 */ f32 look_height_target; /* This frame's look-height target (camera_set_look_height) */
    /* 0x138 */ f32 look_height_gain; /* Look-height spring gain */
    /* 0x13C */ u8 unk_13C[0x8];
    /* 0x144 */ u8 vmode; /* Vertical mode 0-11 of the follow point's height [type inferred] */
    /* 0x145 */ u8 vmode_old; /* Old mode, set by a blend [type inferred] */
    /* 0x146 */ s16 vmode_timer; /* Blend timer (changes only +0x110's spring) (size assumed) */
    /* 0x148 */ s32 vmode_rate; /* Blend rate (changes only +0x110's spring) (size assumed) */
    /* 0x14C */ u8 unk_14C[0xC];
    /* 0x158 */ u8 aim_blend_n; /* n: +1 a frame up to +0x16C while +0x159 is set, else -1 to 0; init clears it [type inferred] */
    /* 0x159 */ u8 aim_blend_on; /* Aim blend flag; strafing, lock-on, bosses, volumes set it; cleared at frame end */
    /* 0x15A */ u8 look_height_set; /* Flag: a look-height target is set this frame [type inferred] */
    /* 0x15B */ u8 unk_15B[0x1];
    /* 0x15C */ f32 look_h_gain; /* Horizontal look-point spring gain (class 0x11 eases it from pvar +0x38) */
    /* 0x160 */ f32 look_h_damping; /* Horizontal look-point spring damping, as the symbols have it */
    /* 0x164 */ f32 look_v_gain; /* Vertical look-point spring gain (default 0.0125) */
    /* 0x168 */ f32 look_v_damping; /* Vertical look-point spring damping (default 0.2) */
    /* 0x16C */ s32 aim_blend_max; /* The 90: aim blend frames, set each frame end from 0x1DF6B0 (size assumed) */
    /* 0x170 */ f32 look_gap; /* Last frame's distance between the look point's height and the follow point's */
    /* 0x174 */ s32 land_count; /* Counts down the 15 frames after landing (size assumed) */
    /* 0x178 */ u8 unk_178[0x8];
    /* 0x180 */ Vec4f arm_desired; /* Desired (dragged) arm from the pivot: lerp(arm, last camera - pivot, 0.85) */
    /* 0x190 */ Vec4f arm_actual; /* Actual arm; its yaw and elevation spring 0.015/0.2 to the desired arm */
    /* 0x1A0 */ u8 unk_1A0[0xC];
    /* 0x1AC */ f32 distance; /* Follow distance, springs to 4.64 (gain 0.003, damping 0.2) */
    /* 0x1B0 */ f32 height; /* Height, springs to 2.0 */
    /* 0x1B4 */ u8 unk_1B4[0x8];
    /* 0x1BC */ s16 distance_set; /* Flag: a distance target is set this frame (size assumed) */
    /* 0x1BE */ s16 height_set; /* Flag: a height target is set this frame (size assumed) */
    /* 0x1C0 */ f32 distance_target; /* This frame's follow-distance target (camera_set_distance) */
    /* 0x1C4 */ u8 unk_1C4[0x4];
    /* 0x1C8 */ f32 distance_gain; /* Distance spring gain; not reset at the end of the frame */
    /* 0x1CC */ f32 height_target; /* This frame's height target (camera_set_height) */
    /* 0x1D0 */ u8 unk_1D0[0x4];
    /* 0x1D4 */ f32 height_gain; /* Height spring gain; not reset at the end of the frame */
    /* 0x1D8 */ u8 unk_1D8[0x8];
    /* 0x1E0 */ s32 stick_spring; /* Spring between the virtual and the real stick (gain 2, damping 4) (size assumed) */
    /* 0x1E4 */ u8 unk_1E4[0xC];
    /* 0x1F0 */ s32 stick_lock_bits; /* Stick-lock bits (bit 0 x, bit 1 y) (size assumed) */
    /* 0x1F4 */ f32 lock_turn_speed; /* Lock-on turn speed (t/400) x pi/2 rad a frame. Doc says the camera's */
    /* 0x1F8 */ u8 unk_1F8[0x4];
    /* 0x1FC */ s32 virtual_stick; /* Virtual right stick set from the lock-on target; cleared at frame end (size assumed) */
    /* 0x200 */ u8 unk_200[0x4];
    /* 0x204 */ f32 tilt_target; /* Arm's tilt target while the right stick's y rests (volume slot +0x0C) */
    /* 0x208 */ u8 unk_208[0x38];
    /* 0x240 */ f32 pull_in; /* Pull-in: arm length = distance - pull-in */
    /* 0x244 */ s32 pull_in_timer; /* Pull-in timer: 2000 at rest, 2180 on a wall turn; eases (1 - cos(pi t/2000))/2 (size assumed) */
    /* 0x248 */ s16 end_contact; /* First contact of the camera-end sphere: ceiling, floor or wall (size assumed) */
    /* 0x24A */ s16 pull_in_fast; /* Set when the camera starts beyond the distance; the timer counts twice as fast (size assumed) */
    /* 0x24C */ s32 clearance_a; /* One of the clearance radius terms (r = 0.35 + growth x scale x (count-1)) (size assumed) */
    /* 0x250 */ s32 clearance_b; /* One of the clearance radius terms; reset each frame by 0x3E4008 (size assumed) */
    /* 0x254 */ s32 clearance_c; /* One of the clearance radius terms (listed first in the doc) (size assumed) */
    /* 0x258 */ s32 end_mask; /* Collision mask of the camera-end sphere (size assumed) */
    /* 0x25C */ s16 blocked_frames; /* Frames the pivot-to-camera line is blocked; at 30 the camera is re-made (size assumed) */
    /* 0x25E */ s16 no_sweep; /* Set in states 80, 125-127, 129: no arm sweep and no blocked count (size assumed) */
    /* 0x260 */ s32 claim; /* Claim by 0x17 and 0x11 cameras; the higher priority (pvar +0x1C) wins (size assumed) */
    /* 0x264 */ u8 unk_264[0x2];
    /* 0x266 */ s16 no_push_back; /* Turns off the run-at-camera push-back for this frame (size assumed) */
    /* 0x268 */ u8 unk_268[0x8];
    /* 0x270: zone_value (size not stated): A value class 0x11 subtypes 10 and 11 set */
};

struct CameraVolumeSlot {
    /* 0x000 */ f32 distance; /* Distance target, gain 0.001 */
    /* 0x004 */ f32 height; /* Height target, gain 0.001 */
    /* 0x008 */ f32 look_height; /* Look-height target, gain 0.005 */
    /* 0x00C */ f32 tilt; /* Arm's tilt target in radians while the stick's y rests (follow +0x204) */
    /* 0x010 */ f32 fov; /* FOV target (default 1.11), gain 0.005, damping 0.2 */
    /* 0x014 */ f32 drag; /* Replaces the arm drag's 0.85 (0x1D5FE8); -1 unset */
    /* 0x018 */ u8 look_blend; /* Look-point blend on, springs 0.03 / 0.01, push-back off, follow +0x10 cleared */
    /* 0x019 */ u8 look_blend2; /* Look-point blend on, springs 0.03 / 0.0075 (never set from data) */
    /* 0x01A */ s16 stick_lock; /* 1 ignores both right-stick axes, 2 the yaw, 3 the pitch (size assumed) */
    /* 0x01C */ u8 priority; /* Priority (default 5); the highest in-use slot wins, ties to the lowest slot */
    /* 0x01D */ u8 in_use; /* In use */
    /* 0x01E */ u8 steer; /* Steer the arm toward +0x20 at up to +0x34 deg a frame */
    /* 0x01F */ u8 steer_idle; /* Steer once the right stick rested +0x32 frames */
    /* 0x020 */ f32 direction[4]; /* Steer direction (horizontal) */
    /* 0x030 */ s16 rest_timer; /* Rest timer [type inferred] */
    /* 0x032 */ s16 rest_frames; /* Frames of rest before steering (default 120) [type inferred] */
    /* 0x034 */ s32 steer_deg; /* Steer speed in degrees a frame (default 6) (size assumed) */
    /* 0x038 */ s32 lifetime; /* Lifetime: positive counts down and frees the slot at 0; -1 forever (size assumed) */
    /* 0x03C */ s32 no_look; /* Keeps the mode 4 camera from taking over (never set from data) (size assumed) */
};
/* size 0x40 */

struct CameraPvars {
    /* 0x000 */ f32 lead; /* 8.0 on the 0x17 and 0x11 cameras, 0 elsewhere (0x11: steer cap, degrees a frame) */
    /* 0x004 */ void *update_object; /* Filled in at load: the camera's update object */
    /* 0x008 */ s32 sphere; /* Sphere index, -1 for none */
    /* 0x00C */ s32 cuboid; /* Cuboid index, -1 for none */
    /* 0x010 */ s32 cylinder; /* Cylinder index, -1 for none */
    /* 0x014 */ s32 path; /* Path index, -1 for none (0x11: a camera collider) */
    /* 0x018 */ f32 focus_height; /* 1.5 on every camera seen; not read */
    /* 0x01C */ u8 priority; /* Priority: 5 the follow camera, 4 the 0x17, 6 the rest */
    /* 0x01D */ u8 blend_in; /* How the switch to this camera blends (0 to 6) */
    /* 0x01E */ u8 blend_out; /* Not read */
    /* 0x01F */ u8 activation; /* When the camera may take over (activation type 0 to 7) */
};
/* size 0x20 */

struct CameraPvars11 {
    /* 0x000 */ f32 steer_deg; /* Steer cap toward the record's yaw, degrees a frame, ramped in over 200 frames */
    /* 0x004 */ u8 unk_04[0x4];
    /* 0x008 */ s32 sphere; /* Sphere tested */
    /* 0x00C */ s32 cuboid; /* First cuboid tested */
    /* 0x010 */ s32 cylinder; /* Cylinder tested */
    /* 0x014 */ s32 collider; /* Camera collider tested */
    /* 0x018 */ u8 unk_18[0x4];
    /* 0x01C */ u8 priority; /* Priority; the higher claims the follow camera */
    /* 0x01D */ u8 unk_1D[0x7];
    /* 0x024 */ f32 distance; /* Distance target (gain 0.003; 0.002 in subtypes 6, 8); 0 leaves it */
    /* 0x028 */ f32 height; /* Height target (gain 0.003) */
    /* 0x02C */ s16 subtype; /* Subtype (1, 7, 9, 10: stick push restarts; 2, 4: hold; 10, 11: follow bits) (size assumed) */
    /* 0x02E */ s16 frame_count; /* Its frame count for the steer ramp (size assumed) */
    /* 0x030 */ f32 look_height; /* Look height target (gain 0.005) */
    /* 0x034 */ u8 unk_34[0x4];
    /* 0x038 */ f32 look_gain_h; /* Look point's horizontal spring gain (to follow +0x15C over 120 frames) */
    /* 0x03C */ f32 look_gain_v; /* Look point's vertical spring gain (to follow +0x160) */
    /* 0x040 */ u8 unk_40[0xC];
    /* 0x04C */ s32 cuboid2; /* Second cuboid tested */
    /* 0x050 */ f32 tilt_deg; /* Tilt, degrees */
};

struct CameraPvars13 {
    struct CameraPvars common;     /* 0x000 */
    /* 0x020 */ s32 path; /* The path it moves along */
    /* 0x024 */ s32 look_path; /* Path it looks at, at the same fraction of its length; -1 none */
    /* 0x028 */ s32 look_moby; /* Moby link to look at instead (UID in the file, index once loaded) */
    /* 0x02C */ f32 look_offset[3]; /* Added to that moby's position */
    /* 0x038 */ u8 started; /* Set while running (script start, camera_flythrough_start) */
    /* 0x039 */ u8 finished; /* Finished; never starts again once set */
    /* 0x03A */ s16 frames; /* Flight length in frames when positive; speed = path length / it */
    /* 0x03C */ f32 speed; /* Speed along the path in u/s */
    /* 0x040 */ u8 end_test; /* Tested at the end of the flight; not read */
    /* 0x041 */ u8 free_hero; /* 0 holds the hero in state 116 for the flight */
    /* 0x042 */ s8 need_state; /* -1, or the hero state needed to start */
    /* 0x043 */ s8 need_state_type; /* -1, or the hero state type needed to start */
    /* 0x044 */ u8 inited; /* Set once initialised */
    /* 0x045 */ u8 unk_45[0x1];
    /* 0x046 */ s16 hold_a; /* Hold time at the end; not read in full */
    /* 0x048 */ s32 hold_b; /* Hold time at the end (word); not read in full */
    /* 0x04C */ s32 next_camera; /* Probably a camera to start at the end; -1 none */
    /* 0x050 */ u8 unk_50[0x4];
    /* 0x054 */ u8 no_fade_in; /* Set: no fade at the start */
    /* 0x055 */ u8 no_fade_out; /* Set: no fade at the end */
    /* 0x056 */ u8 unk_56[0x6];
    /* 0x05C */ s32 end_moby; /* Moby (index) whose class function is called at the end; -1 none */
    /* 0x060 */ f32 fovs[8]; /* Written at start: fields of view in degrees, from the path */
    /* 0x080 */ s32 fov_points[8]; /* Written at start: the path points those apply at */
    /* 0x0A0 */ s32 progress_flag; /* Progress flag (byte 0x1BBC40 + flag + level x 16, bit 0x80) that stops it */
    /* 0x0A4 */ u8 unk_A4[0xC];
};
/* size 0xB0 */

struct CameraPvars17 {
    struct CameraPvars common;     /* 0x000 */
    /* 0x020 */ s32 frames; /* Runtime: frames it has applied, up to 200 */
    /* 0x024 */ s16 keep_flag; /* 0 makes it clear follow block +0x10 each frame; 1 on Veldin and Florana */
    /* 0x026 */ s16 let_go; /* Runtime: set when it lets go; never applies again in that visit */
    /* 0x028 */ f32 tilt_deg; /* Tilt in degrees to hold, 0 none */
    /* 0x02C */ f32 pitch; /* View pitch (radians); with +0x30 both 0, the camera's rotation y and z */
    /* 0x030 */ f32 yaw; /* View yaw (radians) */
    /* 0x034 */ s32 stick_release; /* Nonzero: let go as soon as the right stick turns the camera */
    /* 0x038 */ f32 distance; /* Runtime: horizontal distance hero to camera position (6.339 respawn) */
    /* 0x03C */ f32 height; /* Runtime: camera position's height above the hero */
    /* 0x040 */ f32 look_height; /* Runtime: the look height that gives the pitch at +0x2C */
    /* 0x044 */ f32 hold_yaw; /* Runtime: a yaw to hold, 0 none */
    /* 0x048 */ s16 state_gate_in; /* Nonzero lets it apply only in a follow-camera state (critter byte 1 or 2) */
    /* 0x04A */ s16 state_gate_out; /* Nonzero lets it apply only out of that state; not read further */
    /* 0x04C */ u8 unk_4C[0x14];
};
/* size 0x60 */

struct CameraVolumePvars {
    /* 0x000 */ s32 cuboid; /* Cuboid the hero must be in */
    /* 0x004 */ f32 distance; /* Follow distance, -1 none (to slot +0x00) */
    /* 0x008 */ f32 height; /* Height, -1 none (slot +0x04) */
    /* 0x00C */ f32 look_height; /* Look height, -1 none (slot +0x08) */
    /* 0x010 */ f32 tilt; /* Tilt in radians, -1 none (slot +0x0C) */
    /* 0x014 */ f32 fov; /* Field of view in radians, -1 none (slot +0x10) */
    /* 0x018 */ f32 drag; /* Arm drag, -1 none (slot +0x14) */
    /* 0x01C */ u8 stiff_look; /* Stiff look, copied unless the halfword is -1 (slot +0x18) */
    /* 0x01D */ u8 unk_1D[0x1];
    /* 0x01E */ s16 stick_lock; /* Stick lock, -1 none (slot +0x1A) */
    /* 0x020 */ u8 priority; /* Priority, 0 keeps the slot's 5 (slot +0x1C) */
    /* 0x021 */ u8 in_use; /* Copied if nonzero (slot +0x1D, the in-use flag) */
    /* 0x022 */ u8 steer; /* Steer always (slot +0x1E) */
    /* 0x023 */ u8 steer_idle; /* Steer once the stick rests (slot +0x1F) */
    /* 0x024 */ s16 rest_timer; /* Rest timer, -1 none (slot +0x30) */
    /* 0x026 */ s16 rest_frames; /* Frames of rest before steering, -1 none (slot +0x32) */
    /* 0x028 */ s32 inside; /* Runtime: the hero is inside */
    /* 0x02C */ s32 slot; /* Runtime: the slot it holds */
    /* 0x030 */ f32 direction[4]; /* Steer direction unless the first is -1 (slot +0x20) */
    /* 0x040 */ s32 group; /* Moby group that must have a living member */
};

#endif /* STRUCTS_CAMERA_H */
