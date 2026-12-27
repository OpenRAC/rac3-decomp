#ifndef PVARS_SHARED_UI_H
#define PVARS_SHARED_UI_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared ui code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by agent_bullet_draw and agent_bullet_tracer. */
struct AgentBulletVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 spin;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 flown;
};

/* Used by code_entry_screen_update and func_L03_003A1EE8. */
struct CodeEntryScreenVars {
    /* 0x00 */ s32 element_id_0;
    /* 0x04 */ s32 element_id_4;
    /* 0x08 */ s32 letter_index;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 letters;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by enemy_bullet_spawn and enemy_bullet_update. */
struct EnemyBulletVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 phase;
    /* 0x14 */ s32 ticks;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *owner;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 damage;
    /* 0x28 */ s32 flags;
};

/* Used by func_L01_00317C48. */
struct ClassL01_00317c48Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 unk_08;
};

/* Used by func_L01_0031AC38. */
struct ClassL01_0031ac38Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *unk_10;
};

/* Used by func_L01_0031B090. */
struct ClassL01_0031b090Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *unk_10;
};

/* Used by guise_talk_gui_draw. */
struct GuiseTalkGuiVars {
    /* 0x000 */ u8 unk_00[0x498];
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ s32 unk_49C;
};

/* Used by guise_talk_read_button. */
struct GuiseTalkReadButtonVars {
    /* 0x000 */ u8 unk_00[0x480];
    /* 0x480 */ s32 unk_480;
};

/* Used by health_level_up. */
struct HealthLevelUpVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ struct Moby *child;
    /* 0x0C */ struct Moby *child2;
    /* 0x10 */ s32 light;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 minor;
};

/* Used by hit_counter_draw and hit_counter_update. */
struct HitCounterVars {
    /* 0x00 */ s32 target_a;
    /* 0x04 */ s32 target_b;
    /* 0x08 */ s32 watch_a;
    /* 0x0C */ s32 watch_b;
    /* 0x10 */ s32 hits_left;
    /* 0x14 */ s32 start_hidden;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ struct Moby *breaker;
    /* 0x20 */ u8 phase[4];
    /* 0x24 */ f32 timer;
};

/* Used by holo_fold_draw_v1 and holo_fold_draw_v3. */
struct HoloFoldVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 frame;
    /* 0x18 */ u8 unk_18[0x1c];
    /* 0x34 */ f32 quad_spin_34;
    /* 0x38 */ f32 quad_spin_38;
    /* 0x3C */ f32 quad_spin_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 strip_spin_44;
    /* 0x48 */ f32 strip_spin_48;
    /* 0x4C */ f32 strip_spin_4C;
};

/* Used by holo_wall_draw_v1. */
struct HoloWallDrawV1Vars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ f32 quad_spin_34;
    /* 0x38 */ f32 quad_spin_38;
    /* 0x3C */ f32 quad_spin_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 strip_spin_44;
    /* 0x48 */ f32 strip_spin_48;
    /* 0x4C */ f32 strip_spin_4C;
};

/* Used by level_up_effect_draw. */
struct LevelUpEffectVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
};

/* Used by level_up_effect_update and level_up_sparks_update. */
struct LevelUpVars {
    /* 0x00 */ s32 timer2;
    /* 0x04 */ s32 timer;
    /* 0x08 */ struct Moby *unk_08;
    /* 0x0C */ struct Moby *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 length;
    /* 0x18 */ s32 unk_18;
};

/* Used by level_up_effect_update. */
struct LevelUpEffect2Vars {
    /* 0x00 */ s32 unk_00;
};

/* Used by level_up_effect_update. */
struct LevelUpEffect3Vars {
    /* 0x00 */ s32 pvar;
};

/* Used by level_up_shell_inner_draw. */
struct LevelUpShellInnerVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by level_up_shell_outer_draw. */
struct LevelUpShellOuterVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by rift_fire_sparkles and rift_inducer_update. */
struct RiftInducerVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 from;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 aim;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

/* Used by ring_blocker_move and ring_blocker_update. */
struct RingBlockerVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 progress;
    /* 0x28 */ s32 ring;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 joint;
    /* 0x34 */ u8 unk_34[0x14];
    /* 0x48 */ f32 sink;
};

/* Used by ring_cover_sync_segments and ring_cover_update. */
struct RingCoverVars {
    /* 0x00 */ void *segment;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by ring_game_add_hit and ring_game_update_hit_text. */
struct RingGame3Vars {
    /* 0x00 */ u8 unk_00[0x1a];
    /* 0x1A */ u8 hits_1A;
    /* 0x1B */ u8 unk_1B[0x11];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x20];
    /* 0x50 */ s32 hits_50;
};

/* Used by ring_game_draw_fail_tint, ring_game_draw_hits_gauge and 4 more. */
struct RingGameVars {
    /* 0x00 */ s32 ring;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 phase;
    /* 0x14 */ u8 unk_14[0x18];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ void *moby;
    /* 0x34 */ u8 unk_34[0x1c];
    /* 0x50 */ s32 hits;
    /* 0x54 */ s32 unk_54;
};

/* Used by ring_game_freeze_projectiles and ring_game_resume. */
struct RingGame4Vars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
};

/* Used by ring_game_handle_input, ring_grabber_spawn and 2 more. */
struct RingVars {
    /* 0x00 */ s32 owner;
    /* 0x04 */ s32 joint;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
};

/* Used by ring_game_init_beam_params and ring_game_signal_won. */
struct RingGame2Vars {
    /* 0x000 */ u8 unk_00[0x7f0];
    /* 0x7F0 */ s32 unk_7F0;
    /* 0x7F4 */ f32 unk_7F4;
    /* 0x7F8 */ f32 unk_7F8;
    /* 0x7FC */ f32 unk_7FC;
    /* 0x800 */ f32 unk_800;
    /* 0x804 */ f32 unk_804;
    /* 0x808 */ f32 unk_808;
    /* 0x80C */ f32 unk_80C;
    /* 0x810 */ f32 unk_810;
    /* 0x814 */ f32 unk_814;
    /* 0x818 */ f32 unk_818;
    /* 0x81C */ f32 unk_81C;
    /* 0x820 */ f32 unk_820;
    /* 0x824 */ s32 unk_824;
    /* 0x828 */ s32 unk_828;
};

/* Used by ring_game_spawn_ring. */
struct RingGameSpawnRingVars {
    /* 0x00 */ f32 rotation_x;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by ring_game_spawn_wave and ring_projectile_spawn. */
struct RingProjectileVars {
    /* 0x000 */ void *moby;
    /* 0x004 */ u8 unk_04[0x28];
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x804];
    /* 0x834 */ s32 unk_834;
    /* 0x838 */ s32 unk_838;
};

/* Used by ring_grabber_draw and ring_grabber_spawn. */
struct RingGrabber2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 owner;
    /* 0x34 */ s32 joint;
};

/* Used by ring_grabber_update and stop_3B92E8. */
struct RingGrabberVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ struct Moby *target;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ void *moby;
    /* 0x34 */ s32 joint;
    /* 0x38 */ s32 unk_38;
};

/* Used by ring_shot_spawn. */
struct RingShot2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 owner;
    /* 0x2C */ s32 joint;
};

/* Used by ring_shot_update. */
struct RingShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ void *moby;
    /* 0x2C */ s32 joint;
};

/* Used by scenery_color_pulse_update. */
struct SceneryColorPulseVars {
    /* 0x00 */ s32 group_0;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 angle2;
    /* 0x0C */ f32 phase;
    /* 0x10 */ s32 color;
    /* 0x14 */ s32 selected_14;
    /* 0x18 */ s32 selected_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 group_21;
    /* 0x22 */ u8 class_slot;
    /* 0x23 */ u8 opacity;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 anim_time;
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ u8 unk_4C[0x18];
    /* 0x64 */ void *update;
    /* 0x68 */ void *pvar;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 direction;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
};

/* Used by shield_copy_settings. */
struct ShieldCopySettingsVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 scale_x;
    /* 0x44 */ f32 scale_y;
    /* 0x48 */ f32 scale_z;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ s32 ring_count;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

/* Used by shield_list_coll_off and shield_list_coll_on. */
struct ShieldListCollVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[3];
    /* 0x64 */ struct Moby *unk_64;
};

/* Used by straight_shot_trail_callback, straight_shot_trail_draw and straight_shot_update. */
struct StraightShotVars {
    /* 0x00 */ vu0_v4 pvar;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 damage;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 unk_44;
};

/* Used by tweak_menu_draw and tweak_menu_update. */
struct TweakMenuVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer;
};

#endif
