#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `bomb_update_mp` in src/levels/shared/weapons/rocket_incoming_check_mp.c: the
 * frame-time scale 0.0004f becomes 1/3600 (0.00027777778f).
 */
/* localdecomp:start func_L39_0054C0E8 */
#include "vu0.h"



extern f32 bomb_bounce_damping_mp_us __attribute__((section(".sdata")));
extern f32 bomb_bounce_max_up_dot_mp_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B190, 4");
__asm__(".extern D_L39_0024B194, 4");
extern f32 bomb_gravity_mp_us;
extern CanisterHitPoint coll_hit_point_mp_us;
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));

extern void gravity_up_at_mp(void *a0, void *a1, s32 a2);
extern void func_L19_003AFE00(s32, void *, s32);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 projectile_collide_step_mp(void *, s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 moby_get_guber(void *a0);
extern void player_moby_lists_coll_on(s32 a0);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern s32 moby_play_sound_mp(s32 index, s32 a1, u8 *a2);
extern s32 mp_blast_spawn(void *, void *, s32, void *, void *);
extern s32 mp_level_has_class_106a(void);
extern u8 *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void moby_remove_us(void *);
extern f32 angle_add_us(f32, f32);
extern void blob_shadow_add(f32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 unk_28;
} BombUpdateMpData;


/* Per-frame update of a thrown bomb: moves it under gravity, tests for collisions, and in state 2
   explodes it and removes it. It is also removed when it leaves the level bounds (2 to 1021). */
void bomb_update_mp_us(struct Moby *o) {
    BombUpdateBombVars *v = *(BombUpdateBombVars **)&o->pvar;
    vu0_v4 old[1];
    BombHitFilter filter;
    u8 tmp[16] __attribute__((aligned(16)));
    BombSweep coll __attribute__((aligned(16)));
    vu0_v4 pos[1];
    vu0_v4 dir[1];
    vu0_v4 off[1];
    vu0_q qa, qb;
    s32 restore;
    s32 r;
    struct Moby *hit;
    struct DamageRecord *pv;
    u8 *p;
    u8 *q;
    vu0_v4 *d;
    struct MpHero *w;
    s32 res;
    s32 id;
    vu0_v4 *opos;

    switch (o->state) {
    case 0:
        o->state = 1;
    case 1:
        old[0] = o->position;
        gravity_up_at_mp(old, tmp, 1);
        opos = &o->position;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v->vel));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(o->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(o->position) : "j"(qa));
        func_L19_003AFE00(v->unk_44, v, 0);
        restore = 0;
        gravity_up_mp(v->unk_50, opos, &v->normal);
        vec_scale_us(&v->normal, &v->normal, -(bomb_gravity_mp_us * 0.00027777778f));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v->vel));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v->normal));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(v->vel) : "j"(qa));
        filter.a = 0;
        filter.b = 0x108A;
        coll.start = old[0];
        coll.end = o->position;
        coll.vel = v->vel;
        coll.hit = (struct Moby *)o;
        coll.filter = &filter;
        coll.unk_38 = 2;
        coll.unk_3C = 0.25f;
        coll.bomb_bounce_damping = bomb_bounce_damping_mp_us;
        coll.bomb_bounce_max_up_dot = bomb_bounce_max_up_dot_mp_us;
        coll.unk_48 = 0;
        coll.unk_4C = 0;
        coll.unk_58 = 0;
        if (v->unk_4C->collision != 0) {
            v->unk_4C->collision = 0;
            restore = 1;
        }
        r = projectile_collide_step_mp(&coll, v->unk_50->player_index);
        if (restore) {
            v->unk_4C->collision = ((BombHitClass *)v->unk_4C->pclass)->collision;
        }
        if (coll.hit != 0 && coll.hit == v->unk_4C) {
            coll.start = old[0];
            coll.end = o->position;
            coll.vel = v->vel;
            coll.filter = &filter;
            coll.unk_38 = 2;
            coll.unk_3C = 0.25f;
            coll.bomb_bounce_damping = bomb_bounce_damping_mp_us;
            coll.bomb_bounce_max_up_dot = bomb_bounce_max_up_dot_mp_us;
            coll.hit = 0;
            coll.unk_48 = 0;
            coll.unk_4C = 0;
            coll.unk_58 = 0;
        } else if (r == 2) {
            o->state = r;
        }
        o->position = coll.end;
        v->vel = coll.vel;
        v->velocity = coll.start;
        if (coll.hit == 0 || coll.hit == v->unk_4C) {
            break;
        }
        if (((BombHitClass *)coll.hit->pclass)->unk_46 != 5 && ((BombHitClass *)coll.hit->pclass)->unk_46 != 9 && !(coll.hit->mode_flags & 0x4000)) {
            break;
        }
        pv = moby_damage_record_us(coll.hit);
        p = (u8 *)moby_get_guber(coll.hit);
        q = 0;
        if (p != 0 && (p[3] & 0xF) == 0) {
            q = p;
        }
        if (q != 0) {
            gravity_up_mp(q, &coll.hit->position, dir);
            d = dir;
        } else {
            vec_set_length_us(dir, &v->normal, -1.0f);
            d = dir;
        }
        pos[0] = o->position;
        if (pv != 0) {
            vec_scale_us(off, d, *(f32 *)&pv->aim_height);
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos[0]));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(off[0]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(pos[0]) : "j"(qa));
        }
        vec_scale_us(d, d, -3.0f);
        o->state = 2;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(dir[0]));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pos[0]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(dir[0]) : "j"(qa));
        o->position = *(vu0_v4 *)&coll_hit_point_mp_us.pos;
        v->velocity = *(vu0_v4 *)&coll_hit_point_mp_us.dir;
        vec_set_length_us(&v->velocity, &v->velocity, 1.0f);
        id = v->unk_50->player_index;
        w = mp_player_objects_us[id];
        hit = coll.hit;
        id = w != 0 ? w->team : -1;
        player_moby_lists_coll_on(id);
        res = coll_line_us(pos, d, 6, hit, 0);
        player_moby_lists_coll_off();
        if (res != 0) {
            o->position = *(vu0_v4 *)&coll_hit_point_mp_us.pos;
            v->velocity = *(vu0_v4 *)&coll_hit_point_mp_us.dir;
            vec_set_length_us(&v->velocity, &v->velocity, 1.0f);
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, (u8 *)o);
        res = mp_blast_spawn(&o->position, &v->velocity, v->damage, v->unk_50, &v->normal);
        if (res != 0 && mp_level_has_class_106a() != 0) {
            BombUpdateMpData *t = shot_event_find(v->damage);
            if (t != 0) {
                t->unk_28 = res;
            }
        }
        projectile_curve_release(v->unk_44);
        moby_remove_us(o);
        return;
    }
    o->rotation.x = angle_add_us(o->rotation.x, v->angle);
    o->rotation.y = angle_add_us(o->rotation.y, v->angle2);
    blob_shadow_add(0.2f, o);
    if (o->position.x < 2.0f || 1021.0f < o->position.x ||
        o->position.y < 2.0f || 1021.0f < o->position.y ||
        o->position.z < 2.0f || 1021.0f < o->position.z) {
        projectile_curve_release(v->unk_44);
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L39_0054C0E8 */
