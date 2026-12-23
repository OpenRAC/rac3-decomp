#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* declared by functions of L17_003B8B18.c, which this file was cut from */
extern f32 jagged_beam_scroll;
extern f32 jagged_beam_core_width;
extern void jagged_beam_strip_draw(void *, s32, s32, s32, f32, f32, f32);

/* localdecomp:start func_L17_003B8BF8 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 c[4];
    f32 uv[8];
    unsigned long prim, tex, mode, flags;
} JaggedBeamQuad;
extern vu0_v4 jagged_beam_view_position;
extern f32 jagged_beam_core_width;
__asm__(".extern D_L17_001DE5AC, 4");
extern f32 jagged_beam_scroll;
__asm__(".extern D_L17_001DE59C, 4");
extern s32 jagged_beam_core_colour;
__asm__(".extern D_L17_001DE5A4, 4");
extern s32 jagged_beam_halo_colour;
__asm__(".extern D_L17_001DE5A8, 4");
extern s32 D_L17_001DE5D0_003B8BF8;
__asm__(".extern D_L17_001DE5D0_003B8BF8, 4");
extern s32 jagged_beam_halo_texture;
__asm__(".extern D_L17_001DE5D4, 4");
extern long fx_tex0(s32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern void packet_set_gs_register(s32, unsigned long);

/* from rac2-decomp's func_0030D5B8 */
void jagged_beam_strip_draw(void *arg0, s32 alpha, s32 haloAlpha, s32 count, f32 unused, f32 width, f32 extend) {
    vu0_v4 *points = arg0;
    JaggedBeamQuad core, halo;
    vu0_v4 normal, widthVector, eye, tangent, first, last, firstRay, lastRay, toEye, extension;
    f32 length, initialLength, haloLength, firstLength, lastLength;
    s32 i;
    u32 coreColor, haloColor;

    core.tex = fx_tex0(D_L17_001DE5D0_003B8BF8);
    coreColor = jagged_beam_core_colour | (alpha << 24);
    core.flags = 0x8000000048UL;
    core.mode = 0xFF9000000260UL;
    core.prim = 0;
    core.c[3] = coreColor; core.c[2] = coreColor;
    core.c[1] = coreColor; core.c[0] = coreColor;
    halo.tex = fx_tex0(jagged_beam_halo_texture);
    halo.flags = core.flags; halo.mode = core.mode; halo.prim = core.prim;
    haloColor = jagged_beam_halo_colour | (haloAlpha << 24);
    halo.c[3] = haloColor; halo.c[2] = haloColor;
    halo.c[1] = haloColor; halo.c[0] = haloColor;
    halo.uv[0] = 0; halo.uv[1] = 0; halo.uv[2] = 0; halo.uv[3] = 1;
    halo.uv[4] = 1; halo.uv[5] = 0; halo.uv[6] = 1; halo.uv[7] = 1;
    core.uv[0] = jagged_beam_scroll + 0.0f; core.uv[1] = 0; core.uv[2] = jagged_beam_scroll + 0.0f; core.uv[3] = 1;
    core.uv[4] = jagged_beam_scroll + 1.0f; core.uv[5] = 0; core.uv[6] = jagged_beam_scroll + 1.0f; core.uv[7] = 1;
    vec_sub_ab(&eye, points, &jagged_beam_view_position);
    vec_sub_ab(&tangent, points + 1, points);
    vec3_cross(&normal, &tangent, &eye);
    initialLength = vec_length(&normal);
    if (initialLength != 0) initialLength = 1.0f / initialLength;
    vec_scale(&normal, &normal, jagged_beam_core_width * initialLength);
    vec_add_ba(&core.v[0], points, &normal);
    vec_sub_ab(&core.v[1], points, &normal);
    for (i = 1; i < count - 1; i++) {
        vec_sub_ab(&eye, points + i, &jagged_beam_view_position);
        vec_sub_ab(&tangent, points + i + 1, points + i);
        vec3_cross(&normal, &tangent, &eye);
        length = vec_length(&normal);
        if (length != 0) length = 1.0f / length;
        vec_scale(&normal, &normal, jagged_beam_core_width * length);
        vec_add_ba(&core.v[2], points + i, &normal);
        vec_sub_ab(&core.v[3], points + i, &normal);
        if (i == 1) { core.c[1] = jagged_beam_core_colour; core.c[0] = jagged_beam_core_colour; }
        else if (i == count - 2) { core.c[3] = jagged_beam_core_colour; core.c[2] = jagged_beam_core_colour; }
        else if (i == 2) { core.c[1] = coreColor; core.c[0] = coreColor; }
        fx_quad_draw(&core, 0, 0);
        *(vu0_q *)&core.v[0] = *(vu0_q *)&core.v[2];
        *(vu0_q *)&core.v[1] = *(vu0_q *)&core.v[3];
    }
    for (i = 0; i < count - 2; i++) {
        vec_sub_ab(&firstRay, points + i, &jagged_beam_view_position);
        vec_sub_ab(&lastRay, points + i + 1, &jagged_beam_view_position);
        firstLength = vec_length(&firstRay);
        lastLength = vec_length(&lastRay);
        if (lastLength < firstLength) {
            if (lastLength == 0) { *(vu0_q *)&lastRay = *(vu0_q *)&firstRay; }
            else vec_scale(&lastRay, &lastRay, firstLength / lastLength);
        } else if (firstLength == 0) { *(vu0_q *)&firstRay = *(vu0_q *)&lastRay; }
        else vec_scale(&firstRay, &firstRay, lastLength / firstLength);
        vec_add_ba(&first, &jagged_beam_view_position, &firstRay);
        vec_add_ab(&last, &jagged_beam_view_position, &lastRay);
        vec_sub_ba(&tangent, &last, &first);
        vec_scale(&extension, &tangent, extend);
        vec_sub_ab(&first, &first, &extension);
        vec_add_ab(&last, &last, &extension);
        vec_sub_ab(&toEye, &jagged_beam_view_position, &first);
        vec3_cross(&normal, &toEye, &tangent);
        haloLength = vec_length(&normal);
        if (haloLength != 0) haloLength = 1.0f / haloLength;
        vec_scale(&widthVector, &normal, width * haloLength);
        vec_add_ba(&halo.v[0], &first, &widthVector);
        vec_sub_ab(&halo.v[1], &first, &widthVector);
        vec_add_ba(&halo.v[2], &last, &widthVector);
        vec_sub_ab(&halo.v[3], &last, &widthVector);
        if (i == 0) { halo.c[1] = jagged_beam_halo_colour; halo.c[0] = jagged_beam_halo_colour; }
        else if (i == count - 3) { halo.c[3] = jagged_beam_halo_colour; halo.c[2] = jagged_beam_halo_colour; }
        else if (i == 1) { halo.c[1] = haloColor; halo.c[0] = haloColor; }
        fx_quad_draw(&halo, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L17_003B8BF8 */
