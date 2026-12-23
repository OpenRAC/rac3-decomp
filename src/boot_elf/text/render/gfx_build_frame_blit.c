#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gfx_build_frame_blit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 video_wide_buffer;

typedef struct {
    u8 p0[0x150];
    s16 h150, h152, h154, h156, h158, h15A;
} GfxDrawBuffersView;
extern unsigned long gfx_frame_blit_packet[];
extern GfxDrawBuffersView *gfx_draw_buffers;
extern u8 option_widescreen[];
extern s32 video_wide_buffer;
/* localdecomp:start func_00391880 */
/* Builds the GIF packet at `gfx_frame_blit_packet` that draws the back buffer onto the screen as 16 vertical
   strips, 40 pixels wide each in progressive mode and 32 otherwise. When use_given is 0,
   full_height is taken from the widescreen option; with full_height false the picture is
   squashed vertically by 115/160. */
void gfx_build_frame_blit(s32 use_given, s32 full_height) {
    unsigned long *packet = gfx_frame_blit_packet;
    s32 half_height;
    s32 n;
    s32 i;
    packet[0] = (0xC22DUL << 46) | 1;
    packet[1] = 0xEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x8000UL << 17) | 0x261;
    packet[5] = 0x14;
    packet[6] = ((long)gfx_draw_buffers->h156 << 5) | ((long)(((u16)gfx_draw_buffers->h150 >> 6) & 0x3F) << 14) | ((long)gfx_draw_buffers->h154 << 20) | (0xEA80UL << 20);
    packet[7] = 6;
    packet[8] = (0x8800UL << 47) | 0x8010;
    packet[9] = 0x5353;
    if (use_given == 0) full_height = option_widescreen[0] != 0;
    if (full_height) half_height = gfx_draw_buffers->h15A;
    else half_height = gfx_draw_buffers->h15A * 0x73 / 0xA0;
    n = 10;
    for (i = 0; i < 16; i++) {
        if (video_wide_buffer != 0) {
            packet[n++] = i * gfx_draw_buffers->h150;
            packet[n++] = (i * 0x280 + 0x6BF8) | ((long)(0x7FF8 - half_height * 8) << 16);
            packet[n++] = ((i + 1) * gfx_draw_buffers->h150) | (0x1A0L << 20);
            packet[n++] = ((i + 1) * 0x280 + 0x6BF8) | ((long)(half_height * 8 + 0x7FF8) << 16);
        } else {
            packet[n++] = i * gfx_draw_buffers->h150;
            packet[n++] = (i * 0x200 + 0x6FF8) | ((long)(0x7FF8 - half_height * 8) << 16);
            packet[n++] = ((i + 1) * gfx_draw_buffers->h150) | (0x1A0L << 20);
            packet[n++] = ((i + 1) * 0x200 + 0x6FF8) | ((long)(half_height * 8 + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end func_00391880 */
