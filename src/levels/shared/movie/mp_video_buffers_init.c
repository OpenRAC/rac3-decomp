#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/mp_video_buffers_init.h"

/* localdecomp:start func_L39_005FCC58 */
extern u32 current_level_mp;
extern s32 level_display_list_sizes_mp[];
extern s32 D_L39_00242920;
extern s32 display_list_size_limit_mp_b;
extern s32 display_list_size_limit_mp;
extern void packet_buffer_update_limits(void);

/* Sets the display list buffer size from a per-level table (0x120000 for levels 39 to 59) and a
   second size of 0x1E000, then calls the video buffer setup. */
void mp_video_buffers_init(void) {
    u32 level = current_level_mp;
    u32 level_raw = level;
    if (level >= 37) {
        level = 0;
    }
    D_L39_00242920 = 0x1E000;
    display_list_size_limit_mp_b = level_display_list_sizes_mp[level];
    if (level_raw - 39 < 21) {
        display_list_size_limit_mp = 0x120000;
    }
    packet_buffer_update_limits();
}
/* localdecomp:end func_L39_005FCC58 */
