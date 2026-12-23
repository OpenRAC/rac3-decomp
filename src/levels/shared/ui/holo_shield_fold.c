#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"

/* declared by functions of L01_003778D0.c, which this file was cut from */
typedef struct { s32 w[0x2900 / 4]; } Hw_374790;
typedef struct OpenRiftMoby OpenRiftMoby;
typedef struct {
    u8 pad0[0x54];
    OpenRiftMoby *w54;
} S_3738B0m;
struct OpenRiftMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[0x68 - 0x20];
    S_3738B0m *p68;
};
extern OpenRiftMoby *open_rifts;

/* localdecomp:start func_L01_00379368 */
extern void moby_set_state(u8 *, s32, s32);

/* Makes a Holo Shield start folding away: resets its frame counter and puts it in state 5. */
void holo_shield_fold(u8 *shield) {
    u8 *pvars = *(u8 **)(shield + 104);
    if (pvars != 0) {
        *(s32 *)(pvars + 20) = 0;
    }
    moby_set_state(shield, 5, -1);
}
/* localdecomp:end func_L01_00379368 */

/* localdecomp:start func_L01_00379398 */
#include "structs/weapon.h"
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB44, 4");
__asm__(".extern D_L01_001DDB48, 4");
__asm__(".extern D_L01_001DDB4C, 4");
__asm__(".extern D_L01_001DDB50, 4");
__asm__(".extern D_L01_001DDB54, 4");

__asm__(".extern D_L01_001DDB24, 4");
__asm__(".extern D_L01_001DDB28, 4");
__asm__(".extern D_L01_001DDB2C, 4");
__asm__(".extern D_L01_001DDB30, 4");
__asm__(".extern D_L01_001DDB34, 4");
__asm__(".extern D_L01_001DDB38, 4");
__asm__(".extern D_L01_001DDB3C, 4");
__asm__(".extern D_L01_001DDB40, 4");

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];       /* 0x10 */
    u8 pad20[0x68 - 0x20];
    u8 *state;        /* 0x68 */
} M_379398;

typedef struct {
    u8 pad0[0x34];
    f32 roll34;
    f32 roll38;
    f32 roll3c;
    u8 pad40[4];
    f32 roll44;
    f32 roll48;
    f32 roll4c;
} W_379398;

extern f32 holo_shield_fade_a_start;   /* near distance of the fade-in */
extern f32 holo_shield_fade_a_end;   /* far distance of the fade-in */
extern f32 holo_shield_fade_b_start;
extern f32 holo_shield_fade_b_end;
extern s32 holo_shield_v1_flat_strip_on;
extern s32 holo_shield_v1_ring_quads_on;
extern s32 holo_shield_v1_center_quads_on;
extern s32 holo_shield_v1_side_strips_on;
extern s32 holo_shield_v1_overlay_quad_on;
extern s32 holo_shield_upgrade_quad_texture;
extern s32 holo_shield_billboard_on;
extern s32 holo_shield_inner_quads_on;
extern s32 holo_shield_outer_quads_on;
extern s32 holo_shield_upgrade_quad_on;
extern s32 holo_shield_side_strips_on;
extern s32 holo_shield_fast_strips_on;
extern s32 holo_shield_flat_strip_on;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 camera_position[];
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void holo_quad(void *, void *, s32, u32, s32, f32, f32, f32);

/* holo_wall_draw_v3: the standing shield's wall from V3 */
void holo_wall_draw_v3(M_379398 *shield) {
    W_379398 *vars = (W_379398 *)shield->state;
    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    u32 rgba_a, rgba_b, rgba_c, rgba_d;
    f32 *centre_a, *centre_b, *centre_c, *centre_d, *centre_e;

    vars->roll44 = angle_add(vars->roll44, rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->roll34 = angle_add(vars->roll34, rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->roll48 = angle_add(vars->roll48, rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->roll38 = angle_add(vars->roll38, rand_range(-1.5f, -2.5f) * 0.017453292f);
    vars->roll4c = angle_add(vars->roll4c, rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->roll3c = angle_add(vars->roll3c, rand_range(-0.5f, -1.5f) * 0.017453292f);
    dist = dist2_xy(shield->pos, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    if (0.25f < fade_b && holo_shield_billboard_on != 0) {
        rgba_a = 0x4FFF4020;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 79.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_a = (alpha << 24) | 0xFF4020;
        }
        centre_a = shield->pos;
        fx_billboard(centre_a, 57, rgba_a, 1, 0.2f, 0.0f, vars->roll34);
        fx_billboard(centre_a, 57, rgba_a, 1, 0.2f, 0.0f, -vars->roll3c);
    }
    if (0.25f < fade_b && holo_shield_inner_quads_on != 0) {
        rgba_b = 0x3FFF2040;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 63.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_b = (alpha << 24) | 0xFF2040;
        }
        centre_b = shield->pos;
        holo_quad(shield, centre_b, 11, rgba_b, 1, 0.22500001f, 0.01f, vars->roll38);
        rgba_b = 0x157F1010;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 21.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_b = (alpha << 24) | 0x7F1010;
        }
        holo_quad(shield, centre_b, 11, rgba_b, 1, 1.0f, 0.01f, vars->roll38);
    }
    if (0.0f < fade_b && holo_shield_outer_quads_on != 0) {
        rgba_c = 0x4F204080;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 79.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0x204080;
        }
        centre_c = shield->pos;
        holo_quad(shield, centre_c, 27, rgba_c, 1, 1.15f, 0.0f, vars->roll34);
        holo_quad(shield, centre_c, 27, rgba_c, 1, 1.15f, 0.0f, vars->roll38);
        rgba_c = 0x1FFF1010;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 31.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0xFF1010;
        }
        holo_quad(shield, centre_c, 8, rgba_c, 1, 1.1f, 0.01f, vars->roll38);
    }
    if ((weapon_table_l01 + item_weapon_rows[0x67])->level >= 4 && holo_shield_upgrade_quad_on != 0) {
        holo_quad(shield, shield->pos, holo_shield_upgrade_quad_texture, 0x5F204080, 1, 1.15f, 0.0f, vars->roll38);
    }
    if (holo_shield_flat_strip_on != 0) {
        holo_masked_strip(shield, shield->pos, 67, 67, 0x2F404040, 1.0f, 1.0f, 1.0f, vars->roll44, vars->roll34, 0.0f, 0);
    }
    if (0.0f < fade_a && holo_shield_side_strips_on != 0) {
        rgba_d = 0x2F604040;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_d = (alpha << 24) | 0x604040;
        }
        centre_d = shield->pos;
        holo_masked_strip(shield, centre_d, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll48, vars->roll38, 0.02f, 0);
        holo_masked_strip(shield, centre_d, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll48, vars->roll38, -0.02f, 0);
    }
    if (0.25f < fade_b && holo_shield_fast_strips_on != 0) {
        rgba_d = 0x2F80407F;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_d = (alpha << 24) | 0x80407F;
        }
        centre_e = shield->pos;
        holo_masked_strip(shield, centre_e, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll4c, vars->roll3c, 0.04f, 0);
        holo_masked_strip(shield, centre_e, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll4c, vars->roll3c, -0.04f, 0);
    }
}
/* localdecomp:end func_L01_00379398 */

/* localdecomp:start func_L01_00379B20 */
#include "structs/moby.h"
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB44, 4");
__asm__(".extern D_L01_001DDB48, 4");
__asm__(".extern D_L01_001DDB4C, 4");
__asm__(".extern D_L01_001DDB50, 4");
__asm__(".extern D_L01_001DDB54, 4");

/* The standing Holo Shield's pvars, as its draws read them. */
typedef struct {
    u8 pad_0[0x34];
    f32 quad_spin[3];              /* 0x34: the quads' turns (and the strips' second), stepped a random few degrees a frame */
    u8 pad_40[0x44 - 0x40];
    f32 strip_spin[3];             /* 0x44: the masked strips' turns */
} HoloShield_379B20;

extern f32 holo_shield_fade_a_start;   /* near distance of the fade-in */
extern f32 holo_shield_fade_a_end;   /* far distance of the fade-in */
extern f32 holo_shield_fade_b_start;
extern f32 holo_shield_fade_b_end;
extern s32 holo_shield_v1_flat_strip_on;
extern s32 holo_shield_v1_ring_quads_on;
extern s32 holo_shield_v1_center_quads_on;
extern s32 holo_shield_v1_side_strips_on;
extern s32 holo_shield_v1_overlay_quad_on;
extern u8 camera_position[];      /* the point the fades measure from */
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern void holo_quad(void *, void *, s32, u32, s32, f32, f32, f32);

/* holo_wall_draw_v1: draw the standing Holo Shield's wall (V1-V2) */
void holo_wall_draw_v1(struct Moby *shield) {
    Vec4f *centre_a, *centre_b, *centre_c;
    HoloShield_379B20 *vars = shield->pvar;
    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    u32 rgba_a, rgba_b, rgba_c, rgba_d;

    vars->strip_spin[0] = angle_add(vars->strip_spin[0], rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->quad_spin[0] = angle_add(vars->quad_spin[0], rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->strip_spin[1] = angle_add(vars->strip_spin[1], rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->quad_spin[1] = angle_add(vars->quad_spin[1], rand_range(1.5f, 2.5f) * 0.017453292f);
    vars->strip_spin[2] = angle_add(vars->strip_spin[2], rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->quad_spin[2] = angle_add(vars->quad_spin[2], rand_range(0.5f, 1.5f) * 0.017453292f);
    dist = dist2_xy(&shield->position, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    if (holo_shield_v1_flat_strip_on != 0) {
        holo_masked_strip(shield, &shield->position, 71, 72, 0x8FFF0032, 1.0f, 1.0f, 1.7f, vars->strip_spin[0], vars->quad_spin[0], 0.0f, 0);
    }
    if (fade_a > 0.0f && holo_shield_v1_ring_quads_on != 0) {
        rgba_a = 0x2F804020;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_a = (alpha << 24) | 0x804020;
        }
        centre_a = &shield->position;
        holo_quad(shield, centre_a, 27, rgba_a, 1, 1.15f, 0.0f, vars->quad_spin[0]);
        holo_quad(shield, centre_a, 27, rgba_a, 1, 1.15f, 0.0f, vars->quad_spin[1]);
    }
    if (fade_b > 0.0f && holo_shield_v1_center_quads_on != 0) {
        rgba_b = 0x7FFF0032;
        if (fade_b != 1.0f) {
            s32 full = 0x7F;
            u8 scaled = (s32)((f32)full * fade_b);
            unsigned long wide = scaled;
            s32 alpha = (wide >> 7) == 0 ? scaled : 0x7F;
            rgba_b = (alpha << 24) | 0xFF0032;
        }
        centre_b = &shield->position;
        holo_quad(shield, centre_b, 76, rgba_b, 1, 0.5f, 0.0f, -vars->quad_spin[1]);
        rgba_b = 0x7F300505;
        if (fade_b != 1.0f) {
            s32 full = 0x7F;
            u8 scaled = (s32)((f32)full * fade_b);
            unsigned long wide = scaled;
            s32 alpha = (wide >> 7) == 0 ? scaled : 0x7F;
            rgba_b = (alpha << 24) | 0x300505;
        }
        holo_quad(shield, centre_b, 76, rgba_b, 1, 0.2f, 0.0f, vars->quad_spin[1]);
    }
    if (fade_a > 0.0f && holo_shield_v1_side_strips_on != 0) {
        rgba_c = 0x8F804020;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 143.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0x804020;
        }
        centre_c = &shield->position;
        holo_masked_strip(shield, centre_c, 71, 72, rgba_c, 1.0f, 1.0f, 1.7f, vars->strip_spin[1], vars->quad_spin[1], 0.05f, 0);
        rgba_c = 0x8F20207F;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 143.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0x20207F;
        }
        holo_masked_strip(shield, centre_c, 71, 72, rgba_c, 1.0f, 1.0f, 1.7f, vars->strip_spin[2], vars->quad_spin[2], 0.1f, 0);
    }
    if (fade_b > 0.0f && holo_shield_v1_overlay_quad_on != 0) {
        rgba_d = 0x7F204080;
        if (fade_b != 1.0f) {
            s32 full = 0x7F;
            u8 scaled = (s32)((f32)full * fade_b);
            unsigned long wide = scaled;
            s32 alpha = (wide >> 7) == 0 ? scaled : 0x7F;
            rgba_d = (alpha << 24) | 0x204080;
        }
        holo_quad(shield, &shield->position, 75, rgba_d, 0, 0.6f, 0.0f, vars->quad_spin[0]);
    }
}
/* localdecomp:end func_L01_00379B20 */

/* localdecomp:start func_L01_0037A0F8 */
#include "structs/weapon.h"
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB44, 4");
__asm__(".extern D_L01_001DDB48, 4");
__asm__(".extern D_L01_001DDB4C, 4");
__asm__(".extern D_L01_001DDB50, 4");
__asm__(".extern D_L01_001DDB54, 4");

__asm__(".extern D_L01_001DDB24, 4");
__asm__(".extern D_L01_001DDB28, 4");
__asm__(".extern D_L01_001DDB2C, 4");
__asm__(".extern D_L01_001DDB30, 4");
__asm__(".extern D_L01_001DDB34, 4");
__asm__(".extern D_L01_001DDB38, 4");
__asm__(".extern D_L01_001DDB3C, 4");
__asm__(".extern D_L01_001DDB40, 4");

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];       /* 0x10 */
    u8 pad20[0x68 - 0x20];
    u8 *state;        /* 0x68 */
} HoloShieldMoby;

typedef struct {
    u8 pad0[0x34];
    f32 roll34;
    f32 roll38;
    f32 roll3c;
    f32 grow;         /* 0x40: how far the hit ring has grown */
    f32 roll44;
    f32 roll48;
    f32 roll4c;
} HoloShieldHitPvars;

extern f32 holo_shield_fade_a_start;   /* near distance of the fade-in */
extern f32 holo_shield_fade_a_end;   /* far distance of the fade-in */
extern f32 holo_shield_fade_b_start;
extern f32 holo_shield_fade_b_end;
extern s32 holo_shield_v1_flat_strip_on;
extern s32 holo_shield_v1_ring_quads_on;
extern s32 holo_shield_v1_center_quads_on;
extern s32 holo_shield_v1_side_strips_on;
extern s32 holo_shield_v1_overlay_quad_on;
extern s32 holo_shield_upgrade_quad_texture;
extern s32 holo_shield_billboard_on;
extern s32 holo_shield_inner_quads_on;
extern s32 holo_shield_outer_quads_on;
extern s32 holo_shield_upgrade_quad_on;
extern s32 holo_shield_side_strips_on;
extern s32 holo_shield_fast_strips_on;
extern s32 holo_shield_flat_strip_on;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 camera_position[];
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void holo_quad(void *, void *, s32, u32, s32, f32, f32, f32);

static inline u32 func_L01_0037A0F8_fade(u32 color, f32 fade, f32 scale) {
    unsigned long a;
    u8 b;
    s32 al;

    if (fade != 1.0f) {
        al = 0x7F;
        b = (s32)(fade * scale);
        a = b;
        if ((a >> 7) == 0) {
            al = b;
        }
        color = (al << 24) | (color & 0xFFFFFF);
    }
    return color;
}

/* holo_hit_draw_v3: the wall as a hit shakes it, from V3 */
void holo_hit_draw_v3(HoloShieldMoby *shield) {
    HoloShieldHitPvars *vars = (HoloShieldHitPvars *)shield->state;
    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    u32 rgba_a, rgba_b, rgba_c, rgba_d, rgba_e;
    unsigned long wide;
    u8 scaled;
    s32 alpha;
    u32 rgb;
    f32 *centre;

    vars->roll44 = angle_add(vars->roll44, rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->roll34 = angle_add(vars->roll34, rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->roll48 = angle_add(vars->roll48, rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->roll38 = angle_add(vars->roll38, rand_range(-1.5f, -2.5f) * 0.017453292f);
    vars->roll4c = angle_add(vars->roll4c, rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->roll3c = angle_add(vars->roll3c, rand_range(-0.5f, -1.5f) * 0.017453292f);
    dist = dist2_xy(shield->pos, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    centre = shield->pos;
    if (0.25f < fade_b && holo_shield_billboard_on != 0) {
        {
            rgba_a = 0x4FFF4020;
            rgba_a = func_L01_0037A0F8_fade(rgba_a, fade_b, 79.0f);
            fx_billboard(centre, 57, rgba_a, 1, 0.2f, 0.0f, vars->roll34);
            fx_billboard(centre, 57, rgba_a, 1, 0.2f, 0.0f, -vars->roll3c);
        }
    }
    if (0.25f < fade_b && holo_shield_inner_quads_on != 0) {
        {
            rgba_b = 0x3FFF2040;
        rgba_b = func_L01_0037A0F8_fade(rgba_b, fade_b, 63.0f);
            holo_quad(shield, centre, 11, rgba_b, 1, 0.22500001f, 0.01f, vars->roll38);
            rgba_b = 0x157F1010;
        rgba_b = func_L01_0037A0F8_fade(rgba_b, fade_b, 21.0f);
            holo_quad(shield, centre, 11, rgba_b, 1, 1.0f, 0.01f, vars->roll38);
        }
    }
    if (0.0f < fade_b && holo_shield_outer_quads_on != 0) {
        rgba_c = 0x4F204080;
        rgba_c = func_L01_0037A0F8_fade(rgba_c, fade_b, 79.0f);
        holo_quad(shield, centre, 27, rgba_c, 1, 1.15f, 0.0f, vars->roll34);
        holo_quad(shield, centre, 27, rgba_c, 1, 1.15f, 0.0f, vars->roll38);
    }
    if ((weapon_table_l01 + item_weapon_rows[0x67])->level >= 4 && holo_shield_upgrade_quad_on != 0) {
        holo_quad(shield, centre, holo_shield_upgrade_quad_texture, 0x5F204080, 1, 1.15f, 0.0f, vars->roll38);
    }
    if (vars->grow < 1.1f) {
        vars->grow += 0.05f;
        holo_quad(shield, centre, 8, 0x25204080, 1, vars->grow, 0.01f, vars->roll38);
    }
    holo_quad(shield, centre, 8, 0x4F204080, 1, 1.1f, 0.01f, vars->roll38);
    if (holo_shield_flat_strip_on != 0) {
        holo_masked_strip(shield, centre, 67, 67, 0x2F404040, 1.0f, 1.0f, 1.0f, vars->roll44, vars->roll34, 0.0f, 0);
    }
    if (0.0f < fade_a && holo_shield_side_strips_on != 0) {
        rgba_d = 0x2F604040;
        rgba_d = func_L01_0037A0F8_fade(rgba_d, fade_a, 47.0f);
        holo_masked_strip(shield, centre, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll48, vars->roll38, 0.02f, 0);
        holo_masked_strip(shield, centre, 67, 67, rgba_d, 1.0f, 1.0f, 1.0f, vars->roll48, vars->roll38, -0.02f, 0);
    }
    if (0.25f < fade_b && holo_shield_fast_strips_on != 0) {
        rgba_e = 0x2F80407F;
        rgba_e = func_L01_0037A0F8_fade(rgba_e, fade_b, 47.0f);
        holo_masked_strip(shield, centre, 67, 67, rgba_e, 1.0f, 1.0f, 1.0f, vars->roll4c, vars->roll3c, 0.04f, 0);
        holo_masked_strip(shield, centre, 67, 67, rgba_e, 1.0f, 1.0f, 1.0f, vars->roll4c, vars->roll3c, -0.04f, 0);
    }
}
/* localdecomp:end func_L01_0037A0F8 */

/* localdecomp:start func_L01_0037A880 */
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB44, 4");
__asm__(".extern D_L01_001DDB4C, 4");
__asm__(".extern D_L01_001DDB50, 4");
__asm__(".extern D_L01_001DDB54, 4");

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];       /* 0x10 */
    u8 pad20[0x68 - 0x20];
    u8 *state;        /* 0x68 */
} M_37A880;

typedef struct {
    u8 pad0[0x34];
    f32 roll34;
    f32 roll38;
    f32 roll3c;
    f32 pad40;
    f32 roll44;
    f32 roll48;
    f32 roll4c;
} W_37A880;

static inline u32 fade_0037A880(u32 color, f32 fade) {
    if (fade != 1.0f) {
        u8 a = (color >> 24) * fade;
        s32 alpha = 127;
        if (a < 128) alpha = a;
        color = (alpha << 24) | (color & 0xFFFFFF);
    }
    return color;
}

/* Draws the Holo Shield wall while it reacts to a hit, for the V1 and V2 glove, in its own color
   set; some layers fade out as the camera comes close. */
void func_L01_0037A880(M_37A880 *shield) {
    W_37A880 *vars = (W_37A880 *)shield->state;
    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    f32 *centre;

    vars->roll44 = angle_add(vars->roll44, rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->roll34 = angle_add(vars->roll34, rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->roll48 = angle_add(vars->roll48, rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->roll38 = angle_add(vars->roll38, rand_range(1.5f, 2.5f) * 0.017453292f);
    vars->roll4c = angle_add(vars->roll4c, rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->roll3c = angle_add(vars->roll3c, rand_range(0.5f, 1.5f) * 0.017453292f);
    dist = dist2_xy(shield->pos, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    centre = shield->pos;
    if (holo_shield_v1_flat_strip_on != 0) {
        holo_masked_strip(shield, centre, 71, 72, 0x8F800032, 1.0f, 1.0f, 1.7f, vars->roll44, vars->roll34, 0.0f, 0);
    }
    if (0.0f < fade_a && holo_shield_v1_side_strips_on != 0) {
        holo_masked_strip(shield, centre, 71, 72, fade_0037A880(0x8F204080, fade_a), 1.0f, 1.0f, 1.7f, vars->roll48, vars->roll38, 0.05f, 0);
        holo_masked_strip(shield, centre, 71, 72, fade_0037A880(0x8F7F2020, fade_a), 1.0f, 1.0f, 1.7f, vars->roll4c, vars->roll3c, 0.1f, 0);
    }
    holo_quad(shield, centre, 27, 0x2F2040FF, 1, 1.15f, 0.0f, vars->roll34);
    holo_quad(shield, centre, 27, 0x2F2040FF, 1, 1.15f, 0.0f, vars->roll38);
    if (0.0f < fade_b && holo_shield_v1_center_quads_on != 0) {
        holo_quad(shield, centre, 76, fade_0037A880(0x7F320080, fade_b), 1, 0.5f, 0.0f, -vars->roll38);
        holo_quad(shield, centre, 76, fade_0037A880(0x7F050530, fade_b), 1, 0.2f, 0.0f, vars->roll38);
    }
    if (0.0f < fade_b && holo_shield_v1_overlay_quad_on != 0) {
        holo_quad(shield, centre, 75, fade_0037A880(0x7F204080, fade_b), 0, 0.6f, 0.0f, vars->roll34);
    }
}
/* localdecomp:end func_L01_0037A880 */

/* localdecomp:start func_L01_0037ADE0 */
#include "structs/moby.h"
#include "structs/weapon.h"
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB24, 4");
__asm__(".extern D_L01_001DDB28, 4");
__asm__(".extern D_L01_001DDB2C, 4");
__asm__(".extern D_L01_001DDB30, 4");
__asm__(".extern D_L01_001DDB34, 4");
__asm__(".extern D_L01_001DDB38, 4");
__asm__(".extern D_L01_001DDB3C, 4");
__asm__(".extern D_L01_001DDB40, 4");

/* The standing Holo Shield's pvars, as its draws read them. */
typedef struct {
    u8 pad_0[0x14];
    s32 frame;                     /* 0x14: frames since the fold started */
    u8 pad_18[0x34 - 0x18];
    f32 quad_spin[3];              /* 0x34: the quads' turns (and the strips' second), stepped a random few degrees a frame */
    u8 pad_40[0x44 - 0x40];
    f32 strip_spin[3];             /* 0x44: the masked strips' turns */
} HoloShieldPvars;

extern f32 holo_shield_fade_a_start;   /* near distance of the fade-in */
extern f32 holo_shield_fade_a_end;   /* far distance of the fade-in */
extern f32 holo_shield_fade_b_start;
extern f32 holo_shield_fade_b_end;
extern s32 holo_shield_upgrade_quad_texture;
extern s32 holo_shield_billboard_on;
extern s32 holo_shield_inner_quads_on;
extern s32 holo_shield_outer_quads_on;
extern s32 holo_shield_upgrade_quad_on;
extern s32 holo_shield_side_strips_on;
extern s32 holo_shield_fast_strips_on;
extern s32 holo_shield_flat_strip_on;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 camera_position[];      /* the point the fades measure from */
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void holo_quad(void *, void *, s32, u32, s32, f32, f32, f32);

/* holo_fold_draw_v3: the folding shield from V3 (state 5): holo_wall_draw_v3's layers, each alpha
   falling 2 a frame (the disc 3), the stars at half size; sets the moby's alpha to 0x15 less the frame. */
void holo_fold_draw_v3(struct Moby *shield) {
    HoloShieldPvars *vars = shield->pvar;

    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    u32 rgba_a, rgba_b, rgba_c, rgba_d;

    if (vars == 0) {
        return;
    }
    vars->strip_spin[0] = angle_add(vars->strip_spin[0], rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->quad_spin[0] = angle_add(vars->quad_spin[0], rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->strip_spin[1] = angle_add(vars->strip_spin[1], rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->quad_spin[1] = angle_add(vars->quad_spin[1], rand_range(-1.5f, -2.5f) * 0.017453292f);
    vars->strip_spin[2] = angle_add(vars->strip_spin[2], rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->quad_spin[2] = angle_add(vars->quad_spin[2], rand_range(-0.5f, -1.5f) * 0.017453292f);
    dist = dist2_xy(&shield->position, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    if (0.25f < fade_b && holo_shield_billboard_on != 0) {
        rgba_a = 0x4FFF4020;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 79.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_a = (alpha << 24) | 0xFF4020;
        }
        fx_billboard(&shield->position, 57, ((0x4F - vars->frame * 2) << 24) | (rgba_a & 0xFFFFFF), 1, 0.1875f, 0.0f, vars->quad_spin[0]);
        fx_billboard(&shield->position, 57, ((0x4F - vars->frame * 2) << 24) | (rgba_a & 0xFFFFFF), 1, 0.1875f, 0.0f, -vars->quad_spin[2]);
    }
    if (0.25f < fade_b && holo_shield_inner_quads_on != 0) {
        rgba_b = 0x3FFF2040;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 63.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_b = (alpha << 24) | 0xFF2040;
        }
        holo_quad(shield, &shield->position, 11, ((0x3F - vars->frame * 2) << 24) | (rgba_b & 0xFFFFFF), 1, 0.22500001f, 0.01f, vars->quad_spin[1]);
        rgba_b = 0x157F1010;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 21.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_b = (alpha << 24) | 0x7F1010;
        }
        holo_quad(shield, &shield->position, 11, ((0x15 - vars->frame * 2) << 24) | (rgba_b & 0xFFFFFF), 1, 1.0f, 0.01f, vars->quad_spin[1]);
    }
    if (0.0f < fade_b && holo_shield_outer_quads_on != 0) {
        rgba_c = 0x4F204080;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 79.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0x204080;
        }
        holo_quad(shield, &shield->position, 27, ((0x4F - vars->frame * 2) << 24) | (rgba_c & 0xFFFFFF), 1, 1.15f, 0.0f, vars->quad_spin[0]);
        holo_quad(shield, &shield->position, 27, ((0x4F - vars->frame * 2) << 24) | (rgba_c & 0xFFFFFF), 1, 1.15f, 0.0f, vars->quad_spin[1]);
        rgba_c = 0x1FFF1010;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 31.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0xFF1010;
        }
        holo_quad(shield, &shield->position, 8, ((0x3F - vars->frame * 2) << 24) | (rgba_c & 0xFFFFFF), 1, 1.1f, 0.01f, vars->quad_spin[1]);
    }
    if ((weapon_table_l01 + item_weapon_rows[0x67])->level /* the Holo Shield Glove (item 0x67) */ >= 4 && holo_shield_upgrade_quad_on != 0) {
        holo_quad(shield, &shield->position, holo_shield_upgrade_quad_texture, ((0x4F - vars->frame * 3) << 24) | 0x204080, 1, 1.15f, 0.0f, vars->quad_spin[1]);
    }
    if (holo_shield_flat_strip_on != 0) {
        holo_masked_strip(shield, &shield->position, 67, 67, ((0x2F - vars->frame * 2) << 24) | 0x404040, 1.0f, 1.0f, 1.0f, vars->strip_spin[0], vars->quad_spin[0], 0.0f, 0);
    }
    if (0.0f < fade_a && holo_shield_side_strips_on != 0) {
        rgba_d = 0x2F604040;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_d = (alpha << 24) | 0x604040;
        }
        holo_masked_strip(shield, &shield->position, 67, 67, ((0x2F - vars->frame * 2) << 24) | (rgba_d & 0xFFFFFF), 1.0f, 1.0f, 1.0f, vars->strip_spin[1], vars->quad_spin[1], 0.02f, 0);
        holo_masked_strip(shield, &shield->position, 67, 67, ((0x2F - vars->frame * 2) << 24) | (rgba_d & 0xFFFFFF), 1.0f, 1.0f, 1.0f, vars->strip_spin[1], vars->quad_spin[1], -0.02f, 0);
    }
    if (0.25f < fade_b && holo_shield_fast_strips_on != 0) {
        rgba_d = 0x2F80407F;
        if (fade_b != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_b * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_d = (alpha << 24) | 0x80407F;
        }
        holo_masked_strip(shield, &shield->position, 67, 67, ((0x3F - vars->frame * 2) << 24) | (rgba_d & 0xFFFFFF), 1.0f, 1.0f, 1.0f, vars->strip_spin[2], vars->quad_spin[2], 0.04f, 0);
        holo_masked_strip(shield, &shield->position, 67, 67, ((0x3F - vars->frame * 2) << 24) | (rgba_d & 0xFFFFFF), 1.0f, 1.0f, 1.0f, vars->strip_spin[2], vars->quad_spin[2], -0.04f, 0);
    }
    shield->opacity = 0x15 - vars->frame;
}
/* localdecomp:end func_L01_0037ADE0 */

/* localdecomp:start func_L01_0037B6C0 */
#include "structs/moby.h"
__asm__(".extern D_L01_001DDB14, 4");
__asm__(".extern D_L01_001DDB18, 4");
__asm__(".extern D_L01_001DDB1C, 4");
__asm__(".extern D_L01_001DDB20, 4");
__asm__(".extern D_L01_001DDB44, 4");
__asm__(".extern D_L01_001DDB48, 4");
__asm__(".extern D_L01_001DDB4C, 4");
__asm__(".extern D_L01_001DDB50, 4");
__asm__(".extern D_L01_001DDB54, 4");

/* The standing Holo Shield's pvars, as its draws read them. */
typedef struct {
    u8 pad_0[0x14];
    s32 frame;                     /* 0x14: frames since the fold started */
    u8 pad_18[0x34 - 0x18];
    f32 quad_spin[3];              /* 0x34: the quads' turns (and the strips' second), stepped a random few degrees a frame */
    u8 pad_40[0x44 - 0x40];
    f32 strip_spin[3];             /* 0x44: the masked strips' turns */
} HoloShield_37B6C0;

extern f32 holo_shield_fade_a_start;   /* near distance of the fade-in */
extern f32 holo_shield_fade_a_end;   /* far distance of the fade-in */
extern f32 holo_shield_fade_b_start;
extern f32 holo_shield_fade_b_end;
extern s32 holo_shield_v1_flat_strip_on;
extern s32 holo_shield_v1_ring_quads_on;
extern s32 holo_shield_v1_center_quads_on;
extern s32 holo_shield_v1_side_strips_on;
extern s32 holo_shield_v1_overlay_quad_on;
extern u8 camera_position[];      /* the point the fades measure from */
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern void holo_quad(void *, void *, s32, u32, s32, f32, f32, f32);


/* holo_fold_draw_v1: the folding shield from V1: holo_wall_draw_v1's layers in another order, each
   alpha falling 2 a frame, the 0x4C pair without the distance fade; sets the moby's alpha to 0x15 less the frame. */
void holo_fold_draw_v1(struct Moby *shield) {
    HoloShield_37B6C0 *vars = shield->pvar;
    f32 dist;
    f32 t;
    f32 fade_a;
    f32 fade_b;
    u32 rgba_a, rgba_c, rgba_d;

    if (vars == 0) {
        return;
    }
    vars->strip_spin[0] = angle_add(vars->strip_spin[0], rand_range(-0.5f, -1.0f) * 0.017453292f);
    vars->quad_spin[0] = angle_add(vars->quad_spin[0], rand_range(-1.0f, -2.0f) * 0.017453292f);
    vars->strip_spin[1] = angle_add(vars->strip_spin[1], rand_range(-1.0f, -1.5f) * 0.017453292f);
    vars->quad_spin[1] = angle_add(vars->quad_spin[1], rand_range(1.5f, 2.5f) * 0.017453292f);
    vars->strip_spin[2] = angle_add(vars->strip_spin[2], rand_range(-0.5f, -1.5f) * 0.017453292f);
    vars->quad_spin[2] = angle_add(vars->quad_spin[2], rand_range(0.5f, 1.5f) * 0.017453292f);
    dist = dist2_xy(&shield->position, camera_position);
    if (dist < holo_shield_fade_a_end) {
        t = (dist - holo_shield_fade_a_start) / (holo_shield_fade_a_end - holo_shield_fade_a_start);
    } else {
        t = 1.0f;
    }
    fade_a = t < 0.0f ? 0.0f : t;
    if (dist < holo_shield_fade_b_end) {
        t = (dist - holo_shield_fade_b_start) / (holo_shield_fade_b_end - holo_shield_fade_b_start);
    } else {
        t = 1.0f;
    }
    fade_b = t < 0.0f ? 0.0f : t;
    if (holo_shield_v1_flat_strip_on != 0) {
        holo_masked_strip(shield, &shield->position, 71, 72, ((0x8F - vars->frame * 2) << 24) | 0xFF0032, 1.0f, 1.0f, 1.7f, vars->strip_spin[0], vars->quad_spin[0], 0.0f, 0);
    }
    if (0.0f < fade_a && holo_shield_v1_side_strips_on != 0) {
        rgba_c = 0x8F804020;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 143.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_c = (alpha << 24) | 0x804020;
        }
        holo_masked_strip(shield, &shield->position, 71, 72, ((0x8F - vars->frame * 2) << 24) | (rgba_c & 0xFFFFFF), 1.0f, 1.0f, 1.7f, vars->strip_spin[1], vars->quad_spin[1], 0.05f, 0);
        rgba_c = 0x8F20207F;
        if (fade_a != 1.0f) {
            s32 full = 0x8F;
            u8 scaled = (s32)((f32)full * fade_a);
            unsigned long wide = scaled;
            s32 alpha = (wide >> 7) == 0 ? scaled : 0x7F;
            rgba_c = (alpha << 24) | 0x20207F;
        }
        holo_masked_strip(shield, &shield->position, 71, 72, ((0x8F - vars->frame * 2) << 24) | (rgba_c & 0xFFFFFF), 1.0f, 1.0f, 1.7f, vars->strip_spin[2], vars->quad_spin[2], 0.1f, 0);
    }
    if (0.0f < fade_a && holo_shield_v1_ring_quads_on != 0) {
        rgba_a = 0x2F804020;
        if (fade_a != 1.0f) {
            s32 alpha = 0x7F;
            u8 scaled = (s32)(fade_a * 47.0f);
            unsigned long wide = scaled;
            if ((wide >> 7) == 0) {
                alpha = scaled;
            }
            rgba_a = (alpha << 24) | 0x804020;
        }
        holo_quad(shield, &shield->position, 27, ((0x2F - vars->frame * 2) << 24) | (rgba_a & 0xFFFFFF), 1, 1.15f, 0.0f, vars->quad_spin[0]);
        holo_quad(shield, &shield->position, 27, ((0x2F - vars->frame * 2) << 24) | (rgba_a & 0xFFFFFF), 1, 1.15f, 0.0f, vars->quad_spin[1]);
    }
    if (0.0f < fade_b && holo_shield_v1_center_quads_on != 0) {
        holo_quad(shield, &shield->position, 76, ((0x7F - vars->frame * 2) << 24) | 0xFF0032, 1, 0.5f, 0.0f, -vars->quad_spin[1]);
        holo_quad(shield, &shield->position, 76, ((0x7F - vars->frame * 2) << 24) | 0x300505, 1, 0.2f, 0.0f, vars->quad_spin[1]);
    }
    if (0.0f < fade_b && holo_shield_v1_overlay_quad_on != 0) {
        rgba_d = 0x7F204080;
        if (fade_b != 1.0f) {
            s32 full = 0x7F;
            u8 scaled = (s32)((f32)full * fade_b);
            unsigned long wide = scaled;
            s32 alpha = (wide >> 7) == 0 ? scaled : 0x7F;
            rgba_d = (alpha << 24) | 0x204080;
        }
        holo_quad(shield, &shield->position, 75, ((0x7F - vars->frame * 2) << 24) | (rgba_d & 0xFFFFFF), 0, 0.6f, 0.0f, vars->quad_spin[0]);
    }
    shield->opacity = 0x15 - vars->frame;
}
/* localdecomp:end func_L01_0037B6C0 */
