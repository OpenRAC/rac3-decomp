#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/screen_copy_regions_process_mp.h"
#include "structs/render_types.h"


/* localdecomp:start func_L39_0058CC68 */
typedef struct {
    /* 0x00 */ u8 pad[0x1c];
    /* 0x1C */ int flags;
    /* 0x20 */ short x;
    /* 0x22 */ short y;
    /* 0x24 */ short w;
    /* 0x26 */ short height;
    /* 0x28 */ u8 tail[8];
} CopyRegion;
extern CopyRegion screen_copy_regions[];
extern int screen_copy_pending_count;
extern int D_L39_0024BA7C_sda;
extern int display_list_buffer_index_mp;
__asm__(".extern D_L39_0024BA7C, 16");
__asm__(".extern D_L39_0024CADC, 16");
extern u8 *display_list_buffers_mp[];
extern void depth_rect_read_mp(int, int, int, int, void *);
extern void sce_gs_sync_path(int, int);
extern void ComputeRegionThresholdRatio(void *, int);

/* Processes the pending screen copy regions from the highest slot down: reads each region back
   from the frame into one of two buffers while the one read before is handled. One-shot regions
   are retired and the pending count lowered. From rac2-decomp's func_00280710. */
void screen_copy_regions_process_mp(void) {
    u8 *buffers[2];
    int current, next, i, index;
    if (screen_copy_pending_count == 0) return;
    buffers[0] = display_list_buffers_mp[1 - display_list_buffer_index_mp];
    buffers[1] = buffers[0] + 0x40000;
    current = 0;
    next = -1;
    for (i = 31; i >= 0; i--) {
        if (screen_copy_regions[i].flags & 4) {
            next = i;
            depth_rect_read_mp(screen_copy_regions[i].x, screen_copy_regions[i].y, screen_copy_regions[i].w, screen_copy_regions[i].height,
                          buffers[current]);
            sce_gs_sync_path(0, 0);
        }
    }
    if (next == -1) return;
    index = next;
    while (index >= 0) {
        current = 1 - current;
        next = -1;
        for (i = index - 1; i >= 0; i--) {
            if (screen_copy_regions[i].flags & 4) {
                next = i;
                depth_rect_read_mp(screen_copy_regions[i].x, screen_copy_regions[i].y, screen_copy_regions[i].w, screen_copy_regions[i].height,
                              buffers[current]);
            }
        }
        ComputeRegionThresholdRatio(buffers[1 - current], index);
        if ((screen_copy_regions + index)->flags & 1) {
            (screen_copy_regions + index)->flags &= ~5;
            screen_copy_pending_count = D_L39_0024BA7C_sda - 1;
        }
        if (next >= 0) sce_gs_sync_path(0, 0);
        index = next;
    }
}
/* localdecomp:end func_L39_0058CC68 */

/* localdecomp:start func_L39_0058CE50 */
extern TransitionDrawSceneGsBufferAddresses mp_vram_layout;
extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);

/* Runs three draw passes (`sky_draw_begin`, `sky_draw_shells` and the GIF paging of `do_gif_paging`),
   then restores the TEST and ZBUF registers. */
void sky_draw_mp(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, 0x1000000 | (mp_vram_layout.unk_08 >> 13));
}
/* localdecomp:end func_L39_0058CE50 */
