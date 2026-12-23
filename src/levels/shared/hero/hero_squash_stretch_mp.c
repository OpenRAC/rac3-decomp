#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} HeroHistoryView;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} HeroWallGravityView;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);

/* localdecomp:start func_L39_00631E90 */
#include "vu0.h"
/* log:
 * v1: one volatile block per VU0 sequence (form 3), file flags: 25 diff (s/i registers swapped,
 *     and retail puts `move $a0` between the vsub and its sqc2).
 * v2: vec_sub_ba / vec_add_ab of vu0.h (j-form) with --flags=-mvu0-use-vf0-vf2: MATCH.
 * v3: form 3 with the sqc2 split into its own statement, file flags: 25 diff.
 */
typedef struct {
    f32 m[3][4];
} HeroScaleMatrix;

extern void mat3_identity(void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);
extern f32 approach_float(f32 *, f32, f32);

/* While the flag at +0x2488 is set, applies the hero's scale vector (+0xF0) in his own frame to
   his body moby and his attached mobys, then eases the scale back to 1 and clears the flag once
   it arrives. */
void hero_squash_stretch_mp(u8 *hero) {
    HeroScaleMatrix scale_matrix;
    Vec4 scale;
    HeroScaleMatrix world_scale;
    Vec4 offset;
    s32 i;
    s32 j;

    if (*(s16 *)(hero + 0x2488) == 0) {
        return;
    }
    mat3_identity(&scale_matrix);
    scale.q = *(u128_t *)(hero + 0xF0);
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
    matrix_multiply(&world_scale, &scale_matrix, hero + 0x60);
    matrix_multiply(&world_scale, hero + 0x20, &world_scale);
    matrix_multiply((u8 *)*(s32 *)(hero + 0x2524) + 0xC0, (u8 *)*(s32 *)(hero + 0x2524) + 0xC0, &scale_matrix);
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            u8 *moby = *(u8 **)(hero + i * 0x50 + 0x450);
            if (j == 1) {
                moby = *(u8 **)(hero + i * 0x50 + 0x454);
            }
            if (moby != 0) {
                matrix_multiply(moby + 0xC0, &world_scale, moby + 0xC0);
                vec_sub_ba(&offset, moby + 0x10, hero + 0xA0);
                vec_rotate_by_matrix(offset.f, offset.f, (u8 *)&world_scale);
                vec_add_ab(moby + 0x10, &offset, hero + 0xA0);
            }
        }
    }
    if (*(f32 *)(hero + 0xF0) == 1.0f && *(f32 *)(hero + 0xF4) == 1.0f && *(f32 *)(hero + 0xF8) == 1.0f) {
        *(s16 *)(hero + 0x2488) = 0;
    }
    approach_float((f32 *)(hero + 0xF0), 1.0f, 0.0800000057f);
    approach_float((f32 *)(hero + 0xF4), 1.0f, 0.0800000057f);
    approach_float((f32 *)(hero + 0xF8), 1.0f, 0.0800000057f);
}
/* localdecomp:end func_L39_00631E90 */
