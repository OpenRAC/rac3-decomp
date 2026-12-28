#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/final_boss_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L20_003EFA10 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern vu0_v4 D_L20_001D66B0_003EFA10 __attribute__((section(".sdata")));
extern u8 *D_L20_002202B4_003EFA10 __attribute__((section(".data")));
extern u8 *D_L20_001E9BD8_003EFA10[];
extern vu0_v4 D_L20_001E9BE0_003EFA10;
extern void tyhrranoid_missile_trail_draw(void *);

extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 func_L01_0032FE90_003EFA10(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_remove_us(void *);
extern void draw_callback_add(void (*)(void *), void *);


/*
 * Line collision test for the missile, ignoring the moby, with the damage record attached. If
 * something is hit and the moby in `final_boss_coll_hit_moby`[0] has class 0x186D and is not in
 * state 2 or 5, that moby is put into state 4. Returns non-zero on a hit.
 */
static __inline__ s32 collide_003F1A78(struct Moby *p, void *from, void *info) {
    struct LaserRecord *o;
    s32 hit;

    o = (struct LaserRecord *)p->parent;
    moby_list_coll_on();
    hit = coll_line_us(from, &p->position, 0, (s32)o, (s32)info);
    if (hit != 0) {
        struct Moby *b = D_L20_001E9BD8_003EFA10[0];
        if (b != 0 && b->oclass == 0x186D && b->state != 2 && b->state != 5) {
            b->state = 4;
        }
    }
    moby_list_coll_off();
    return hit;
}

/* Update for a homing missile. It plays a loop sound and leaves an ember and a short trail; after
   60 frames it steers toward its target, and it explodes with area damage when it hits something
   or is 421 frames old. */
void homing_missile_update_us(struct Moby *p) {
    f32 pos[4] __attribute__((aligned(16)));
    vu0_v4 dir;
    vu0_v4 v;
    vu0_v4 off;
    u8 info[0x30];
    HomingMissileUpdateHomingMissileVars *pv;
    struct SoundSlot *e;
    u8 *t;
    struct Moby *m;
    struct Particle *pt;
    s32 n;
    s32 i;
    s32 hit;
    vu0_v4 *h;

    pv = p->pvar;
    if (pv->snd == -1 || (e = sound_slots_base_us + (pv->snd << 7), e->owner != p) || e->state == 0) {
        pv->snd = moby_play_sound_us(1, 4, p);
    }
    if (p->state_time >= 0x1A5) {
        if (pv->snd != -1) {
            e = sound_slots_base_us + (pv->snd << 7);
            if (e->owner == p && e->state != 0) {
                sound_stop_us(pv->snd);
            }
        }
        pv->snd = -1;
        moby_play_sound_us(0, 0, p);
        func_L01_0032FE90_003EFA10(&p->position, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(p);
        return;
    }
    moby_point_position_us(p, 0, pos);
    n = rand_below_us(0x28);
    pt = particle_spawn_ember_us(pos, &D_L20_001D66B0_003EFA10, 0x14, 0x60, 0x101010, n,
                           252000.02f, rand_range_us(500.0f, 1500.0f), 1.0f, 0.0f, 0.0f);
    if (pt != 0) {
        pt->texture = *D_L20_002202B4_003EFA10;
        pt->blend = 0x44;
    }
    if (p->state_time >= 0x3D) {
        t = pv->target;
        if (t == (u8 *)hero_us.body_moby) {
            vec_sub_ab(&dir, &hero_us.body_center, &p->position);
        } else {
            vec_sub_ab(&dir, t + 0x10, &p->position);
        }
        m = hero_us.vehicle_moby;
        if (m != 0 && m->oclass == 0x1A17 && pv->target == (u8 *)hero_us.body_moby
            && 0.16666667f < ((HomingMissileUpdateVarsUnk6D0 *)((HomingMissileUpdateVars *)m->pvar)->unk_6D0)->unk_138) {
            vec_set_length_us(&off, &m->matrix[0], (f32)rand_int_us(0xF, 0x1E));
            vec_add_ba(&v, &off, &hero_us.body_center);
            vec_sub_ab(&dir, &v, &p->position);
        }
        v = pv->unk_10;
        math_lerp_vec4_us(&pv->unk_10, &v, &dir, 0.01f);
    }
    if (p->state_time >= 0x3D && pv->unk_20 != 0) {
        dir = pv->dir;
        v = pv->unk_10;
        math_lerp_vec4_us(pv, &dir, &v, 0.005f);
        if (vec_length_us(pv) > 1.6666667f) {
            vec_set_length_us(pv, pv, 1.6666667f);
        }
        if (pv->unk_20 == 1) {
            vec_set_length_us(pv, pv, 1.0f);
        }
    }
    dir = p->position;
    vec_rotate_axis_us(pv, pv, &pv->unk_10, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
    p->rotation.y = -fast_atan2_us(vec_length_xy_us(pv), pv->dir.z);
    p->rotation.z = fast_atan2_us(pv->dir.x, pv->dir.y);
    p->rotation.x = angle_add_us(p->rotation.x, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
    vec_add_ba(&p->position, &p->position, pv);
    vec_set_length_us(&v, pv, 1.0f);
    damage_info_fill(info, p, 1, 45.0f, &v);
    info[0x18] = 1;
    info[0x19] = 1;
    ((struct FireballDamage *)info)->oclass = p->oclass;
    hit = collide_003F1A78(p, &dir, info);
    if (hit != 0) {
        struct Moby *b = (struct Moby *)D_L20_001E9BD8_003EFA10[0];
        if (b == 0 || (u16)(b->oclass - 0x199A) >= 3) {
            if (pv->snd != -1) {
                e = sound_slots_base_us + (pv->snd << 7);
                if (e->owner == p && e->state != 0) {
                    sound_stop_us(pv->snd);
                }
            }
            pv->snd = -1;
            moby_play_sound_us(0, 0, p);
            func_L01_0032FE90_003EFA10(&D_L20_001E9BE0_003EFA10, 1.0f, 0, 6, 6, 6, 6, 10, 0, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ball_damage_pushed(p, &D_L20_001E9BE0_003EFA10, 1, 0, 1, 0, 2.0f, 45.0f, 1.0f);
            moby_remove_us(p);
            return;
        }
    }
    off = *(vu0_v4 *)pos;
    for (i = 3, h = &pv->hist[2]; i > 0; i--, h--) {
        h[1] = h[0];
    }
    pv->hist[0] = off;
    pv->counter++;
    if (pv->counter >= 4) {
        draw_callback_add(tyhrranoid_missile_trail_draw, p);
    }
    p->state_time += 1;
}
/* localdecomp:end func_L20_003EFA10 */
