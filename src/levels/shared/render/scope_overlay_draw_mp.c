#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0054FE80 */
extern s32 *mp_local_player_count;
extern s32 screen_width_l39;
extern s32 screen_height_l39;
__asm__(".extern D_L39_00240300, 16");
__asm__(".extern D_L39_00240304, 16");
extern s32 mp_vram_layout[];
extern s32 scope_overlay_texture_mp;
extern s32 scope_overlay_color_mp;
/* These PAL address names also occur in a native NTSC-U file for different data.
   The caller suffix distinguishes their relocations in that edition. */
extern s32 D_L39_0024B0F0_0054FE80;
extern s32 D_L39_0024B0F4_0054FE80;
extern s32 D_L39_0024B0F8_0054FE80;
extern s32 D_L39_0024B0FC_0054FE80;
extern s32 D_L39_0024B100_0054FE80;
extern s32 D_L39_0024B104_0054FE80;
extern s32 D_L39_0024B108_0054FE80;
extern s32 D_L39_0024B10C_0054FE80;
extern s32 D_L39_0024B110_0054FE80;
extern s32 D_L39_0024B114_0054FE80;
extern s32 D_L39_0024B118_0054FE80;
__asm__(".extern D_L39_0024B0E8, 4");
__asm__(".extern D_L39_0024B0EC, 4");
__asm__(".extern D_L39_0024B0F0_0054FE80, 4");
__asm__(".extern D_L39_0024B0F4_0054FE80, 4");
__asm__(".extern D_L39_0024B0F8_0054FE80, 4");
__asm__(".extern D_L39_0024B0FC_0054FE80, 4");
__asm__(".extern D_L39_0024B100_0054FE80, 4");
__asm__(".extern D_L39_0024B104_0054FE80, 4");
__asm__(".extern D_L39_0024B108_0054FE80, 4");
__asm__(".extern D_L39_0024B10C_0054FE80, 4");
__asm__(".extern D_L39_0024B110_0054FE80, 4");
__asm__(".extern D_L39_0024B114_0054FE80, 4");
__asm__(".extern D_L39_0024B118_0054FE80, 4");
extern void flux_scope_draw(f32 *, f32, f32, f32, f32);
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void append_fullscreen_setup_strips(void);
extern long texture_tex0_get(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

/* Draws the weapon scope overlay: with one local player it hands over to flux_scope_draw with
   the same point and four floats, and otherwise draws texture 0x46 mirrored into the four
   quarters of the screen. The second argument is unused. */
void scope_overlay_draw_mp(Vec4 *pos, s32 unused, f32 x, f32 y, f32 z, f32 w) {
    long tex0;

    if (*mp_local_player_count == 1) {
        flux_scope_draw(pos->v, x, y, z, w);
        return;
    }
    gs_alpha_blend_state_add();
    packet_set_gs_register(0x4E, (long)(mp_vram_layout[2] >> 13) | 0x1000000L | 0x100000000L);
    fx_screen_rect_textured(0, 0, (s32)(screen_width_l39 * 0.5f), (s32)(screen_height_l39 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, texture_tex0_get(0x46));
    fx_screen_rect_textured(screen_width_l39, 0, -(s32)(screen_width_l39 * 0.5f), (s32)(screen_height_l39 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, texture_tex0_get(0x46));
    fx_screen_rect_textured(0, screen_height_l39, (s32)(screen_width_l39 * 0.5f), -(s32)(screen_height_l39 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, texture_tex0_get(0x46));
    fx_screen_rect_textured(screen_width_l39, screen_height_l39, -(s32)(screen_width_l39 * 0.5f), -(s32)(screen_height_l39 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, texture_tex0_get(0x46));
    if (*mp_local_player_count == 1) {
        packet_set_gs_register(0x42, (long)D_L39_0024B0F4_0054FE80 | ((long)D_L39_0024B0F8_0054FE80 << 2) | ((long)D_L39_0024B0FC_0054FE80 << 4) |
                                ((long)D_L39_0024B100_0054FE80 << 6) | 0x8000000000L);
        append_fullscreen_setup_strips();
        tex0 = texture_tex0_get(scope_overlay_texture_mp);
        fx_screen_rect_textured(0, 0, (s32)(screen_width_l39 * 0.5f), (s32)(screen_height_l39 * 0.5f), 0, 0, 0xFF, 0xFF, scope_overlay_color_mp, tex0);
        fx_screen_rect_textured(screen_width_l39, 0, -(s32)(screen_width_l39 * 0.5f), (s32)(screen_height_l39 * 0.5f), 0, 0, 0xFF, 0xFF, scope_overlay_color_mp, tex0);
        fx_screen_rect_textured(0, screen_height_l39, (s32)(screen_width_l39 * 0.5f), -(s32)(screen_height_l39 * 0.5f), 0, 0, 0xFF, 0xFF, scope_overlay_color_mp, tex0);
        fx_screen_rect_textured(screen_width_l39, screen_height_l39, -(s32)(screen_width_l39 * 0.5f), -(s32)(screen_height_l39 * 0.5f), 0, 0, 0xFF, 0xFF, scope_overlay_color_mp, tex0);
        packet_set_gs_register(0x42, (long)D_L39_0024B0F4_0054FE80 | ((long)D_L39_0024B0F8_0054FE80 << 2) | ((long)D_L39_0024B0FC_0054FE80 << 4) |
                                ((long)D_L39_0024B100_0054FE80 << 6) | 0x8000000000L);
        packet_set_gs_register(0x42, (long)D_L39_0024B104_0054FE80 | ((long)D_L39_0024B108_0054FE80 << 2) | ((long)D_L39_0024B10C_0054FE80 << 4) |
                                ((long)D_L39_0024B110_0054FE80 << 6) | 0x8000000000L);
        fx_screen_rect_textured(0, 0, screen_width_l39, screen_height_l39, D_L39_0024B114_0054FE80, D_L39_0024B118_0054FE80,
                      screen_width_l39 - 20, screen_height_l39 - 20, D_L39_0024B0F0_0054FE80, texture_tex0_get(-7));
    }
    packet_set_gs_register(0x4E, (long)(mp_vram_layout[2] >> 13) | 0x1000000L);
}
/* localdecomp:end func_L39_0054FE80 */

/* localdecomp:start func_L39_00550358 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00550358;

typedef struct {
    f32 x, y, z;
} SniperShotVec3;

typedef struct {
    u8 pad0[2];
    u8 flags;
    u8 kind;
    s32 w4;
    u32 target_uid;
    SniperShotVec3 pos;
    SniperShotVec3 dir;
} SniperShotMessage;

typedef struct {
    u8 pad0[0x3B0];
    V4_00550358 v3B0;
    u8 pad3C0[0x1180 - 0x3C0];
    V4_00550358 v1180;
    u8 pad1190[0x11A0 - 0x1190];
    V4_00550358 v11A0;
    u8 pad11B0[0x11C0 - 0x11B0];
    V4_00550358 v11C0;
    u8 pad11D0[0x122C - 0x11D0];
    s32 w122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 f1250;
    u8 pad1254[0x12B0 - 0x1254];
    V4_00550358 v12B0;
    u8 pad12C0[0x1310 - 0x12C0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
} SniperShotHeroView;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad34[0x3C - 0x34];
    SniperShotHeroView *g;
} SniperShotWeaponVars;

typedef struct {
    u8 pad0[0x68];
    SniperShotWeaponVars *h;
    u8 pad6C[0xD0 - 0x6C];
    V4_00550358 vD0;
} SniperShotWeaponMoby;

extern u8 hero_value_decode_table[];
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern u32 *moby_get_guber(s32);

/* Fills a shot message of kind 8: the target UID (all ones for none), the start position and the
   aim direction of the shooter's shot. When the decoded hero byte is not 0x1D the position comes
   from the hero's vectors at +0x1180, +0x11A0 and +0x11C0 and flag 0x80 is set; otherwise it is
   point 0 of the moby. */
void sniper_shot_message_fill_mp(SniperShotWeaponMoby *moby, SniperShotMessage *msg) {
    SniperShotWeaponVars *pvars;
    SniperShotHeroView *ratchet;
    V4_00550358 start;
    V4_00550358 tmp;
    s32 x;
    SniperShotVec3 *out_pos;

    pvars = moby->h;
    msg->target_uid = 0xFFFFFFFF;
    msg->w4 = -1;
    msg->flags |= 0x40;
    if (msg->kind != 8)
        return;
    if (pvars->g != 0 && ({
            u8 *p = &pvars->g->b19E4;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)p;
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                x = ((u32 *)&tmp)[1];
            }
            x ^ 0x1D;
        }) == 0) {
        V4_00550358 b __attribute__((aligned(16)));
        V4_00550358 *q;

        start = pvars->g->v1180;
        ratchet = pvars->g;
        q = &ratchet->v11A0;
        vec_scale(&tmp, &ratchet->v11C0, -0.2f);
        vec_scale(&b, q, 0.1f);
        vec_add_ba(&start, &start, &b);
        vec_add_ab(&start, &start, &tmp);
        msg->flags |= 0x80;
    } else {
        moby_point_position(moby, 0, &start);
    }
    out_pos = &msg->pos;
    out_pos->x = start.x;
    out_pos->y = start.y;
    out_pos->z = start.z;
    {
        SniperShotHeroView *gg = pvars->g;

        if (gg != 0 && gg->b1A08 != 0) {
            vec_set_length(&tmp, &moby->vD0, -1.0f);
            {
                SniperShotVec3 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        } else if (gg != 0 && gg->w1310 != 0) {
            if (gg->w122C != 0) {
                u32 *e = moby_get_guber(pvars->w30);
                if (e != 0 && 1.0f <= pvars->g->f1250)
                    msg->target_uid = *e;
            }
            vec_sub_ba(&tmp, &pvars->g->v12B0, &start);
            vec_set_length(&tmp, &tmp, 1.0f);
            if (vec3_dot(&tmp, &pvars->g->v3B0) < 0.5f) {
                V4_00550358 *v = &pvars->g->v3B0;
                SniperShotVec3 *dp = &msg->dir;

                dp->x = v->x;
                dp->y = v->y;
                dp->z = v->z;
            } else {
                SniperShotVec3 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        } else {
            vec_scale(&tmp, &moby->vD0, -1.0f);
            {
                SniperShotVec3 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        }
    }
}
/* localdecomp:end func_L39_00550358 */
