#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern s32 mp_menu_frame_count_us;

/* localdecomp:start func_L39_00575DE8 */
extern s32 mp_player_settings_us[];
extern s8 D_L39_0025D021[];
extern s32 D_L39_002412A8[];
__asm__(".extern D_001D6330_sda_00575DE8, 4");
extern s32 D_001D6330_sda_00575DE8;
__asm__(".extern D_001D6334_sda_00575DE8, 4");
extern s32 D_001D6334_sda_00575DE8;
/* the frame counter `mp_menu_frame_count_us`, stored here through $gp (the prelude's .extern 16 makes the plain name lui) */
__asm__(".extern D_L39_0024BAC8_00575DE8, 4");
extern s32 D_L39_0024BAC8_00575DE8;
extern void pads_update_all(void);
extern void mp_gameplay_update_us(void);
extern void mp_cutscene_update_us(void);
extern void rumble_slots_mix_us(void);
extern s32 mp_sce_gs_sync_v_us(s32);

/* Ends a frame with a wait for vertical sync, using the hardware timer to detect frames that
   overrun their budget; a small state machine then redraws only every other wait, and counts game
   frames. */
void frame_end_vsync_mp_us(void) {
    s32 limit;
    s32 t;

    t = *(volatile s32 *)0x10000800; /* T0_COUNT */
    limit = 0x2580;
    if (mp_player_settings_us[0] != 0) {
        limit = 0x2D00;
    }
    if (D_001D6330_sda_00575DE8 == 0) {
        if (limit < t) {
            D_001D6330_sda_00575DE8 = 1;
            D_001D6334_sda_00575DE8 = 0;
        }
    } else if (D_001D6330_sda_00575DE8 == 1) {
        if (D_001D6334_sda_00575DE8 >= 2) {
            D_001D6330_sda_00575DE8 = 2;
            D_001D6334_sda_00575DE8 = 0;
        }
    } else if (D_001D6330_sda_00575DE8 == 2) {
        if (D_001D6334_sda_00575DE8 >= 4 && !(limit < t)) {
            D_001D6330_sda_00575DE8 = 3;
            D_001D6334_sda_00575DE8 = 0;
        }
    } else if (D_001D6330_sda_00575DE8 == 3) {
        D_001D6330_sda_00575DE8 = 0;
        D_001D6334_sda_00575DE8 = 0;
    }
    D_001D6334_sda_00575DE8++;
    if (D_001D6330_sda_00575DE8 != 0) {
        if (D_001D6330_sda_00575DE8 == 1) {
            D_L39_0024BAC8_00575DE8 = mp_menu_frame_count_us + 1;
            return;
        } else if (D_001D6330_sda_00575DE8 == 2) {
            if (limit < t) {
                D_001D6334_sda_00575DE8 = 0;
            }
            if (D_L39_002412A8[0] == 0) {
                pads_update_all();
                mp_gameplay_update_us();
            } else if (D_L39_002412A8[0] == 2 && D_L39_0025D021[0] == 0) {
                pads_update_all();
                mp_cutscene_update_us();
            }
            rumble_slots_mix_us();
        } else if (D_001D6330_sda_00575DE8 == 3) {
            mp_sce_gs_sync_v_us(0);
        } else {
            return;
        }
    }
    mp_sce_gs_sync_v_us(0);
    mp_menu_frame_count_us++;
}
/* localdecomp:end func_L39_00575DE8 */
