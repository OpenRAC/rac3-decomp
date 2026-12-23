#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L07_003C1EB8 */
/* following rac3-decomp's `challenge_draw_result` */
typedef struct { u8 pad00[0x30]; s32 f30; u8 pad34[7]; u8 b3B; } ArenaResultVars;
extern s32 libc_sprintf();
extern char *libc_strcat(char *, char *);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern u8 arena_result_message_format[];
extern u8 arena_result_winnings_format[];
extern char arena_result_line_separator[];
extern u8 movie_language[];
extern f32 screen_y_scale_annihilation;
__asm__(".extern D_L07_001E05A4, 16");
extern s32 D_L07_001E05A0;
__asm__(".extern D_L07_001E05A0, 16");
extern s32 screen_center_x;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L07_001D64E8;
__asm__(".extern D_L07_001D64E8, 16");

static __inline__ s32 scale_003C1EB8(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(v * screen_y_scale_annihilation + 0.5f + (D_L07_001E05A0 == 1 ? z0 : z1));
}

/* Draws the challenge result panel: a centered text box with the outcome (failure message or
   bolts won), plus an extra line when every challenge has been completed. */
void arena_result_draw(u8 *moby) {
    char text[0x400];
    u16 box[16];
    ArenaResultVars *vars = *(ArenaResultVars **)(moby + 0x68);
    u32 line_height;
    s32 half_height, half_width;

    switch (vars->f30) {
    case 0:
        libc_sprintf(text, arena_result_message_format, text_get(0x58B));
        break;
    case -1:
        libc_sprintf(text, arena_result_message_format, text_get(0x269));
        break;
    case -2:
        libc_sprintf(text, arena_result_message_format, text_get(0x185E));
        break;
    case -3:
        libc_sprintf(text, arena_result_message_format, text_get(0x1660));
        break;
    default: {
        u8 *format = arena_result_winnings_format;
        s32 prefix = text_get(0x269);
        s32 middle = text_get(0x125C);
        s32 suffix = text_get(0x282);
        libc_sprintf(text, format, prefix, middle, vars->f30, suffix);
        break;
    }
    }
    if (vars->b3B) {
        libc_strcat(text, arena_result_line_separator);
        libc_strcat(text, (char *)text_get(0x12B3));
    }
    half_width = 0x90;
    line_height = movie_language[0] == 2 ? half_width : 0x80;
    box[12] = 2;
    box[13] = 2;
    font_set_window_forward((s16 *)box, scale_003C1EB8(256.0f), scale_003C1EB8((f32)(s32)(line_height + 0x100)), screen_center_x - 0x90, screen_center_x + 0x90, screen_center_x, (line_height >> 1) | 0x100, 0x10, 0x27);
    text_box_draw(box, 0x8066CCFFL, text, -1, 0x80000000UL, 1.0f, 1.0f);
    half_width = ((s16)box[6] >> 1) + 8;
    half_height = ((s16)box[7] >> 1) + 8;
    draw_rounded_box(((s16)box[5]) - half_height, ((s16)box[5]) + half_height, ((s16)box[4]) - half_width, ((s16)box[4]) + half_width, 0x33, 0x331465B7);
    hud_box_frame_draw(0x33, 0x332299DE, (s16)box[5] - half_height, (s16)box[5] + half_height, (s16)box[4] - half_width, (s16)box[4] + half_width);
    box[9] &= 0xFFFB;
    text_box_draw(box, 0x8066CCFFL, text, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L07_001D64E8 = 1;
}
/* localdecomp:end func_L07_003C1EB8 */
