#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00425A10 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00425A10;
typedef struct { u8 r, g, b; } GatlingRingColor;
typedef struct {
    u8 p0[0x230]; s32 target;
    u8 p234[0x23C - 0x234]; s32 ring_alpha;
    u8 p240[0x2A0 - 0x240]; s32 idle;
} GatlingRingVars;
typedef struct {
    u8 p0[0x10]; V4_00425A10 pos;
    u8 p20[0x68 - 0x20]; GatlingRingVars *vars;
    u8 p6C[0xBE - 0x6C]; u8 bBE;
    u8 pBF[0xC0 - 0xBF]; u8 fC0[0x10];
} GatlingRingMoby;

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
void gatling_turret_range_ring_draw(GatlingRingMoby *moby) {
    V4_00425A10 basis[4];
    GatlingRingColor first_color;
    GatlingRingColor second_color;
    GatlingRingVars *pvar;
    f32 spin;

    spin = gatling_turret_ring_scroll + gatling_turret_ring_scroll_speed;
    pvar = moby->vars;
    gatling_turret_ring_scroll = spin;
    if (spin >= 7.0f) {
        gatling_turret_ring_scroll = spin - 7.0f;
    }
    copy_memory_aligned(basis, moby->fC0, 0x30);
    basis[3] = moby->pos;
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
    if (moby->bBE & 8) {
        first_color.r = 0xFF;
        first_color.b = 0x80;
        second_color.r = 0xFF;
        second_color.b = 0x80;
    }
    fx_ring_fan(basis, gatling_turret_ring_texture_0, gatling_turret_ring_scroll, (pvar->ring_alpha << 24) | (first_color.b << 16) | (first_color.g << 8) | first_color.r, gatling_turret_ring_count, 1);
    fx_ring_fan(basis, gatling_turret_ring_texture_1, gatling_turret_ring_scroll, (pvar->ring_alpha << 24) | (second_color.b << 16) | (second_color.g << 8) | second_color.r, gatling_turret_ring_count, 1);
}
/* localdecomp:end func_L40_00425A10 */
