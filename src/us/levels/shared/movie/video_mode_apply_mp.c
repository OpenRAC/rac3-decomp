#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00595C30 */
extern void mp_sce_gs_reset_path_us(void), sce_gs_reset_graph_us(s32, s32, s32, s32);
extern s32 mp_player_settings_us[];
extern s32 video_mode_flag_mp_us;

/* from rac4-decomp's func_00458670 */
/* Calls `mp_sce_gs_reset_path_us`, clears a global flag when a mode byte is set, and then calls `sce_gs_reset_graph_us`
 * with arguments chosen from that flag and mode. */
void video_mode_apply_mp_us(void)
{
    s32 mode;
    mp_sce_gs_reset_path_us();
    mode = mp_player_settings_us[0];
    if (mode)
        video_mode_flag_mp_us = 0;
    if (video_mode_flag_mp_us)
        sce_gs_reset_graph_us(0, 0, 80, 1);
    else
        sce_gs_reset_graph_us(0, 1, mode ? 3 : 2, 0);
}
/* localdecomp:end func_L39_00595C30 */
