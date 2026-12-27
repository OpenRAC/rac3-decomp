#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/text_types.h"

extern s32 text_screen_state_us[];
extern f32 screen_fade_level_us;

/* localdecomp:start func_L01_003FD2F0 */
extern struct TextScreenPages text_screen_pages_us[];
extern s32 gs_frame_buffer_address[];
extern s32 D_L01_001D60C0_003FD2F0;
__asm__(".extern D_L01_001D60C0_003FD2F0, 4");
extern void func_00384B68(s32);
extern long packet_upload_texture_us(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void dma_close_draw_section_us(void);
extern void fill_screen_rgba_us(s32, s32, s32, s32);

/* Draws the text screen: the background picture, the page title and the lines, each fading (style
   0) or sliding (styles 1 and 2) by the page timer, then the black fade over it. */
void text_screen_draw_us(void)
{
    TextScreenDrawTextScreen *g = (TextScreenDrawTextScreen *)text_screen_state_us;
    s32 i, fade;
    f32 t;

    if (g->active) {
        func_00384B68(0);
        packet_upload_texture_us(g->buffers[(s16)(g->buffer ^ 1)] + 16, gs_frame_buffer_address[0], 512, 416);
        text_screen_draw_title();
        switch (text_screen_pages_us[g->layout].state) {
        case 0:
            for (i = 0; i < text_screen_pages_us[g->layout].unk_1C; i++) {
                if (g->timer < D_L01_001D60C0_003FD2F0)
                    t = (f32)g->timer / (f32)D_L01_001D60C0_003FD2F0;
                else if (text_screen_pages_us[g->layout].unk_24 - D_L01_001D60C0_003FD2F0 < g->timer)
                    t = (f32)(text_screen_pages_us[g->layout].unk_24 - g->timer) / (f32)D_L01_001D60C0_003FD2F0;
                else
                    t = 1.0f;
                text_screen_draw_fading_line(i, t);
            }
            break;
        case 1:
        case 2: {
            TextScreenDrawTextScreen *s;
            s32 j, n;
            for (j = 0; j < text_screen_pages_us[((TextScreenDrawTextScreen *)text_screen_state_us)->layout].unk_1C; j = n) {
                n = j + 1;
                s = (TextScreenDrawTextScreen *)text_screen_state_us;
                text_screen_draw_sliding_line(j, 1.0f - ((f32)s->timer - (f32)(text_screen_pages_us[s->layout].unk_1C - n) * (f32)s->delay) / (f32)s->fade);
            }
            break;
        }
        }
        dma_close_draw_section_us();
    }
    fill_screen_rgba_us(0, 0, 0, (s32)(screen_fade_level_us * 128.0f));
}
/* localdecomp:end func_L01_003FD2F0 */
