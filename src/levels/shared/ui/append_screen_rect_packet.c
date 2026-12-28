#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/ui/append_screen_rect_packet.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"

LINKER_REMNANT("asm/levels", func_L01_00421730);

/* localdecomp:start func_L01_00421738 */
extern long *dma_packet_cursor;
__asm__(".extern D_L01_001E1068, 16");
extern s32 screen_offset_x;
extern s32 screen_offset_y;


__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");

/* Appends a flat, alpha-blended screen rectangle from (a0, a1) to (a2, a3) in the color p4 to
   the display list. Coordinates are whole pixels, or 1/16 pixels when p5 is nonzero. */
void append_screen_rect_packet(s32 x0, s32 y0, s32 x1, s32 y1, long color, s32 subpixel) {
    long *packet;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000003;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000003;
    packet = dma_packet_cursor;
    dma_packet_cursor = packet + 2;
    packet[2] = 0x4400000000008001L;
    packet[3] = 0x4410;
    packet[4] = 70;
    packet[5] = color;
    if (subpixel != 0) {
        packet[6] = (x0 + screen_offset_x - 8) | ((long)(y0 + screen_offset_y - 8) << 16) | 0xFFFFF000000000L;
        packet[7] = (x1 + screen_offset_x - 8) | ((long)(y1 + screen_offset_y - 8) << 16) | 0xFFFFF000000000L;
    } else {
        packet[6] = ((x0 << 4) + screen_offset_x - 16) | ((long)((y0 << 4) + screen_offset_y - 16) << 16) | 0xFFFFF000000000L;
        packet[7] = ((x1 << 4) + screen_offset_x - 16) | ((long)((y1 << 4) + screen_offset_y - 16) << 16) | 0xFFFFF000000000L;
    }
    dma_packet_cursor = dma_packet_cursor + 6;
}
/* localdecomp:end func_L01_00421738 */

LINKER_REMNANT("asm/levels", func_L01_004218C8);

/* localdecomp:start func_L01_00421988 */
__asm__(".extern D_L01_001D6A08, 4");
__asm__(".extern D_L01_001D6A0C, 4");
__asm__(".extern D_L01_001D6A10, 4");
__asm__(".extern D_L01_001D6A14, 4");
__asm__(".extern D_L01_001D6A18, 4");
extern s32 screen_gauge_timer;
extern s32 screen_gauge_kind;
extern f32 screen_gauge_fill;
extern s32 screen_gauge_color;
extern s32 screen_gauge_second_color;
extern u8 screen_gauge_update(void);
extern u8 screen_gauge_draw(void);
extern void hud_callback_pair_set(void *, void *, s32);
extern void int_approach(s32 *, s32, s32);

/* Shows or refreshes the vertical on-screen gauge: registers its callbacks if it is not up (kind
   2 also takes over from another kind), and for the current kind stores the two colors and fill
   and fades it in. */
void screen_gauge_show(s32 kind, s32 color, s32 second_color, f32 fill) {
    if (screen_gauge_timer == 0 || (screen_gauge_kind != 2 && kind == 2)) {
        screen_gauge_kind = kind;
        hud_callback_pair_set(screen_gauge_update, screen_gauge_draw, 1);
    }
    if (kind == screen_gauge_kind) {
        screen_gauge_color = color;
        screen_gauge_second_color = second_color;
        screen_gauge_fill = fill;
        int_approach(&screen_gauge_timer, 10, 2);
    }
}
/* localdecomp:end func_L01_00421988 */

/* localdecomp:start func_L01_00421A30 */
__asm__(".extern D_L01_001D6A08, 4");
__asm__(".extern D_L01_001D6A0C, 4");
__asm__(".extern D_L01_001D6A10, 4");
__asm__(".extern D_L01_001D6A14, 4");
__asm__(".extern D_L01_001D6A18, 4");
extern u8 D_L01_001D6808;
__asm__(".extern D_L01_001D6808, 1");
extern u8 *hud_object;
extern s32 help_state[];
extern struct FogFlashViewSettings fog_flash_view_settings;
extern f32 screen_scale_y;
__asm__(".extern D_L01_001E11A4, 16");
extern s32 level_gui_aspect_mode;
__asm__(".extern D_L01_001E11A0_00421A30, 16");
extern void view_projection_setup(void);
extern s32 colour_lerp(s32, s32, f32);
extern void *widget3d_archive_find(void *, s32);
extern void widget3d_draw_scaled(void *, s32, f32, f32, f32, f32, f32);
extern void fx_screen_rect(s32, s32, s32, s32, s32);

static __inline__ s32 scale_00421A30(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)(v * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? z0 : z1));
}

/* Draw callback of the on-screen gauge: draws its frame and the filled segments for its kind,
   faded by the show timer, unless a help message is up or pending. */
u8 screen_gauge_draw(void) {
    f32 saved_view_width, fade;
#ifdef VERSION_KR
    s32 *help;
    s32 i, c1, c2, c3, limit_y;
    s32 bar_color;
    s32 fill_color;
#else
    s32 i, frame_color, c1, c2, c3, limit_y;
    s32 *help;
#endif

    if (hud_object != 0) {
        help = help_state;
        if (help[0] == 0 && help[9] == -1) {
            saved_view_width = fog_flash_view_settings.unk_B0;
            fog_flash_view_settings.unk_B0 = 0.62f;
            view_projection_setup();
            fade = (f32)screen_gauge_timer * 0.1f;
            BY_VERSION(frame_color, frame_color, i) = colour_lerp(0x1465B7, 0x331465B7, fade);
            c1 = colour_lerp(0x2299DE, 0x332299DE, fade);
            if (screen_gauge_kind == 3) {
                widget3d_draw_scaled(widget3d_archive_find(hud_object + 0x7090, 0x10), BY_VERSION(frame_color, frame_color, i), 484.0f, (f32)scale_00421A30(174.0f), 1.0f, 1.0f, 0.0f);
                widget3d_draw_scaled(widget3d_archive_find(hud_object + 0x7090, 0x11), c1, 484.0f, (f32)scale_00421A30(174.0f), 1.0f, 1.0f, 0.0f);
            } else {
                widget3d_draw_scaled(widget3d_archive_find(hud_object + 0x7090, 0x10), BY_VERSION(frame_color, frame_color, i), 484.0f, (f32)scale_00421A30(206.0f), 1.0f, 1.0f, 0.0f);
                widget3d_draw_scaled(widget3d_archive_find(hud_object + 0x7090, 0x11), c1, 484.0f, (f32)scale_00421A30(206.0f), 1.0f, 1.0f, 0.0f);
            }
            switch (screen_gauge_kind) {
            case 3: {
                f32 a, b, c, k;
                BY_VERSION(c1, c1, bar_color) = colour_lerp(screen_gauge_color & 0xFFFFFF, screen_gauge_color, fade);
                a = (f32)scale_00421A30(253.0f);
                b = (f32)scale_00421A30(253.0f - (1.0f - screen_gauge_fill) * 157.0f);
                k = (f32)scale_00421A30(96.0f) * 0.2f;
                c = a - k + 1.0f;
                for (i = 0; i < 10; i++) {
                    if (c <= b) {
                        c = b;
                    }
                    fx_screen_rect((s32)c, (s32)a, 0x1DD, 0x1E9, BY_VERSION(c1, c1, bar_color));
                    a -= k;
                    c -= k;
                    if (a <= b) {
                        break;
                    }
                }
                break;
            }
            case 0: {
                f32 a, b, c, k, k2;
#ifdef VERSION_KR
                if (!(screen_gauge_fill < 0.0f) && !(screen_gauge_fill > 1.0f)) {
                    fill_color = colour_lerp(screen_gauge_color & 0xFFFFFF, screen_gauge_color, fade);
#else
                if (screen_gauge_fill >= 0.0f && screen_gauge_fill <= 1.0f) {
                    c2 = colour_lerp(screen_gauge_color & 0xFFFFFF, screen_gauge_color, fade);
#endif
                    c3 = colour_lerp(screen_gauge_second_color & 0xFFFFFF, screen_gauge_second_color, fade);
                    limit_y = scale_00421A30((f32)(0x11D - (s32)((1.0f - screen_gauge_fill) * 157.0f)));
                    b = (f32)scale_00421A30(128.0f) * 0.25f;
                    a = (f32)scale_00421A30(285.0f);
                    c = a - b + 1.0f;
                    for (i = 0; i < 5; i++) {
                        k = (f32)limit_y;
                        if (c <= k) {
                            c = k;
                        }
                        fx_screen_rect((s32)c, (s32)a, 0x1DD, 0x1E9, BY_VERSION(c2, c2, fill_color));
                        a -= b;
                        c -= b;
                        if (a <= k) {
                            break;
                        }
                    }
                    c = (f32)scale_00421A30(128.0f);
                    a = c + b - 1.0f;
                    for (i = 0; i < 5; i++) {
                        k2 = (f32)limit_y;
                        if (k2 <= a) {
                            a = k2;
                        }
                        fx_screen_rect((s32)c, (s32)a, 0x1DC, 0x1E8, c3);
                        c += b;
                        a += b;
                        if (k2 <= c) {
                            break;
                        }
                    }
                }
                break;
            }
            case 1:
            case 2: {
                f32 a, b, c, k;
                c2 = colour_lerp(screen_gauge_color & 0xFFFFFF, screen_gauge_color, fade);
                limit_y = scale_00421A30((f32)(0x11D - (s32)((1.0f - screen_gauge_fill) * 157.0f)));
                b = (f32)scale_00421A30(128.0f) * 0.25f;
                a = (f32)scale_00421A30(285.0f);
                c = a - b + 1.0f;
                for (i = 0; i < 5; i++) {
                    k = (f32)limit_y;
                    if (c <= k) {
                        c = k;
                    }
                    fx_screen_rect((s32)c, (s32)a, 0x1DC, 0x1E8, c2);
                    a -= b;
                    c -= b;
                    if (a <= k) {
                        break;
                    }
                }
                break;
            }
            }
            fog_flash_view_settings.unk_B0 = saved_view_width;
            view_projection_setup();
        }
    }
    return D_L01_001D6808;
}
/* localdecomp:end func_L01_00421A30 */

/* localdecomp:start func_L01_00422338 */
__asm__(".extern D_L01_001D6A08, 4");
__asm__(".extern D_L01_001D6808, 1");
extern s32 game_mode_current[] __attribute__((section(".sdata")));
extern s32 timer_tick(void *);
extern void hud_callback_pair_clear(s32);

/* Update callback of the on-screen gauge: in game modes 0 and 7 counts down its timer and
   removes the callbacks when it runs out. */
u8 screen_gauge_update(void) {
    s32 game_mode = game_mode_current[0];
    if (game_mode == 0 || game_mode == 7) {
        if (timer_tick(&screen_gauge_timer)) {
            hud_callback_pair_clear(1);
        }
    }
    return D_L01_001D6808;
}
/* localdecomp:end func_L01_00422338 */

/* localdecomp:start func_L01_00422388 */
extern void func_L01_00422388(void);

extern s32 D_L01_001D6A3C;
/* Sets the byte D_L01_001D6A3C to 1. */
void func_L01_00422388(void) {
    *(u8 *)&D_L01_001D6A3C = 1;
}
/* localdecomp:end func_L01_00422388 */
