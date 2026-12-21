#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_select_packet_buffer_size(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_select_packet_buffer_size */
extern u32 mp_current_level;
extern s32 mp_level_packet_sizes[];
extern s32 mp_packet_reserved_bytes;
extern s32 mp_packet_buffer_size_00298E30;
extern s32 mp_packet_buffer_size_00298E30;
extern void mp_set_packet_limits(void);

/* mp_select_packet_buffer_size: Choose the draw packet budget for the current level. Use entry
   zero outside the table and a fixed size for levels 39 through 59. */
void mp_select_packet_buffer_size(void) {
    u32 tableIndex = mp_current_level;
    u32 level = tableIndex;
    if (tableIndex >= 37) {
        tableIndex = 0;
    }
    mp_packet_reserved_bytes = 0x1E000;
    mp_packet_buffer_size_00298E30 = mp_level_packet_sizes[tableIndex];
    if (level - 39 < 21) {
        mp_packet_buffer_size_00298E30 = 0x120000;
    }
    mp_set_packet_limits();
}
/* localdecomp:end mp_select_packet_buffer_size */
