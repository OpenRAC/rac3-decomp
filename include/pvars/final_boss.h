#ifndef PVARS_FINAL_BOSS_H
#define PVARS_FINAL_BOSS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the final boss code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "pvars/soldier_bot.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by boss_beam_end_sparks and boss_beam_update. */
struct BossBeamVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 damage;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[6];
    /* 0x2C */ f32 width;
    /* 0x30 */ f32 length;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 sound_slot;
};

/* Used by boss_beam_spawn. */
struct BossBeamL20Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 start_copy[0x10];
    /* 0x20 */ s32 damage_flags;
    /* 0x24 */ u8 damage;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[6];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by boss_explosion_burst and boss_explosion_damage. */
struct BossExplosionBurstVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 scale;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ s32 color_40;
    /* 0x44 */ s32 color_44;
    /* 0x48 */ s32 color_48;
    /* 0x4C */ s32 color_4C;
    /* 0x50 */ s32 color_50;
    /* 0x54 */ s32 color_54;
    /* 0x58 */ u8 unk_58[0xc];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 damage;
};

/* Used by boss_explosion_draw. */
struct BossExplosionL20Vars {
    /* 0x00 */ f32 inner;
    /* 0x04 */ f32 outer;
    /* 0x08 */ f32 brightness;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s16 frame;
    /* 0x12 */ s16 duration;
    /* 0x14 */ s16 alpha;
    /* 0x16 */ u8 unk_16[2];
    /* 0x18 */ s16 ring;
    /* 0x1A */ s16 flash;
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ s16 glow;
};

/* Used by boss_explosion_update. */
struct BossExplosionVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 timer;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ u8 unk_14[2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x14];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 platform;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[0x1a];
    /* 0x58 */ s32 grow_max;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 color;
};

/* Used by contact_spark_emitter_update. */
struct ContactSparkEmitterVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 sound_slot;
    /* 0x10 */ f32 scroll_u;
    /* 0x14 */ f32 scroll_u_speed;
    /* 0x18 */ f32 scroll_v;
    /* 0x1C */ f32 scroll_v_speed;
    /* 0x20 */ s32 flag;
};

/* Used by drop_missile_spawn. */
struct DropMissileVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 damage;
    /* 0x08 */ f32 length;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 config[1];
};

/* Used by enemy_pair_anim_blend, enemy_pair_frame_end and 4 more. */
struct EnemyPairVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xf0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xc];
    /* 0x250 */ u8 layer[0x80];
    /* 0x2D0 */ s32 zone_2D0;
    /* 0x2D4 */ f32 scale_2D4;
    /* 0x2D8 */ s32 zone_2D8;
    /* 0x2DC */ f32 scale_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ u8 unk_2E4[2];
    /* 0x2E6 */ s16 timer_2E6;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ struct Moby *part;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 joint;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[4];
    /* 0x300 */ vu0_v4 point2;
    /* 0x310 */ u8 unk_310[4];
    /* 0x314 */ s32 zone_314;
};

/* Used by energy_ball_spawn and energy_ball_update. */
struct EnergyBallVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 gravity;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by energy_orb_glow_draw. */
struct EnergyOrbGlowVars {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ u8 unk_28[0x24];
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ u8 unk_50[0xd10];
    /* 0xD60 */ f32 scroll;
};

/* Used by energy_orb_ribbons_draw. */
struct EnergyOrbRibbonsVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 color;
};

/* Used by energy_orb_ribbons_reset. */
struct EnergyOrbRibbonsResetVars {
    /* 0x000 */ u8 unk_00[0x28];
    /* 0x028 */ s32 total;
    /* 0x02C */ u8 unk_2C[0x16];
    /* 0x042 */ s16 timer;
    /* 0x044 */ u8 unk_44[0x60c];
    /* 0x650 */ f32 ang_650;
    /* 0x654 */ f32 ang_654;
    /* 0x658 */ f32 ang_658;
    /* 0x65C */ u8 unk_65C[0x604];
    /* 0xC60 */ f32 ang_C60;
    /* 0xC64 */ f32 ang_C64;
    /* 0xC68 */ f32 ang_C68;
};

/* Used by energy_orb_ribbons_step. */
struct EnergyOrbRibbonsStepVars {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x16];
    /* 0x42 */ s16 frames_left;
    /* 0x44 */ s32 unk_44;
};

/* Used by eruption_patch_init, eruption_patch_update and sprite_burst_spawn_scattered. */
struct EruptionPatchVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x88];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 unk_9C[4];
    /* 0xA0 */ s32 unk_A0;
};

/* The final boss: Nefarious on foot, with two arm mobys (final_boss_update). */
struct FinalBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xB4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x14];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8A];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ u8 unk_2D8[0x8];
    /* 0x2E0 */ u8 unk_2E0[0x8];
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x4];
    /* 0x2F8 */ struct Moby *right_arm;
    /* 0x2FC */ struct Moby *left_arm;
    /* 0x300 */ struct Moby *unk_300;
    /* 0x304 */ struct Moby *unk_304;
    /* 0x308 */ struct Moby *unk_308;
    /* 0x30C */ u8 unk_30C[0x84];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ u8 unk_394[0x84];
    /* 0x418 */ f32 unk_418;
    /* 0x41C */ u8 unk_41C[0x7C];
    /* 0x498 */ f32 unk_498;
    /* 0x49C */ u8 unk_49C[0x74];
    /* 0x510 */ f32 unk_510;
    /* 0x514 */ f32 unk_514;
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ u8 unk_51C[0x74];
    /* 0x590 */ f32 unk_590;
    /* 0x594 */ u8 unk_594[0x1C];
    /* 0x5B0 */ vu0_v4 unk_5B0;
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ s32 unk_5C4;
    /* 0x5C8 */ s32 unk_5C8;
    /* 0x5CC */ s32 phase;                /* 1 to 4 */
    /* 0x5D0 */ vu0_v4 unk_5D0;
    /* 0x5E0 */ s32 unk_5E0;
    /* 0x5E4 */ s32 unk_5E4;
    /* 0x5E8 */ s32 unk_5E8;
    /* 0x5EC */ s32 unk_5EC;
    /* 0x5F0 */ f32 unk_5F0;
    /* 0x5F4 */ f32 unk_5F4;
    /* 0x5F8 */ u8 unk_5F8[0x18];
    /* 0x610 */ s32 unk_610;
    /* 0x614 */ s32 unk_614;
    /* 0x618 */ struct Moby *unk_618;
    /* 0x61C */ s32 unk_61C;
    /* 0x620 */ s32 phase2_health;
    /* 0x624 */ s32 phase3_health;
    /* 0x628 */ s32 phase4_health;
    /* 0x62C */ s32 unk_62C;
    /* 0x630 */ f32 unk_630;
    /* 0x634 */ s32 unk_634;
    /* 0x638 */ s32 unk_638;
    /* 0x63C */ s32 unk_63C;
    /* 0x640 */ s32 unk_640;
    /* 0x644 */ f32 *unk_644;
    /* 0x648 */ s32 unk_648;
    /* 0x64C */ u8 unk_64C[0x4];
    /* 0x650 */ s32 last_health;
    /* 0x654 */ s32 unk_654;
    /* 0x658 */ s32 unk_658;
    /* 0x65C */ s32 unk_65C;
    /* 0x660 */ s32 unk_660;
    /* 0x664 */ s32 unk_664;
    /* 0x668 */ u8 unk_668[0x8];
    /* 0x670 */ s32 unk_670;
    /* 0x674 */ s32 unk_674;
    /* 0x678 */ s32 unk_678;
    /* 0x67C */ struct Moby *unk_67C;
    /* 0x680 */ u8 unk_680[0x9C];
    /* 0x71C */ s32 unk_71C;
    /* 0x720 */ s32 unk_720;
    /* 0x724 */ u8 unk_724[0xDC];
};

/* The machine before him: a body, a turret and a cannon moby (final_l20_boss_update). */
struct FinalL20BossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xBC];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x14];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8A];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ struct Moby *cannon;
    /* 0x2E4 */ struct Moby *turret;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 unk_2F0[0x4];
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ vu0_v4 unk_300;
    /* 0x310 */ vu0_v4 unk_310;
    /* 0x320 */ u8 unk_320[0x44];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 unk_368[0x28];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ u8 unk_39C[0x64];
};

/* Used by final_boss_beam_draw. */
struct FinalBossBeamVars {
    /* 0x000 */ u8 unk_00[0x2dc];
    /* 0x2DC */ s32 moby_index;
    /* 0x2E0 */ void *moby;
    /* 0x2E4 */ u8 unk_2E4[0xc];
    /* 0x2F0 */ f32 scroll;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 width;
    /* 0x300 */ vu0_v4 unk_300;
    /* 0x310 */ vu0_v4 unk_310;
};

/* Used by final_boss_draw_charge_flare. */
struct FinalBossDrawChargeFlareVars {
    /* 0x000 */ u8 unk_00[0x2ec];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x2ec];
    /* 0x5E0 */ s32 unk_5E0;
};

/* Used by final_boss_draw_rings. */
struct FinalBossDrawRingsVars {
    /* 0x000 */ u8 unk_00[0x64c];
    /* 0x64C */ f32 unk_64C;
};

/* Used by final_boss_explosion_chunk_init. */
struct FinalBossExplosionChunkVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 length;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
};

/* Used by final_boss_explosion_chunk_update. */
struct FinalBossExplosionChunkL20Vars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
};

/* Used by final_boss_finish. */
struct FinalBossFinishVars {
    /* 0x000 */ u8 unk_00[0x2f8];
    /* 0x2F8 */ s32 moby;
    /* 0x2FC */ s32 moby2;
    /* 0x300 */ u8 unk_300[0x318];
    /* 0x618 */ struct Moby *unk_618;
    /* 0x61C */ u8 unk_61C[0x28];
    /* 0x644 */ s32 volume;
    /* 0x648 */ s32 unk_648;
    /* 0x64C */ u8 unk_64C[0x1c];
    /* 0x668 */ s32 track;
    /* 0x66C */ s32 argument;
    /* 0x670 */ u8 unk_670[0xc];
    /* 0x67C */ struct Moby *unk_67C;
};

/* Used by final_boss_glow_draw. */
struct FinalBossGlowVars {
    /* 0x000 */ u8 unk_00[0x2e0];
    /* 0x2E0 */ s32 moby;
};

/* Used by final_boss_orb_draw_beam. */
struct FinalBossOrbDrawBeamVars {
    /* 0x000 */ u8 unk_00[0xd40];
    /* 0xD40 */ f32 unk_D40;
    /* 0xD44 */ u8 unk_D44[4];
    /* 0xD48 */ f32 unk_D48;
    /* 0xD4C */ f32 f_d4_c;
    /* 0xD50 */ vu0_v4 unk_D50;
    /* 0xD60 */ vu0_v4 unk_D60;
};

/* Used by final_boss_orb_draw_glow. */
struct FinalBossOrbDrawGlowVars {
    /* 0x000 */ f32 spin;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ u8 unk_08[0x24];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0xd10];
    /* 0xD40 */ f32 unk_D40;
};

/* Used by final_boss_orb_update, twin_lightning_bolt_draw and 2 more. */
struct TwinLightningBoltVars {
    /* 0x000 */ f32 angle;
    /* 0x004 */ f32 angle2;
    /* 0x008 */ s32 lifetime;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ u8 unk_10[4];
    /* 0x014 */ s16 unk_14;
    /* 0x016 */ s16 unk_16;
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ s16 unk_1A;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s16 timer_20;
    /* 0x022 */ s16 timer_22;
    /* 0x024 */ s32 color;
    /* 0x028 */ u8 unk_28[4];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0x600];
    /* 0x630 */ f32 angles_630;
    /* 0x634 */ f32 angles_634;
    /* 0x638 */ f32 angles_638;
    /* 0x63C */ u8 unk_63C[0x604];
    /* 0xC40 */ f32 angles_C40;
    /* 0xC44 */ f32 angles_C44;
    /* 0xC48 */ f32 angles_C48;
    /* 0xC4C */ u8 unk_C4C[0xf8];
    /* 0xD44 */ f32 unk_D44;
    /* 0xD48 */ f32 unk_D48;
    /* 0xD4C */ f32 unk_D4C;
    /* 0xD50 */ vu0_v4 unk_D50;
    /* 0xD60 */ vu0_v4 start_pos;
    /* 0xD70 */ s32 sound_slot;
    /* 0xD74 */ struct Moby *unk_D74;
};

/* Used by final_boss_retracting_moby_update. */
struct FinalBossL20Vars {
    /* 0x00 */ s32 unk_00;
};

/* Used by green_orb_glow_draw. */
struct GreenOrbGlowVars {
    /* 0x000 */ f32 roll_a;
    /* 0x004 */ f32 roll_b;
    /* 0x008 */ u8 unk_08[0x24];
    /* 0x02C */ f32 beam_length;
    /* 0x030 */ u8 unk_30[0xd10];
    /* 0xD40 */ f32 beam_scroll;
};

/* Used by green_orb_lightning_build, green_orb_lightning_draw and 2 more. */
struct GreenOrbLightningVars {
    /* 0x000 */ f32 roll_a;
    /* 0x004 */ f32 roll_b;
    /* 0x008 */ s32 life;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ u8 unk_10[4];
    /* 0x014 */ s16 rebuild_time;
    /* 0x016 */ s16 repeat;
    /* 0x018 */ s16 unk_18;
    /* 0x01A */ s16 unk_1A;
    /* 0x01C */ s32 first_time;
    /* 0x020 */ s16 timer;
    /* 0x022 */ s16 count;
    /* 0x024 */ s32 color;
    /* 0x028 */ u8 unk_28[4];
    /* 0x02C */ f32 beam_length;
    /* 0x030 */ u8 unk_30[0x600];
    /* 0x630 */ f32 ang_630;
    /* 0x634 */ f32 unk_634;
    /* 0x638 */ f32 unk_638;
    /* 0x63C */ u8 unk_63C[0x604];
    /* 0xC40 */ f32 ang_C40;
    /* 0xC44 */ f32 unk_C44;
    /* 0xC48 */ f32 unk_C48;
};

/* Used by hero_slide_to_target_point and hero_slide_to_target_update. */
struct HeroSlideToTargetVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 moby_index;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 decel;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *volume;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
};

/* Used by homing_missile_spawn and homing_missile_update. */
struct HomingMissileL20Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 speed_mode;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 snd;
    /* 0x2C */ void *target;
    /* 0x30 */ vu0_v4 hist;
};

/* Used by lightning_emitter_update and lightning_l20_bolt_step. */
struct LightningEmitterVars {
    /* 0x000 */ u8 unk_00[6];
    /* 0x006 */ s16 unk_06;
    /* 0x008 */ s16 unk_08;
    /* 0x00A */ s16 unk_0A;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s16 timer_10;
    /* 0x012 */ s16 timer_12;
    /* 0x014 */ s32 color;
    /* 0x018 */ u8 unk_18[0x608];
    /* 0x620 */ s32 lifetime;
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ u8 unk_628[0x3c];
    /* 0x664 */ void *unk_664;
    /* 0x668 */ u8 unk_668[0x4];
    /* 0x66C */ s32 unk_66C;
};

/* Used by lightning_l20_bolt_draw. */
struct LightningBoltL20Vars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 color;
};

/* Used by moby_1d91_spawn. */
struct Moby1d91Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x80];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 radius;
    /* 0x9C */ f32 unk_9C;
};

/* Used by moby_fade_timer_update. */
struct MobyFadeTimerVars {
    /* 0x00 */ u8 timer;
};

/* Used by path_flyer_update. */
struct PathFlyerVars {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ u32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ vu0_v4 velocity;
    /* 0x120 */ u8 unk_120[0x120];
    /* 0x240 */ s32 map_path_index;
    /* 0x244 */ s32 counter;
};

/* Used by red_orb_glow_draw. */
struct RedOrbGlowVars {
    /* 0x000 */ f32 roll;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ u8 unk_08[0x24];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0xd10];
    /* 0xD40 */ f32 unk_D40;
};

/* Used by red_orb_lightning_build. */
struct RedOrbLightningBuildVars {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x16];
    /* 0x022 */ s16 count;
    /* 0x024 */ u8 unk_24[0x60c];
    /* 0x630 */ f32 unk_630;
    /* 0x634 */ f32 unk_634;
    /* 0x638 */ f32 unk_638;
    /* 0x63C */ u8 unk_63C[0x604];
    /* 0xC40 */ f32 unk_C40;
    /* 0xC44 */ f32 unk_C44;
    /* 0xC48 */ f32 unk_C48;
};

/* Used by red_orb_lightning_draw. */
struct RedOrbLightningVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 color;
};

/* Used by red_orb_lightning_update and red_orb_update. */
struct RedOrbVars {
    /* 0x00 */ f32 roll_a;
    /* 0x04 */ f32 roll_b;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s16 rebuild_time;
    /* 0x16 */ s16 repeat;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 first_time;
    /* 0x20 */ s16 timer;
    /* 0x22 */ s16 count;
    /* 0x24 */ s32 color;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 beam_length;
};

/* Used by shockwave_ring_draw and shockwave_ring_update. */
struct ShockwaveRingVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
};

/* Used by soldier_bot_l20_frame_end and soldier_bot_l20_thruster_particles. */
struct SoldierBotL20Vars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x1bc];
    /* 0x3EC */ struct Moby *unk_3EC;
};

#endif
