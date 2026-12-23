#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L04_003E20D0 */
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 auto_turret_find_target(s32, u8 *, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void auto_turret_aim(void *, u8 *);
extern s32 anim_frame_reached(void *, f32);
extern void auto_turret_fire(void *, u8 *);
extern void auto_turret_joints_update(void *, u8 *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L04_001DF030, 4");
__asm__(".extern D_L04_001DF034, 4");
__asm__(".extern D_L04_001DF038, 4");
__asm__(".extern D_L04_001DF03C, 4");
__asm__(".extern D_L04_001DF044, 4");
__asm__(".extern D_L04_001DF048, 4");
__asm__(".extern D_L04_001DF05C, 4");
__asm__(".extern D_L04_001DF060, 4");
extern s32 auto_turret_idle_colour;
extern s32 auto_turret_active_colour;
extern s32 auto_turret_idle_time;
extern s32 auto_turret_spin_up_time;
extern s32 auto_turret_sweep_time_min;
extern s32 auto_turret_sweep_time_max;
extern f32 auto_turret_sweep_pitch_min;
extern f32 auto_turret_sweep_pitch_max;

typedef struct {
    u8 pad_0[0x60];
    s32 timer;              /* 0x60 */
    f32 aim_yaw;            /* 0x64 */
    f32 aim_pitch;          /* 0x68 */
} AutoTurretVars;

typedef struct {
    u8 pad_0[0x20];
    u8 state;               /* 0x20 */
    u8 pad_21[0x43 - 0x21];
    u8 cur_seq;             /* 0x43 */
    u8 pad_44[0x48 - 0x44];
    f32 anim_speed;         /* 0x48 */
    u8 pad_4C[0x60 - 0x4C];
    u8 anim_flags;          /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    AutoTurretVars *pvar;       /* 0x68 */
    u8 pad_6C[0x78 - 0x6C];
    s32 color;              /* 0x78 */
} AutoTurretMoby;

/* Update for a small automatic turret: it idles (state 2), spins up (3), sweeps to random yaws
   while searching (4) and, with a target (6), aims at it and fires when the animation reaches
   its middle. */
void auto_turret_update(AutoTurretMoby *moby) {
    AutoTurretVars *pvars = moby->pvar;
    f32 spin_fraction;

    switch (moby->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(moby))
            pvars->timer = auto_turret_idle_time;
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->timer = auto_turret_spin_up_time;
            moby_anim_blend(moby, 1, 0, 0);
            moby->anim_speed = 0.25f;
        }
        if (moby->cur_seq == 1 && (moby->anim_flags & 2))
            moby_anim_blend(moby, 2, 0, 0);
        if (timer_tick(&pvars->timer) && moby->cur_seq != 1) {
            moby->color = auto_turret_active_colour;
            pvars->aim_pitch = auto_turret_sweep_pitch_max * 0.017453292f;
            moby_set_state(moby, 4, -1);
        } else {
            spin_fraction = 1.0f - (f32)pvars->timer / (f32)auto_turret_spin_up_time;
            moby->color = colour_lerp(auto_turret_idle_colour, auto_turret_active_colour, spin_fraction);
            pvars->aim_pitch = spin_fraction * (auto_turret_sweep_pitch_max * 0.017453292f);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby_anim_blend(moby, 2, 0, 5);
            pvars->timer = auto_turret_sweep_time_min;
        }
        if (auto_turret_find_target((s32)moby, (u8 *)pvars, 0)) {
            moby_set_state(moby, 6, -1);
        } else if (timer_tick(&pvars->timer)) {
            pvars->aim_yaw = rand_angle();
            pvars->aim_pitch = rand_range(auto_turret_sweep_pitch_min * 0.017453292f, auto_turret_sweep_pitch_max * 0.017453292f);
            pvars->timer = rand_int(auto_turret_sweep_time_min, auto_turret_sweep_time_max);
        }
        break;
    case 5:
        break;
    case 6:
        if (moby_state_entered(moby))
            moby_anim_blend(moby, 3, 5, 5);
        if (!auto_turret_find_target((s32)moby, (u8 *)pvars, 1)) {
            moby_set_state(moby, 4, -1);
        } else {
            auto_turret_aim(moby, (u8 *)pvars);
            if (anim_frame_reached(moby, 0.5f))
                auto_turret_fire(moby, (u8 *)pvars);
        }
        break;
    }
    auto_turret_joints_update(moby, (u8 *)pvars);
}
/* localdecomp:end func_L04_003E20D0 */

/* localdecomp:start func_L04_003E2390 */
extern u8 *moby_spawn(s32, s32);
extern void fill_words(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L04_001DF040, 4");
__asm__(".extern D_L04_001DF030, 4");
__asm__(".extern D_L04_001DF064, 4");
extern f32 auto_turret_yaw_offset;
extern s32 auto_turret_idle_colour;
extern f32 auto_turret_default_shot_damage;
/* Spawns the automatic turret (class 0x1B29) at a position and rotation and stores its search
   and attack settings. Returns the moby, or 0 if none could be spawned. */
u8 *auto_turret_spawn(s32 owner, u128_t *pos, u128_t *rot, s32 search_arg, s32 attack_arg, f32 search_range, f32 attack_range, f32 shot_value) {
    u8 *moby;
    u8 *pvars;
    u8 *moby_rot;
    moby = moby_spawn(0x1B29, 0x200);
    if (moby != 0) {
        *(s32 *)(moby + 0xB8) = owner;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 2.0f;
        *(u16 *)(moby + 0x34) |= 0x20;
        pvars = *(u8 **)(moby + 0x68);
        *(u8 **)(pvars + 0xC) = pvars + 0x30;
        fill_words(pvars + 0x30, 0, 0x20);
        *(u128_t *)(moby + 0x10) = *pos;
        moby_rot = moby + 0xF0;
        *(u128_t *)moby_rot = *rot;
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), auto_turret_yaw_offset * 0.017453292f);
        mat3_from_euler_vu0(moby + 0xC0, moby_rot);
        *(s32 *)(moby + 0x78) = auto_turret_idle_colour;
        *(s32 *)(pvars + 0x50) = search_arg;
        *(f32 *)(pvars + 0x54) = search_range;
        *(s32 *)(pvars + 0x58) = attack_arg;
        *(f32 *)(pvars + 0x5C) = attack_range;
        *(f32 *)(pvars + 0x64) = *(f32 *)(moby + 0xF8);
        *(s32 *)(pvars + 0x68) = 0;
        if (shot_value != *(f32 *)(pvars + 0x68))
            *(f32 *)(pvars + 0x6C) = shot_value;
        else
            *(f32 *)(pvars + 0x6C) = auto_turret_default_shot_damage;
        fill_words(pvars + 0x70, 0, 0x80);
        fill_words(pvars + 0xF0, 0, 0x80);
        fill_words(pvars + 0x170, 0, 0x80);
        moby_set_state(moby, 1, -1);
    }
    return moby;
}
/* localdecomp:end func_L04_003E2390 */
