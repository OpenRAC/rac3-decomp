#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_00448CC0 */
/* Packs four color channels given as 0 to 1 floats into an RGBA word, red in the lowest byte. */
u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a) {
    u32 green_bits = ((s32)(g * 255.0f) & 0xff) << 8;
    return ((s32)(r * 255.0f) & 0xff) | green_bits | (((s32)(b * 255.0f) & 0xff) << 16) | (((s32)(a * 255.0f) & 0xff) << 24);
}
/* localdecomp:end func_L01_00448CC0 */

/* localdecomp:start func_L01_00448D28 */
/* Swaps pairs of three values according to mask: bit 0 the first and second, bit 1 the second
   and third, bit 2 the third and first, in that order. From rac2-decomp's func_002AAF40. */
void swap_color_channel_words(int *first, int *second, int *third, int mask) {
    int x, y;
    if (mask & 1) { x = *second; y = *first; *first = x; *second = y; }
    if (mask & 2) { x = *third; y = *second; *second = x; *third = y; }
    if (mask & 4) { x = *first; y = *third; *third = x; *first = y; }
}
/* localdecomp:end func_L01_00448D28 */

/* localdecomp:start func_L01_00448D88 */
extern void swap_color_channel_words(s32 *r, s32 *g, s32 *b, s32 a3);
/* Returns an RGBA color with its red, green and blue swapped as the mask says; alpha is kept. */
u32 colour_swap_channels(u32 colour, s32 mask) {
    s32 r;
    s32 g;
    s32 b;
    u32 a;
    if (mask == 0) {
        return colour;
    }
    r = colour & 0xff;
    g = (s32)(colour & 0xff00) >> 8;
    b = (colour >> 16) & 0xff;
    a = colour >> 24;
    swap_color_channel_words(&r, &g, &b, mask);
    return (a << 24) | (b << 16) | (g << 8) | r;
}
/* localdecomp:end func_L01_00448D88 */

/* localdecomp:start func_L01_00448E10 */
extern void vec_set_length(f32 *, f32 *, f32);
/* Normalizes the three columns of a matrix's 3x3 part in place. */
void mat3_normalize_columns(f32 (*matrix)[4]) {
    f32 column[4] __attribute__((aligned(16)));
    s32 i;
    s32 j;
    for (i = 0; i < 3; i++) {
        column[3] = 0.0f;
        for (j = 0; j < 3; j++) {
            column[j] = matrix[j][i];
        }
        vec_set_length(column, column, 1.0f);
        for (j = 0; j < 3; j++) {
            matrix[j][i] = column[j];
        }
    }
}
/* localdecomp:end func_L01_00448E10 */

/* localdecomp:start func_L01_00448EC0 */
extern void matrix_transpose_rotation(void *, s32);
extern void vec4_transform(void *, void *, void *);

/* Returns one component (axis) of the offset from a0 to a2, expressed through the matrix built
   from a1. */
f32 vec_local_axis_offset(f32 *origin, s32 matrix, f32 *point, s32 axis) {
    vu0_v4 offset;
    vu0_v4 local;
    vu0_v4 v;
    vu0_v4 u[3];
    f32 *p = (f32 *)&local;

    vec_sub_ab(&offset, point, origin);
    matrix_transpose_rotation(&v, matrix);
    vec4_transform(&local, &offset, &v);
    return p[axis];
}
/* localdecomp:end func_L01_00448EC0 */

/* localdecomp:start func_L01_00448F30 */
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Writes vector less amount times its component along axis, so amount 1 flattens it onto the
   plane with that normal. */
void vec_remove_axis_component(vu0_v4 *out, vu0_v4 *vector, f32 *axis, f32 amount) {
    vu0_v4 scaled;
    vu0_v4 direction;
    f32 along;
    vec_set_length((f32 *)&direction, axis, 1.0f);
    along = vec3_dot(&direction, vector);
    vec_scale(&scaled, &direction, along * amount);
    vec_sub_ab(out, vector, &scaled);
}
/* localdecomp:end func_L01_00448F30 */

/* localdecomp:start func_L01_00448FB8 */
/* Returns the word at pvar +0x14 of a moby that has pvars and mode flag 0x20, else 0. */
s32 moby_linked_moby_ref(struct Moby *moby) {
    struct MobyLinkedMobyRefVars *pvars;
    if (moby == 0 || (pvars = moby->pvar) == 0 || !(moby->mode_flags & 0x20)) {
        return 0;
    }
    return pvars->unk_14;
}
/* localdecomp:end func_L01_00448FB8 */

/* localdecomp:start func_L01_00448FF0 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 v;
} Info;
typedef struct {
    /* 0x00 */ u8 pad[0x34];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 pad36[0x68 - 0x36];
    /* 0x68 */ Info *info;
} Obj;

/*
 * Returns the word of the moby's pvar header when mode flag 0x20 is set, else 0 (also for no
 * moby). From rac4-decomp's func_00476660.
 */
s32 moby_reaction_vars(Obj *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return moby->info->v;
    }
    return 0;
}
/* localdecomp:end func_L01_00448FF0 */

/* localdecomp:start func_L01_00449020 */
/* Returns the targeting block (pvar +0x0C) of a moby with mode flag 0x20, else 0. */
s32 moby_target_info(struct Moby *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->mode_flags & 0x20) {
        return ((struct MobyPoolLinkVars2 *)moby->pvar)->unk_0C;
    }
    return 0;
}
/* localdecomp:end func_L01_00449020 */

/* localdecomp:start func_L01_00449050 */
/* Returns the block at pvar +0x2C of a moby with mode flag 0x20, probably its link in the
   per-class object pools, else 0. */
s32 moby_pool_link(struct Moby *moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby->mode_flags & 0x20) {
        return ((struct MobyPoolLinkVars2 *)moby->pvar)->unk_2C;
    }
    return 0;
}
/* localdecomp:end func_L01_00449050 */

LINKER_REMNANT("asm/levels", func_L01_00449080);
