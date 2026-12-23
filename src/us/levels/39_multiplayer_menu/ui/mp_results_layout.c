#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006A79C0. */
/* localdecomp:start func_L39_006A5108 */
typedef struct S_006A5108_obj S_006A5108_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(S_006A5108_obj *, s32, s32);
    u8 pad20[0x8];
    void (*f28)(S_006A5108_obj *, f32, f32);
    void (*f2C)(S_006A5108_obj *, f32, f32);
    u8 pad30[0x10];
    void (*f40)(S_006A5108_obj *, s32);
    void (*f44)(S_006A5108_obj *, s32, f32, f32);
    void (*f48)(S_006A5108_obj *, s32, s32);
    void (*f4C)(S_006A5108_obj *, s32, s32);
    u8 pad50[0xC];
    void (*f5C)(S_006A5108_obj *, f32);
} S_006A5108_vt;
struct S_006A5108_obj {
    u8 pad0[0x60];
    S_006A5108_vt *vt;
};
typedef struct {
    u8 pad0[0x110];
    S_006A5108_obj *w[0x42];
} ResultsScreen;
typedef struct {
    f32 a, b, c, d;
    u32 e;
} S_006A5108_r;
typedef struct {
    s32 a;
    f32 b, c, d, e;
    u32 f;
} S_006A5108_q;
extern S_006A5108_r mp_results_title_panel_us, D_L39_004B0568_006A5108, D_L39_004B05C8_006A5108, mp_results_map_panel_us, mp_results_scores_panel_us;
extern S_006A5108_q mp_results_heading_bars_us, mp_results_row_bars_us, mp_results_lower_bars_us;
extern f32 mp_results_title_bounds_us[], mp_results_winner_bounds_us[], mp_results_time_bounds_us[], mp_results_caption_bounds_us[], mp_results_map_image_bounds_us[];
typedef struct {
    f32 x, y;
    f32 xs[5];
    f32 ys[5];
    f32 dy;
} S_006A5108_t;
extern S_006A5108_t D_L39_004B0688_006A5108;
extern const S_006A5108_t mp_results_row_layout_us;
extern f32 mp_results_marker_bounds_us[];
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);

void mp_results_layout_us(void *a0)
{
    ResultsScreen *p = a0;
    s32 i, j, xIndex;
    f32 y;

    mp_menu_scroll_arrow_set(p, 0, mp_results_title_panel_us.a, mp_results_title_panel_us.b, mp_results_title_panel_us.c, mp_results_title_panel_us.d, mp_results_title_panel_us.e);
    p->w[0]->vt->f28(p->w[0], mp_results_title_bounds_us[0], mp_results_title_bounds_us[1]);
    p->w[0]->vt->f2C(p->w[0], mp_results_title_bounds_us[2], mp_results_title_bounds_us[3]);
    p->w[0]->vt->f4C(p->w[0], 0x40, 1);
    p->w[0]->vt->f48(p->w[0], 3, 3);
    p->w[0]->vt->f1C(p->w[0], 1, 0);
    mp_menu_scroll_arrow_set(p, 1, D_L39_004B0568_006A5108.a, D_L39_004B0568_006A5108.b, D_L39_004B0568_006A5108.c, D_L39_004B0568_006A5108.d, D_L39_004B0568_006A5108.e);
    mp_menu_row_bars_set(p, 0, mp_results_heading_bars_us.a, mp_results_heading_bars_us.b, mp_results_heading_bars_us.c, mp_results_heading_bars_us.d, mp_results_heading_bars_us.e, mp_results_heading_bars_us.f);
    p->w[1]->vt->f28(p->w[1], mp_results_winner_bounds_us[0], mp_results_winner_bounds_us[1]);
    p->w[1]->vt->f2C(p->w[1], mp_results_winner_bounds_us[2], mp_results_winner_bounds_us[3]);
    p->w[1]->vt->f40(p->w[1], 1);
    p->w[1]->vt->f4C(p->w[1], 0x40, 1);
    p->w[1]->vt->f48(p->w[1], 3, 3);
    p->w[1]->vt->f1C(p->w[1], 1, 0);
    p->w[1]->vt->f44(p->w[1], 1, mp_results_winner_bounds_us[2], 0.0f);
    p->w[2]->vt->f28(p->w[2], mp_results_time_bounds_us[0], mp_results_time_bounds_us[1]);
    p->w[2]->vt->f2C(p->w[2], mp_results_time_bounds_us[2], mp_results_time_bounds_us[3]);
    p->w[2]->vt->f40(p->w[2], 1);
    p->w[2]->vt->f4C(p->w[2], 0x40, 1);
    p->w[2]->vt->f48(p->w[2], 3, 3);
    p->w[2]->vt->f1C(p->w[2], 1, 0);
    mp_menu_scroll_arrow_set(p, 2, D_L39_004B05C8_006A5108.a, D_L39_004B05C8_006A5108.b, D_L39_004B05C8_006A5108.c, D_L39_004B05C8_006A5108.d, D_L39_004B05C8_006A5108.e);
    p->w[3]->vt->f28(p->w[3], mp_results_caption_bounds_us[0], mp_results_caption_bounds_us[1]);
    p->w[3]->vt->f2C(p->w[3], mp_results_caption_bounds_us[2], mp_results_caption_bounds_us[3]);
    p->w[3]->vt->f4C(p->w[3], 0x40, 1);
    mp_menu_scroll_arrow_set(p, 3, mp_results_map_panel_us.a, mp_results_map_panel_us.b, mp_results_map_panel_us.c, mp_results_map_panel_us.d, mp_results_map_panel_us.e);
    p->w[4]->vt->f28(p->w[4], mp_results_map_image_bounds_us[0], mp_results_map_image_bounds_us[1]);
    p->w[4]->vt->f2C(p->w[4], mp_results_map_image_bounds_us[2], mp_results_map_image_bounds_us[3]);
    p->w[4]->vt->f1C(p->w[4], 1, 0);
    mp_menu_scroll_arrow_set(p, 4, mp_results_scores_panel_us.a, mp_results_scores_panel_us.b, mp_results_scores_panel_us.c, mp_results_scores_panel_us.d, mp_results_scores_panel_us.e);
    mp_menu_row_bars_set(p, 1, mp_results_row_bars_us.a, mp_results_row_bars_us.b, mp_results_row_bars_us.c, mp_results_row_bars_us.d, mp_results_row_bars_us.e, mp_results_row_bars_us.f);
    mp_menu_row_bars_set(p, 2, mp_results_lower_bars_us.a, mp_results_lower_bars_us.b, mp_results_lower_bars_us.c, mp_results_lower_bars_us.d, mp_results_lower_bars_us.e, mp_results_lower_bars_us.f);

    /* Keep the X coordinate cursor independent of the widget and Y indices. */
    for (i = 0, xIndex = 0; i < 5; i++, xIndex++) {
        p->w[0x15 + i]->vt->f28(p->w[0x15 + i], D_L39_004B0688_006A5108.xs[xIndex], D_L39_004B0688_006A5108.x);
        p->w[0x15 + i]->vt->f2C(p->w[0x15 + i], D_L39_004B0688_006A5108.ys[i], D_L39_004B0688_006A5108.y);
        p->w[0x15 + i]->vt->f40(p->w[0x15 + i], 1);
        p->w[0x15 + i]->vt->f4C(p->w[0x15 + i], 0x40, 1);
        p->w[0x15 + i]->vt->f48(p->w[0x15 + i], 1, 3);
        p->w[0x15 + i]->vt->f1C(p->w[0x15 + i], 1, 0);
    }

    y = mp_results_marker_bounds_us[1];
    for (i = 0; i < 8; i++) {
        p->w[5 + i]->vt->f28(p->w[5 + i], mp_results_marker_bounds_us[0], y);
        p->w[5 + i]->vt->f2C(p->w[5 + i], mp_results_marker_bounds_us[2], mp_results_marker_bounds_us[3]);
        p->w[5 + i]->vt->f1C(p->w[5 + i], 0, 0);
        p->w[13 + i]->vt->f28(p->w[13 + i], mp_results_marker_bounds_us[0], y);
        p->w[13 + i]->vt->f2C(p->w[13 + i], mp_results_marker_bounds_us[2] * 0.7f, mp_results_marker_bounds_us[3] * 0.7f);
        p->w[13 + i]->vt->f1C(p->w[13 + i], 0, 0);
        y += mp_results_marker_bounds_us[5];
    }

    for (j = 0; j < 8; j++) {
        for (i = 0; i < 5; i++) {
            if (i == 0) {
                p->w[0x1A + j * 5]->vt->f5C(p->w[0x1A + j * 5], 0.2f);
                p->w[0x1A + j * 5]->vt->f44(p->w[0x1A + j * 5], 1, 0.2f, 0.0f);
            }
            p->w[0x1A + j * 5 + i]->vt->f28(p->w[0x1A + j * 5 + i], mp_results_row_layout_us.xs[i], mp_results_row_layout_us.x + mp_results_row_layout_us.dy * (f32)j);
            p->w[0x1A + j * 5 + i]->vt->f2C(p->w[0x1A + j * 5 + i], mp_results_row_layout_us.ys[i], mp_results_row_layout_us.y);
            p->w[0x1A + j * 5 + i]->vt->f40(p->w[0x1A + j * 5 + i], 1);
            p->w[0x1A + j * 5 + i]->vt->f4C(p->w[0x1A + j * 5 + i], 0x40, 1);
            p->w[0x1A + j * 5 + i]->vt->f48(p->w[0x1A + j * 5 + i], 1, 3);
            p->w[0x1A + j * 5 + i]->vt->f1C(p->w[0x1A + j * 5 + i], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A5108 */
