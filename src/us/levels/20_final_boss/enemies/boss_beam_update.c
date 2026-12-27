#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "structs/final_boss_records.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_003E33F0 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
} BossBeamCollResult;

typedef struct {
    u8 pad0[0xD4];
    u8 *unk_D4;
} BossBeamParticleTextureLists;

extern u8 D_001A30B0_003E33F0[];
extern u8 *D_L20_001E9BD8_003E33F0[];
extern BossBeamCollResult D_L20_001E9BC0_003E33F0;
extern vu0_v4 D_L20_001E9BE0_003E33F0;
extern BossBeamParticleTextureLists D_L20_00220258_003E33F0;
extern f32 D_L20_001D66B0_003E33F0[2];
__asm__(".extern D_L20_001D66B0_003E33F0, 16");

extern f32 vec_length_us(void *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 timer_tick_byte(void *);
extern void moby_remove_us(void *);
extern void sound_stop_us(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void boss_beam_end_sparks_us(struct Moby *);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback2_add(void *, void *);
extern void beam_draw_us(void *);

/* Update of the boss beam (spawned by `boss_beam_spawn`). It damages what the line touches, is
   cut short where it hits nothing but the world or a class 0x1868 moby, and sheds particles
   around its far end. */
void boss_beam_update_us(struct Moby *self) {
    vu0_v4 a;
    BossBeamUpdateView info;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    struct BossBeamVars *v;
    struct Moby *o;
    struct LaserRecord *tgt;
    s32 hit;
    s32 lo;
    s32 hi;
    s32 i;
    f32 t;

    v = self->pvar;
    vec_set_length_us(&a, v, v->length);
    vec_add_ab(&a, &v->pos, &a);
    if (timer_tick_byte(&v->unk_25) == 0) {
        v->length = v->length + 1.0f;
        if (v->unk_25 < 16) {
            t = v->width - 0.15f;
            v->width = t;
            if (t < 0.0f) {
                v->width = 0.0f;
            }
        }
    } else {
        s32 idx = v->sound_slot;

        if (idx != -1) {
            struct SoundSlot *e = D_001A30B0_003E33F0 + (idx << 7);

            if (e->owner == self && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        v->sound_slot = -1;
        moby_remove_us(self);
        return;
    }
    vec_set_length_us(&c, v, 1.0f);
    damage_info_fill(&info, self, v->flags, (f32)v->damage, &c);
    info.unk_18 = 1;
    info.unk_19 = 1;
    info.oclass = self->oclass;
    tgt = (struct LaserRecord *)self->parent;
    moby_list_coll_on();
    hit = coll_line_us(&v->pos, &a, 0, tgt, &info);
    if (hit != 0) {
        o = D_L20_001E9BD8_003E33F0[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        struct Moby *q = (struct Moby *)D_L20_001E9BC0_003E33F0.unk_18;

        if (q == 0 || q->oclass == 0x1868) {
            v->unk_34 = 1;
            a = D_L20_001E9BC0_003E33F0.unk_20;
            vec_sub_ab(&d, &a, &v->pos);
            v->length = vec_length_us(&d);
            boss_beam_end_sparks_us(self);
        }
    }
    tgt = (struct LaserRecord *)self->parent;
    moby_list_coll_on();
    hit = coll_line_us(&v->pos, &a, 2, tgt, 0);
    if (hit != 0) {
        o = D_L20_001E9BD8_003E33F0[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        v->unk_34 = 1;
        a = D_L20_001E9BE0_003E33F0;
        vec_sub_ab(&d, &a, &v->pos);
        v->length = vec_length_us(&d);
        boss_beam_end_sparks_us(self);
    }
    hi = 0x1E;
    lo = 0x14;
    if (v->unk_34 != 0) {
        hi = 5;
        lo = 3;
    }
    if (v->unk_25 >= 4) {
        struct Particle *p;

        p = particle_spawn_sparkle(&v->pos, 5, 2.0f, 0.0f, 0xAF000000, 0, 2, D_L20_001D66B0_003E33F0, 0.0f, 0);
        if (p != 0) {
            p->blend = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        struct Particle *p;
        s32 n;

        vec_set_length_us(&e, v, -(rand_range_us(0.0f, 50.0f) * 0.0166666675f));
        vec_add_ab(&d, &a, &e);
        n = rand_int_us(lo, hi);
        p = particle_spawn_sprite_us(&d, D_L20_001D66B0_003E33F0, n, 0x7F000000, rand_int_us(-5, 5), 0x4F, 0, 210000.0f, 21000.0f,
                              -0.000277777785f, 0);
        if (p != 0) {
            p->blend = 0x44;
            p->texture = D_L20_00220258_003E33F0.unk_D4[0];
        }
    }
    d = a;
    for (i = 0; i < 1; i++) {
        struct Particle *p;
        s32 n;

        d.x += rand_range_us(-0.2f, 0.2f);
        d.y += rand_range_us(-0.2f, 0.2f);
        d.z += rand_range_us(-0.2f, 0.2f);
        n = rand_int_us(lo, hi);
        p = particle_spawn_sprite_us(&d, D_L20_001D66B0_003E33F0, n, 0xA0A96, rand_int_us(-5, 5), 0x4F, 0, 157500.0f, 0.0f, -0.000277777785f,
                              0);
        if (p != 0) {
            p->texture = D_L20_00220258_003E33F0.unk_D4[0];
        }
    }
    draw_callback2_add(beam_draw_us, self);
}
/* localdecomp:end func_L20_003E33F0 */
