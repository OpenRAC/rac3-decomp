#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `draw_save_spinner_and_fade`: 60 Hz timer (25 -> 30). */
/* localdecomp:start func_U_003B7378 */
typedef struct {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x150];
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
} MemcardSpinnerStateUs;
extern MemcardSpinnerStateUs D_00142430_003B7378;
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
/* While the game is saving, and for 30 frames after, draws a spinning save icon in the lower part
   of the screen. Then draws the black fade rectangle with strength `screen_fade_strength`. */
void draw_save_spinner_and_fade_us(void) {
    f32 rotation, y, size;
    if ((D_00142430_003B7378.unk_15C == 15 || D_00142430_003B7378.unk_15C == 16) ||
        D_00142430_003B7378.unk_164 == 15 || save_spinner_frames_us != 0) {
#ifdef VERSION_ASIA
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        /* The icon is drawn only while a card is in the slot. */
        if (D_00142430_003B7378.unk_08 == 2) {
            size = 272.0f;
#else
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        {
#endif
            fx_screen_rect_textured(0x2C, screen_height_us - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
            rotation = (f32)(frame_counter_us % 55) * -6.2831855f / 55.0f;
            y = (f32)((screen_height_us - 64) << 4);
            draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        }
        dma_close_draw_section();
        if ((D_00142430_003B7378.unk_15C == 15 || D_00142430_003B7378.unk_15C == 16) ||
            D_00142430_003B7378.unk_164 == 15) {
            save_spinner_frames_us = 30;
        } else {
            save_spinner_frames_us--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_strength_us * 128.0f));
}
/* localdecomp:end func_U_003B7378 */
