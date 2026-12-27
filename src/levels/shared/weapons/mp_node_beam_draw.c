#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/mp_node_beam_draw.h"
#include "structs/camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0053E300 */
#include "vu0.h"
extern struct TeamColourTableMp team_colour_table_mp[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 c[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ u8 unk_70[0x20];
} BeamQuad;
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ s32 unk_28;
} MpNodeBeamVars;
extern struct TeamCodeTable *team_code_table[];
extern struct GameCamera mp_game_cameras[];
extern s32 split_screen_view_index;
__asm__(".extern D_L39_00241118, 16");
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of a multiplayer node: draws a scrolling light beam from the node up to height
   500, turned toward the camera, as a wide soft quad and a narrower bright one. The color fades
   from white to the owning team's color with the node's percentage (probably capture progress). */
void mp_node_beam_draw(struct Moby *moby) {
    BeamQuad quad;
    vu0_v4 top;
    vu0_v4 to_camera;
    vu0_v4 beam_axis;
    vu0_v4 side;
    vu0_v4 pos;
    MpNodeBeamVars *pvars;
    s32 team;
    s32 percent;
    s32 r;
    s32 g;
    s32 b;
    s32 r2;

    pvars = (MpNodeBeamVars *)moby->pvar;
    team = team_code_table[0]->tbl[pvars->unk_1C];
    percent = team_code_table[0]->unk_E8[pvars->unk_1C];
    if (team == -1) {
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
    } else {
        f32 fl;
        f32 base;
        if (percent > 0x50) {
            pvars->unk_28 = 1;
        }
        fl = (f32)percent;
        base = (100.0f - fl) * 255.0f / 100.0f;
        r = (s32)((f32)team_colour_table_mp[team].unk_00[0] * fl / 100.0f + base) & 0xFF;
        g = (s32)((f32)team_colour_table_mp[team].unk_01 * fl / 100.0f + base) & 0xFF;
        b = (s32)((f32)team_colour_table_mp[team].unk_02 * fl / 100.0f + base) & 0xFF;
    }
    fx_quad_setup(&quad, 0x17, 0, 0x80);
    quad.c[0] = quad.c[1] = 0x40000000 | (b << 16) | (g << 8) | r;
    quad.c[3] = quad.c[2] = (b << 16) | (g << 8) | r;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 5.0f;
    quad.uv[7] = 1.0f;
    quad.uv[4] = 5.0f;
    {
        s32 i;
        f32 *uv;

        for (uv = quad.uv, i = 3; i >= 0; i--, uv += 2) {
            *uv -= pvars->unk_18;
            if (*uv <= 7.0f) {
                *uv += 7.0f;
            }
        }
    }
    pvars->unk_18 = pvars->unk_18 + 0.1f;
    if (pvars->unk_18 >= 4.0f) {
        pvars->unk_18 = pvars->unk_18 - 4.0f;
    }
    top = moby->position;
    top.z = 500.0f;
    {
        /* Save the beam origin and subtract the camera position. */
        vu0_q origin, eye, direction;
        __asm__("lqc2 %0, %1" : "=j"(origin) : "m"(moby->position));
        vec_copy(&pos, &moby->position);
        __asm__("lqc2 %0, %1" : "=j"(eye) : "m"(mp_game_cameras[split_screen_view_index].position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(direction) : "j"(origin), "j"(eye));
        __asm__("sqc2 %1, %0" : "=m"(to_camera) : "j"(direction));
    }
    vec_sub_ab(&beam_axis, &top, &pos);
    vec3_cross(&side, &to_camera, &beam_axis);
    vec_set_length(&side, &side, 2.0f);
    vec_add_ba(&quad.v[0], &moby->position, &side);
    vec_sub_ab(&quad.v[1], &moby->position, &side);
    vec_add_ba(&quad.v[2], &top, &side);
    vec_sub_ab(&quad.v[3], &top, &side);
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 0xE, 1, 0x80);
    r2 = r + 0x20;
    if (r2 >= 0x100) {
        r2 = 0xFF;
    }
    quad.c[0] = quad.c[1] = 0x40000000 | (b << 16) | (g << 8) | r2;
    quad.c[3] = quad.c[2] = (b << 16) | (g << 8) | r2;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    vec_set_length(&side, &side, 6.0f);
    vec_add_ba(&quad.v[0], &moby->position, &side);
    vec_sub_ab(&quad.v[1], &moby->position, &side);
    vec_add_ba(&quad.v[2], &top, &side);
    vec_sub_ab(&quad.v[3], &top, &side);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L39_0053E300 */
