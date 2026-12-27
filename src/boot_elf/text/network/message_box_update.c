#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
void assert_fail(void *, s32, void *);
void assert_fail(void *, s32, void *);
extern u8 D_001D8370[], D_001D8380[];
extern void widget3d_set_anim_time(void *, f32);
extern s32 widget_get_color(void *);
extern char message_two_icon_spaced_format[], message_two_icon_spaced_gap_format[], message_two_icon_format[], message_two_icon_gap_format[], message_one_icon_format[], message_one_icon_gap_format[], message_plain_format[];

LINKER_REMNANT("asm/boot_elf/remnants", func_003ACCE0);

/* localdecomp:start func_003ACCF8 */
/* Does nothing. */
s32 message_box_post_update() {
}
/* localdecomp:end func_003ACCF8 */

extern f32 D_001D8434_003ACD00;
extern f32 D_001D8438_003ACD00;
/* localdecomp:start func_003ACD00 */
__asm__(".extern D_001D8434_003ACD00, 4");
__asm__(".extern D_001D8438_003ACD00, 4");
/* Per-frame update of a message box: fades its alpha in while frames remain and out otherwise,
   applies it to all its colors, and for styles 0 and 1 recomputes the box size and stretches the
   frame pieces to match. */
s32 message_box_update(void *box_ptr) {
    GuiMessageBoxFade *box = box_ptr;
    s32 frames_left = box->show_frames;
    s32 alpha = box->fill_color[3];
    struct SpriteWidgetRecord *bracket;
    struct SpriteWidgetRecord *top_piece;
    s32 alpha_bits;
    s32 style;
    if (frames_left > 0) {
        alpha = alpha + 9;
        alpha = (alpha >= 0x81) ? 0x80 : alpha;
        box->show_frames = frames_left - 1;
    } else {
        alpha = alpha - 9;
        alpha = (alpha <= -1) ? 0 : alpha;
    }
    if (alpha == 0) {
        *box->visibility = 0;
    } else {
        f32 k14 = 14.0f;
        f32 k23 = 23.5f;
        f32 g = 0.0f;
        f32 zero;
        alpha_bits = alpha << 24;
        bracket = box->bracket;
        top_piece = box->unk_4C;
        { s32 *r = (s32 *)box->fill_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = box->text_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)widget_get_color(bracket); *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)widget_get_color(top_piece); *r = (*r & 0xFFFFFF) | alpha_bits; }
        style = box->style;
        switch (style) {
        case 0: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->unk_19C = 8;
            box->unk_1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(top_piece, k + 0.005f); }
            f = D_001D8434_003ACD00;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
            if (zero <= f) {
                widget3d_set_anim_time(bracket, f);
            }
            box->unk_1B0 = g * 306.0f + k23;
            break;
        }
        case 1: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->unk_19C = 8;
            box->unk_1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(top_piece, k + 0.005f); }
            f = D_001D8434_003ACD00;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
            if (zero <= f) {
                widget3d_set_anim_time(bracket, f);
            }
            box->unk_1B0 = g * 306.0f + k23;
            break;
        }
        case 2:
            break;
        }
    }
}
/* localdecomp:end func_003ACD00 */

/* localdecomp:start func_003ACF70 */
/* Does nothing (the update for message boxes of kind 2). */
s32 message_box_update_kind2() {
}
/* localdecomp:end func_003ACF70 */

/* localdecomp:start func_003ACF78 */
extern s32 message_box_update(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x4];
    /* 0x004 */ f32 *unk_04;
    /* 0x008 */ u8 pad_08[0x1A0];
    /* 0x1A8 */ s32 kind;
} MessageBoxUpdateBox;


/* Updates a visible message box according to its kind. */
void message_box_tick(MessageBoxUpdateBox *box) {
    s32 kind;

    if (*(box->unk_04) != 0.0f) {
        kind = (box->kind);
        switch (kind) {                          /* irregular */
        case 0:
            message_box_update(box);
            break;
        case 2:
            message_box_update_kind2(box);
            break;
        }
        message_box_post_update(box);
    }
}
/* localdecomp:end func_003ACF78 */
