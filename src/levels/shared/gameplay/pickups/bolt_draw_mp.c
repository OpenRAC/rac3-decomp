#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00565860 */
/* `bolt_draw_mp` log (needs -mvu0-use-vf0-vf2: vu0.h vec_sub/vec_add helpers)
 * - first draft (block 2 with a vec_copy of the camera vector): 285 diff; that 0xF0 slot is
 *   the compiler's spill of the shared `view_camera_mp` load, so both blocks are written alike
 * - $gp slot needs the .extern size hint; block 2's constants 0.05/0.15/0.325
 * - s.v[k] = t = r reproduces retail's lq/sq through the 0xD0 temporary
 * - uv table as two symbols (as rac2-decomp's func_0030DB88: D_001AF0A0 / D_001AF0A4), both
 *   addressed unsplit (section .sdata, like rac2's MACRO_ADDR), colours stored 3, 2, 1, 0
 * - left: the 2 nops retail has before the div.s (DIVS)
 */
#include "vu0.h"

typedef struct {
    f32 u, v;
} BoltBeamUv;

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    BoltBeamUv uv[4];
    unsigned long unk_70, tag, unk_80, unk_88;
} BoltBeamQuad;

extern f32 rand_range_signed_mp(f32, f32);
extern unsigned long texture_tex0_get(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern vu0_v4 view_camera_mp;
extern f32 bolt_beam_uv_u_mp[] __attribute__((section(".sdata")));
extern f32 bolt_beam_uv_v_mp[] __attribute__((section(".sdata")));
extern s32 bolt_beam_alpha_fix_mp;
__asm__(".extern D_L39_0024B558, 4");

/* Draws the bolt between its two points as two camera-facing quads, a wide colored one and a
   thinner pale one, with random width flicker that fades late in its life. */
void bolt_draw_mp(struct Moby *moby, vu0_v4 unused)
{
    struct BoltVars *pvars = moby->pvar;
    BoltBeamQuad s;
    vu0_v4 a, b, c, t, r;
    f32 fade = 0.65f;
    f32 age;
    s32 i, color;

    age = pvars->age;
    if (age > 32.0f) {
        fade = (1.0f - (age - 32.0f) / 6.0f) * fade;
        if (fade < 0.001f)
            fade = 0.001f;
    }

    vec_sub_ba(&c, pvars, &pvars->position);
    vec_sub_ba(&a, pvars, &view_camera_mp);
    vec_sub_ba(&b, &pvars->position, &view_camera_mp);
    vec3_cross(&a, &a, &c);
    vec_set_length(&a, &a, moby->scale * (rand_range_signed_mp(0.1f, 0.3f) + 0.65f) * fade);
    vec3_cross(&b, &b, &c);
    vec_set_length(&b, &b, moby->scale * (rand_range_signed_mp(0.1f, 0.3f) + 0.65f) * fade);
    s.tag = texture_tex0_get(0x3E);
    s.unk_80 = 0xFF9000000260UL;
    s.unk_70 = 0;
    s.unk_88 = ((unsigned long)bolt_beam_alpha_fix_mp << 32) | 0x48;
    color = pvars->color;
    s.col[3] = color;
    s.col[2] = color;
    s.col[1] = color;
    s.col[0] = color;
    for (i = 0; i < 4; i++) {
        s.uv[i].u = bolt_beam_uv_u_mp[2 * i];
        s.uv[i].v = bolt_beam_uv_v_mp[2 * i];
    }
    vec_sub_ba(&r, pvars, &a);
    s.v[0] = t = r;
    vec_add_ba(&r, pvars, &a);
    s.v[1] = t = r;
    vec_sub_ba(&r, &pvars->position, &b);
    s.v[2] = t = r;
    vec_add_ba(&r, &pvars->position, &b);
    s.v[3] = t = r;
    fx_quad_draw(&s, 0, 0);

    vec_sub_ba(&c, pvars, &pvars->position);
    vec_sub_ba(&a, pvars, &view_camera_mp);
    vec_sub_ba(&b, &pvars->position, &view_camera_mp);
    vec3_cross(&a, &a, &c);
    vec_set_length(&a, &a, moby->scale * (rand_range_signed_mp(0.05f, 0.15f) + 0.325f) * fade);
    vec3_cross(&b, &b, &c);
    vec_set_length(&b, &b, moby->scale * (rand_range_signed_mp(0.05f, 0.15f) + 0.325f) * fade);
    s.tag = texture_tex0_get(0x3F);
    s.unk_80 = 0xFF9000000260UL;
    s.unk_70 = 0;
    s.unk_88 = ((unsigned long)bolt_beam_alpha_fix_mp << 32) | 0x48;
    s.col[3] = 0x60DDDDDD;
    s.col[2] = 0x60DDDDDD;
    s.col[1] = 0x60DDDDDD;
    s.col[0] = 0x60DDDDDD;
    for (i = 0; i < 4; i++) {
        s.uv[i].u = bolt_beam_uv_u_mp[2 * i];
        s.uv[i].v = bolt_beam_uv_v_mp[2 * i];
    }
    vec_sub_ba(&r, pvars, &a);
    s.v[0] = t = r;
    vec_add_ba(&r, pvars, &a);
    s.v[1] = t = r;
    vec_sub_ba(&r, &pvars->position, &b);
    s.v[2] = t = r;
    vec_add_ab(&r, &pvars->position, &b);
    s.v[3] = t = r;
    fx_quad_draw(&s, 0, 0);
}
/* localdecomp:end func_L39_00565860 */
