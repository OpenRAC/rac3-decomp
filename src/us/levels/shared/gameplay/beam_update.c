#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L13_003B21D8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
} BeamCollResult;


extern u8 *coll_hit_moby_holostar_ratchet_us[];
extern BeamCollResult coll_result_holostar_ratchet_us;
extern vu0_v4 coll_hit_point_holostar_ratchet_us;
extern struct ParticleTextureListsHolostarRatchet particle_texture_lists_holostar_ratchet_us;
extern f32 zero_vector_holostar_us[2];
__asm__(".extern D_L13_001D66B0, 16");

extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 timer_tick_byte(void *);
extern void moby_remove_us(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 vec_length_us(void *);
extern void beam_l13_hit_sparks_us(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range_us(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void beam_draw_us(void *);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Update of a beam shot: lengthens it each frame, damages what the line hits, cuts it at the
   first obstacle with sparks, sheds particles and queues its drawing. It deletes itself when its
   life timer runs out. */
void beam_update_us(struct Moby *self) {
    vu0_v4 a;
    vu0_v4 b;
    BeamUpdateView info;
    vu0_v4 c;
    vu0_v4 d;
    struct BeamVars *v;
    struct Moby *o;
    struct LaserRecord *tgt;
    s32 hit;
    s32 lo;
    s32 hi;
    s32 i;
    f32 t;

    v = self->pvar;
    vec_set_length_us(&a, v, v->length);
    vec_add_ab(&a, &v->unk_10, &a);
    vec_set_length_us(&b, v, 0.75000006f);
    if (v->unk_25 < 70) {
        if (vec_distance_xy_us(&v->unk_10, &a) > 2.5000002f) {
            vec_add_ab(&v->unk_10, &v->unk_10, &b);
        }
    }
    if (timer_tick_byte(&v->unk_25) != 0) {
        moby_remove_us(self);
        return;
    }
    v->length = v->length + 0.75000006f;
    if (v->unk_25 < 16) {
        t = v->width - 0.15f;
        v->width = t;
        if (t < 0.0f) {
            v->width = 0.0f;
        }
    }
    vec_set_length_us(&c, v, 1.0f);
    damage_info_fill(&info, self, v->flags, (f32)v->damage, &c);
    info.unk_18 = 1;
    info.unk_19 = 1;
    info.oclass = self->oclass;
    tgt = (struct LaserRecord *)self->parent;
    moby_list_coll_on();
    hit = coll_line_us(&v->unk_10, &a, 0x10, tgt, &info);
    if (hit != 0) {
        o = coll_hit_moby_holostar_ratchet_us[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        struct Moby *q = (struct Moby *)coll_result_holostar_ratchet_us.unk_18;

        if (q == 0 || q->oclass == 0x1868) {
            v->unk_34 = 1;
            a = coll_result_holostar_ratchet_us.unk_20;
            vec_sub_ab(&d, &a, &v->unk_10);
            v->length = vec_length_us(&d);
            beam_l13_hit_sparks_us(self);
        }
    }
    tgt = (struct LaserRecord *)self->parent;
    moby_list_coll_on();
    hit = coll_line_us(&v->unk_10, &a, 0x12, tgt, 0);
    if (hit != 0) {
        o = coll_hit_moby_holostar_ratchet_us[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        v->unk_34 = 1;
        a = coll_hit_point_holostar_ratchet_us;
        vec_sub_ab(&d, &a, &v->unk_10);
        v->length = vec_length_us(&d);
        beam_l13_hit_sparks_us(self);
    }
    hi = 0x1E;
    lo = 0x14;
    if (v->unk_34 != 0) {
        hi = 5;
        lo = 3;
    }
    if (v->unk_25 >= 12) {
        struct Particle *p;
        s32 n;

        p = ((u8 * (*)(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32))particle_spawn_sparkle)(
            &v->unk_10.x, 10, 0xAF076007, 0, 2, zero_vector_holostar_us, 2.0f, 0.0f, 0.0f, 0);
        if (p != 0) {
            p->blend = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        struct Particle *p;
        s32 n;

        n = rand_int_us(lo, hi);
        p = particle_spawn_sprite_us(&a, zero_vector_holostar_us, n, 0x96309, rand_int_us(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.000277777785f,
                              0);
        if (p != 0) {
            p->texture = particle_texture_lists_holostar_ratchet_us.unk_1A0[rand_int_us(0, 3)];
        }
    }
    d = a;
    for (i = 0; i < 2; i++) {
        struct Particle *p;
        s32 n;

        d.x += rand_range_us(-0.2f, 0.2f);
        d.y += rand_range_us(-0.2f, 0.2f);
        d.z += rand_range_us(-0.2f, 0.2f);
        n = rand_int_us(lo, hi);
        p = particle_spawn_sprite_us(&d, zero_vector_holostar_us, n, 0x509650, rand_int_us(-5, 5), 0x4F, 0, 262500.0f, 0.0f, -0.000277777785f,
                              0);
        if (p != 0) {
            p->texture = particle_texture_lists_holostar_ratchet_us.unk_184[5];
        }
    }
    draw_callback2_add(beam_draw_us, self);
}
/* localdecomp:end func_L13_003B21D8 */
