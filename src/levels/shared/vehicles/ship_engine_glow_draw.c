#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L01_004ACF48 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    struct { f32 x, y; } uv[4];
    long unk_70, tex0, unk_80, unk_88;
} S_4ACF48;
__asm__(".extern D_L01_001D99A0, 8");
extern f32 ship_engine_glow_uvs[2];
__asm__(".extern D_L01_001D99C0, 4");
extern s32 ship_engine_glow_count;
__asm__(".extern D_L01_001D99D0, 8");
extern f32 ship_engine_glow_corners[2];
extern f32 ship_engine_glow_uv_v[2];
extern u8 ship_engine_glow_points[];
extern long fx_tex0(s32);
extern void moby_joint_matrix(void *, s32, void *);
extern s32 rand_below(s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} ShipEngineGlowDrawGlow;


/*
 * Draws a set of small glow quads attached to joint 1 of the object (probably the ship's engines),
 * with size and opacity from its byte plus a random flicker.
 */
void ship_engine_glow_draw(struct ShipEngineGlowShip *ship) {
    S_4ACF48 quad;
    vu0_v4 joint[4];
    s32 glow_count;
    s32 j;
    s32 i;
    s32 q;
    s32 intensity;
    ShipEngineGlowDrawGlow *glow;
    u8 *glows;
    s32 color;
    f32 size;

    glow_count = ship_engine_glow_count;
    glows = ship_engine_glow_points;
    quad.tex0 = fx_tex0(5);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x8000000048L;
    quad.unk_70 = 0;
    for (q = 0; q < 4; q++) {
        quad.uv[q].x = ship_engine_glow_uvs[q * 2];
        quad.uv[q].y = ship_engine_glow_uv_v[q * 2];
    }
    moby_joint_matrix(ship, 1, joint);
    for (j = 0; j < glow_count; j++) {
        intensity = ship->intensity;
        if (ship->unk_B2 != 0) {
            intensity += rand_below(ship->unk_B2);
        }
        glow = (u8 *)(j * 16 + (s32)glows);
        color = (intensity << 24) | 0x2058B0;
        size = (f32)intensity * (glow->unk_0C / 40.0f);
        for (i = 0; i < 4; i++) {
            quad.c[i] = color;
            vec_scale(&quad.m[i], ship_engine_glow_corners + i * 4, size);
            vec_add_ba(&quad.m[i], &quad.m[i], glows + j * 16);
            vec_rotate_by_matrix(&quad.m[i], &quad.m[i], joint);
            vec_add_ab(&quad.m[i], &quad.m[i], &joint[3]);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_004ACF48 */
