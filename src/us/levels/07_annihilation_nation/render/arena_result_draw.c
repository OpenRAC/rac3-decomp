#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/render_types.h"

extern s32 text_get_us(s32);

/* localdecomp:start func_L07_003C0568 */
extern void libc_sprintf();
extern char *libc_strcat(char *, char *);
extern void font_set_window_forward_us(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_0038B1E8(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box_us(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern u8 arena_result_message_format_us[];
extern u8 arena_result_winnings_format_us[];
extern char arena_result_line_separator_us[];
extern f32 D_L07_001E05A4_003C0568;
__asm__(".extern D_L07_001E05A4_003C0568, 16");
extern s32 D_L07_001E05A0_003C0568;
__asm__(".extern D_L07_001E05A0_003C0568, 16");
extern s32 screen_center_x_us;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L07_001D64E8_003C0568;
__asm__(".extern D_L07_001D64E8_003C0568, 16");

static __inline__ s32 scale_003C1EB8(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(v * D_L07_001E05A4_003C0568 + 0.5f + (D_L07_001E05A0_003C0568 == 1 ? z0 : z1));
}

/* Draws the challenge result panel: a centered text box with the outcome (failure message or
   bolts won), plus an extra line when every challenge has been completed. */
void arena_result_draw_us(struct Moby *self) {
    char buf[0x400];
    u16 m[16];
    ArenaResultDrawArenaResultVars *p = self->pvar;
    u32 y;
    s32 h, w;

    switch (p->state) {
    case 0:
        libc_sprintf(buf, arena_result_message_format_us, text_get_us(0x58B));
        break;
    case -1:
        libc_sprintf(buf, arena_result_message_format_us, text_get_us(0x269));
        break;
    case -2:
        libc_sprintf(buf, arena_result_message_format_us, text_get_us(0x185E));
        break;
    case -3:
        libc_sprintf(buf, arena_result_message_format_us, text_get_us(0x1660));
        break;
    default: {
        u8 *fmt = arena_result_winnings_format_us;
        s32 a = text_get_us(0x269);
        s32 b = text_get_us(0x125C);
        s32 c = text_get_us(0x282);
        libc_sprintf(buf, fmt, a, b, p->state, c);
        break;
    }
    }
    if (p->unk_3B) {
        libc_strcat(buf, arena_result_line_separator_us);
        libc_strcat(buf, (char *)text_get_us(0x12B3));
    }
    m[12] = 2;
    m[13] = 2;
    font_set_window_forward_us(m, scale_003C1EB8(256.0f), scale_003C1EB8(384.0f), screen_center_x_us - 0x90, screen_center_x_us + 0x90, screen_center_x_us, 0x140, 0x10, 0x27);
    func_0038B1E8(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    w = ((s16)m[6] >> 1) + 8;
    h = ((s16)m[7] >> 1) + 8;
    draw_rounded_box_us(((s16)m[5]) - h, ((s16)m[5]) + h, ((s16)m[4]) - w, ((s16)m[4]) + w, 0x33, 0x331465B7);
    hud_box_frame_draw(0x33, 0x332299DE, (s16)m[5] - h, (s16)m[5] + h, (s16)m[4] - w, (s16)m[4] + w);
    m[9] &= 0xFFFB;
    func_0038B1E8(m, 0x8066CCFFL, buf, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L07_001D64E8_003C0568 = 1;
}
/* localdecomp:end func_L07_003C0568 */
