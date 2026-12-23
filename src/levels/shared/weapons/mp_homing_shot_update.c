#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_00561630.c, which this file was cut from */
typedef struct {
    u8 pad0[0x18];
    s32 x18;
    u8 pad1C[0x10];
    f32 x2C;
} MpShotExplosionVars;
typedef struct {
    u8 pad0[0x68];
    MpShotExplosionVars *p68;
} MpShotExplosionMoby;

/* localdecomp:start func_L39_005617D8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    u8 pad0C[0x14];
    u8 b20;
} MpHomingShotTarget;

typedef struct {
    f32 v[4];
    s16 h10;
    s16 h12;
    void *p14;
    s32 w18;
    s32 w1C;
    f32 f20;
    MpHomingShotTarget *p24;
    f32 f28;
    f32 f2C;
    s32 w30;
} MpHomingShotVars;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    MpHomingShotVars *v68;
    u8 pad6C[0x2A];
    u16 h96;
    s32 w98;
    u8 pad9C[0x1C];
    void *pB8;
    u8 padBC[4];
    f32 m[3][4];
} MpHomingShotMoby;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} MpHomingShotSoundSlot;

extern u8 mp_sound_state[];
typedef struct {
    u8 pad0[0x18];
    void *f18;
    u8 pad1C[4];
    f32 v20[4];
} MpHomingShotCollResult;

extern MpHomingShotCollResult coll_result;
typedef struct { u8 pad0[0x1C]; u8 *p1C; } MpHomingShotPlayerGlobals;
extern MpHomingShotPlayerGlobals D_L39_0024CE00 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00242930, 16");
extern s32 zero_vector;

extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern u8 *moby_damage_record(s32);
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
extern void projectile_explode_mp(MpShotExplosionMoby *a0, u8 *a1);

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
    MpHomingShotVars *pvars = moby->v68;
    f32 np[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 base[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 pt[4] __attribute__((aligned(16)));

    switch (moby->b20) {
    case 0: {
        MpHomingShotTarget *target;
        MpHomingShotCollResult *g;
        f32 *pos;
        s32 collided;

        moby->h96++;
        if (sound_slot_is_playing_mp((s32)moby, pvars->w30) == 0) {
            pvars->w30 = moby_play_sound_mp(0, 4, moby);
        }
        target = pvars->p24;
        if (target != 0) {
            f32 *q = (f32 *)moby_damage_record((s32)target);
            if (target->b20 == 0xFE || (target->b20 == 0xFD || (q != 0 && *q <= 0.0f))) {
                pvars->p24 = 0;
            } else if (moby->h96 >= 5) {
                f32 a;
                f32 s;
                t[0] = target->x * 0.0009765625f;
                t[1] = target->y * 0.0009765625f;
                t[2] = target->z * 0.0009765625f;
                t[3] = 0.0f;
                vec_sub_ba(d, t, moby->pos);
                vec_set_length(d, d, 1.0f);
                vec_set_length(dir, pvars, 1.0f);
                a = angle_wrap_front(fast_asin(vec3_dot(d, dir)) + 1.5707964f);
                s = 1.0f;
                if (pvars->f28 < a) {
                    s = pvars->f28 / a;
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
        if (pvars->h12 < 12) {
            pvars->h12++;
        }
        if (pvars->f2C > 0.0f) {
            damage_info_fill(dir, moby, 0x10001, 0.0f, &zero_vector);
        } else {
            damage_info_fill(dir, moby, 0x10001, (f32)pvars->w18, &zero_vector);
        }
        {
            s32 team = -1;
            void *n = pvars->p14;
            pos = moby->pos;
            if (D_L39_0024CE00.p1C != 0) team = *(s32 *)(D_L39_0024CE00.p1C + 0x2548);
            collided = collide_005617D8(team, pos, np, 0, n, dir);
        }
        if (collided != 0 && (g = &coll_result)->f18 != moby->pB8 && g->f18 != moby) {
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(moby, g->v20, 10, 1);
            moby_play_sound_mp(1, 0, moby);
        } else if (timer_tick_short(&pvars->h10)) {
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            moby_set_state(moby, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(moby, pos, 10, 1);
            moby_play_sound_mp(1, 0, moby);
        } else {
            s32 i;
            moby_point_position(moby, 1, base);
            vec_scale(step, pvars, 0.2f);
            for (i = 0; i < 5; i++) {
                f32 f = rand_range_mp(0.1f, 0.3f) * pvars->f20;
                s32 c = rand_below_mp(0xFF);
                vec_random_direction_length(pt, 0.0f, 0.1f);
                vec_add_ba(pt, pt, base);
                particle_spawn_flame(pt, &zero_vector, 12, pvars->w1C, c, 0x20, 0, f * 210000.0f, f * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(base, base, step);
            }
        }
        *(vu0_q *)moby->pos = *(vu0_q *)np;
        break;
    }
    case 1: {
        s32 h = pvars->w30;
        if (h != -1) {
            MpHomingShotSoundSlot *e = (MpHomingShotSoundSlot *)(mp_sound_state + (h << 7));
            if (e->pDC == moby && e->bD0 != 0) {
                sound_stop_mp(h);
            }
        }
        pvars->w30 = -1;
        if (--pvars->h12 == -1) {
            moby_remove(moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_005617D8 */
