#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L35_003BC4B8 */
#include "vu0.h"
extern f32 vidcomic_falling_piece_view_radius;
__asm__(".extern D_L35_001DEE90, 4");
extern f32 vidcomic_falling_piece_hit_radius;
__asm__(".extern D_L35_001DEE94, 4");
extern vu0_v4 vidcomic_coll_hit_point;
extern u8 vidcomic_zero_vector[8];
extern u8 *particle_type_textures[];
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);

/* Update of the falling piece a rocket leaves: it spins and falls until it lands or leaves the
   view, then explodes with a sound, damage, sparks and debris and is removed. */
void vidcomic_falling_piece_update(u8 *moby_addr) {
    struct Moby *moby = (struct Moby *)moby_addr;
    s32 state = moby->state;
    VidcomicFallingPiecePvarsUs *pvars = *(VidcomicFallingPiecePvarsUs **)&moby->pvar;
    vu0_v4 temp;
    vu0_v4 gravity_step;
    VidcomicFallingPieceHit hit_record;
    s32 i;
    struct Particle *particle;

    switch (state) {
    case 0:
        moby->rotation.x += pvars->unk_10;
        moby->rotation.y += pvars->unk_14;
        moby->rotation.z += pvars->unk_18;
        qzero(&gravity_step);
        gravity_step.z = pvars->unk_28;
        vec_add_ba(&pvars->unk_00, &pvars->unk_00, &gravity_step);
        vec_add_ba(&moby->position, &moby->position, &pvars->unk_00);
        if ((coll_sphere_push(&moby->position, 0, moby_addr, vidcomic_falling_piece_hit_radius * moby->scale / moby->pclass->scale) != 0 &&
             (vec_sub_ba(&temp, &vidcomic_coll_hit_point, &moby->position), vec3_dot(&temp, &gravity_step) > 0.0f)) ||
            vidcomic_point_in_view(&moby->position, vidcomic_falling_piece_view_radius) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
            damage_record_init(&hit_record, moby, pvars, 1, 0, 20.0f);
            if (pvars->unk_20 != 0) {
                hit_record.flags |= 0x30000;
            }
            ball_damage(&moby->position, 1, moby, &hit_record, vidcomic_falling_piece_hit_radius * moby->scale / moby->pclass->scale);
            for (i = 19; i >= 0; i--) {
                rand_direction(&gravity_step, 0.060000002f, 0.16000001f);
                rand_direction(&temp, 0.0f, 0.016f);
                vec_add_ab(&temp, &temp, &moby->position);
                particle = particle_spawn_spinning_sprite(&temp, &gravity_step, 0x19, rand_int(-3, 3), 0x7FFFF38F, 0x10FFF38F,
                                      147000.0f, 42000.0f, 10.0f, 0);
                if (particle != 0) {
                    particle->texture = rand_below(3) ? particle_type_textures[127][rand_int(1, 3)] : particle_type_textures[53][0];
                    particle->blend = rand_below(2) ? 0x44 : 0x48;
                }
            }
            crate_debris_spawn(moby, 0x3F, vidcomic_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L35_003BC4B8 */

/* localdecomp:start func_L35_003BC828 */
typedef struct {
    vu0_q unk_00;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u8 pad1C[4];
    s32 extra_flags;
    s32 unk_24;
    f32 gravity;
} VidcomicFallingPieceVars;
typedef struct {
    u8 pad0[0x24];
    f32 unk_24;
} VidcomicFallingPieceClass;
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);

/* Spawns a falling piece (class 0x1E16) with the given velocity, scale and gravity and a random
   spin. A non-zero extra_flags makes its damage record carry flags 0x30000. Returns the moby or
   0. */
struct Moby *vidcomic_falling_piece_spawn(vu0_q *pos, vu0_q *velocity, f32 scale, s32 extra_flags, f32 gravity) {
    struct Moby *moby = (struct Moby *)moby_spawn(0x1E16, 0x80);
    VidcomicFallingPieceVars *pvars;

    if (moby == 0) {
        return 0;
    }
    *(u8 *)&moby->update_dist = 0xFF;
    *(s16 *)&moby->draw_dist = 0x40;
    *(f32 *)&moby->scale = scale * (*(VidcomicFallingPieceClass **)&moby->pclass)->unk_24;
    pvars = *(VidcomicFallingPieceVars **)&moby->pvar;
    *(u8 *)&moby->opacity = 0x50;
    *(vu0_q *)&moby->position = *pos;
    pvars->unk_00 = *velocity;
    pvars->extra_flags = extra_flags;
    pvars->gravity = gravity;
    pvars->unk_24 = 3;
    pvars->unk_10 = rand_range(-0.06f, 0.06f);
    pvars->unk_14 = rand_range(-0.06f, 0.06f);
    pvars->unk_18 = rand_range(-0.06f, 0.06f);
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L35_003BC828 */
