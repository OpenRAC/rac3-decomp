#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `func_L01_004AC618` in src/levels/shared/vehicles/ship_update.c. Constants
 * changed from PAL to NTSC-U: 126 -> 151.
 */
/* localdecomp:start func_L01_004A8C28 */
/* localdecomp:start func_L01_004A8C28 */
#include "vu0.h"
extern s32 D_L01_001D673C_004A8C28;
extern s32 D_L01_001D6694_004A8C28;
extern ShipShadowDrawView D_0016C580_004A8C28;
extern u8 D_L01_001D9970_004A8C28[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9970_004A8C28, 8");
extern f32 D_L01_001D9990_004A8C28[][4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9990_004A8C28, 8");
extern void vec4_scale_us(void *, void *, f32);
extern s32 func_L01_0040D1B8_004A8C28(void *, s32 *, f32);
extern long fx_tex0_us(s32);
extern void restore_draw_environment_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void fx_quad_draw_us(void *, s32, s32);

/* Draws a textured quad on the ground under `obj`, rotated with it and faded by the visibility
   check; probably the ship's shadow. */
void ship_shadow_draw_us(struct ShipShadowRecord *obj)
{
    f32 pos[4];
    ShipShadowQuad quad;
    f32 tmp[4];
    s32 alpha;
    f32 z;
    s32 i;

    if (D_L01_001D673C_004A8C28 != 0) {
        return;
    }
    alpha = 0;
    vec4_scale_us(pos, obj, 0.0009765625f);
    if (func_L01_0040D1B8_004A8C28(pos, &alpha, 32.0f) < 0) {
        return;
    }
    if (D_L01_001D6694_004A8C28 == 6 && D_0016C580_004A8C28.unk_20 == 1
        && D_0016C580_004A8C28.unk_22 >= 0x97) {
        alpha -= D_0016C580_004A8C28.unk_22;
        if (alpha <= 0) {
            return;
        }
    }
    quad.tex0 = fx_tex0_us(0);
    quad.q2 = 0xFF9000000260L;
    quad.q3 = 0x8000000044L;
    quad.q0 = 0;
    restore_draw_environment_us(quad.tag, D_L01_001D9970_004A8C28, 0x20);
    vec_scale_us(tmp, obj, 0.0009765625f);
    z = obj->pos.z + 0.1f;
    if (D_L01_001D6694_004A8C28 == 6 || D_L01_001D6694_004A8C28 == 0 || D_L01_001D6694_004A8C28 == 4) {
        z = raycast_down_height_us(&obj->pos, 0, 0, 0.5f) + 0.1f;
    }
    for (i = 0; i < 4; i++) {
        quad.colors[i] = ((alpha >> 1) << 24) | 0x808080;
        vec_rotate_by_matrix_us(&quad.verts[i], D_L01_001D9990_004A8C28[i], &obj->unk_C0);
        vec_add_ab(&quad.verts[i], &quad.verts[i], &obj->pos);
        quad.verts[i].z = z;
    }
    fx_quad_draw_us(quad.verts, 0, 0);
}
/* localdecomp:end func_L01_004A8C28 */
