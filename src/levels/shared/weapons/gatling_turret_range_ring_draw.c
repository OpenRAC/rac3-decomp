#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00425A10 */
typedef struct {
    /* 0x00 */ u8 r, g, b;
} GatlingRingColor;
typedef struct {
    /* 0x000 */ u8 unk_00[0x230];
    /* 0x230 */ s32 target;
    /* 0x234 */ u8 unk_234[0x23C - 0x234];
    /* 0x23C */ s32 ring_alpha;
    /* 0x240 */ u8 unk_240[0x2A0 - 0x240];
    /* 0x2A0 */ s32 idle;
} GatlingRingVars;

extern f32 gatling_turret_ring_scroll;
extern f32 gatling_turret_ring_scroll_speed;
extern f32 gatling_turret_ring_scale_z;
extern f32 gatling_turret_ring_scale_y;
extern f32 gatling_turret_ring_scale_x;
extern s32 gatling_turret_ring_alpha_max;
extern s32 gatling_turret_ring_alpha_step;
extern s32 gatling_turret_ring_texture_0;
extern s32 gatling_turret_ring_texture_1;
extern s32 gatling_turret_ring_count;
extern GatlingRingColor gatling_turret_ring_base_color[];
extern void copy_memory_aligned(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);

/* Draw hook of a gatling turret: draws two spinning rings round it (fx_ring_fan) that fade in
   while it is idle or has no target (pVar +0x2A0, +0x230) and fade out otherwise. The rings are
   red-tinted for team 0 (+0xBE bit 3). @param moby the turret moby */
void gatling_turret_range_ring_draw(struct Moby *moby) {
    vu0_v4 basis[4];
    GatlingRingColor first_color;
    GatlingRingColor second_color;
    GatlingRingVars *pvar;
    f32 spin;

    spin = gatling_turret_ring_scroll + gatling_turret_ring_scroll_speed;
    pvar = moby->pvar;
    gatling_turret_ring_scroll = spin;
    if (spin >= 7.0f) {
        gatling_turret_ring_scroll = spin - 7.0f;
    }
    copy_memory_aligned(basis, moby->matrix, 0x30);
    basis[3] = moby->position;
    vec_scale(&basis[0], &basis[0], gatling_turret_ring_scale_x);
    vec_scale(&basis[1], &basis[1], gatling_turret_ring_scale_y);
    vec_scale(&basis[2], &basis[2], gatling_turret_ring_scale_z);
    if (pvar->target == 0 || pvar->idle != 0) {
        if (pvar->ring_alpha < gatling_turret_ring_alpha_max) {
            pvar->ring_alpha = pvar->ring_alpha + gatling_turret_ring_alpha_step;
        }
    } else {
        if (pvar->ring_alpha > 0) {
            pvar->ring_alpha = pvar->ring_alpha - gatling_turret_ring_alpha_step;
        }
    }
    if (pvar->ring_alpha > gatling_turret_ring_alpha_max) {
        pvar->ring_alpha = gatling_turret_ring_alpha_max;
    }
    if (pvar->ring_alpha < 0) {
        pvar->ring_alpha = 0;
    }
    first_color = gatling_turret_ring_base_color[0];
    second_color = gatling_turret_ring_base_color[0];
    if (moby->pending_flags & 8) {
        first_color.r = 0xFF;
        first_color.b = 0x80;
        second_color.r = 0xFF;
        second_color.b = 0x80;
    }
    fx_ring_fan(basis, gatling_turret_ring_texture_0, gatling_turret_ring_scroll, (pvar->ring_alpha << 24) | (first_color.b << 16) | (first_color.g << 8) | first_color.r, gatling_turret_ring_count, 1);
    fx_ring_fan(basis, gatling_turret_ring_texture_1, gatling_turret_ring_scroll, (pvar->ring_alpha << 24) | (second_color.b << 16) | (second_color.g << 8) | second_color.r, gatling_turret_ring_count, 1);
}
/* localdecomp:end func_L40_00425A10 */
