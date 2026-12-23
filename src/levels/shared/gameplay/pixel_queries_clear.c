#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_004077C8);

/* localdecomp:start func_L01_004077D0 */
extern char pixel_queries[];
extern int pixel_query_count;
extern void fill_words(void *, int, int);
/* Clears the 32 screen-region pixel queries and their count. */
void pixel_queries_clear(void) {
    fill_words(pixel_queries, 0, 1536);
    pixel_query_count = 0;
}
/* localdecomp:end func_L01_004077D0 */

LINKER_REMNANT("asm/levels", func_L01_00407800);

/* localdecomp:start func_L01_00407808 */
extern char pixel_queries[];
typedef struct {
    u8 pad0[16];
    s32 w16;
    s32 w20;
    u8 pad1[4];
    s32 w28;
    u16 h32;
    u16 h34;
    u16 h36;
    u16 h38;
    u8 pad2[8];
} PixelQuery;

extern s32 pixel_query_count;

/* Sets up a screen-region pixel query: rectangle, threshold and where to store the result. A
   negative slot takes a free slot. Returns the slot, or -1 when none is free. */
s32 pixel_query_add(s32 slot, u16 x, u16 y, u16 width, u16 height, s32 threshold, s32 result) {
    PixelQuery *query;
    s32 i;

    if (slot < 0) {
        for (i = 0; i < 32; i++) {
            if (!(((PixelQuery *)&pixel_queries)[i].w28 & 5)) {
                slot = i;
            }
        }
        if (slot < 0) {
            return -1;
        }
    }
    pixel_query_count++;
    query = &((PixelQuery *)&pixel_queries)[slot];
    query->h32 = x;
    query->h34 = y;
    query->h36 = width;
    query->h38 = height;
    query->w20 = threshold;
    query->w28 = 5;
    query->w16 = result;
    return slot;
}
/* localdecomp:end func_L01_00407808 */

LINKER_REMNANT("asm/levels", func_L01_004078A8);

/* localdecomp:start func_L01_004078B0 */
extern char pixel_queries[];
typedef struct {
    u8 pad0[16];
    f32 *w16;
    u32 w20;
    u8 pad1[4];
    s32 w28;
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 pad2[8];
} S4054E0;


/* Stores the fraction of the query rectangle's pixels whose low 24 bits are not above the
   query's threshold. */
void ComputeRegionThresholdRatio(u32 *pixels, s32 slot) {
    S4054E0 *query = &((S4054E0 *)&pixel_queries)[slot];
    s32 pixel_count = query->h36 * query->h38;
    s32 above = 0;
    s32 i;

    for (i = 0; i < pixel_count; i++) {
        if (query->w20 < (pixels[i] & 0xFFFFFF)) {
            above++;
        }
    }
    *(&((S4054E0 *)&pixel_queries)[slot])->w16 = (f32)(pixel_count - above) / (f32)pixel_count;
}
/* localdecomp:end func_L01_004078B0 */

/* localdecomp:start func_L01_00407950 */
typedef struct {
    u8 pad0[0x1C];
    s32 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad28[8];
} S_407950;

extern u8 *dma_packet_buffers_veldin[];
extern s32 dma_packet_buffer_index_veldin;
extern void gfx_capture_depth_rect(s32, s32, s32, s32, u8 *);
extern void WaitGsPathsIdle(s32, s32);

/* from rac2-decomp's func_00280710 */
void func_L01_00407950(void) {
    u8 *buffers[2];
    s32 current;
    s32 next;
    s32 i;
    s32 index;
    if (pixel_query_count == 0) {
        return;
    }
    buffers[0] = dma_packet_buffers_veldin[1 - dma_packet_buffer_index_veldin];
    buffers[1] = buffers[0] + 0x40000;
    /* two buffers alternate: one is counted while the next rectangle is read into the other */
    current = 0;
    next = -1;
    for (i = 31; i >= 0; i--) {
        if (((S_407950 *)pixel_queries)[i].flags & 4) {
            next = i;
            gfx_capture_depth_rect(((S_407950 *)pixel_queries)[i].x, ((S_407950 *)pixel_queries)[i].y, ((S_407950 *)pixel_queries)[i].w, ((S_407950 *)pixel_queries)[i].h, buffers[current]);
            WaitGsPathsIdle(0, 0);
        }
    }
    if (next == -1) {
        return;
    }
    index = next;
    while (index >= 0) {
        current = 1 - current;
        next = -1;
        for (i = index - 1; i >= 0; i--) {
            if (((S_407950 *)pixel_queries)[i].flags & 4) {
                next = i;
                gfx_capture_depth_rect(((S_407950 *)pixel_queries)[i].x, ((S_407950 *)pixel_queries)[i].y, ((S_407950 *)pixel_queries)[i].w, ((S_407950 *)pixel_queries)[i].h, buffers[current]);
            }
        }
        ComputeRegionThresholdRatio(buffers[1 - current], index);
        if (((S_407950 *)pixel_queries + index)->flags & 1) {
            ((S_407950 *)pixel_queries + index)->flags &= ~5;
            pixel_query_count--;
        }
        if (next >= 0) {
            WaitGsPathsIdle(0, 0);
        }
        index = next;
    }
}
/* localdecomp:end func_L01_00407950 */

/* localdecomp:start func_L01_00407B38 */
extern void packet_set_gs_register(s32, unsigned long);
extern void sky_draw_pass();

extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern s32 depth_buffer_address[];
/* Runs three drawing calls (the last is DoGifPaging), then sets the GS pixel test and Z buffer
   registers. */
void sky_draw_pass(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, (depth_buffer_address[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_L01_00407B38 */
