#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* declared by functions of L39_00561630.c, which this file was cut from */

/* localdecomp:start func_L39_005617D8 */
#include "vu0.h"


extern u8 mp_sound_state[];

extern struct CollResult coll_result;
extern MpHomingShotPlayerGlobals D_L39_0024CE00 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00242930, 16");
extern s32 zero_vector;

extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern struct DamageRecord *moby_damage_record(s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 angle_wrap_front(f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void sound_stop_mp(s32);
extern void moby_remove(void *);
extern void projectile_explode_mp(struct Moby *a0, u8 *a1);


/* Casts a collision line from one point to another with the given team's mobys taken into
   account, and returns the result of coll_line. */
static __inline__ s32 collide_005617D8(s32 team, void *from, void *to, s32 flags, void *ignore, void *out) {
    s32 r;
    player_moby_lists_coll_on(team);
    r = coll_line(from, to, flags, ignore, out);
    player_moby_lists_coll_off();
    return r;
}

/* Update function of a homing projectile. It steers toward its target within a turn limit,
   explodes on a hit or when its life timer ends, and leaves a flame trail. State 1 stops its
   sound and removes it after a few frames. */
void mp_homing_shot_update(MpHomingShotMoby *moby) {
    MpHomingShotVars *pvars = moby->pvars;
    f32 np[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 base[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 pt[4] __attribute__((aligned(16)));

    switch (moby->state) {
    case 0: {
        struct Moby *target;
        struct CollResult *g;
        f32 *pos;
        s32 collided;

        moby->counter++;
        if (sound_slot_is_playing_mp((s32)moby, pvars->unk_30) == 0) {
            pvars->unk_30 = moby_play_sound_mp(0, 4, moby);
        }
        target = pvars->target;
        if (target != 0) {
            struct DamageRecord *q = moby_damage_record((s32)target);
            if (target->state == 0xFE || (target->state == 0xFD || (q != 0 && q->health <= 0.0f))) {
                pvars->target = 0;
            } else if (moby->counter >= 5) {
                f32 a;
                f32 s;
                t[0] = target->bsphere.x * 0.0009765625f;
                t[1] = target->bsphere.y * 0.0009765625f;
                t[2] = target->bsphere.z * 0.0009765625f;
                t[3] = 0.0f;
                vec_sub_ba(d, t, moby->pos);
                vec_set_length(d, d, 1.0f);
                vec_set_length(dir, pvars, 1.0f);
                a = angle_wrap_front(fast_asin(vec3_dot(d, dir)) + 1.5707964f);
                s = 1.0f;
                if (pvars->unk_28 < a) {
                    s = pvars->unk_28 / a;
                }
                math_lerp_vec4(d, dir, d, s);
                {
                    f32 *r0 = moby->m[0];
                    f32 *r1 = moby->m[1];
                    f32 *r2 = moby->m[2];
                    vec_set_length(d, d, 1.0f);
                    *(vu0_q *)r0 = *(vu0_q *)d;
                    vec3_cross(r1, r0, r2);
                    vec3_cross(r2, r1, r0);
                }
                moby->m[0][3] = 0.0f;
                moby->m[1][3] = 0.0f;
                moby->m[2][3] = 0.0f;
                vec_set_length(pvars, d, vec_length(pvars));
            }
        }
        vec_add_ba(np, moby->pos, pvars);
        if (pvars->timer < 12) {
            pvars->timer++;
        }
        if (pvars->unk_2C > 0.0f) {
            damage_info_fill(dir, moby, 0x10001, 0.0f, &zero_vector);
        } else {
            damage_info_fill(dir, moby, 0x10001, (f32)pvars->damage, &zero_vector);
        }
        {
            s32 team = -1;
            void *n = pvars->unk_14;
            pos = moby->pos;
            if (D_L39_0024CE00.unk_1C != 0) team = ((MpHomingShotPlayerGlobalsUnk1C *)D_L39_0024CE00.unk_1C)->unk_2548;
            collided = collide_005617D8(team, pos, np, 0, n, dir);
        }
        if (collided != 0 && (g = &coll_result)->moby != moby->parent && (void *)g->moby != moby) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(moby, (&g->pos), 10, 1);
            moby_play_sound_mp(1, 0, moby);
        } else if (timer_tick_short(&pvars->timer2)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(moby, pos, 10, 1);
            moby_play_sound_mp(1, 0, moby);
        } else {
            s32 i;
            moby_point_position(moby, 1, base);
            vec_scale(step, pvars, 0.2f);
            for (i = 0; i < 5; i++) {
                f32 f = rand_range_mp(0.1f, 0.3f) * pvars->unk_20;
                s32 c = rand_below_mp(0xFF);
                vec_random_direction_length(pt, 0.0f, 0.1f);
                vec_add_ba(pt, pt, base);
                particle_spawn_flame(pt, &zero_vector, 12, pvars->color, c, 0x20, 0, f * 210000.0f, f * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(base, base, step);
            }
        }
        *(vu0_q *)moby->pos = *(vu0_q *)np;
        break;
    }
    case 1: {
        s32 h = pvars->unk_30;
        if (h != -1) {
            MpHomingShotSoundSlot *e = (MpHomingShotSoundSlot *)(mp_sound_state + (h << 7));
            if (e->unk_DC == moby && e->unk_D0 != 0) {
                sound_stop_mp(h);
            }
        }
        pvars->unk_30 = -1;
        if (--pvars->timer == -1) {
            moby_remove(moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_005617D8 */
