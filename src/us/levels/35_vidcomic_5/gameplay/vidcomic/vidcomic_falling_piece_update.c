#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* NTSC-U version of `vidcomic_falling_piece_update`, with regional particle timing. */
/* localdecomp:start func_L35_003BA758 */
#include "vu0.h"
extern f32 vidcomic_falling_piece_view_radius_us;
__asm__(".extern D_L35_001DEED0, 4");
extern f32 vidcomic_falling_piece_hit_radius_us;
__asm__(".extern D_L35_001DEED4, 4");
extern vu0_v4 vidcomic_coll_hit_point_us;
extern u8 vidcomic_zero_vector[8];
extern u8 *particle_type_textures_vidcomic_l35_us[];
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot_us(void *, void *);
extern s32 func_L30_0034C9F8_003BA758(void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove_us(void *);

/* Update of the falling piece a rocket leaves: it spins and falls until it lands or leaves the
   view, then explodes with a sound, damage, sparks and debris and is removed. */
void vidcomic_falling_piece_update_us(u8 *arg) {
    struct Moby *m = (struct Moby *)arg;
    s32 st = m->state;
    VidcomicFallingPiecePvarsUs *p = *(VidcomicFallingPiecePvarsUs **)&m->pvar;
    vu0_v4 v10;
    vu0_v4 d;
    VidcomicFallingPieceHit buf;
    s32 i;
    struct Particle *e;

    switch (st) {
    case 0:
        m->rotation.x += p->unk_10;
        m->rotation.y += p->unk_14;
        m->rotation.z += p->unk_18;
        qzero(&d);
        d.z = p->unk_28;
        vec_add_ba(&p->unk_00, &p->unk_00, &d);
        vec_add_ba(&m->position, &m->position, &p->unk_00);
        if ((coll_sphere_push(&m->position, 0, arg, vidcomic_falling_piece_hit_radius_us * m->scale / m->pclass->scale) != 0 &&
             (vec_sub_ba(&v10, &vidcomic_coll_hit_point_us, &m->position), vec3_dot_us(&v10, &d) > 0.0f)) ||
            func_L30_0034C9F8_003BA758(&m->position, vidcomic_falling_piece_view_radius_us) == 0) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(m)) {
            moby_play_sound_us(0, 0, m);
            damage_record_init(&buf, m, p, 1, 0, 20.0f);
            if (p->unk_20 != 0) {
                buf.flags |= 0x30000;
            }
            ball_damage_us(&m->position, 1, m, &buf, vidcomic_falling_piece_hit_radius_us * m->scale / m->pclass->scale);
            for (i = 19; i >= 0; i--) {
                rand_direction_us(&d, 0.050000004f, 0.13333334f);
                rand_direction_us(&v10, 0.0f, 0.013333335f);
                vec_add_ab(&v10, &v10, &m->position);
                e = particle_spawn_spinning_sprite(&v10, &d, 0x1E, rand_int_us(-3, 3), 0x7FFFF38F, 0x10FFF38F,
                                      147000.0f, 42000.0f, 10.0f, 0);
                if (e != 0) {
                    e->texture = rand_below_us(3) ? particle_type_textures_vidcomic_l35_us[127][rand_int_us(1, 3)] : particle_type_textures_vidcomic_l35_us[53][0];
                    e->blend = rand_below_us(2) ? 0x44 : 0x48;
                }
            }
            crate_debris_spawn_us(m, 0x3F, vidcomic_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_remove_us(m);
        }
        break;
    }
}
/* localdecomp:end func_L35_003BA758 */
