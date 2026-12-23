#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00584568 */
typedef struct InfoSlideshowBuffersMp {
    s32 x, y, z, pad0C, f10, f14, f18;
} InfoSlideshowBuffersMp;
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern s32 mp_sce_gs_sync_v(s32);
extern void sound_stop_all_mp(void);
extern s32 memory_slots_mp[];
extern InfoSlideshowBuffersMp info_slideshow_state_mp;
extern s32 mp_menu_frame_count;
extern s32 display_list_size_limit_mp;
extern s32 D_L39_00242920;
extern f32 screen_fade_mp;
extern s32 texture_allocation_base_mp;

/* from rac2-decomp's func_00278EB0 */
void info_slideshow_memory_setup_mp(void) {
    InfoSlideshowBuffersMp *state;
    s32 x, y, z;

    packet_wait_flags(1);
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count++;
    z = display_list_size_limit_mp;
    y = memory_slots_mp[4];
    x = memory_slots_mp[3];
    state = &info_slideshow_state_mp;
    state->f14 = z - 0x60000;
    display_list_size_limit_mp = 0x60000;
    state->x = x + 0x60000;
    state->y = y + 0x60000;
    state->z = state->x + 0xD0800;
    D_L39_00242920 = 0x2000;
    packet_buffers_reset();
    sound_stop_all_mp();
    state->f18 = texture_allocation_base_mp;
    screen_fade_mp = 1.0f;
}
/* localdecomp:end func_L39_00584568 */
