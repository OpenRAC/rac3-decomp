#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_l01_label_show.h"

LINKER_REMNANT("asm/levels", func_L01_004CDB68);

/* localdecomp:start func_L01_004CDB70 */
/* localdecomp:start func_L01_004CDB70 */
extern s32 font_current_index;
extern void font_select(s32);
extern s32 text_width_font1_004CDB70(void *, s32);
extern s32 font_string_width_unscaled_004CDB70(void *, s32);

/* Shows a single-line text label at (x, y) for the given number of frames: measures the text in
   the chosen font (0 or 1) and sets the label's scale or opacity to 1. */
void hud_l01_label_show(u8 *label, s32 font, s32 frames, f32 x, f32 y)
{
    u8 *text = label + 0x88;
    s32 saved_setting;

    (*(f32 **)label)[0] = x;
    (*(f32 **)label)[1] = y;
    label[0x187] = 0;
    *(u8 **)(label + 0x1B8) = text;
    saved_setting = font_current_index;
    *(s32 *)(label + 0x1A4) = font;
    *(s32 *)(label + 0x198) = frames;
    font_select(1);
    switch (*(s32 *)(label + 0x1A4)) {
    case 0:
        *(s32 *)(label + 0x1B4) = text_width_font1_004CDB70(text, -1);
        break;
    case 1:
        *(s32 *)(label + 0x1B4) = font_string_width_unscaled_004CDB70(text, -1);
        break;
    case 2:
        break;
    }
    font_select(saved_setting);
    *(s32 *)(label + 0x190) = 1;
    **(f32 **)(label + 4) = 1.0f;
}
/* localdecomp:end func_L01_004CDB70 */
/* localdecomp:end func_L01_004CDB70 */

/* localdecomp:start func_L01_004CDC38 */
typedef struct {
    f32 x;
    f32 y;
} HudLabelPosition;
typedef struct {
    HudLabelPosition *pos;
    f32 *scale;
    u8 pad8[0x80];
    u8 text[0x108];
    s32 lineCount;
    s32 pad194;
    s32 f198;
    s32 pad19C[2];
    s32 mode;
    s32 pad1A8[3];
    s32 maxWidth;
    u8 *lines[0x1E];
} HudLinesLabel;

extern s32 func_0011A264(void *, s32, s32);
extern s32 font_current_index;
extern void font_select(s32);
extern s32 font_string_width_unscaled_004CDC38(u8 *, s32);
extern s32 text_width_font1_004CDC38(u8 *, s32);

/* Like the single-line label, but splits the text into lines at bytes of value 1 and takes the
   widest line as the label's width. */
void hud_label_show_lines(void *label, s32 font, s32 frames, f32 x, f32 y) {
    HudLinesLabel *self = label;
    u8 line[0x100];
    s32 saved_setting;
    s32 width = 1;
    s32 line_length = 0;
    s32 one_line = 1;
    s32 i = 0;

    self->pos->x = x;
    self->pos->y = y;
    self->f198 = frames;
    self->mode = font;
    self->text[0xFF] = 0;
    self->lineCount = 1;
    self->maxWidth = 0;
    func_0011A264(line, 0, 0x100);
    func_0011A264(self->lines, 0, 0x78);
    saved_setting = font_current_index;
    self->lines[self->lineCount - 1] = self->text;
    font_select(1);
    for (; i < 0xFF && self->text[i] != 0; i++) {
        if (self->text[i] == 1) {
            self->text[i] = 0;
            line[line_length] = 0;
            one_line = 0;
            self->lines[self->lineCount] = &self->text[i + 1];
            self->lineCount++;
            if (self->mode != 1) {
                if (self->mode < 2) {
                    if (self->mode == 0) {
                        width = text_width_font1_004CDC38(line, -1);
                    }
                }
            } else {
                width = font_string_width_unscaled_004CDC38(line, -1);
            }
            line_length = 0;
            self->maxWidth = (self->maxWidth < width) ? width : self->maxWidth;
        } else {
            line[line_length] = self->text[i];
            line_length++;
        }
    }
    if (one_line) {
        if (self->mode != 1) {
            if (self->mode < 2) {
                if (self->mode == 0) {
                    self->maxWidth = text_width_font1_004CDC38(line, -1);
                }
            }
        } else {
            self->maxWidth = font_string_width_unscaled_004CDC38(line, -1);
        }
    } else {
        if (self->mode != 1) {
            if (self->mode < 2) {
                if (self->mode == 0) {
                    width = text_width_font1_004CDC38(line, -1);
                }
            }
        } else {
            width = font_string_width_unscaled_004CDC38(line, -1);
        }
        self->maxWidth = (self->maxWidth < width) ? width : self->maxWidth;
    }
    font_select(saved_setting);
    *self->scale = 1.0f;
}
/* localdecomp:end func_L01_004CDC38 */

/* localdecomp:start func_L01_004CDEA8 */
extern s32 func_11BB58(void *, s32, s32);
extern void hud_label_show_lines(void *, s32, s32, f32, f32);

/* Copies a string into the HUD's message box at +0x4ED0 and shows it for count frames (300 when
   count is -1). */
void hud_l01_message_show(u8 *hud, s32 text, s32 frames)
{
    s32 duration = (frames == -1) ? 300 : frames;
    u8 *label = hud + 0x4ED0;

    func_11BB58((void *)(hud + 0x4F58), text, 255);
    hud_label_show_lines((void *)label, 1, duration, 255.0f, 80.0f);
}
/* localdecomp:end func_L01_004CDEA8 */

/* localdecomp:start func_L01_004CDF10 */
/* Hides the HUD's message box by zeroing its scale or opacity. */
void hud_l01_message_hide(u8 *hud) {
    **(s32 **)(hud + 20180) = 0;
}
/* localdecomp:end func_L01_004CDF10 */
