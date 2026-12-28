#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of `draw_save_spinner_and_fade`: (boot_elf): 25 -> 30; 25 -> 30. */
#include "common.h"
#include "structs/moby.h"
#include "structs/render_types.h"


extern void transition_draw_overlay_us(void);
typedef struct {
    /* 0x000 */ u8 unk_00[0x15C];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
} S_142430;
extern S_142430 D_142430_003BCC10;
extern s32 save_spinner_frames_us;
extern s32 screen_height_us;
extern s32 frame_counter_total_us;
extern f32 screen_fade_strength_us;
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
/* localdecomp:start func_U_003BCB38 */
#ifdef VERSION_ASIA
typedef struct {
     u8 unk_00[8];
     s32 unk_08;
     u8 unk_0C[0x150];
     s32 unk_15C;
     s32 unk_160;
     s32 unk_164;
} MemcardSpinnerStateUs;
extern MemcardSpinnerStateUs D_00142430_003BCB38;
extern s32 save_spinner_frames_us;
extern s32 screen_height_us;
extern s32 frame_counter_us;
extern f32 screen_fade_strength_us;
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
__asm__(".extern D_U_001D8D20, 4");
void transition_draw_overlay_us(void) {
    f32 rotation, y, size;
    if ((D_00142430_003BCB38.unk_15C == 15 || D_00142430_003BCB38.unk_15C == 16) ||
        D_00142430_003BCB38.unk_164 == 15 || save_spinner_frames_us != 0) {
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
                if (D_00142430_003BCB38.unk_08 == 2) {
            size = 272.0f;
            fx_screen_rect_textured(0x2C, screen_height_us - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
            rotation = (f32)(frame_counter_us % 55) * -6.2831855f / 55.0f;
            y = (f32)((screen_height_us - 64) << 4);
            draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        }
        dma_close_draw_section();
        if ((D_00142430_003BCB38.unk_15C == 15 || D_00142430_003BCB38.unk_15C == 16) ||
            D_00142430_003BCB38.unk_164 == 15) {
            save_spinner_frames_us = 30;
        } else {
            save_spinner_frames_us--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_strength_us * 128.0f));
}
#else
__asm__(".extern D_U_001D8D20, 4");

/*
 * Draws the overlay of a transition: the save icon with its spinner while the memory card is
 * written, then the black fade over the whole screen.
 */
void transition_draw_overlay_us(void) {
    f32 rotation, y, size;
    if ((D_142430_003BCC10.unk_15C == 15 || D_142430_003BCC10.unk_15C == 16) ||
        D_142430_003BCC10.unk_164 == 15 || save_spinner_frames_us != 0) {
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        fx_screen_rect_textured(0x2C, screen_height_us - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
        rotation = (f32)(frame_counter_total_us % 55) * -6.2831855f / 55.0f;
        y = (f32)((screen_height_us - 64) << 4);
        draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        dma_close_draw_section();
        if ((D_142430_003BCC10.unk_15C == 15 || D_142430_003BCC10.unk_15C == 16) ||
            D_142430_003BCC10.unk_164 == 15) {
            save_spinner_frames_us = 30;
        } else {
            save_spinner_frames_us--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_strength_us * 128.0f));
}
#endif
/* localdecomp:end func_U_003BCB38 */
