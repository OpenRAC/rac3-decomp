#include "common.h"
#include "version.h"
#ifdef VERSION_ASIA
#include "structs/globals_movie.h"
#endif
#include "names/us/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_006A5108 */
typedef struct S_006A5108_obj S_006A5108_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*unk_1C)(S_006A5108_obj *, s32, s32);
    u8 pad20[0x8];
    void (*unk_28)(S_006A5108_obj *, f32, f32);
    void (*unk_2C)(S_006A5108_obj *, f32, f32);
    u8 pad30[0x10];
    void (*unk_40)(S_006A5108_obj *, s32);
    void (*unk_44)(S_006A5108_obj *, s32, f32, f32);
    void (*unk_48)(S_006A5108_obj *, s32, s32);
    void (*unk_4C)(S_006A5108_obj *, s32, s32);
    u8 pad50[0xC];
    void (*unk_5C)(S_006A5108_obj *, f32);
} S_006A5108_vt;
struct S_006A5108_obj {
    u8 pad0[0x60];
    S_006A5108_vt *vt;
};
typedef struct {
    u8 pad0[0x110];
    S_006A5108_obj *w[0x42];
} ResultsScreen;
extern struct MpResultsScoresPanel mp_results_title_panel_us, D_L39_004B0568_006A5108, D_L39_004B05C8_006A5108, mp_results_map_panel_us, mp_results_scores_panel_us;
extern struct MpResultsLowerBars mp_results_heading_bars_us, mp_results_row_bars_us, mp_results_lower_bars_us;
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

/* Position headings, team bars and the five cells in each results row. */
void mp_results_layout_us(struct MpResultsPage *a0)
{
    ResultsScreen *p = a0;
    s32 i, j, xIndex;
    f32 y;

    mp_menu_scroll_arrow_set(p, 0, mp_results_title_panel_us.x, mp_results_title_panel_us.y, mp_results_title_panel_us.width, mp_results_title_panel_us.height, mp_results_title_panel_us.color);
    p->w[0]->vt->unk_28(p->w[0], mp_results_title_bounds_us[0], mp_results_title_bounds_us[1]);
    p->w[0]->vt->unk_2C(p->w[0], mp_results_title_bounds_us[2], mp_results_title_bounds_us[3]);
    p->w[0]->vt->unk_4C(p->w[0], 0x40, 1);
    p->w[0]->vt->unk_48(p->w[0], 3, 3);
    p->w[0]->vt->unk_1C(p->w[0], 1, 0);
    mp_menu_scroll_arrow_set(p, 1, D_L39_004B0568_006A5108.x, D_L39_004B0568_006A5108.y, D_L39_004B0568_006A5108.width, D_L39_004B0568_006A5108.height, D_L39_004B0568_006A5108.color);
    mp_menu_row_bars_set(p, 0, mp_results_heading_bars_us.count, mp_results_heading_bars_us.x, mp_results_heading_bars_us.y, mp_results_heading_bars_us.height, mp_results_heading_bars_us.width, mp_results_heading_bars_us.color);
    p->w[1]->vt->unk_28(p->w[1], mp_results_winner_bounds_us[0], mp_results_winner_bounds_us[1]);
    p->w[1]->vt->unk_2C(p->w[1], mp_results_winner_bounds_us[2], mp_results_winner_bounds_us[3]);
    p->w[1]->vt->unk_40(p->w[1], 1);
    p->w[1]->vt->unk_4C(p->w[1], 0x40, 1);
    p->w[1]->vt->unk_48(p->w[1], 3, 3);
    p->w[1]->vt->unk_1C(p->w[1], 1, 0);
    p->w[1]->vt->unk_44(p->w[1], 1, mp_results_winner_bounds_us[2], 0.0f);
    p->w[2]->vt->unk_28(p->w[2], mp_results_time_bounds_us[0], mp_results_time_bounds_us[1]);
    p->w[2]->vt->unk_2C(p->w[2], mp_results_time_bounds_us[2], mp_results_time_bounds_us[3]);
    p->w[2]->vt->unk_40(p->w[2], 1);
    p->w[2]->vt->unk_4C(p->w[2], 0x40, 1);
    p->w[2]->vt->unk_48(p->w[2], 3, 3);
    p->w[2]->vt->unk_1C(p->w[2], 1, 0);
    mp_menu_scroll_arrow_set(p, 2, D_L39_004B05C8_006A5108.x, D_L39_004B05C8_006A5108.y, D_L39_004B05C8_006A5108.width, D_L39_004B05C8_006A5108.height, D_L39_004B05C8_006A5108.color);
    p->w[3]->vt->unk_28(p->w[3], mp_results_caption_bounds_us[0], mp_results_caption_bounds_us[1]);
    p->w[3]->vt->unk_2C(p->w[3], mp_results_caption_bounds_us[2], mp_results_caption_bounds_us[3]);
    p->w[3]->vt->unk_4C(p->w[3], 0x40, 1);
    mp_menu_scroll_arrow_set(p, 3, mp_results_map_panel_us.x, mp_results_map_panel_us.y, mp_results_map_panel_us.width, mp_results_map_panel_us.height, mp_results_map_panel_us.color);
    p->w[4]->vt->unk_28(p->w[4], mp_results_map_image_bounds_us[0], mp_results_map_image_bounds_us[1]);
    p->w[4]->vt->unk_2C(p->w[4], mp_results_map_image_bounds_us[2], mp_results_map_image_bounds_us[3]);
    p->w[4]->vt->unk_1C(p->w[4], 1, 0);
    mp_menu_scroll_arrow_set(p, 4, mp_results_scores_panel_us.x, mp_results_scores_panel_us.y, mp_results_scores_panel_us.width, mp_results_scores_panel_us.height, mp_results_scores_panel_us.color);
    mp_menu_row_bars_set(p, 1, mp_results_row_bars_us.count, mp_results_row_bars_us.x, mp_results_row_bars_us.y, mp_results_row_bars_us.height, mp_results_row_bars_us.width, mp_results_row_bars_us.color);
    mp_menu_row_bars_set(p, 2, mp_results_lower_bars_us.count, mp_results_lower_bars_us.x, mp_results_lower_bars_us.y, mp_results_lower_bars_us.height, mp_results_lower_bars_us.width, mp_results_lower_bars_us.color);

    /* Keep the X coordinate cursor independent of the widget and Y indices. */
    for (i = 0, xIndex = 0; i < 5; i++, xIndex++) {
        p->w[0x15 + i]->vt->unk_28(p->w[0x15 + i], D_L39_004B0688_006A5108.xs[xIndex], D_L39_004B0688_006A5108.x);
        p->w[0x15 + i]->vt->unk_2C(p->w[0x15 + i], D_L39_004B0688_006A5108.ys[i], D_L39_004B0688_006A5108.y);
        p->w[0x15 + i]->vt->unk_40(p->w[0x15 + i], 1);
        p->w[0x15 + i]->vt->unk_4C(p->w[0x15 + i], 0x40, 1);
        p->w[0x15 + i]->vt->unk_48(p->w[0x15 + i], 1, 3);
        p->w[0x15 + i]->vt->unk_1C(p->w[0x15 + i], 1, 0);
    }

    y = mp_results_marker_bounds_us[1];
    for (i = 0; i < 8; i++) {
        p->w[5 + i]->vt->unk_28(p->w[5 + i], mp_results_marker_bounds_us[0], y);
        p->w[5 + i]->vt->unk_2C(p->w[5 + i], mp_results_marker_bounds_us[2], mp_results_marker_bounds_us[3]);
        p->w[5 + i]->vt->unk_1C(p->w[5 + i], 0, 0);
        p->w[13 + i]->vt->unk_28(p->w[13 + i], mp_results_marker_bounds_us[0], y);
        p->w[13 + i]->vt->unk_2C(p->w[13 + i], mp_results_marker_bounds_us[2] * 0.7f, mp_results_marker_bounds_us[3] * 0.7f);
        p->w[13 + i]->vt->unk_1C(p->w[13 + i], 0, 0);
        y += mp_results_marker_bounds_us[5];
    }

    for (j = 0; j < 8; j++) {
        for (i = 0; i < 5; i++) {
            if (i == 0) {
                p->w[0x1A + j * 5]->vt->unk_5C(p->w[0x1A + j * 5], 0.2f);
                p->w[0x1A + j * 5]->vt->unk_44(p->w[0x1A + j * 5], 1, 0.2f, 0.0f);
            }
            p->w[0x1A + j * 5 + i]->vt->unk_28(p->w[0x1A + j * 5 + i], mp_results_row_layout_us.xs[i], mp_results_row_layout_us.x + mp_results_row_layout_us.dy * (f32)j);
            p->w[0x1A + j * 5 + i]->vt->unk_2C(p->w[0x1A + j * 5 + i], mp_results_row_layout_us.ys[i], mp_results_row_layout_us.y);
            p->w[0x1A + j * 5 + i]->vt->unk_40(p->w[0x1A + j * 5 + i], 1);
            p->w[0x1A + j * 5 + i]->vt->unk_4C(p->w[0x1A + j * 5 + i], 0x40, 1);
            p->w[0x1A + j * 5 + i]->vt->unk_48(p->w[0x1A + j * 5 + i], 1, 3);
            p->w[0x1A + j * 5 + i]->vt->unk_1C(p->w[0x1A + j * 5 + i], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A5108 */
