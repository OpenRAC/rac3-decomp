#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003FF240 (src/levels/shared/L01_003FE908.c) */
typedef struct {
    s32 v[10];
} TextPage;
extern s32 text_screen_state_us[];
extern f32 screen_fade_level_us;
extern s32 text_screen_state_us[];

/* localdecomp:start func_L01_003FD2F0 */
typedef struct {
    s32 buffers[7];     /* 0x00 */
    u16 buffer;         /* 0x1C: the buffer drawn last */
    u8 pad1E[0x22 - 0x1E];
    s16 layout;         /* 0x22: index into `text_screen_pages_us` */
    u8 pad24[0x26 - 0x24];
    s16 active;         /* 0x26 */
    u8 pad28[0x2C - 0x28];
    s32 timer;          /* 0x2C */
    u8 pad30[0x370 - 0x30];
    s32 delay;          /* 0x370 */
    s32 fade;           /* 0x374 */
} TextScreenState;
extern TextPage text_screen_pages_us[];
extern s32 gs_frame_buffer_address[];
extern s32 D_L01_001D60C0_003FD2F0;
__asm__(".extern D_L01_001D60C0_003FD2F0, 4");
extern void func_00384B68(s32);
extern long func_003A42E0(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void func_00384C98(void);
extern void func_003866E8(s32, s32, s32, s32);

void text_screen_draw_us(void)
{
    TextScreenState *g = (TextScreenState *)text_screen_state_us;
    s32 i, fade;
    f32 t;

    if (g->active) {
        func_00384B68(0);
        func_003A42E0(g->buffers[(s16)(g->buffer ^ 1)] + 16, gs_frame_buffer_address[0], 512, 416);
        text_screen_draw_title();
        switch (text_screen_pages_us[g->layout].v[6]) {
        case 0:
            for (i = 0; i < text_screen_pages_us[g->layout].v[7]; i++) {
                if (g->timer < D_L01_001D60C0_003FD2F0)
                    t = (f32)g->timer / (f32)D_L01_001D60C0_003FD2F0;
                else if (text_screen_pages_us[g->layout].v[9] - D_L01_001D60C0_003FD2F0 < g->timer)
                    t = (f32)(text_screen_pages_us[g->layout].v[9] - g->timer) / (f32)D_L01_001D60C0_003FD2F0;
                else
                    t = 1.0f;
                text_screen_draw_fading_line(i, t);
            }
            break;
        case 1:
        case 2: {
            TextScreenState *s;
            s32 j, n;
            for (j = 0; j < text_screen_pages_us[((TextScreenState *)text_screen_state_us)->layout].v[7]; j = n) {
                n = j + 1;
                s = (TextScreenState *)text_screen_state_us;
                text_screen_draw_sliding_line(j, 1.0f - ((f32)s->timer - (f32)(text_screen_pages_us[s->layout].v[7] - n) * (f32)s->delay) / (f32)s->fade);
            }
            break;
        }
        }
        func_00384C98();
    }
    func_003866E8(0, 0, 0, (s32)(screen_fade_level_us * 128.0f));
}
/* localdecomp:end func_L01_003FD2F0 */
