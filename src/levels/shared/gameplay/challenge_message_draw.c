#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B42E8 */
extern s32 text_get(s32);
extern s32 libc_sprintf();
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern char challenge_message_buffer[];
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0xE8];
} ChallengeRewardItemRow;
extern ChallengeRewardItemRow weapon_table_l01[];
extern u8 challenge_message_format_item_extra[];
extern u8 challenge_message_format_extra[];
extern u8 challenge_message_format_item[];
extern u8 challenge_message_format_amount[];
extern u8 challenge_message_format_plain[];
extern f32 screen_scale_y;
__asm__(".extern D_L01_001E11A4, 16");
extern s32 level_gui_aspect_mode;
__asm__(".extern D_L01_001E11A0, 16");
extern s32 screen_center_x;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L01_001D64E8;
__asm__(".extern D_L01_001D64E8, 16");

/* Scales a vertical screen coordinate by the factor at `screen_scale_y` and rounds it to the
   nearest integer. */
static __inline__ s32 scale_003B42E8(f32 y) {
    f32 zero_a = 0.0f, zero_b = 0.0f;
    return (s32)(y * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? zero_a : zero_b));
}

/* Builds a message from the text number and the optional amount, item name and extra phrase,
   then draws it in a framed box near the bottom center of the screen. */
void challenge_message_draw(s32 text_id, s32 amount, s32 item, s32 extra_phrase) {
    u32 text_color = 0x8066CCFF;
    s32 box_y = 0x100;
    u16 text_box[16];
    s32 h, w;
    s32 c, b, item_name;

    if (amount != 0 || item != 0 || extra_phrase != 0) {
        s32 x = text_get(0x125C);
        if (amount != 0) {
            if (extra_phrase != 0) {
                if (item != 0) {
                    c = text_get(0x282);
                    b = text_get(0x12B4);
                    item_name = text_get(((ChallengeRewardItemRow *)(item * 0xF0 + (u8 *)weapon_table_l01))->unk_04);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_item_extra, text_get(text_id), b, x, item_name, x, amount, c);
                } else {
                    c = text_get(0x282);
                    b = text_get(0x12B4);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_extra, text_get(text_id), b, x, amount, c);
                }
            } else {
                if (item != 0) {
                    c = text_get(0x282);
                    item_name = text_get(((ChallengeRewardItemRow *)(item * 0xF0 + (u8 *)weapon_table_l01))->unk_04);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_item, text_get(text_id), x, item_name, x, amount, c);
                } else {
                    c = text_get(0x282);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_amount, text_get(text_id), x, amount, c);
                }
            }
        }
    } else {
        libc_sprintf(challenge_message_buffer, challenge_message_format_plain, text_get(text_id));
    }
    font_set_window_forward(text_box, scale_003B42E8((f32)box_y), scale_003B42E8(384.0f), screen_center_x - 0x90, screen_center_x + 0x90, screen_center_x, 0x140, 0x10, 0x27);
    text_box[12] = 2;
    text_box[13] = 2;
    text_box_draw(text_box, text_color, challenge_message_buffer, -1, 0x80000000UL, 1.0f, 1.0f);
    w = (s16)text_box[6] / 2 + 8;
    h = (s16)text_box[7] / 2 + 8;
    draw_rounded_box((s16)text_box[5] - h, (s16)text_box[5] + h, (s16)text_box[4] - w, (s16)text_box[4] + w, 0x33, 0x331465B7);
    hud_box_frame_draw(0x60, 0x332299DE, (s16)text_box[5] - h, (s16)text_box[5] + h, (s16)text_box[4] - w, (s16)text_box[4] + w);
    text_box[9] &= 0xFFFB;
    text_box_draw(text_box, text_color, challenge_message_buffer, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L01_001D64E8 = 1;
}
/* localdecomp:end func_L01_003B42E8 */
