#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00575F70 */
extern s32 mp_player_settings_us[];
extern s8 D_L39_0025D021[];
extern s32 mp_menu_frame_count_us;
extern void pads_update_all(void);
extern void mp_cutscene_update_us(void);
extern void rumble_slots_mix_us(void);
extern s32 mp_sce_gs_sync_v_us(s32);

/* Per-frame step: when a hardware counter exceeds a limit (9600, or 11520 under a flag) and a flag
 * is clear, runs two helper calls, then runs `rumble_slots_mix_us` and `mp_sce_gs_sync_v_us`(0), bumps a frame
 * counter and returns the latter's result. */
s32 frame_end_vsync_cutscene_mp_us(void) {
    s32 limit = 9600;
    s32 r;

    if (mp_player_settings_us[0] != 0) {
        limit = 11520;
    }
    if (limit < *(volatile s32 *)0x10000800 && D_L39_0025D021[0] == 0) {
        pads_update_all();
        mp_cutscene_update_us();
    }
    rumble_slots_mix_us();
    r = mp_sce_gs_sync_v_us(0);
    mp_menu_frame_count_us++;
    return r;
}
/* localdecomp:end func_L39_00575F70 */
