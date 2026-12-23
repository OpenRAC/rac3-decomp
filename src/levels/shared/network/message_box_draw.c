#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/message_box_draw.h"

typedef struct ImageLoader ImageLoader;
typedef struct {
    s32 pad[3];
    void (*fn)(ImageLoader *);
} ImageLoaderVtable;
struct ImageLoader {
    s32 pad;
    ImageLoaderVtable *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern void message_box_draw(s32 r);
extern void fill_screen_rgba(s32, s32, s32, s32);

/* localdecomp:start func_L01_004968C0 */
/* following rac3-decomp's `arena_result_draw` */
extern void fill_screen_rgba(s32, s32, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern char message_box_text_format[];
extern f32 screen_scale_y;
__asm__(".extern D_L01_001E11A4, 16");
extern s32 level_gui_aspect_mode;
__asm__(".extern D_L01_001E11A0_004968C0, 16");
extern s32 screen_center_x;
__asm__(".extern D_001D4BC8, 16");

/* Scales a vertical coordinate by the factor `screen_scale_y` and rounds it to an integer. */
static __inline__ s32 scale_004968C0(f32 y) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(y * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? z0 : z1));
}

/* Dims the screen and draws a centered message box: the string with number r combined with
   string 0xCD5, over a rounded box sized from the measured text. */
void message_box_draw(s32 text_id) {
    char message[0x400];
    u16 box[16];
    s32 half_height, half_width;

    fill_screen_rgba(0, 0, 0, 0x60);
    libc_sprintf(message, message_box_text_format, text_get(text_id), text_get(0xCD5));
    box[12] = 2;
    box[13] = 2;
    font_set_window_forward((s16 *)box, scale_004968C0(256.0f), scale_004968C0(384.0f), screen_center_x - 0x90, screen_center_x + 0x90, screen_center_x, 0x140, 0x10, 0x27);
    text_box_draw(box, 0x8066CCFFL, message, -1, 0x80000000UL, 1.0f, 1.0f);
    half_width = ((s16)box[6] >> 1) + 8;
    half_height = ((s16)box[7] >> 1) + 8;
    draw_rounded_box(((s16)box[5]) - half_height, ((s16)box[5]) + half_height, ((s16)box[4]) - half_width, ((s16)box[4]) + half_width, 0x33, 0x331465B7);
    hud_box_frame_draw(0x33, 0x332299DE, (s16)box[5] - half_height, (s16)box[5] + half_height, (s16)box[4] - half_width, (s16)box[4] + half_width);
    box[9] &= 0xFFFB;
    text_box_draw(box, 0x8066CCFFL, message, -1, 0x80000000UL, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_004968C0 */
