#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/gameplay/shield_still_active_mp.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00565008 */
typedef union ShieldDecodeBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} ShieldDecodeBuf;
typedef struct ShieldVars {
    u8 pad0[0x40];
    u8 *unk_40;
} ShieldVars;
extern u8 hero_value_decode_table[];

/*
 * Returns 1 while the shield should stay up: points is positive, the player's two encoded state
 * bytes do not decode to 0x31 or 0x14, and the encoded value is positive. Returns 0 otherwise.
 */
s32 shield_still_active_mp(u8 *self, f32 points) {
    struct Moby *s = (struct Moby *)self;
    ShieldVars *o;
    u8 *q1;
    u8 *q2;
    u8 *q3;
    u32 r;
    f32 v;
    u8 t;
    s32 x;
    f32 zero;
    ShieldDecodeBuf buf;

    o = *(struct ShieldVars **)&s->pvar;
    if (points <= 0.0f) {
        goto fail;
    }
    q1 = o->unk_40 + 0x19E4;
    if (*q1 == 0) {
        r = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;
        n = *q1;
        k = ((u32)q1 - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q1;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        r = b;
    }
    if ((r ^ 0x31) == 0) {
        goto fail;
    }
    q2 = o->unk_40 + 0x19E6;
    if (*q2 == 0) {
        r = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;
        n = *q2;
        k = ((u32)q2 - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q2;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        r = b;
    }
    if ((r ^ 0x14) == 0) {
        goto fail;
    }
    zero = 0.0f;
    q3 = o->unk_40 + 0x2476;
    if (*q3 == 0) {
        v = zero;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;
        n = *q3;
        k = ((u32)q3 - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q3;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        v = buf.f[1];
    }
    x = v <= zero;
    t = x;
    if (t != 0) {
fail:
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_00565008 */

/* localdecomp:start func_L39_005651F0 */
#include "vu0.h"


extern f32 bolt_fx_far_distance_mp;
__asm__(".extern D_L39_0024B554, 4");
extern u8 zero_vector;
extern struct MpHero *mp_local_player;
extern struct CollResult coll_result;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_angle_mp(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern s32 moby_is_triggered(void *);
extern void bolt_impact_effect_mp(void *, s32, s32, f32);
extern void moby_set_triggered(void *, s32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void straight_shot_trail_callback(u8 *);
extern void draw_callback_add(void *, void *);
/* level 39 calls ``moby_empty_update_8``'s place, level 45 another empty function */
extern void moby_empty_update_8(void *);
extern void moby_remove(void *);

/* Update function of a bolt projectile. Its head advances along its direction and is
   collision-tested; after 15 frames it stops growing and the tail catches up. A hit spawns an
   impact effect and damage and removes it. */
void bolt_update_mp(struct Moby *moby) {
    struct BoltVars *pvars = moby->pvar;
    vu0_q seg[2];
    vu0_v4 dir;
    BoltDamageRecord hit;
    vu0_v4 back;
    f32 age;
    f32 s;
    f32 scale;
    s32 collided;
    s32 last;
    f32 step;
    s32 team;
    struct CollResult *g;
    vu0_v4 *pos;

    age = pvars->age + 1.0f;
    s = pvars->unk_3C;
    pvars->age = age;
    if (age > 32.0f) {
        s *= 1.0f - (age - 32.0f) / 6.0f;
    }
    scale = (s > 1.0f) ? s : 1.0f;
    if (age > 2.0f) {
        seg[0] = *(vu0_q *)&pvars->position;
    } else {
        seg[0] = *(vu0_q *)&pvars->position2;
    }
    seg[1] = *(vu0_q *)&pvars->position;
    ((f32 *)&seg[1])[3] = 0.5f;
    if (sphere_in_view_mp(&seg[1], 0, bolt_fx_far_distance_mp) != -1) {
        particle_spawn_ember(&pvars->position, &zero_vector, 3, 0x60, pvars->color, (s32)rand_angle_mp(),
                          moby->scale * 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    }
    if (pvars->age < 15.0f) {
        pvars->unk_34 += pvars->unk_4C * 0.020000001f;
        vec_set_length(&pvars->position, &pvars->unk_20, pvars->unk_34);
        vec_set_length(&dir, &pvars->unk_20, 0.080000006f);
        damage_info_fill(&hit, moby, 0x10001, scale, &dir);
        hit.oclass = moby->oclass;
        vec_add_ba(&pvars->position, &((ShieldStillActiveBoltVars *)pvars)->unk_00, &pvars->position);
        vec_set_length(&hit.unk_30, &pvars->unk_20, -(pvars->unk_4C * 0.020000001f));
        vec_add_ab(&hit.unk_30, &hit.unk_30, &pvars->position);
        team = -1;
        if (mp_local_player != 0) {
            team = mp_local_player->team;
        }
        player_moby_lists_coll_on(team);
        collided = coll_line(&pvars->position, seg, 0x10, moby, &hit);
        player_moby_lists_coll_off();
        if (collided != 0 && (g = &coll_result)->moby != moby->parent) {
            last = g->moby == 0;
            pos = &g->pos;
            pvars->position = *pos;
            if (moby_is_triggered(moby) == 0) {
                bolt_impact_effect_mp(pos, 0x14, pvars->unk_48, moby->scale);
                moby_set_triggered(moby, 1);
                if (last) {
                    ball_damage_pushed((s32)moby, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                }
            }
            moby_remove(moby);
            return;
        }
        draw_callback_add(straight_shot_trail_callback, moby);
    } else if (pvars->age < 38.0f) {
        f32 d = vec_distance_xy(pvars, &pvars->position);
        step = pvars->unk_4C * 0.020000001f;
        if (step < d) {
            pvars->unk_34 += step;
            vec_set_length(&pvars->position, &pvars->unk_20, pvars->unk_34);
            vec_set_length(&dir, &pvars->unk_20, 0.080000006f);
            damage_info_fill(&hit, moby, 0x10001, scale, &dir);
            hit.oclass = moby->oclass;
            vec_add_ba(&pvars->position, &((ShieldStillActiveBoltVars *)pvars)->unk_00, &pvars->position);
            vec_set_length(&hit.unk_30, &pvars->unk_20, -(pvars->unk_4C * 0.020000001f));
            vec_add_ab(&hit.unk_30, &hit.unk_30, &pvars->position);
            team = -1;
            if (mp_local_player != 0) {
                team = mp_local_player->team;
            }
            player_moby_lists_coll_on(team);
            collided = coll_line(&pvars->position, seg, 0x10, moby, &hit);
            player_moby_lists_coll_off();
            if (collided != 0 && (g = &coll_result)->moby != moby->parent) {
                last = g->moby == 0;
                if (g->moby == 0 || g->moby->oclass != 0x1625) {
                    pos = &g->pos;
                    pvars->position = *pos;
                    if (moby_is_triggered(moby) == 0) {
                        bolt_impact_effect_mp(pos, 0x14, pvars->unk_48, moby->scale);
                        moby_set_triggered(moby, 1);
                        if (last) {
                            ball_damage_pushed((s32)moby, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                        }
                    }
                    moby_remove(moby);
                    return;
                }
            }
            vec_set_length(&back, &pvars->unk_20, pvars->unk_4C * 2.0f * 0.020000001f);
            vec_add_ab(&((ShieldStillActiveBoltVars *)pvars)->unk_00, &((ShieldStillActiveBoltVars *)pvars)->unk_00, &back);
            draw_callback_add(straight_shot_trail_callback, moby);
        }
    } else {
        moby_empty_update_8(&pvars->position);
        moby_remove(moby);
        return;
    }
    moby->position = pvars->position2;
}
/* localdecomp:end func_L39_005651F0 */
