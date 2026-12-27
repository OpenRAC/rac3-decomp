#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L39_0054C760 */
#include "vu0.h"

typedef struct CanisterMoby CanisterMoby;

extern f32 D_L39_0024B198;
__asm__(".extern D_L39_0024B198, 4");
extern f32 D_L39_0024B19C;
__asm__(".extern D_L39_0024B19C, 4");
extern CanisterHitPoint coll_hit_point_mp_us;
extern void gravity_up_at_mp(void *, void *, s32);
extern void func_L19_003AFE00(s32, void *, s32);
extern void gravity_apply_mp(void *, void *, f32 *, f32);
extern s32 projectile_collide_step_mp(CanisterSweep *, s32);
extern s32 moby_damage_record_us(void *);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern CanisterMoby *mp_dome_blast_spawn(void *, void *, s32, void *);
extern s32 mp_level_has_class_106a(void);
extern CanisterShotEvent *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void moby_remove_us(s32);
extern f32 angle_add_us(f32, f32);
extern void blob_shadow_add(void *, f32);

/* Per-frame update of a lobbed canister: moves it under gravity and tests for collisions; in
   state 2 it spawns the class 0x1091 moby where it landed and removes itself. */
void deploy_canister_update_mp_us(CanisterMoby *obj) {
    CanisterVars *st = obj->pvars;
    vu0_v4 start;
    CanisterSweepFilter filter;
    vu0_v4 out;
    CanisterSweep c;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    struct Moby *t;
    CanisterMoby *m;

    switch (obj->state) {
    case 0:
        obj->state = 1;
    case 1:
        *(vu0_q *)&start = obj->pos;
        gravity_up_at_mp(&start, &out, 1);
        vec_add_ba(&obj->pos, &obj->pos, st);
        func_L19_003AFE00(st->unk_34, st, 0);
        gravity_apply_mp(st->ratchet, &obj->pos, (f32 *)st, 0.0055555557f);
        filter.b = 0x107F;
        c.dir = *(vu0_q *)&start;
        c.pos = obj->pos;
        filter.a = 0;
        c.vel = st->vel;
        c.unk_40 = D_L39_0024B198;
        c.unk_44 = D_L39_0024B19C;
        c.hit = obj;
        c.filter = &filter;
        c.unk_38 = 2;
        c.unk_3C = 0.25f;
        c.unk_48 = 0;
        c.unk_4C = 0;
        c.unk_58 = 0;
        r = projectile_collide_step_mp(&c, st->ratchet->unk_2544);
        if (c.hit != 0 && c.hit == st->unk_3C) {
            c.dir = *(vu0_q *)&start;
            c.pos = obj->pos;
            c.vel = st->vel;
            c.filter = &filter;
            c.unk_38 = 2;
            c.unk_3C = 0.25f;
            c.unk_40 = D_L39_0024B198;
            c.unk_44 = D_L39_0024B19C;
            c.hit = 0;
            c.unk_48 = 0;
            c.unk_4C = 0;
            c.unk_58 = 0;
        } else if (r == 2) {
            obj->state = r;
        }
        obj->pos = c.pos;
        st->vel = c.vel;
        st->dir = c.dir;
        if (c.hit != 0 && c.hit != st->unk_3C) {
            if (c.hit->pclass->unk_46 == 5 || c.hit->pclass->unk_46 == 9 || (c.hit->mode_flags & 0x4000)) {
                t = (void *)moby_damage_record_us(c.hit);
                gravity_up_mp(st->ratchet, &c.hit->pos, &a);
                *(vu0_q *)&d = obj->pos;
                if (t != 0) {
                    vec_scale_us(&b, &a, t->position.x);
                    vec_add_ab(&d, &d, &b);
                }
                vec_scale_us(&a, &a, -3.0f);
                obj->state = 2;
                vec_add_ab(&a, &a, &d);
                obj->pos = coll_hit_point_mp_us.pos;
                st->dir = coll_hit_point_mp_us.dir;
                vec_set_length_us(&st->dir, &st->dir, 1.0f);
                if (coll_line_us(&d, &a, 6, c.hit, 0) != 0) {
                    obj->pos = coll_hit_point_mp_us.pos;
                    st->dir = coll_hit_point_mp_us.dir;
                    vec_set_length_us(&st->dir, &st->dir, 1.0f);
                }
            }
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, obj);
        m = mp_dome_blast_spawn(&obj->pos, &st->dir, st->damage, st->ratchet);
        if (mp_level_has_class_106a() != 0 && m != 0) {
            CanisterShotEvent *p = shot_event_find(st->damage);
            if (p != 0) {
                p->deployed = m;
            }
        }
        m->parent = st->parent;
        projectile_curve_release(st->unk_34);
        moby_remove_us((s32)obj);
        return;
    }
    obj->angle = angle_add_us(obj->angle, st->angle);
    obj->angle2 = angle_add_us(obj->angle2, st->angle2);
    blob_shadow_add(obj, 0.2f);
    if (((f32 *)&obj->pos)[0] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[0] ||
        ((f32 *)&obj->pos)[1] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[1] ||
        ((f32 *)&obj->pos)[2] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[2]) {
        projectile_curve_release(st->unk_34);
        moby_remove_us((s32)obj);
    }
}
/* localdecomp:end func_L39_0054C760 */
