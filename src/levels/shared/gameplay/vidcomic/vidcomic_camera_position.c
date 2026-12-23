#include "common.h"
#include "vu0.h"

/* declared by functions of L30_003A8D68.c, which this file was cut from */
extern s32 D_L30_001DEAB0;
extern s32 D_L30_001DEAB4;
extern vu0_q D_L30_002A2560[];

/* localdecomp:start func_L30_003A8E10 */
__asm__(".extern D_L30_001DEAB0, 4");
__asm__(".extern D_L30_001DEAB4, 4");
__asm__(".extern D_L30_001DEAD8, 4");
__asm__(".extern D_L30_001DEAB8, 4");
__asm__(".extern D_L30_001DEABC, 4");
__asm__(".extern D_L30_001DEAC0, 4");
__asm__(".extern D_L30_001DEAC4, 4");
__asm__(".extern D_L30_001DEAC8, 4");
__asm__(".extern D_L30_001DEACC, 4");
__asm__(".extern D_L30_001DF2C0, 4");
extern u8 D_001A4BE0[], D_001A4C60[];
extern s32 D_L30_001DF2C0;
extern f32 D_L30_001DEAD8, D_L30_001DEAC8, D_L30_001DEAC4, D_L30_001DEACC, D_L30_001DEAB8, D_L30_001DEABC, D_L30_001DEAC0;
extern f32 D_L30_001E1BC4, D_L30_001E1BC0, D_L30_001E1BCC, D_L30_001E1BC8;
typedef struct {
    s32 shape_group;
    u8 pad[0x18];
    f32 weight;
} Row_003A8E10;

typedef struct {
    vu0_v4 pos;
    vu0_v4 acc;
    f32 vel[3];
    f32 total_weight;
    Row_003A8E10 rows[32];
} State_003A8E10;

/* Computes the vid-comic camera position: blends the positions of the camera zones the hero is
   in by depth and weight, springs towards the result, keeps the hero within the view's margins,
   applies an optional override moby and one-shot x and z limits, and writes it to both vectors. */
void func_L30_003A8E10(u8 *moby, vu0_v4 *out, vu0_v4 *input, u8 *override_moby) {
    extern s32 func_L01_00456500(void *, s32);
    extern s32 func_L30_0034D8D8(void *, f32);
    extern void func_L30_003A9508(void *, void *, void *);
    extern f32 func_L30_003A9928(s32, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_004482A0(void *, void *, f32, f32, f32, f32);
    extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_L30_0034DA70(s32, f32, f32, f32);
    vu0_v4 original, zone_pos, shift;
    f32 min_x, max_x, min_z, max_z, inner_min_x, inner_max_x, inner_min_z, inner_max_z;
    u8 *hero = D_001A4BE0;
    State_003A8E10 *state = *(State_003A8E10 **)(moby + 0x68);
    s32 i, j, k;

    *out = *input;
    state->total_weight = 0;
    original = *input;
    if (*(s32 *)(hero + 0x25c4) == 159 || *(s32 *)(hero + 0x25c4) == 161 || *(s32 *)(hero + 0x25c4) == 160) return;
    for (i = 0; i < 32; i++) {
        if (state->rows[i].shape_group != -1 && func_L01_00456500(D_001A4C60, state->rows[i].shape_group) && state->rows[i].weight > 0.0f) {
            f32 weight, blend;
            func_L30_003A9508(&state->rows[i], &zone_pos, &D_L30_002A2560[i]);
            weight = state->rows[i].weight * func_L30_003A9928(state->rows[i].shape_group, D_001A4C60);
            blend = weight / (weight + state->total_weight);
            func_0038CE20(&zone_pos, &zone_pos, blend);
            func_0038CE20(&state->acc, &state->acc, 1.0f - blend);
            vec_add_ab(&state->acc, &state->acc, &zone_pos);
            state->total_weight += weight;
        }
    }
    for (i = 0; i < 32; i++) {
        /* Zones the hero is outside of follow the current blend, so entering one does not jump. */
        if (state->rows[i].shape_group != -1 && !func_L01_00456500(D_001A4C60, state->rows[i].shape_group)) {
            D_L30_002A2560[i] = *(vu0_q *)&state->acc;
        }
    }
    if (!func_L30_0034D8D8(D_001A4C60, D_L30_001DEAD8) || D_L30_001DF2C0 < 20) {
        *out = state->acc;
        state->vel[0] = 0; state->vel[1] = 0; state->vel[2] = 0;
    } else {
        func_L01_004482A0(&out->x, &state->vel[0], state->acc.x, D_L30_001DEAC8, D_L30_001DEAC4, D_L30_001DEACC);
        func_L01_004482A0(&out->y, &state->vel[1], state->acc.y, D_L30_001DEAC8, D_L30_001DEAC4, D_L30_001DEACC);
        func_L01_004482A0(&out->z, &state->vel[2], state->acc.z, D_L30_001DEAC8, D_L30_001DEAC4, D_L30_001DEACC);
    }
    if (D_L30_001DEAB0 && D_L30_001DF2C0 > 20) {
        f32 x, z, scale;
        u8 *hero = D_001A4BE0;
        func_L30_0034CDC0(&min_x, &max_x, &min_z, &max_z, D_L30_001DEAB8);
        func_L30_0034CDC0(&inner_min_x, &inner_max_x, &inner_min_z, &inner_max_z, D_L30_001DEABC);
        x = out->x - (inner_min_x + inner_max_x) * 0.5f;
        z = out->z - (inner_min_z + inner_max_z) * 0.5f;
        min_x += x; max_x += x; inner_min_x += x; inner_max_x += x; min_z += z; max_z += z; inner_min_z += z; inner_max_z += z;
        zone_pos = *out;
        if (*(f32 *)(hero + 0x80) < min_x) {
            scale = 1.0f + (D_L30_001DEAC0 - 1.0f) * func_L30_0034DA70(0, *(f32 *)(hero + 0x80), inner_min_x, min_x);
            func_L01_004482A0(&out->x, &state->vel[0], out->x - (min_x - *(f32 *)(hero + 0x80)), scale * D_L30_001DEAC8, D_L30_001DEAC4, scale * D_L30_001DEACC);
        }
        if (*(f32 *)(hero + 0x88) < min_z && *(f32 *)(hero + 0x2f8) > 2.0f && *(s32 *)(hero + 0x25c4) != 161) {
            scale = 1.0f + (D_L30_001DEAC0 - 1.0f) * func_L30_0034DA70(0, *(f32 *)(hero + 0x88), inner_min_z, min_z);
            func_L01_004482A0(&out->z, &state->vel[2], out->z - (min_z - *(f32 *)(hero + 0x88)), scale * D_L30_001DEAC8, D_L30_001DEAC4, scale * D_L30_001DEACC);
        }
        {
        u8 *hero = D_001A4BE0;
        if (max_x < *(f32 *)(hero + 0x80)) {
            scale = 1.0f + (D_L30_001DEAC0 - 1.0f) * func_L30_0034DA70(1, *(f32 *)(hero + 0x80), max_x, inner_max_x);
            func_L01_004482A0(&out->x, &state->vel[0], out->x + (*(f32 *)(hero + 0x80) - max_x), scale * D_L30_001DEAC8, D_L30_001DEAC4, scale * D_L30_001DEACC);
        }
        if (*(f32 *)(hero + 0x88) > max_z) {
            scale = 1.0f + (D_L30_001DEAC0 - 1.0f) * func_L30_0034DA70(1, *(f32 *)(hero + 0x88), max_z, inner_max_z);
            func_L01_004482A0(&out->z, &state->vel[2], out->z + (*(f32 *)(hero + 0x88) - max_z), scale * D_L30_001DEAC8, D_L30_001DEAC4, scale * D_L30_001DEACC);
        }
        }
        vec_sub_ba(&shift, out, &zone_pos);
        for (k = 0; k < 32; k++) {
            if (state->rows[k].shape_group != -1 && func_L01_00456500(D_001A4C60, state->rows[k].shape_group)) {
                vec_add_ab(&D_L30_002A2560[k], &D_L30_002A2560[k], &shift);
            }
        }
    }
    if (D_L30_001DEAB4 && override_moby && *(u8 **)(override_moby + 0x68)) {
        *out = *(vu0_v4 *)(*(u8 **)(override_moby + 0x68) + 0xc0);
        state->vel[0] = 0; state->vel[1] = 0; state->vel[2] = 0;
    }
    if (D_L30_001E1BC4 > 0.0f) { if (out->x < D_L30_001E1BC4) out->x = D_L30_001E1BC4; D_L30_001E1BC4 = 0.0f; }
    if (D_L30_001E1BC0 > 0.0f) { if (out->x > D_L30_001E1BC0) out->x = D_L30_001E1BC0; D_L30_001E1BC0 = 0.0f; }
    if (D_L30_001E1BCC > 0.0f) { if (out->z < D_L30_001E1BCC) out->z = D_L30_001E1BCC; D_L30_001E1BCC = 0.0f; }
    if (D_L30_001E1BC8 > 0.0f) { if (out->z > D_L30_001E1BC8) out->z = D_L30_001E1BC8; D_L30_001E1BC8 = 0.0f; }
    *input = *out;
    state->pos = *(vu0_v4 *)D_001A4C60;
}
/* localdecomp:end func_L30_003A8E10 */
