#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/save/memcard_icon_draw_mp.h"

/* localdecomp:start func_L39_005768C8 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x148];
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} MemcardBlock;
extern MemcardBlock mp_memcard_block;
extern s32 D_001D5A18_sda;
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern s32 memcard_icon_frames_mp __attribute__((section(".sdata")));
extern s32 mp_menu_frame_count;
__asm__(".extern D_L39_0024B9C8, 16");
extern u16 D_L39_002004A8[];
extern u16 D_L39_002005C8[];
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void texture_paging_begin_mp(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long func_L39_0059C910(int);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);

/* Draws the spinning icon in the corner for memory card activity and manages the prompts around
   it: opens a memory card dialog when the card state calls for one, and keeps the icon up for 25
   frames after the card stops being busy. */
void memcard_icon_draw_mp(void) {
    s32 icon_frames;
    s32 spin_period;
    f32 icon_size;
    f32 angle;

    if ((u32)(mp_memcard_block.f15C - 0xF) >= 2 && mp_memcard_block.f164 != 0xF && memcard_icon_frames_mp == 0) {
        return;
    }
    if (mp_memcard_block.f16C != 0 || mp_memcard_block.f10 != 0) {
        mp_memcard_block.f17C = 0;
        card_dialog_state_mp = 0x18;
        card_dialog_flags_mp = 0x40;
        memcard_icon_frames_mp = 0;
        if (D_001D5A18_sda == 0) {
            game_mode_push_mp(4, 1, 1, 0, 0);
        } else {
            game_mode_push_mp(4, 2, 1, 0, 0);
        }
        return;
    }
    icon_frames = memcard_icon_frames_mp;
    if (icon_frames == -1) {
        if (D_001D5A18_sda != 0) {
            return;
        }
        if (D_L39_002004A8[0x90] != 0) {
            memcard_icon_frames_mp = 0;
            return;
        }
        D_L39_002004A8[0x90] = 1;
    } else {
        if (D_001D5A18_sda == 0 && D_L39_002005C8[0] == 0) {
            game_mode_push_mp(4, 1, 2, 0, 0);
            memcard_icon_frames_mp = -1;
            return;
        }
        if ((u32)(mp_memcard_block.f15C - 0xF) < 2 || mp_memcard_block.f164 == 0xF) {
            memcard_icon_frames_mp = 0x19;
        } else {
            memcard_icon_frames_mp = icon_frames - 1;
        }
        texture_paging_begin_mp(0);
        spin_period = 0x37;
        icon_size = 272.0f;
        packet_set_gs_register(0x47, 0x2004B);
        hud_draw_sprite(hud_get_texture(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
        angle = (f32)(mp_menu_frame_count % spin_period) * -6.2831855f / (f32)spin_period;
        draw_rotated_quad(7312.0f, 4512.0f, icon_size, icon_size, angle, 0x40, 0x40, func_L39_0059C910(hud_get_texture(0x755D, 1)));
        dma_close_draw_section();
        if (card_dialog_state_mp != 3) {
            return;
        }
    }
    memcard_icon_frames_mp = 0;
}
/* localdecomp:end func_L39_005768C8 */

/* localdecomp:start func_L39_00576B28 */
extern s32 mp_player_settings[];
extern s8 D_L39_0025CF21[];
extern s32 mp_current_mode[];
__asm__(".extern D_001D6330_sda, 4");
extern s32 D_001D6330_sda;
__asm__(".extern D_001D6334_sda, 4");
extern s32 D_001D6334_sda;
/* the frame counter `mp_menu_frame_count`, stored here through $gp (the prelude's .extern 16 makes the plain name lui) */
__asm__(".extern D_L39_0024B9C8_00576B28, 4");
extern s32 mp_menu_frame_count_00576B28;
extern void pads_update_all(void);
extern void mp_gameplay_update(void);
extern void mp_cutscene_update(void);
extern void pad_rumble_update_mp(void);
extern s32 mp_sce_gs_sync_v(s32);

/* Ends a frame with a wait for vertical sync, using the hardware timer to detect frames that
   overrun their budget; a small state machine then redraws only every other wait, and counts
   game frames. */
void frame_end_vsync_mp(void) {
    s32 frame_budget;
    s32 timer_count;

    timer_count = *(volatile s32 *)0x10000800; /* T0_COUNT */
    frame_budget = 0x2580;
    if (mp_player_settings[0] != 0) {
        frame_budget = 0x2D00;
    }
    if (D_001D6330_sda == 0) {
        if (frame_budget < timer_count) {
            D_001D6330_sda = 1;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 1) {
        if (D_001D6334_sda >= 2) {
            D_001D6330_sda = 2;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 2) {
        if (D_001D6334_sda >= 4 && !(frame_budget < timer_count)) {
            D_001D6330_sda = 3;
            D_001D6334_sda = 0;
        }
    } else if (D_001D6330_sda == 3) {
        D_001D6330_sda = 0;
        D_001D6334_sda = 0;
    }
    D_001D6334_sda++;
    if (D_001D6330_sda != 0) {
        if (D_001D6330_sda == 1) {
            mp_menu_frame_count_00576B28 = mp_menu_frame_count + 1;
            return;
        } else if (D_001D6330_sda == 2) {
            if (frame_budget < timer_count) {
                D_001D6334_sda = 0;
            }
            if (mp_current_mode[0] == 0) {
                pads_update_all();
                mp_gameplay_update();
            } else if (mp_current_mode[0] == 2 && D_L39_0025CF21[0] == 0) {
                pads_update_all();
                mp_cutscene_update();
            }
            pad_rumble_update_mp();
        } else if (D_001D6330_sda == 3) {
            mp_sce_gs_sync_v(0);
        } else {
            return;
        }
    }
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count++;
}
/* localdecomp:end func_L39_00576B28 */

/* localdecomp:start func_L39_00576CB0 */
extern s32 mp_player_settings[];
extern s8 D_L39_0025CF21[];
extern void pads_update_all(void);
extern void mp_cutscene_update(void);
extern void pad_rumble_update_mp(void);
extern s32 mp_sce_gs_sync_v(s32);

/* End-of-frame step for game mode 2: if the frame overran its time budget, does an extra update
   and draw, then updates rumble, waits for vertical sync and counts the frame. */
void frame_end_vsync_cutscene_mp(void) {
    s32 frame_budget = 0x2580;

    if (mp_player_settings[0] != 0) {
        frame_budget = 0x2D00;
    }
    if (frame_budget < *(volatile s32 *)0x10000800 /* T0_COUNT */ && D_L39_0025CF21[0] == 0) {
        pads_update_all();
        mp_cutscene_update();
    }
    pad_rumble_update_mp();
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count++;
}
/* localdecomp:end func_L39_00576CB0 */
