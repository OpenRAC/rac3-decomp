#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003E0198 */
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 auto_turret_find_target(s32, u8 *, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void auto_turret_aim(void *, u8 *);
extern s32 anim_frame_reached_us(void *, f32);
extern void auto_turret_fire(void *, u8 *);
extern void auto_turret_joints_update_us(void *, u8 *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L04_001DF070, 4");
__asm__(".extern D_L04_001DF074, 4");
__asm__(".extern D_L04_001DF078, 4");
__asm__(".extern D_L04_001DF07C, 4");
__asm__(".extern D_L04_001DF084, 4");
__asm__(".extern D_L04_001DF088, 4");
__asm__(".extern D_L04_001DF09C, 4");
__asm__(".extern D_L04_001DF0A0, 4");
extern s32 auto_turret_idle_colour_us;
extern s32 auto_turret_active_colour_us;
extern s32 auto_turret_idle_time_us;
extern s32 auto_turret_spin_up_time_us;
extern s32 auto_turret_sweep_time_min_us;
extern s32 auto_turret_sweep_time_max_us;
extern f32 auto_turret_sweep_pitch_min_us;
extern f32 auto_turret_sweep_pitch_max_us;

typedef struct {
    u8 pad_0[0x60];
    s32 timer;              /* 0x60 */
    f32 angle;                /* 0x64 */
    f32 aim_pitch;              /* 0x68 */
} AutoTurretVars;


/* Update for a small automatic turret: it idles (state 2), spins up (3), sweeps to random yaws
   while searching (4) and, with a target (6), aims at it and fires when the animation reaches its
   middle. */
void auto_turret_update_us(struct Moby *a0) {
    AutoTurretVars *p = a0->pvar;
    f32 t;

    switch (a0->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(a0))
            p->timer = auto_turret_idle_time_us;
        if (timer_tick_us(&p->timer)) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            p->timer = auto_turret_spin_up_time_us;
            moby_anim_blend_us(a0, 1, 0, 0);
            a0->anim_speed = 0.25f;
        }
        if (a0->cur_seq == 1 && (a0->anim_flags & 2))
            moby_anim_blend_us(a0, 2, 0, 0);
        if (timer_tick_us(&p->timer) && a0->cur_seq != 1) {
            a0->glow_color = auto_turret_active_colour_us;
            p->aim_pitch = auto_turret_sweep_pitch_max_us * DEG_TO_RAD(1.0f);
            moby_set_state(a0, 4, -1);
        } else {
            t = 1.0f - (f32)p->timer / (f32)auto_turret_spin_up_time_us;
            a0->glow_color = colour_lerp_us(auto_turret_idle_colour_us, auto_turret_active_colour_us, t);
            p->aim_pitch = t * (auto_turret_sweep_pitch_max_us * DEG_TO_RAD(1.0f));
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            moby_anim_blend_us(a0, 2, 0, 6);
            p->timer = auto_turret_sweep_time_min_us;
        }
        if (auto_turret_find_target((s32)a0, (u8 *)p, 0)) {
            moby_set_state(a0, 6, -1);
        } else if (timer_tick_us(&p->timer)) {
            p->angle = rand_angle_us();
            p->aim_pitch = rand_range_us(auto_turret_sweep_pitch_min_us * DEG_TO_RAD(1.0f), auto_turret_sweep_pitch_max_us * DEG_TO_RAD(1.0f));
            p->timer = rand_int_us(auto_turret_sweep_time_min_us, auto_turret_sweep_time_max_us);
        }
        break;
    case 5:
        break;
    case 6:
        if (moby_state_entered(a0))
            moby_anim_blend_us(a0, 3, 5, 6);
        if (!auto_turret_find_target((s32)a0, (u8 *)p, 1)) {
            moby_set_state(a0, 4, -1);
        } else {
            auto_turret_aim(a0, (u8 *)p);
            if (anim_frame_reached_us(a0, 0.5f))
                auto_turret_fire(a0, (u8 *)p);
        }
        break;
    }
    auto_turret_joints_update_us(a0, (u8 *)p);
}
/* localdecomp:end func_L04_003E0198 */
