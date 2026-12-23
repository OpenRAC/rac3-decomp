#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} S_Sub_003BC958;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    S_Sub_003BC958 *f68;
} VidcomicAnnouncerMoby;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    s16 f70;
    u8 pad2[4];
    s16 f76;
    u8 pad3[0x1C];
    s32 f94;
    s16 f98;
    u8 pad4[4];
    s16 f9E;
} VidcomicSoundStreamState;

/* localdecomp:start func_L35_003BC4B8 */
#include "vu0.h"
typedef struct {
    vu0_v4 v0;
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    s32 w20;
    u8 pad24[4];
    f32 f28;
} P_003BC4B8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[3];
    u8 *p24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    P_003BC4B8 *p68;
    u8 pad6C[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} M_003BC4B8;
typedef struct {
    u8 pad0[0x14];
    s32 flags;
    u8 pad18[0x18];
} VidcomicFallingPieceHit;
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
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);

/* Update of the falling piece a rocket leaves: it spins and falls until it lands or leaves the
   view, then explodes with a sound, damage, sparks and debris and is removed. */
void vidcomic_falling_piece_update(u8 *moby_addr) {
    M_003BC4B8 *moby = (M_003BC4B8 *)moby_addr;
    s32 state = moby->b20;
    P_003BC4B8 *pvars = moby->p68;
    vu0_v4 temp;
    vu0_v4 gravity_step;
    VidcomicFallingPieceHit hit_record;
    s32 i;
    u8 *particle;

    switch (state) {
    case 0:
        moby->fF0 += pvars->f10;
        moby->fF4 += pvars->f14;
        moby->fF8 += pvars->f18;
        qzero(&gravity_step);
        gravity_step.z = pvars->f28;
        vec_add_ba(&pvars->v0, &pvars->v0, &gravity_step);
        vec_add_ba(&moby->pos, &moby->pos, &pvars->v0);
        if ((coll_sphere_push(&moby->pos, 0, moby_addr, vidcomic_falling_piece_hit_radius * moby->f2C / *(f32 *)(moby->p24 + 0x24)) != 0 &&
             (vec_sub_ba(&temp, &vidcomic_coll_hit_point, &moby->pos), vec3_dot(&temp, &gravity_step) > 0.0f)) ||
            vidcomic_point_in_view(&moby->pos, vidcomic_falling_piece_view_radius) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
            damage_record_init(&hit_record, moby, pvars, 1, 0, 20.0f);
            if (pvars->w20 != 0) {
                hit_record.flags |= 0x30000;
            }
            ball_damage(&moby->pos, 1, moby, &hit_record, vidcomic_falling_piece_hit_radius * moby->f2C / *(f32 *)(moby->p24 + 0x24));
            for (i = 19; i >= 0; i--) {
                rand_direction(&gravity_step, 0.060000002f, 0.16000001f);
                rand_direction(&temp, 0.0f, 0.016f);
                vec_add_ab(&temp, &temp, &moby->pos);
                particle = particle_spawn_spinning_sprite(&temp, &gravity_step, 0x19, rand_int(-3, 3), 0x7FFFF38F, 0x10FFF38F,
                                      147000.0f, 42000.0f, 10.0f, 0);
                if (particle != 0) {
                    particle[2] = rand_below(3) ? particle_type_textures[127][rand_int(1, 3)] : particle_type_textures[53][0];
                    particle[3] = rand_below(2) ? 0x44 : 0x48;
                }
            }
            func_L01_00451FE0(moby, 0x3F, vidcomic_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L35_003BC4B8 */

/* localdecomp:start func_L35_003BC828 */
typedef struct {
    vu0_q v0;
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    f32 f28;
} VidcomicFallingPieceVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} VidcomicFallingPieceClass;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[3];
    u8 f23;
    VidcomicFallingPieceClass *f24;
    u8 pad28[4];
    f32 f2C;
    u8 f30;
    u8 pad31;
    s16 f32_;
    u8 pad34[0x34];
    VidcomicFallingPieceVars *f68;
} VidcomicFallingPieceMoby;
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);

/* Spawns a falling piece (class 0x1E16) with the given velocity, scale and gravity and a random
   spin. A non-zero extra_flags makes its damage record carry flags 0x30000. Returns the moby or
   0. */
VidcomicFallingPieceMoby *vidcomic_falling_piece_spawn(vu0_q *pos, vu0_q *velocity, f32 scale, s32 extra_flags, f32 gravity) {
    VidcomicFallingPieceMoby *moby = (VidcomicFallingPieceMoby *)moby_spawn(0x1E16, 0x80);
    VidcomicFallingPieceVars *pvars;

    if (moby == 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32_ = 0x40;
    moby->f2C = scale * moby->f24->f24;
    pvars = moby->f68;
    moby->f23 = 0x50;
    moby->pos = *pos;
    pvars->v0 = *velocity;
    pvars->f20 = extra_flags;
    pvars->f28 = gravity;
    pvars->f24 = 3;
    pvars->f10 = rand_range(-0.06f, 0.06f);
    pvars->f14 = rand_range(-0.06f, 0.06f);
    pvars->f18 = rand_range(-0.06f, 0.06f);
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L35_003BC828 */
