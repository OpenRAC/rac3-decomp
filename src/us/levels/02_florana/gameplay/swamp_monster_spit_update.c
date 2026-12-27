#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_0039AB30 */
extern u8 zero_vector_florana_us[] __attribute__((section(".sdata")));
extern u8 *D_L02_0021E2FC[];
extern u8 *collision_hit_moby_us[];


/* Update of the Swamp Monster's spit: flies with a two-color ember trail, damages what it strikes
   (or a Holo Shield in the way) and then bursts into a shower of particles before removing
   itself. It also bursts after 240 frames. */
void swamp_monster_spit_update_us(struct Moby *self) {
    extern void moby_set_state(void *, s32, s32);
    extern void damage_info_fill(void *, s32, s32, f32, void *);
    extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void moby_remove_us(void *);
    extern void vec_jitter_us(void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern struct Particle *particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    struct SwampMonsterSpitVars *st = self->pvar;
    vu0_v4 pos;
    SwampMonsterSpitUpdateView hit;
    vu0_v4 dir;
    SwampMonsterSpitUpdateView info;
    struct Particle *r;
    struct Moby *g;
    s32 i, j;
    f32 a, b, c;
    s32 m1, m2;

    st->counter += 1;
    if (st->counter > 0xF0) {
        ball_damage_pushed(self, 0.6f, &self->position, 0x10001, st->damage, 0.0f, 0, 1, 0);
        moby_set_state(self, 1, -1);
    }
    switch (self->state) {
    case 0:
        r = particle_spawn_ember_us(&self->position, zero_vector_florana_us, 6, 0x4F, 0xFF90, (s32)rand_angle_us(), 472500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (r != 0) {
            r->texture = *D_L02_0021E2FC[0];
        }
        r = particle_spawn_ember_us(&self->position, zero_vector_florana_us, 6, 0x4F, 0x10A182, (s32)rand_angle_us(), 168000.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (r != 0) {
            r->texture = *D_L02_0021E2FC[0];
        }
        vec_add_ba(&pos, &self->position, st);
        damage_info_fill(&hit, (s32)self, 1, st->damage, st);
        ((SwampMonsterSpitUpdateHit *)&hit)->oclass = self->oclass;
        moby_list_coll_on();
        i = coll_line_us(&self->position, &pos, 0, self, &hit);
        if (i != 0) {
            g = collision_hit_moby_us[0];
            if (g != 0 && g->oclass == 0x186D && g->state != 2 && g->state != 5) {
                g->state = 4;
            }
        }
        moby_list_coll_off();
        if (i != 0) {
            if (collision_hit_moby_us[0] != 0) {
                if (collision_hit_moby_us[0] == st->unk_10) {
                    goto fail;
                }
                dir = st->push;
                vec_scale_us(&dir, &dir, 1.5f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, (s32)self, 0x10001, st->damage, &dir);
                *((u8 *)&info + 0x19) = 1;
                ((SwampMonsterSpitUpdateInfo *)&info)->oclass = self->oclass;
                *((u8 *)&info.b.z) = 0;
                ball_damage_us(&self->position, 0, st->unk_10, &info, 0.6f);
                moby_set_state(self, 1, -1);
                return;
            } else {
                dir = st->push;
                vec_scale_us(&dir, &dir, 3.0f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, (s32)self, 0x10001, st->damage, &dir);
                *((u8 *)&info + 0x19) = 1;
                ((SwampMonsterSpitUpdateInfo *)&info)->oclass = (u16)self->oclass;
                *((u8 *)&info.b.z) = 0;
                ball_damage_us(&self->position, 0, st->unk_10, &info, 0.6f);
                moby_set_state(self, 1, -1);
                return;
            }
        }
    fail:
        self->position = pos;
        vec_scale_us(&dir, st, -0.5f);
        break;
    case 1:
        for (i = 0; i < 45; i++) {
            vu0_v4 *pp = &pos;
            pos = self->position;
            vec_jitter_us(pp, 0.25f);
            pos.z += 0.25f;
            a = rand_angle_us();
            b = rand_range_us(1.0f, 8.0f);
            c = rand_range_us(2.0f, 6.0f);
            /* BUG: both limits are the same, so this is always 0.0. */
            vec_scale_us(&hit.a, st, rand_range_us(0.0f, 0.0f) * 0.0166666675f);
            hit.a.x += fast_cos_us(a) * (b * 0.0166666675f);
            hit.a.y += fast_sin_us(a) * (b * 0.0166666675f);
            hit.a.z += c * 0.0166666675f;
            hit.b = hit.a;
            hit.b.z -= 0.1666666716f;
            for (j = 14; j >= 0; j--) {
                f32 s = rand_range_us(0.5f, 1.5f);
                hit.a.w = s * 0.125f;
                hit.b.w = s * 0.065f;
                vec_jitter_us(&pos, 0.125f);
                vec_jitter_us(&hit.b, 0.008333333768f);
                m1 = colour_lerp_us(0x8000EEEE, 0x8000FF90, rand_range_us(0.0f, 1.0f));
                m2 = colour_lerp_us(0xFFEE, 0xFFEE, rand_range_us(0.0f, 1.0f));
                particle_spawn_three_phase_us(&pos, &hit.a, &hit.b, m1, m2, 10, 0x1E, (s32)(rand_range_us(5.0f, 25.0f)), -1);
            }
        }
        moby_remove_us(self);
        break;
    }
}
/* localdecomp:end func_L02_0039AB30 */
