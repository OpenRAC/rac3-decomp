#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/mp_hero.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0051C418 */
#include "vu0.h"
extern MpTrailProjectileTurn D_L39_0024A960_0051C418;
extern f32 mp_trail_projectile_damage_us;
__asm__(".extern D_L39_0024A958, 4");
extern struct MpHero *mp_local_player_us;
extern vu0_q coll_hit_point_mp_us;
extern u8 D_L39_0024DF40[];
extern void set_vector_length_xy_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern s32 collision_hit_material_us(void);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern s32 func_L01_0032FE90_0051C418(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void projectile_trail_free_us(struct Moby *, s32);
extern void moby_remove_us(void *);
extern f32 angle_add_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_mp_us(s32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void particle_spawn_spark_mp_us(void *, void *, s32, s32, f32);


/* from rac2-decomp's func_PAL_L04_003FD8F0 */
void mp_trail_projectile_update_us(struct Moby *m) {
    vu0_v4 old;
    MpTrailProjectileTurn t;
    MpTrailProjectileUpdateView c;
    vu0_v4 diff;
    vu0_v4 cur;
    vu0_v4 v1;
    vu0_v4 v2;
    u8 *pos;
    vu0_v4 *po;
    struct MpTrailProjectileVars *s;
    struct MpTrailProjectileParticle *o;
    s32 r;
    s32 i;
    void *owner;
    s32 d;
    f32 f;
    f32 len;

    pos = &m->position;
    po = &old;
    s = m->pvar;
    t = D_L39_0024A960_0051C418;
    *(vu0_q *)po = *(vu0_q *)pos;
    vec_add_ab(pos, pos, s);
    if (*(f32 *)(pos) < 0.0f || m->position.y < 0.0f || m->position.z < 0.0f) {
        projectile_trail_free_us(m, 0);
        moby_remove_us(m);
        return;
    }
    c.owner = s->owner;
    c.unk_1C = mp_trail_projectile_damage_us;
    c.unk_14 = 0x10001;
    c.unk_20 = 1;
    *(vu0_q *)&c = *(vu0_q *)&s->unk_00;
    set_vector_length_xy_us(&c, &c, 1.0f);
    c.z = 1.0f;
    c.w = 5627.9248f;
    c.unk_18 = 1;
    c.unk_19 = 1;
    c.oclass = m->oclass;
    c.unk_28 = s->unk_60;
    if (timer_tick_us(&s->timer)) {
        projectile_trail_free_us(m, 0);
        moby_remove_us(m);
        return;
    }
    owner = s->owner;
    player_moby_lists_coll_on(mp_local_player_us ? mp_local_player_us->team : -1);
    r = coll_line_us(po, pos, 0, owner, &c);
    player_moby_lists_coll_off();
    if (r != 0) {
        if (collision_hit_material_us()) {
            *(vu0_q *)(pos) = coll_hit_point_mp_us;
            c.unk_1C = mp_trail_projectile_damage_us * 0.5f;
            ball_damage_us(pos, 0, s->owner, &c, 2.0f);
            func_L01_0032FE90_0051C418(pos, 0, 2, 3, 2, 4, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            projectile_trail_free_us(m, 0);
            moby_remove_us(m);
            return;
        }
        if (s->timer > 3) {
            s->timer = 3;
        }
    }
    m->rotation.y = angle_add_us(m->rotation.y, t.b);
    d = s->unk_14 - s->timer;
    if (d < 13) {
        {
            f32 part = (f32)d / 13.0f;
            f = part * 0.15f;
        }
    } else {
        f = 0.15f;
    }
    vec_sub_ab(&diff, &old, &m->position);
    vec_set_length_us(&diff, &diff, f);
    cur = m->position;
    if (s->unk_1C) {
        ((MpTrailProjectileVarsUnk1C *)s->unk_1C)->unk_10 = *(vu0_q *)&cur;
    }
    for (i = 0; i < 16; i++) {
        o = ((u8 **)s->unk_20)[i];
        if (o) {
            vec_add_ab(&o->trail_pos, &cur, &diff);
            cur = o->trail_pos;
            o->trail_pos.x += rand_range_signed_mp_us(0.0f, 0.125f);
            o->trail_pos.y += rand_range_signed_mp_us(0.0f, 0.125f);
            o->trail_pos.z += rand_range_signed_mp_us(0.0f, 0.125f);
            vec_scale_us(&diff, &diff, 1.05f);
        }
    }
    if (rand_below_mp_us(5) == 0) {
        vec3_cross_us(&v1, &diff, D_L39_0024DF40);
        vec_rotate_axis_us(&v1, &v1, &diff, rand_range_signed_mp_us(0.0f, 3.1415927f));
        len = vec_length_us(&v1);
        if (len != 0.0f) {
            vec_scale_us(&v2, &v1, rand_range_mp_us(0.008333334f, 0.033333335f) / len);
            particle_spawn_spark_mp_us(&m->position, &v2, 0x7F2F4F6F, rand_int_mp_us(10, 15), 70000.0f);
        }
    }
}
/* localdecomp:end func_L39_0051C418 */
