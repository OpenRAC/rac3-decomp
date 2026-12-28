#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

typedef void (*Func00325CE8Cb)(void *, s32, s32);


/* declared by functions of L01_003241A0.c, which this file was cut from */
extern u8 hero_position_us[];
extern f32 D_L01_001DCA74_003282D8;
extern f32 D_L01_001DCA78_003282D8;

#include "vu0.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
extern f32 gui_screen_width_l01_us;
extern f32 gui_screen_height_l01_us;
extern f32 radar_max_range_us;
extern f32 D_L01_001DCA88_003282D8;
extern f32 D_L01_001DCA8C_003282D8;
extern f32 radar_blip_scale_y_us;
extern f32 D_L01_001DCA94_003282D8;
extern f32 radar_blip_half_size_default_us;
extern s32 radar_blip_texture_size_us;
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_screen_rect_textured_us(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* localdecomp:start func_L01_003282D8 */
extern void fill_words_us(void *, s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void fe_func_0038CE90(void *, void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern long fx_tex0_us(s32);
extern s32 hud_get_texture_us(s32, s32);
extern void fe_func_003972A0(s32, s32 *, f32, f32, f32, f32, f32);
extern s32 moby_pool_link(void *);
extern s32 mission_controller_get(void);
extern void *func_U_L01_00326898(void);
extern u8 *func_U_L01_003B1D10(void);
extern u8 *hero_moby[];
extern s32 screen_width_us;
extern s32 screen_height_us_l01;
extern f32 D_L01_001E1224;
__asm__(".extern D_L01_001E1220, 16");
__asm__(".extern D_L01_001E1224, 16");
extern s32 screen_height_us;
__asm__(".extern D_001D4BC0, 16");
__asm__(".extern D_001D4BC4, 16");
extern vu0_q radar_reference_axis_us;
__asm__(".extern D_L01_001E2E50, 16");
extern f32 radar_dial_half_width_us;
extern f32 radar_dial_half_height_us;
extern f32 radar_dial_center_x_us;
extern f32 radar_dial_center_y_us;
extern s32 radar_blip_texture_index_us;
extern s32 radar_dial_color_us;
__asm__(".extern D_L01_001DCACC, 16");
extern s32 radar_target_blip_color_us;
__asm__(".extern D_L01_001DCAD4, 16");
extern s32 radar_blip_kind_order_us[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *moby;
} RadarDrawNode;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *unk_68;
} RadarDrawMissionControllerGet;


__asm__(".extern D_L01_001DCAD8, 8");
__asm__(".extern D_L01_001DCAAC, 4");
__asm__(".extern D_L01_001DCAB0, 4");
__asm__(".extern D_L01_001DCAB4, 4");
__asm__(".extern D_L01_001DCAB8, 4");
__asm__(".extern D_L01_001DCABC, 4");
__asm__(".extern D_L01_001DC128, 16");
__asm__(".extern D_L01_001DC12C, 16");
__asm__(".extern D_L01_001DCA74_003282D8, 4");
__asm__(".extern D_L01_001DCA78_003282D8, 4");
__asm__(".extern D_L01_001DCA84, 4");
__asm__(".extern D_L01_001DCA88_003282D8, 4");
__asm__(".extern D_L01_001DCA8C_003282D8, 4");
__asm__(".extern D_L01_001DCA90, 4");
__asm__(".extern D_L01_001DCA94_003282D8, 4");
__asm__(".extern D_L01_001DCA9C, 4");
__asm__(".extern D_L01_001DCAC0, 4");

/* Draws the radar: the background rectangle, then a marker for every live pooled moby (and those
   on the list at data +0x60) whose class reports a kind, in the kind order of
   `radar_blip_kind_order`, and finally one for the position `challenge_round_cuboid_position`
   returns. */
void radar_draw_us(void) {
    s32 usedA[4];
    s32 usedB[16][4];
    s32 usedC[4];
    vu0_v4 cam;
    vu0_v4 ang;
    vu0_v4 mat[3];
    vu0_v4 v180;
    vu0_v4 v190;
    vu0_v4 v1A0;
    RadarColorQuad d;
    vu0_v4 e;
    vu0_v4 g;
    long tex;
    RadarEnemyPools *vars;
    s32 i;
    s32 j;
    s32 k;
    s32 kind;
    struct Moby *o;
    struct Moby *q;
    RadarClassVtable *vt;
    RadarDrawNode *node;
    u8 *p;

    fill_words_us(usedA, 0, sizeof(usedA));
    fill_words_us(usedB, 0, sizeof(usedB));
    fill_words_us(usedC, 0, sizeof(usedC));
    vars = (((RadarDrawMissionControllerGet *)mission_controller_get())->unk_68);
    tex = fx_tex0_us(radar_blip_texture_index_us);
    qzero(&ang);
    ang.z = -DEG_TO_RAD(90.0f);
    mat3_from_euler_vu0_us(mat, &ang);
    cam = ((struct Moby *)hero_moby[0])->matrix[2];
    *(vu0_q *)&v190 = radar_reference_axis_us;
    v1A0 = cam;
    fe_func_0038CE90(&v180, &v190, &v1A0);
    vec_set_length_us(&v180, &v180, 1.0f);
    matrix_multiply_us(&v180, &v180, mat);
    matrix_invert_rotation(&v180, &v180);
    {
        f32 w;
        f32 h;
        s32 iy;
        s32 ih;
#ifdef VERSION_ASIA
        e.x = (radar_dial_center_x_us - radar_dial_half_width_us) * (f32)screen_width_us;
        e.y = (radar_dial_center_y_us - radar_dial_half_height_us) * (f32)screen_height_us;
        w = (radar_dial_half_width_us + radar_dial_half_width_us) * (f32)screen_width_us;
        h = (radar_dial_half_height_us + radar_dial_half_height_us) * (f32)screen_height_us;
#else
        e.x = (radar_dial_center_x_us - radar_dial_half_width_us) * (f32)screen_width_us;
        { f32 z0 = 0.0f, z1 = 0.0f; iy = (s32)((radar_dial_center_y_us - radar_dial_half_height_us) * (f32)screen_height_us * D_L01_001E1224 + 0.5f + (screen_height_us_l01 == 1 ? z0 : z1)); }
        e.y = iy;
        w = (radar_dial_half_width_us + radar_dial_half_width_us) * (f32)screen_width_us;
        { f32 z0 = 0.0f, z1 = 0.0f; ih = (s32)((radar_dial_half_height_us + radar_dial_half_height_us) * (f32)screen_height_us * D_L01_001E1224 + 0.5f + (screen_height_us_l01 == 1 ? z0 : z1)); }
        h = ih;
#endif
        d.w[3] = radar_dial_color_us;
        d.w[2] = radar_dial_color_us;
        d.w[1] = radar_dial_color_us;
        d.w[0] = radar_dial_color_us;
        fe_func_003972A0(hud_get_texture_us(0xE99A, 3), d.w, e.x, e.y, w, h, 0.0f);
    }
    k = radar_blip_kind_order_us[0];
    for (i = 0; i < 16; i++) {
        q = vars->head[i];
        if (q != 0) {
            vt = vars->vt[i];
            if (vt->fn10 != 0) {
                o = q;
                do {
                    node = (u8 *)moby_pool_link(o);
                    kind = vt->fn10(o);
                    if (kind != 0) {
                        if (vt->fn8(o) == 0) {
                            if ((*(unsigned long *)&o->update_dist & (0x8208UL << 29)) != (0x8200UL << 23) || o->collision != 0) {
                                if (kind == k) {
                                    radar_draw_blip(o, kind, &cam, &v180, tex);
                                } else {
                                    usedA[kind] = 1;
                                    usedB[i][kind] = 1;
                                }
                            }
                        }
                    }
                    o = (node->moby);
                } while (o != 0);
            }
        }
    }
    if (vars->moby != 0) {
        vt = func_U_L01_00326898();
        o = vars->moby;
        if (o != 0) {
            do {
                node = (u8 *)moby_pool_link(o);
                kind = vt->fn10(o);
                if (kind != 0) {
                    if (vt->fn8(o) == 0) {
                        if (kind == k) {
                            radar_draw_blip(o, kind, &cam, &v180, tex);
                        } else {
                            usedC[kind] = 1;
                        }
                    }
                }
                o = ((struct Moby *)node->moby);
            } while (o != 0);
        }
    }
    for (j = 1; j < 4; j++) {
        k = radar_blip_kind_order_us[j];
        if (usedA[k] != 0) {
            for (i = 0; i < 16; i++) {
                if (usedB[i][k] != 0) {
                    o = vars->head[i];
                    vt = vars->vt[i];
                    if (o != 0) {
                        do {
                            node = (u8 *)moby_pool_link(o);
                            kind = vt->fn10(o);
                            if (kind == k) {
                                if (vt->fn8(o) == 0) {
                                    if ((*(unsigned long *)&o->update_dist & (0x8208UL << 29)) != (0x8200UL << 23) || o->collision != 0) {
                                        radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                                    }
                                }
                            }
                            o = ((struct Moby *)node->moby);
                        } while (o != 0);
                    }
                }
            }
        }
    }
    if (vars->moby != 0) {
        vt = func_U_L01_00326898();
        for (j = 1; j < 4; j++) {
            k = radar_blip_kind_order_us[j];
            if (usedC[k] != 0) {
                o = vars->moby;
                if (o != 0) {
                    do {
                        node = (u8 *)moby_pool_link(o);
                        kind = vt->fn10(o);
                        if (kind != 0) {
                            if (vt->fn8(o) == 0) {
                                if (kind == k) {
                                    radar_draw_blip((u8 *)o, kind, &cam, &v180, tex);
                                } else {
                                    usedC[kind] = 1;
                                }
                            }
                        }
                        o = ((struct Moby *)node->moby);
                    } while (o != 0);
                }
            }
        }
    }
    p = func_U_L01_003B1D10();
    if (p != 0) {
        f32 len;
        f32 s;
        f32 kk;
        s32 sz;
        vec_sub_ab(&d.v, p, hero_position_us);
        s = fe_func_0038CE68(&d.v, &cam);
        fe_func_0038CE20(&e, &cam, s);
        vec_sub_ab(&d.v, &d.v, &e);
        len = vec_length_us(&d.v);
        if (len > radar_max_range_us) {
            len = radar_max_range_us;
        } else if (len < D_L01_001DCA88_003282D8) {
            len = D_L01_001DCA88_003282D8;
        }
        s = len * (1.0f / radar_max_range_us);
        vec_rotate_by_matrix_us(&d.v, &d.v, &v180);
        vec_set_length_us(&g, &d.v, s * D_L01_001DCA94_003282D8);
        sz = radar_blip_texture_size_us;
        g.x = g.x * D_L01_001DCA8C_003282D8 + D_L01_001DCA74_003282D8 - radar_blip_half_size_default_us;
        g.y = g.y * radar_blip_scale_y_us + D_L01_001DCA78_003282D8 - radar_blip_half_size_default_us;
        kk = radar_blip_half_size_default_us;
        fx_screen_rect_textured_us((s32)(g.x * gui_screen_width_l01_us), (s32)(g.y * gui_screen_height_l01_us), (s32)((kk + kk) * gui_screen_width_l01_us),
                      (s32)((kk + kk) * gui_screen_height_l01_us), 0, 0, sz, sz, radar_target_blip_color_us, tex);
    }
}
/* localdecomp:end func_L01_003282D8 */
