#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* declared by functions of L30_00344610.c, which this file was cut from */
extern s32 frame_counter;
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* localdecomp:start func_L30_003449B0 */
#include "vu0.h"


extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_sin(f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void platform_set_fraction(u8 *, f32);
extern s32 hero_is_on_moby(u8 *);
extern s32 vidcomic_rocket_platform_shake_period; __asm__(".extern D_L30_001DCEDC, 4");
extern f32 vidcomic_rocket_platform_shake_angle; __asm__(".extern D_L30_001DCED8, 4");

/* Update of a platform that shakes when stood on (state 8), accelerates to its end point (6),
   explodes and disappears (7), grows back at the start (10) and waits for the hero again (9). */
void vidcomic_rocket_platform_update(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    vu0_v4 travel;
    vu0_v4 remaining;
    f32 phase;
    struct MobyClass *p;
    vu0_q qa, qb, qc, qd;

    switch (moby->state) {
    case 6:
        if (moby_state_entered(moby)) {
            moby->rotation.y = 0.0f;
            pvars->unk_164 = 0.0f;
            pvars->progress = 0.0f;
            if (moby->oclass == 0x19B9) {
                moby_play_sound(2, 0, moby);
            }
            if (moby->oclass == 0x1745) {
                moby_play_sound(5, 0, moby);
            }
        }
        pvars->unk_164 += pvars->acceleration;
        if (pvars->max_speed < pvars->unk_164) {
            pvars->unk_164 = pvars->max_speed;
        }
        pvars->progress += pvars->unk_164;
        if (1.0f < pvars->progress) {
            pvars->progress = 1.0f;
        }
        vec_sub_ba(&travel, &pvars->end, &pvars->position2);
        vec_scale(&travel, &travel, pvars->progress);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&pvars->position2));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(travel));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&pvars->position) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)&pvars->end));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&pvars->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(remaining) : "j"(qc));
        if (vec3_dot(&travel, &remaining) < 0.0f || vec_length(&remaining) < 0.001f) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby->oclass == 0x1745) {
                moby_play_sound(2, 0, moby);
            }
            if (moby->oclass == 0x19B9) {
                moby_play_sound(3, 0, moby);
            }
            pvars->timer = pvars->total_18C;
            explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 10, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->total_17C;
            if (moby->oclass == 0x1745) {
                moby_play_sound(3, 0, moby);
            }
            if (moby->oclass == 0x19B9) {
                moby_play_sound(1, 0, moby);
            }
        }
        pvars->progress = 0.0f;
        platform_set_fraction(moby, pvars->progress);
        phase = (f32)frame_counter / (f32)vidcomic_rocket_platform_shake_period;
        phase -= cvtsw_asm(cvtws_asm(phase));
        moby->rotation.y = vidcomic_rocket_platform_shake_angle * fast_sin(phase * 6.2831855f);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 9:
        pvars->progress = 0.0f;
        platform_set_fraction(moby, pvars->progress);
        if (hero_is_on_moby(moby)) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            *(vu0_v4 *)&pvars->position = *(vu0_v4 *)&pvars->position2;
            pvars->timer = pvars->total_190;
            pvars->progress = 0.0f;
            if (moby->oclass == 0x1745) {
                moby_play_sound(1, 0, moby);
            }
            moby->mode_flags &= ~0x41;
            p = moby->pclass;
            moby->mode_flags |= p->mode_flags & 0x1000;
            moby->collision = p->collision;
        }
        if (pvars->progress < 0.25f) {
            moby->collision = 0;
        } else {
            moby->collision = moby->pclass->collision;
        }
        pvars->progress22 = pvars->progress2 = pvars->progress = progress_ease_in(pvars->timer, pvars->total_190, 0.0f);
        if (timer_tick(&pvars->timer)) {
            pvars->progress22 = pvars->progress2 = 1.0f;
            moby_set_state(moby, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L30_003449B0 */
