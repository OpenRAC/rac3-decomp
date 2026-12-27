#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"

/*
 * NTSC-U version of `message_box_layout_mp`, which splits a text box's string into lines at the
 * 0x01 bytes and keeps the widest line's width. NTSC-U has no func_0038E150 calls around the split
 * (PAL sets 1, then restores the old value). The text is indexed rather than walked with a
 * pointer, and the line starts are stored through self.
 */

/* localdecomp:start func_L39_005FFF20 */
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412D0, 16");
extern f32 mp_split_text_width_table_us[] __attribute__((section(".sdata")));


typedef struct {
    f32 *pos;
    f32 *scale;
    u8 pad8[0x80];
    u8 text[0x100];
    u8 pad188[0x8];
    s32 counter;
    u8 pad194[0x4];
    s32 duration;
    u8 pad19C[0x8];
    s32 mode;
    u8 pad1A8[0xC];
    s32 maxw;
    MpMessageBoxLines lines;
} S_005FFF20;

/*
 * Places a message box at (x, y) and breaks its text into lines at bytes of value 1, recording the
 * line count and widest line width. mode picks how width is measured (split screen scales it); a4
 * is stored, probably a display time.
 */
void message_box_layout_mp_us(S_005FFF20 *self, s32 mode, f32 x, f32 y, s32 a4) {
    extern void *mp_memset_us(void *, s32, s32);
    extern s32 text_width_font1(u8 *, s32);
    extern s32 font_string_width_unscaled(u8 *, s32);
    extern s32 cheats_menu_pre_draw(u8 *, s32, f32);
    u8 buf[256];
    s32 w = 1;
    s32 idx = 0;
    s32 nobreak = 1;
    s32 k;
    s32 c;
    s32 i;

    self->pos[0] = x;
    self->pos[1] = y;
    self->duration = a4;
    self->mode = mode;
    self->text[0xFF] = 0;
    self->counter = 1;
    self->maxw = 0;
    mp_memset_us(buf, 0, 0x100);
    mp_memset_us(&self->lines, 0, 0x78);
    self->lines.l[self->counter - 1] = self->text;
    for (i = 0; i < 0xFF && self->text[i] != 0; i++) {
        c = self->text[i];
        if ((u8)c == 1) {
            buf[idx] = 0;
            self->text[i] = 0;
            nobreak = 0;
            self->lines.l[self->counter] = &self->text[i + 1];
            self->counter += 1;
            if (self->mode != 1) {
                if (self->mode < 2) {
                    if (self->mode == 0) {
                        w = text_width_font1(buf, -1);
                    }
                }
            } else {
                k = *mp_local_player_count_us;
                if (k >= 2) {
                    w = cheats_menu_pre_draw(buf, -1, mp_split_text_width_table_us[k - 1] / mp_split_text_width_table_us[0]);
                } else {
                    w = font_string_width_unscaled(buf, -1);
                }
            }
            idx = 0;
            self->maxw = self->maxw < w ? w : self->maxw;
        } else {
            buf[idx] = c;
            idx++;
        }
    }
    if (nobreak != 0) {
        switch (self->mode) {
        case 0:
            self->maxw = text_width_font1(buf, -1);
            break;
        case 1:
            k = *mp_local_player_count_us;
            if (k >= 2) {
                self->maxw = cheats_menu_pre_draw(buf, -1, mp_split_text_width_table_us[k - 1] / mp_split_text_width_table_us[0]);
            } else {
                self->maxw = font_string_width_unscaled(buf, -1);
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (self->mode) {
        case 0:
            w = text_width_font1(buf, -1);
            break;
        case 1:
            k = *mp_local_player_count_us;
            if (k >= 2) {
                w = cheats_menu_pre_draw(buf, -1, mp_split_text_width_table_us[k - 1] / mp_split_text_width_table_us[0]);
            } else {
                w = font_string_width_unscaled(buf, -1);
            }
            break;
        case 2:
            break;
        }
        self->maxw = self->maxw < w ? w : self->maxw;
    }
    self->scale[0] = 1.0f;
}
/* localdecomp:end func_L39_005FFF20 */
