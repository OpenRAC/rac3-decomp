#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/shared_enemies_records.h"
#include "structs/enemies_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003A81F0 */
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern s32 level_current_us;
extern u8 *particle_type_textures_us[];
#include "vu0.h"
extern struct Hero hero_us;
extern struct CollResult coll_result_us[];

extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
extern f32 *moby_damage_record_us(u8 *);
extern f32 fast_atan2_us(f32, f32);
extern void moby_remove_us(struct Moby *);
extern f32 rand_range_us(f32, f32);

/* Line test from a to b with moby-list collision on. If it hits a shield moby (class 0x186D) that
   is not in state 2 or 5, sets the shield's state to 4. Returns the test's result. */
static __inline__ s32 trace_003A9978(void *a, void *b, s32 mask, void *par, void *hit)
{
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    s32 r;
    struct Moby *t;

    moby_list_coll_on();
    r = coll_line_us(a, b, mask, par, hit);
    if (r != 0) {
        t = coll_result_us->moby;
        if (t != 0 && t->oclass == 0x186D && t->state != 2 && t->state != 5) {
            t->state = 4;
        }
    }
    moby_list_coll_off();
    return r;
}

/* Update of a beam shot: grows its width and later fades it, extends it from the muzzle, stops it
   at what it hits and damages that, then sprays sparks at the tip and queues the beam's draw. */
void mecha_beam_update_us(struct Moby *obj)
{
    extern s32 refractor_clip_segment(void *, void *, void *, void *);
    extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
    extern void refractor_power_beam_us(void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 func_L01_00366240_003A81F0(void);
    extern f32 vec_length_xy_us(void *);
    extern void approach_float_us(f32 *, f32, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void mecha_beam_draw(u8 *);
    vu0_v4 pos;
    vu0_q qa, qb, qr;
    vu0_v4 dir;
    vu0_v4 scratch;
    MechaBeamDamageInfo hit;
    struct MechaBeamVars *p;
    struct DamageRecord *o;
    struct Moby *hero;
    s32 limit;
    s32 flags;
    s32 got;
    s32 i;
    s32 r;
    s32 c1, c2;
    f32 w;
    f32 alpha;
    struct Particle *eff;
    struct CollResult *e;

    obj->state_time = obj->state_time + 1;
    limit = 30;
    p = obj->pvar;
    if (p->damage < 2.0f) {
        limit = 20;
    }
    if (limit < obj->state_time) {
        f32 down = p->pos.w;
        down -= 0.015f;
        p->pos.w = down;
        if (down <= 0.0f) {
            moby_set_state((TyhrranoidSaucerUpdateView *)obj, 1, -1);
        }
    } else {
        w = p->pos.w;
        w += 0.015f;
        p->pos.w = w;
        if (0.4f < w) {
            p->pos.w = 0.4f;
        }
    }
    alpha = p->pos.w;
    switch (obj->state) {
    case 0:
        __asm__ __volatile__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qa), "=j"(qb) : "m"(p->pos), "m"(p->push));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qr));
        if (refractor_clip_segment(&p->unk_20, &pos, &dir, &scratch) != 0) {
            pos = dir;
            refractor_set_incoming_beam(obj, 0, 1, &p->unk_20, &dir, 0x2F2020FF);
            o = moby_damage_record_us((u8 *)obj->parent);
            refractor_power_beam_us(obj, (f32)o->damage3);
        } else {
            refractor_set_incoming_beam(obj, 0, 0, zero_vector_us_l01, zero_vector_us_l01, 0x2F2020FF);
        }
        flags = 1;
        o = moby_damage_record_us(obj->parent);
        if (o != 0 && o->infected != 0) {
            flags = 0x10000;
        }
        damage_info_fill(&hit, obj, flags, p->damage, p);
        hit.oclass = obj->oclass;
        if (func_L01_00366240_003A81F0() != 0) {
            hero_us.body_moby->collision = 0;
        }
        got = trace_003A9978(&p->unk_20, &p->pos, 0x10, obj->parent, &hit);
        hero = hero_us.body_moby;
        hero->collision = hero->pclass->collision;
        if (got != 0 && coll_result_us->moby != 0) {
            got = trace_003A9978(&p->unk_20, &p->pos, 0x12, (u8 *)obj->parent, 0);
        }
        if ((u8 *)obj->parent != 0) {
            o = moby_damage_record_us((u8 *)obj->parent);
            if (o != 0 && o->infected == 0) {
                damage_info_fill(&hit, obj, 0x10000, p->damage * 0.25f, p);
                hit.oclass = (u16)obj->oclass;
                trace_003A9978(&p->unk_20, &p->pos, 0x10, (u8 *)obj->parent, &hit);
            }
        }
        if (got != 0) {
            e = (struct CollResult *)coll_result_us;
            if (fast_atan2_us(e->normal.z, vec_length_xy_us(&e->normal)) < DEG_TO_RAD(25.0f)) {
                approach_float_us(&pos.z, e->pos.z, 0.5f);
            } else {
                pos = e->pos;
            }
        }
        p->pos = pos;
        p->pos.w = alpha;
        break;
    case 1:
        refractor_set_incoming_beam(obj, 0, 0, zero_vector_us_l01, zero_vector_us_l01, 0x2F2020FF);
        moby_remove_us((struct Moby *)obj);
        return;
    }
    pos = p->pos;
    pos.z -= p->pos.w * 0.5f;
    for (i = 1; i >= 0; i--) {
        c1 = 0x202080;
        c2 = 0x2040DD;
        if (p->push.w != 0.0f && level_current_us == 1) {
            c1 = 0x208020;
            c2 = 0x20DD40;
        }
        rand_direction_us(&dir, 0.16666667f, 0.216666684f);
        if (dir.z < 0.0f) {
            dir.z = -dir.z;
        }
        r = (s32)rand_range_signed_us(2.0f, 5.0f);
        eff = particle_spawn_sprite_us(&pos, &dir, 10, c1, r, 0x7F, 0x7F, rand_range_us(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.004055556f, 6);
        if (eff != 0) {
            eff->texture = *particle_type_textures_us[0xD4 / 4];
        }
        r = (s32)rand_range_signed_us(2.0f, 5.0f);
        eff = particle_spawn_sprite_us(&pos, &dir, 10, c2, r, 0x30, 0x30, rand_range_us(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.004055556f, 0);
        if (eff != 0) {
            eff->texture = *particle_type_textures_us[0xD4 / 4];
        }
    }
    draw_callback_add(mecha_beam_draw, obj);
}
/* localdecomp:end func_L01_003A81F0 */
