#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"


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


/* Update for a small automatic turret: it idles (state 2), spins up (3), sweeps to random yaws
   while searching (4) and, with a target (6), aims at it and fires when the animation reaches
   its middle. */
void auto_turret_update(struct Moby *moby) {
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
            moby->glow_color = auto_turret_active_colour;
            pvars->aim_pitch = auto_turret_sweep_pitch_max * 0.017453292f;
            moby_set_state(moby, 4, -1);
        } else {
            spin_fraction = 1.0f - (f32)pvars->timer / (f32)auto_turret_spin_up_time;
            moby->glow_color = colour_lerp(auto_turret_idle_colour, auto_turret_active_colour, spin_fraction);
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
extern struct Moby *moby_spawn(s32, s32);
extern void fill_words(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
__asm__(".extern D_L04_001DF040, 4");
__asm__(".extern D_L04_001DF030, 4");
__asm__(".extern D_L04_001DF064, 4");
extern f32 auto_turret_yaw_offset;
extern f32 auto_turret_default_shot_damage;
/* Spawns the automatic turret (class 0x1B29) at a position and rotation and stores its search
   and attack settings. Returns the moby, or 0 if none could be spawned. */
struct Moby *auto_turret_spawn(s32 owner, vu0_q *pos, vu0_q *rot, s32 search_arg, s32 attack_arg, f32 search_range, f32 attack_range, f32 shot_value) {
    struct Moby *moby;
    struct AutoTurretVars *pvars;
    u8 *moby_rot;
    moby = moby_spawn(0x1B29, 0x200);
    if (moby != 0) {
        *(s32 *)&moby->parent = owner;
        moby->scale = moby->pclass->scale * 2.0f;
        moby->mode_flags |= 0x20;
        pvars = moby->pvar;
        pvars->unk_0C = pvars->unk_30;
        fill_words(pvars->unk_30, 0, 0x20);
        *(vu0_q *)&moby->position = *pos;
        moby_rot = &moby->rotation;
        *(vu0_q *)moby_rot = *rot;
        moby->rotation.z = angle_add(moby->rotation.z, auto_turret_yaw_offset * DEG_TO_RAD(1.0f));
        mat3_from_euler_vu0(moby->matrix, moby_rot);
        moby->glow_color = auto_turret_idle_colour;
        pvars->search_arg = search_arg;
        pvars->search_range = search_range;
        pvars->attack_arg = attack_arg;
        pvars->attack_range = attack_range;
        pvars->rotation_z = moby->rotation.z;
        pvars->unk_68 = 0;
        if (shot_value != *(f32 *)&pvars->unk_68)
            pvars->shot_value = shot_value;
        else
            pvars->shot_value = auto_turret_default_shot_damage;
        fill_words((u8 *)pvars + 0x70, 0, 0x80);
        fill_words((u8 *)pvars + 0xF0, 0, 0x80);
        fill_words((u8 *)pvars + 0x170, 0, 0x80);
        moby_set_state(moby, 1, -1);
    }
    return moby;
}
/* localdecomp:end func_L04_003E2390 */
