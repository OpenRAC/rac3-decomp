#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/render/mortar_shell_draw_marker.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D48D0 */
/* Adapted from `mortar_shell_draw_marker`, the level 6 sibling. */
typedef struct MortarMarkerUv { f32 u, v; } MortarMarkerUv;
typedef struct MortarMarkerQuad {
    u8 vertices[0x50];
    MortarMarkerUv uv[4];
    unsigned long regs[4];
} MortarMarkerQuad;
typedef struct MortarMarkerContext { u8 bytes[0x40]; } MortarMarkerContext;
typedef struct MortarMarkerVars { s32 timer; } MortarMarkerVars;
typedef struct MortarMarkerShell {
    u8 pad0[0x20]; u8 state;
    u8 pad21[0x47]; MortarMarkerVars *data;
    u8 pad6C[0x3E]; s16 type;
    u8 padAC[0x44]; f32 angle;
} MortarMarkerShell;
extern f32 mortar_marker_uvs_u[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE7C8, 32");
extern f32 mortar_marker_uvs_v[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE7CC, 28");
extern void mat4_identity(MortarMarkerContext *);
extern unsigned long fx_tex0(s32);
extern void quad_set_blended_color(u8 *a0, s32 a1, s32 a2, f32 f);
extern void quad_set_rotated_corners(u8 *a0, u8 *a1, f32 scale, f32 angle);
extern void fx_quad_draw(MortarMarkerQuad *, MortarMarkerContext *, s32);
extern void quad_set_color(s32 arg0, s32 arg1);
/* Draws the landing marker of a mortar shell: textured quads that close in, pulse and turn red
   while the marker state runs, then stay red while the shell is on its way down. */
void mortar_shell_draw_marker(MortarMarkerShell *moby) {
    MortarMarkerQuad quad;
    MortarMarkerContext transform;
    MortarMarkerVars *pvars;
    f32 progress, blend, fade;
    s32 i;
    if (!moby || moby->state == 0xFE || moby->state == 0xFD) return;
    if (moby->type != 0x1C81) return;
    pvars = moby->data;
    if (moby->state < 3) return;
    if (moby->state == 3) progress = 1.0f - (f32)pvars->timer / 60.0f;
    else progress = 1.0f;
    mat4_identity(&transform);
    quad.regs[1] = fx_tex0(0x27);
    quad.regs[2] = 0xFF9000000260UL;
    quad.regs[3] = 0x8000000044UL;
    quad.regs[0] = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = mortar_marker_uvs_u[i * 2];
        quad.uv[i].v = mortar_marker_uvs_v[i * 2];
    }
    switch (moby->state) {
    case 3:
        if (progress >= 0.0f && progress < 0.5f) {
            blend = (progress - 0.0f) * 2.0f;
            quad_set_blended_color((u8 *)&quad, 0x20A0A0A0, 0x80A0A0A0, blend);
            fade = 1.0f - blend;
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + fade * 0.8f * 0.5f, moby->angle + fade * 0.7853981852531433f);
            fx_quad_draw(&quad, &transform, 0);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f - fade * 0.8f * 0.5f, moby->angle + fade * -0.7853981852531433f);
            fx_quad_draw(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 0.9f) {
            blend = (progress - 0.5f) / 0.3999999761581421f;
            quad_set_blended_color((u8 *)&quad, 0x60A0A0A0, 0x00A0A0A0, blend);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.05f, moby->angle);
            fx_quad_draw(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 1.0f) {
            blend = (progress - 0.5f) * 2.0f;
            quad_set_blended_color((u8 *)&quad, 0x80FFFFFF, 0x00808080, blend);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f + blend * 0.8f * 0.25f, moby->angle + blend * 0.2617993950843811f);
            fx_quad_draw(&quad, &transform, 0);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f - blend * 0.8f * 0.25f, moby->angle + blend * -0.2617993950843811f);
            fx_quad_draw(&quad, &transform, 0);
        }
        if (progress >= 0.5f && progress < 0.7f) {
            quad_set_blended_color((u8 *)&quad, 0x10808080, 0x800000FF, (progress - 0.5f) / 0.19999998807907104f);
            quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f, moby->angle);
            fx_quad_draw(&quad, &transform, 0);
        }
        if (progress < 0.7f) break;
    case 4:
    case 5:
        quad_set_color((s32)&quad, 0x800000FF);
        quad_set_rotated_corners((u8 *)pvars, (u8 *)&quad, 0.8f, moby->angle);
        fx_quad_draw(&quad, &transform, 0);
        break;
    }
}
/* localdecomp:end func_L07_003D48D0 */

/* localdecomp:start func_L07_003D4DB8 */
typedef struct { s32 id; u8 pad4[4]; u8 stage; u8 pad9[0x24 - 9]; s32 index; f32 progress; } PetalLiftVars;
extern u8 *annihilation_moby_base[] __attribute__((section(".sdata")));
extern void petal_lift_init(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(u8 *, s32);
extern s32 arena_challenge_result(s32);
extern void petal_lift_pose(u8 *);

/* Update for a five-segment mechanism that opens and then raises a linked moby. vars->stage is
   the requested position (1, 2 or 3); states 4 to 7 move progress between the positions 0, 1 and
   2. */
void petal_lift_update(u8 *moby) {
    PetalLiftVars *pvars;
    petal_lift_init(moby);
    pvars = *(PetalLiftVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        if (pvars->stage >= 2) moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (pvars->stage >= 3) moby_set_state(moby, 6, -1);
        if (pvars->stage < 2) moby_set_state(moby, 5, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) moby_set_triggered(annihilation_moby_base[0] + (pvars->index << 8), 1);
        if (arena_challenge_result(pvars->id) != 4) moby_set_triggered(annihilation_moby_base[0] + (pvars->index << 8), 0);
        if (pvars->stage < 3) {
            moby_set_triggered(annihilation_moby_base[0] + (pvars->index << 8), 0);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 4:
        pvars->progress += 0.012f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        petal_lift_pose(moby);
        break;
    case 5:
        pvars->progress -= 0.012f;
        if (pvars->progress <= 0.0f) {
            pvars->progress = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        petal_lift_pose(moby);
        break;
    case 6:
        pvars->progress += 0.012f;
        if (pvars->progress >= 2.0f) {
            pvars->progress = 2.0f;
            moby_set_state(moby, 3, -1);
        }
        petal_lift_pose(moby);
        break;
    case 7:
        pvars->progress -= 0.012f;
        if (pvars->progress <= 1.0f) {
            pvars->progress = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        petal_lift_pose(moby);
        break;
    }
}
/* localdecomp:end func_L07_003D4DB8 */
