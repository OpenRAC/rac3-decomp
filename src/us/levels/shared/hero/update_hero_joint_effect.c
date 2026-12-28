#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern u8 *moby_spawn_us(s32, s32);
extern void hero_queue_glow_draw(void);

/* localdecomp:start func_L01_004DCFC8 */
extern u8 cheat_big_clank_us;


typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} HeroJoint5AttachmentEffectUnk24;


/*
 * Keeps a glow moby (class 0x4B4) on joint 7 of the hero's moby and eases its color toward a
 * pulse; while the timer runs, the color follows the kind (1-4) and a sound plays on alternate
 * frames early on.
 */
void update_hero_joint_effect_us(void) {
    extern u8 *moby_spawn_us(s32, s32);
    extern void moby_update_bounds_us(void *);
    extern void moby_point_position_us(u8 *, s32, void *);
    extern void moby_joint_matrix_us(u8 *, s32, void *);
    extern void copy_matrix_rows3_us(void *, void *);
    extern void hero_queue_glow_draw(void);
    extern f32 approach_float_us(f32 *, f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern s32 timer_tick_short_us(void *);
    extern void moby_play_sound_us(s32, s32, u8 *);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    struct { vu0_q joint; vu0_q matrix[4]; } work;
    s32 color0, color1, color;
    f32 scale;
    if ((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect == 0) {
        (*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect = moby_spawn_us(0x4B4, 0x80);
        if ((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect) {
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->color = 0x801432D7;
            hero_us.unk_28AC = 0x301432D7;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_10 = *(vu0_q *)&hero_us.pos;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_F0 = *(vu0_q *)&hero_us.rot;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_32 = 64;
            (*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect[0x31] = 1;
            (*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect[0x30] = 0;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_34 = 0;
            ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_2C *= 1.7f;
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_34 |= 0x10;
            moby_update_bounds_us((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect);
        }
    }
    if ((((u8 *)hero_us.body_moby)[0x34] ^ 1) & 1) {
        moby_point_position_us((u8 *)hero_us.body_moby, 7, &work.joint);
        (*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).joint = work.joint;
        hero_queue_glow_draw();
        if ((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect) {
            vu0_q *mat = work.matrix;
            moby_joint_matrix_us((u8 *)hero_us.body_moby, 7, mat);
            ((HeroGlowEffectStateEffectView *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_10 = work.matrix[3];
            copy_matrix_rows3_us((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect + 0xC0, mat);
            moby_update_bounds_us((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect);
            scale = 1.7f;
            if (cheat_big_clank_us) scale = 3.1f;
            if (hero_us.unk_28A8) scale *= 1.4f;
            approach_float_us((f32 *)((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect + 0x2C), ((HeroJoint5AttachmentEffectUnk24 *)((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->unk_24)->unk_24 * scale, 0.02f);
        }
    }
    hero_us.throw_glow_phase = angle_add_us(hero_us.throw_glow_phase, DEG_TO_RAD(170.0f) * NTSC_FRAME_TIME);
    color0 = 0x281414C8;
    color1 = 0x1E00004B;
    if (!timer_tick_short_us(&hero_us.unk_28A8)) {
        hero_us.throw_glow_phase = angle_add_us(hero_us.throw_glow_phase, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        switch ((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).type) {
            case 1: color0 = 0x2814C814; color1 = 0x1E004B00; break;
            case 2: color0 = 0x2814C8C8; color1 = 0x1E004B4B; break;
            case 3: color0 = 0x323232FA; color1 = 0x1E000078; break;
            case 4: color0 = 0x28F01414; color1 = 0x1E4B0000; break;
        }
        if (hero_us.unk_28A8 >= 50 && (hero_us.unk_28A8 & 1)) {
            moby_play_sound_us((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).type + 16, 0, (u8 *)hero_us.body_moby);
        }
    }
    color = colour_lerp_us(color0, color1, fast_sin_us(hero_us.throw_glow_phase) * 0.5f + 0.5f);
    if ((*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect) {
        ((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->color = colour_lerp_us(((struct HeroJoint5AttachmentEffect *)(*(HeroGlowEffectState *)&(*(struct Hero *)&hero_us)).effect)->color, color, 0.1f);
    }
    hero_us.unk_28AC = colour_lerp_us(hero_us.unk_28AC, color, 0.1f);
}
/* localdecomp:end func_L01_004DCFC8 */
