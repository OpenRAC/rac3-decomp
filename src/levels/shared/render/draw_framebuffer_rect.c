#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_00415A58 */
extern int *dma_packet_cursor;
extern void packet_set_gs_register(unsigned int, unsigned long);
extern void vu1_add_vif_code(int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ long unk_20;
    /* 0x28 */ long unk_28;
    /* 0x30 */ long unk_30;
    /* 0x38 */ long unk_38;
    /* 0x40 */ long unk_40;
    /* 0x48 */ long unk_48;
    /* 0x50 */ long unk_50;
    /* 0x58 */ long unk_58;
} DrawFramebufferRectPacketView;


/* from rac2-decomp's func_00285548 */
void DrawFramebufferRect(int left, int top, int right, int bottom, int display_width, int display_height, unsigned int rgba) {
    long *packet;
    int left_fixed, top_fixed, right_fixed, bottom_fixed;
    int half_width, half_height;
    vu1_add_vif_code(0x13000000);
    packet_set_gs_register(0x42, 0x64);
    *(int *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000006;
    *(int *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(int *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(int *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000006;
    left_fixed = (left << 4) + 0x8000;
    top_fixed = (top << 4) + 0x8000;
    right_fixed = (right << 4) + 0x8000;
    bottom_fixed = (bottom << 4) + 0x8000;
    half_width = display_width << 3;
    half_height = display_height << 3;
    dma_packet_cursor += 4;
    packet = (long *)dma_packet_cursor;
    ((struct DrawFramebufferRectPacket *)packet)->unk_00 = 0x1000000000000001L;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_08 = 0xE;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_10 = 0x33003;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_18 = 0x47;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_20 = 0x2400000000000001L;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_28 = 0x10;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_30 = 0x106;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_38 = rgba;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_40 = 0x2400000000008001L;
    *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_48 = 0x44;
    {
        long X1 = right_fixed - half_width;
        long X0 = left_fixed - half_width;
        long Y0 = top_fixed - half_height;
        long Y1 = bottom_fixed - half_height;
        *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_50 = X0 | (Y0 << 16);
        *(long *)&((DrawFramebufferRectPacketView *)packet)->unk_58 = X1 | (Y1 << 16);
    }
    dma_packet_cursor += 0x18;
    packet_set_gs_register(0x42, 0x8000000044L);
    vu1_add_vif_code(0x13000000);
}
/* localdecomp:end func_L01_00415A58 */

/* localdecomp:start func_L01_00415C18 */
extern s32 sceGsSetDefStoreImage(void *, s32, s32, s32, s32, s32, s32, s32);
extern void flush_cache_syscall(s32);
extern s32 func_0012CE48(void *, u8 *);
extern s32 depth_buffer_address[];
extern s32 screen_width;
__asm__(".extern D_001D4BC0, 16");

/* from rac2-decomp's func_00285708 */
void gfx_capture_depth_rect(s32 x, s32 y, s32 w, s32 h, u8 *destination) {
    u8 image[112];
    sceGsSetDefStoreImage(image, (depth_buffer_address[0] << 8) >> 16, (screen_width << 10) >> 16,
                  0x30, (s16)x, (s16)y, (s16)w, (s16)h);
    flush_cache_syscall(0);
    func_0012CE48(image, destination);
}
/* localdecomp:end func_L01_00415C18 */

/* localdecomp:start func_L01_00415C98 */
extern int overlay_screen_state[];

/*
 * Stores two values of the screen state `overlay_screen_state`, using 64 and 16 where an argument
 * is 0.
 */
void overlay_screen_set_size(int first, int second)
{
    int first_value = 64;
    int second_value = 16;
    if (first) first_value = first;
    if (second) second_value = second;
    overlay_screen_state[35] = first_value;
    overlay_screen_state[36] = second_value;
}
/* localdecomp:end func_L01_00415C98 */

/* localdecomp:start func_L01_00415CC0 */
extern s32 overlay_screen_last_type;
/* Returns `overlay_screen_last_type`, the screen type last passed to `overlay_screen_open`. */
s32 overlay_screen_type_get(void) {
    return overlay_screen_last_type;
}
/* localdecomp:end func_L01_00415CC0 */
