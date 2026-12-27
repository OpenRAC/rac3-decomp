#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_options_list_layout.h"

/* localdecomp:start func_L39_005E5118 */
typedef struct {
    s32 unk_00;
    void *unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 row_count;
    s32 column_count;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24[4];
    f32 unk_34[4];
    f32 unk_44[4];
} MpOptionsListParams;

__asm__(".extern D_001D8374_sda, 4");
__asm__(".extern D_001D8388_sda, 4");
__asm__(".extern D_001D838C_sda, 4");
__asm__(".extern D_001D8390_sda, 4");
__asm__(".extern D_001D8394_sda, 4");
__asm__(".extern D_001D8398_sda, 4");
__asm__(".extern D_001D839C_sda, 4");
extern s32 *mp_local_player_count;
extern s32 mp_weapon_right_column;
extern f32 mp_tip_box_height;
extern f32 mp_map_backdrop_x;
extern f32 mp_map_scroll_step;
extern f32 mp_splash_panorama_x;
extern f32 mp_splash_scroll_step;
extern f32 mp_splash_logo_left;

extern s32 gui_context_index(void);
extern void *mp_text_buffer_get(s32);
extern void *list_widget_get(s32);
extern s32 list_widget_init(void *, void *);
extern void list_widget_set_highlight(void *, s32, f32, f32, f32, f32, f32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment(void *, s32, s32, s32);
extern void mp_options_refresh_texts(void);
extern s32 mp_memset(void *, s32, s32);
extern void font_select(s32);
extern void list_widget_fit_columns(s32, s32, f32, f32 *, f32 *);
extern void list_widget_set_text_size(void *, s32, s32, f32, f32);
extern void list_widget_set_column_font(void *, s32, s32);

/* Sets up and lays out the current player's option list, placed according to the number of
   players. With two or more players it also measures the cell texts and shrinks them to fit. */
void mp_options_list_layout(void) {
    MpOptionsListParams desc;
    f32 column_widths[2];
    f32 text_scale;
    f32 u;
    s32 list_index = 0;
    s32 context;
    s32 i;
    s32 j;
    f32 a = 0.5f;
    f32 b = 10.439128f;
    f32 c = a;
    f32 r = 0.817342f;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 k4;

    context = gui_context_index();
    switch (context) {
    case 0:
        break;
    case 1:
        list_index = 1;
        break;
    case 2:
        list_index = 2;
        break;
    case 3:
        list_index = 3;
        break;
    }
    if (*mp_local_player_count >= 3) {
        c = 0.0f;
        b = 10.0f;
        switch (context) {
        case 0:
        case 2:
            a = 0.5f;
            break;
        case 1:
        case 3:
            a = 1.5f;
            break;
        }
    } else if (*mp_local_player_count >= 2) {
        c = 0.0f;
        b = 10.0f;
        switch (context) {
        case 0:
            a = 0.5f;
            break;
        case 1:
            a = 1.0f;
            break;
        }
    }
    desc.unk_00 = 0x200;
    mp_weapon_right_column = 4;
    mp_map_scroll_step = 0.139494f;
    mp_tip_box_height = 0.290759f;
    desc.unk_04 = mp_text_buffer_get(context);
    desc.unk_1C = mp_tip_box_height;
    desc.unk_20 = mp_map_scroll_step;
    desc.unk_08 = 0x14;
    desc.unk_0C = mp_weapon_right_column;
    desc.row_count = mp_weapon_right_column > 8 ? 8 : mp_weapon_right_column;
    desc.column_count = 2;
    desc.unk_18 = 1.0f;
    desc.unk_24[0] = mp_splash_panorama_x;
    desc.unk_24[1] = mp_splash_scroll_step;
    desc.unk_24[2] = 1.0f;
    desc.unk_24[3] = 1.0f;
    desc.unk_34[0] = mp_splash_logo_left;
    desc.unk_34[1] = mp_splash_scroll_step - mp_splash_panorama_x - mp_splash_logo_left;
    desc.unk_34[2] = 0.0f;
    desc.unk_34[3] = 0.0f;
    desc.unk_44[0] = 0.0f;
    desc.unk_44[1] = 0.0f;
    desc.unk_44[2] = 0.0f;
    desc.unk_44[3] = 0.0f;
    list_widget_init(list_widget_get(list_index), &desc);
    k1 = 0.0425f;
    k2 = 0.35f;
    k3 = 0.00666f;
    k4 = 0.03f;
    list_widget_set_highlight(list_widget_get(list_index), 0, a, r, 0.045f, k1, k2);
    list_widget_set_rect(list_widget_get(list_index), a, c, r, b);
    list_widget_set_panel_style(list_widget_get(list_index), 1, mp_map_backdrop_x, k3, k4);
    list_widget_set_column_alignment(list_widget_get(list_index), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(list_index), 1, 2, 3);
    mp_options_refresh_texts();
    if (*mp_local_player_count >= 2) {
        text_scale = 1.0f;
        mp_memset(column_widths, 0, 8);
        font_select(1);
        list_widget_fit_columns(desc.row_count, desc.column_count, mp_splash_scroll_step - mp_splash_panorama_x, &text_scale, column_widths);
        if (text_scale > 1.0f) {
            text_scale = 1.0f;
        }
        u = text_scale;
        desc.unk_34[0] = column_widths[0];
        desc.unk_34[1] = column_widths[1];
        desc.unk_18 = u;
        list_widget_init(list_widget_get(list_index), &desc);
        list_widget_set_highlight(list_widget_get(list_index), 0, 0.5f, r, 0.09f, k1, k2);
        list_widget_set_rect(list_widget_get(list_index), a, c, r, b);
        list_widget_set_panel_style(list_widget_get(list_index), 1, mp_map_backdrop_x, k3, k4);
        list_widget_set_column_alignment(list_widget_get(list_index), 0, 1, 3);
        list_widget_set_column_alignment(list_widget_get(list_index), 1, 2, 3);
        if (*mp_local_player_count >= 2) {
            u = u + u;
        }
        for (i = 0; i < desc.row_count; i++) {
            for (j = 0; j < desc.column_count; j++) {
                list_widget_set_text_size(list_widget_get(list_index), j, i + 1, text_scale, u);
            }
        }
        mp_options_refresh_texts();
    }
    list_widget_set_column_font(list_widget_get(list_index), 0, 1);
    list_widget_set_column_font(list_widget_get(list_index), 1, 1);
}
/* localdecomp:end func_L39_005E5118 */
