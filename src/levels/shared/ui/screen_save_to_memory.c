#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00404F00 */
extern s32 frame_flip_count;
extern s32 gs_frame_buffer_address[];
extern s32 screen_height;
extern void packet_wait_flags(s32 a0);
extern s32 sce_gs_sync_v(s32 a0);
extern void packet_buffers_reset(void);
extern void gs_memory_save(s32 a0, s32 a1, s32 a2);
/* Waits for drawing and the vertical sync, counts the frame, then passes source, `gs_frame_buffer_address` and
   the screen height times 2048 to `gs_memory_save`. */
void screen_save_to_memory(s32 source) {
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_flip_count++;
    packet_buffers_reset();
    gs_memory_save(source, gs_frame_buffer_address[0], screen_height << 11);
}
/* localdecomp:end func_L01_00404F00 */
