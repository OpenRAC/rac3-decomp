#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00596EE0 (src/levels/shared/L39_00596630.c) */
/* localdecomp:start func_L39_00595C30 */
extern void func_00133100(void), func_001393E8(s32, s32, s32, s32);
extern s32 mp_player_settings_us[];
extern s32 video_mode_flag_mp_us;

/* from rac4-decomp's func_00458670 */
/* Calls func_00133100, clears a global flag when a mode byte is set, and then calls func_001393E8
 * with arguments chosen from that flag and mode. */
void video_mode_apply_mp_us(void)
{
    s32 mode;
    func_00133100();
    mode = mp_player_settings_us[0];
    if (mode)
        video_mode_flag_mp_us = 0;
    if (video_mode_flag_mp_us)
        func_001393E8(0, 0, 80, 1);
    else
        func_001393E8(0, 1, mode ? 3 : 2, 0);
}
/* localdecomp:end func_L39_00595C30 */
