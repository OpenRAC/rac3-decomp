#include "common.h"
#include "version.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/vector.h"

/* localdecomp:start func_L39_00603658 */
typedef struct {
    /* 0x00 */ u8 b[8];
} MessageBoxOffsetCopyMp;
typedef struct {
    /* 0x00 */ u8 b[24];
} MessageBoxTextOffsetsCopyMp;
typedef struct {
    /* 0x00 */ s32 v[6];
} MessageBoxTextOffsetsMp;
typedef struct {
    f32 *pos;            /* 0x0 */
    u8 unk_04[4];
    u32 *col;            /* 0x8 */
    u32 *c;              /* 0xC */
    u8 widget[0x3C];         /* 0x10 */
    u8 widget2[0x13C];        /* 0x4C */
    s32 half_width;
    s32 half_height;
    s32 line_count;
    u8 unk_194[8];
    s32 text_x_offset;
    u8 unk_1A0[4];
    s32 style;
    u8 unk_1A8[8];
    f32 unk_1B0;
    u8 unk_1B4[4];
    s32 lines[1];
} MessageBoxMp;
__asm__(".extern D_L39_002454B4, 4");
extern MessageBoxOffsetCopyMp message_box_corner_offset_mp __attribute__((section(".data")));
extern MessageBoxOffsetCopyMp message_box_edge_offset_mp __attribute__((section(".data")));
extern MessageBoxTextOffsetsCopyMp message_box_split_text_offsets_mp;
extern MessageBoxTextOffsetsCopyMp message_box_text_offsets_mp;
extern s32 *mp_local_player_count;
extern s32 font_index_mp;
extern f32 message_box_model_scale_mp;
extern f32 message_box_model_scale_small_mp;
extern f32 mp_split_text_width_table[] __attribute__((section(".sdata")));
extern void draw_gradient_rect(s32, s32, s32, s32, s32, void *);
extern void font_select(s32);
extern void font_draw_string(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);
extern void widget_set_position(void *, f32, f32, f32, f32);
extern void widget_set_size(void *, f32, f32, f32, f32);
extern void model_widget_draw_mp(void *);

static __inline__ u32 setAlpha_00603658(u32 c, s32 a) {
    return (c & 0xFFFFFF) | (a << 24);
}

/* Draws a message box: its background, the corner and edge models around it and its lines of
   text. Style 1 scales the text for split screen. */
void message_box_draw_mp(MessageBoxMp *box) {
    u32 colors[4];
    Vec2f corner_offset;
    Vec2f edge_offset;
    MessageBoxTextOffsetsMp C1;
    MessageBoxTextOffsetsMp C2;
    f32 model_scale;
    f32 text_scale;
    s32 ix, iy;
    s32 i, save, step;
    u32 c;
    s32 alpha;
    c = *box->col;
    alpha = c >> 24;
    if (alpha > 0x60) alpha = 0x60;
    c = setAlpha_00603658(c, alpha);
    colors[0] = c; colors[1] = c; colors[2] = c; colors[3] = c;
    draw_gradient_rect((s32)(box->pos[0] - box->half_width), (s32)(box->pos[1] - box->half_height),
                  (s32)(box->pos[0] + box->half_width + 2.0f), (s32)(box->pos[1] + box->half_height),
                  0xFFFFF0, colors);
    *(MessageBoxOffsetCopyMp *)&corner_offset = message_box_corner_offset_mp;
    *(MessageBoxOffsetCopyMp *)&edge_offset = message_box_edge_offset_mp;
    model_scale = 1.0f;
    if (box->style == 0) {
        model_scale = (*mp_local_player_count >= 3) ? message_box_model_scale_small_mp : message_box_model_scale_mp;
    }
    text_scale = 1.0f;
    if (*mp_local_player_count >= 2) {
        text_scale = mp_split_text_width_table[*mp_local_player_count - 1] / mp_split_text_width_table[0];
    }
    step = BY_VERSION(0x10, 0x10, 0x15);
    i = 0;
    widget_set_position(box->widget, box->pos[0] - box->half_width - corner_offset.x, box->pos[1] - box->half_height - corner_offset.y, 0.0f, 0.0f);
    widget_set_size(box->widget, -model_scale, model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget);
    widget_set_position(box->widget, box->pos[0] + box->half_width + corner_offset.x + 1.0f, box->pos[1] - box->half_height - corner_offset.y, 0.0f, 0.0f);
    widget_set_size(box->widget, model_scale, model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget);
    widget_set_position(box->widget2, box->pos[0] + box->half_width + edge_offset.x, box->pos[1] - box->half_height - edge_offset.y, 0.0f, 0.0f);
    widget_set_size(box->widget2, model_scale, model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget2);
    widget_set_position(box->widget2, box->pos[0] - box->half_width - edge_offset.x + 1.0f, box->pos[1] - box->half_height - edge_offset.y, 0.0f, 0.0f);
    widget_set_size(box->widget2, -model_scale, model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget2);
    widget_set_position(box->widget2, box->pos[0] + box->half_width + edge_offset.x, box->pos[1] - box->half_height - edge_offset.y + box->unk_1B0, 0.0f, 0.0f);
    widget_set_size(box->widget2, model_scale, -model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget2);
    widget_set_position(box->widget2, box->pos[0] - box->half_width - edge_offset.x + 1.0f, box->pos[1] - box->half_height - edge_offset.y + box->unk_1B0, 0.0f, 0.0f);
    widget_set_size(box->widget2, -model_scale, -model_scale, 0.0f, 0.0f);
    model_widget_draw_mp(box->widget2);
    ix = (s32)(box->pos[0] - box->half_width + box->text_x_offset);
    iy = (s32)(box->pos[1] - box->half_height);
    *(MessageBoxTextOffsetsCopyMp *)&C1 = message_box_split_text_offsets_mp;
    *(MessageBoxTextOffsetsCopyMp *)&C2 = message_box_text_offsets_mp;
    switch (box->style) {
    case 0:
        if (box->lines[0] != 0 && box->line_count > 0) {
            for (; i < box->line_count; i++) {
                save = font_index_mp;
                font_select(1);
                font_draw_string(*box->c, box->lines[i], -1, (f32)(ix + C2.v[2]), (f32)(iy + C2.v[3] + i * step), 1.0f, 1.0f,
                              0, 1, 0x80000000, 2.0f, 2.0f);
                font_select(save);
            }
        }
        break;
    case 1:
        if (box->lines[0] != 0 && box->line_count > 0) {
            for (; i < box->line_count; i++) {
                font_select(1);
                if (*mp_local_player_count >= 2) {
                    font_draw_string(*box->c, box->lines[i], -1, (f32)ix + C1.v[2], (f32)iy + C1.v[3] + (f32)(i * step), text_scale, text_scale,
                                  0, 1, 0x80000000, 1.0f, 1.0f);
                } else {
                    font_draw_string(*box->c, box->lines[i], -1, (f32)(ix + C1.v[2]), (f32)(iy + C1.v[3] + i * step + 2), 1.0f, 1.0f,
                                  0, 1, 0x80000000, 2.0f, 2.0f);
                }
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L39_00603658 */
