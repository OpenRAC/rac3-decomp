#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_0048B198 */
extern s32 D_001E09AC_sda;
__asm__(".extern D_001E09AC_sda, 4");
extern f32 D_001D8CD4_sda;
__asm__(".extern D_001D8CD4_sda, 4");
extern f32 D_001D8CC8_sda;
__asm__(".extern D_001D8CC8_sda, 4");
extern f32 D_001E09A8_sda;
__asm__(".extern D_001E09A8_sda, 4");
extern s32 D_001E09B4_sda;
__asm__(".extern D_001E09B4_sda, 4");
extern f32 D_001E09B0_sda;
__asm__(".extern D_001E09B0_sda, 4");
extern s32 D_001D8CB0_sda;
__asm__(".extern D_001D8CB0_sda, 4");
extern s32 D_001D8CAC_sda;
__asm__(".extern D_001D8CAC_sda, 4");
extern s32 D_001D8CA8_sda;
__asm__(".extern D_001D8CA8_sda, 4");
extern f32 D_001D8CD8_sda;
__asm__(".extern D_001D8CD8_sda, 4");
extern struct Pad *hero_pad_us;
extern s32 mission_picture_delay_us;
extern s32 D_L01_001E09D8_0048B198;
extern s32 level_sound_play_us(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_highlight_apply_pulse_us(s32);

/* Moves the mission cursor within the three rows of the window with up and down, starting a
   scroll when it would leave them, and places the pulsing highlight on the cursor row. */
void mission_screen_move_cursor_us(void) {
    s32 flags;

    if (D_001E09AC_sda == 0) {
        D_001E09A8_sda = D_001D8CD4_sda + D_001D8CC8_sda + 0.002f;
        D_001E09AC_sda = 1;
    }
    if (D_001E09B4_sda == 0) {
        D_001E09B0_sda = D_001D8CC8_sda + 0.03846154f;
        D_001E09B4_sda = 1;
    }
    flags = hero_pad_us->menu_pressed;
    if (flags & 0x1000) {
        level_sound_play_us(3, 0, 0);
        mission_picture_delay_us = 0x14;
        D_001D8CB0_sda--;
        if (D_001D8CB0_sda < 0) {
            D_001D8CB0_sda = 0;
            if (D_001D8CAC_sda - 1 >= 0) {
                D_L01_001E09D8_0048B198 = 2;
            }
        }
    } else if (flags & 0x4000) {
        if (D_001D8CB0_sda < D_001D8CA8_sda - 1) {
            level_sound_play_us(3, 0, 0);
            mission_picture_delay_us = 0x14;
            D_001D8CB0_sda++;
            if (D_001D8CB0_sda >= 3) {
                D_001D8CB0_sda = 2;
                if (D_001D8CAC_sda + 1 <= D_001D8CA8_sda - 3) {
                    D_L01_001E09D8_0048B198 = 1;
                }
            }
        }
    }
    gui_element_set_position(0x160008, D_001D8CD8_sda, D_001E09A8_sda + (f32)D_001D8CB0_sda * D_001E09B0_sda);
    gui_highlight_apply_pulse_us(0x160008);
}
/* localdecomp:end func_L01_0048B198 */
