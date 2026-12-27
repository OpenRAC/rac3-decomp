#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);

/* localdecomp:start func_L39_00631E90 */
#include "vu0.h"

extern void mat3_identity(void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern f32 approach_float(f32 *, f32, f32);


/*
 * While the flag is set, applies the hero's scale vector in his own frame to his body moby and his
 * attached mobys, then eases the scale back to 1 and clears the flag once it arrives.
 */
void hero_squash_stretch_mp(struct MpHero *hero) {
    HeroScaleMatrix scale_matrix;
    GatlingVec4 scale;
    HeroScaleMatrix world_scale;
    GatlingVec4 offset;
    s32 i;
    s32 j;

    if (hero->unk_2488 == 0) {
        return;
    }
    mat3_identity(&scale_matrix);
    scale.q = *(vu0_q *)&hero->unk_F0;
    if (scale.f[0] < 0.0f) {
        scale.f[0] = 0.0f;
    }
    if (scale.f[1] < 0.0f) {
        scale.f[1] = 0.0f;
    }
    if (scale.f[2] < 0.0f) {
        scale.f[2] = 0.0f;
    }
    vec_set_length(scale_matrix.m[0], scale_matrix.m[0], scale.f[0]);
    vec_set_length(scale_matrix.m[1], scale_matrix.m[1], scale.f[1]);
    vec_set_length(scale_matrix.m[2], scale_matrix.m[2], scale.f[2]);
    matrix_multiply(&world_scale, &scale_matrix, &hero->inverse_matrix);
    matrix_multiply(&world_scale, &hero->matrix_x, &world_scale);
    matrix_multiply(hero->body_moby->matrix, hero->body_moby->matrix, &scale_matrix);
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            struct Moby *moby = *(u8 **)&((struct MpHero *)((u8 *)hero + i * 0x50))->item_moby;
            if (j == 1) {
                moby = *(u8 **)&((struct MpHero *)((u8 *)hero + i * 0x50))->unk_454;
            }
            if (moby != 0) {
                matrix_multiply(moby->matrix, &world_scale, moby->matrix);
                vec_sub_ba(&offset, &moby->position, &hero->position);
                vec_rotate_by_matrix(offset.f, offset.f, (u8 *)&world_scale);
                vec_add_ab(&moby->position, &offset, &hero->position);
            }
        }
    }
    if (hero->unk_F0.x == 1.0f && hero->unk_F0.y == 1.0f && hero->unk_F0.z == 1.0f) {
        hero->unk_2488 = 0;
    }
    approach_float(&hero->unk_F0.x, 1.0f, 0.0800000057f);
    approach_float(&hero->unk_F0.y, 1.0f, 0.0800000057f);
    approach_float(&hero->unk_F0.z, 1.0f, 0.0800000057f);
}
/* localdecomp:end func_L39_00631E90 */
