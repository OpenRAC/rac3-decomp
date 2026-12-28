#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L01_003EF2D8 */
extern void pause_menu_request_close_us(void);
extern s32 game_mode_stacked_us(void);
extern struct MemoryCardState memory_card_state;
extern s32 D_001D6694_sda_003EF2D8;
extern s32 D_001D4CE8;
__asm__(".extern D_001D4CE8, 16");
extern s32 save_screen_flags_us;
__asm__(".extern D_001D4CEC, 16");
extern s32 D_L01_001DF800 __attribute__((section(".sdata")));
extern s32 D_L01_001DF9C8;
__asm__(".extern D_L01_001DF9C8, 16");
extern u16 help_slots_us[];
extern u16 D_001A7F38[];
extern void game_mode_push_us(s32, s32, s32, s32, s32);
extern void func_00384B68(s32);
extern void random_point_near_us(s32, unsigned long);
extern s32 hud_get_texture_us(s32, s32);
extern void hud_draw_sprite_us(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0_us(int);
extern void draw_rotated_quad_us(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section_us(void);

/* Runs a timed prompt screen with a rotating icon: counts a timer down, pushes game mode screens
 * via game_mode_push, and resets to 0 once the result flag shows completion. */
void memory_card_icon_update_us(void) {
    s32 v;
    s32 n;
    f32 big;
    f32 ang;

    if ((u32)(memory_card_state.state - 0xF) >= 2 && memory_card_state.timer != 0xF && D_L01_001DF800 == 0) {
        return;
    }
    if (memory_card_state.message != 0 || memory_card_state.unk_10 != 0) {
        memory_card_state.unk_17C = 0;
        D_001D4CE8 = 0x18;
        save_screen_flags_us = 0x40 ASIA_ONLY(| 0x400);
        D_L01_001DF800 = 0;
#ifdef VERSION_ASIA
        if (D_001D6694_sda_003EF2D8 == 3) {
            pause_menu_request_close_us();
        } else if (D_001D6694_sda_003EF2D8 != 6 && game_mode_stacked_us() != 3) {
            if (D_001D6694_sda_003EF2D8 == 0) {
                game_mode_push_us(4, 1, 1, 0, 0);
            } else if (D_001D6694_sda_003EF2D8 != 5) {
                game_mode_push_us(4, 2, 1, 0, 0);
            }
        }
#else
        if (D_001D6694_sda_003EF2D8 == 0) {
            game_mode_push_us(4, 1, 1, 0, 0);
        } else {
            game_mode_push_us(4, 2, 1, 0, 0);
        }
#endif
        return;
    }
    v = D_L01_001DF800;
    if (v == -1) {
        if (D_001D6694_sda_003EF2D8 != 0) {
            return;
        }
        if (help_slots_us[0x90] != 0) {
            D_L01_001DF800 = 0;
            return;
        }
        help_slots_us[0x90] = 1;
    } else {
        if (D_001D6694_sda_003EF2D8 == 0 && D_001A7F38[0] == 0) {
            game_mode_push_us(4, 1, 2, 0, 0);
            D_L01_001DF800 = -1;
            return;
        }
        if ((u32)(memory_card_state.state - 0xF) < 2 || memory_card_state.timer == 0xF) {
            D_L01_001DF800 = 0x1E;
        } else {
            D_L01_001DF800 = v - 1;
        }
        func_00384B68(0);
        n = 0x37;
        random_point_near_us(0x47, 0x2004B);
#ifdef VERSION_ASIA
        if (memory_card_state.type == 2)
#endif
        {
            big = 272.0f;
            hud_draw_sprite_us(hud_get_texture_us(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
            ang = (f32)(D_L01_001DF9C8 % n) * -6.2831855f / (f32)n;
            draw_rotated_quad_us(7312.0f, 4512.0f, big, big, ang, 0x40, 0x40, hud_texture_tex0_us(hud_get_texture_us(0x755D, 1)));
        }
        dma_close_draw_section_us();
        if (D_001D4CE8 != 3) {
            return;
        }
    }
    D_L01_001DF800 = 0;
}
/* localdecomp:end func_L01_003EF2D8 */
