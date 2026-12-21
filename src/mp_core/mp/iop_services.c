#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_send_image(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_send_image */
extern u32 *mp_packet_cursor_00285660;
extern int sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_001264E0(s32);
extern int sce_gs_exec_load_image(void *, s32);
/* mp_send_image: Transfer pixels to a GS block using format and log2 dimensions. Submit
   immediately if requested, otherwise append the transfer and a data reference to the chain. */
void mp_send_image(s32 pixels, s32 block, s32 format, s32 widthLog2, s32 heightLog2, s32 immediate) {
    u32 localPacket[24];
    u32 *packet;
    s32 bufferWidth, quadwords;
    bufferWidth = (1 << widthLog2) >> 6;
    quadwords = 1 << (widthLog2 + heightLog2 - 4);
    if (bufferWidth <= 0) bufferWidth = 1;
    if (immediate == 0) {
        mp_packet_cursor_00285660[0] = 0x10000006;
        mp_packet_cursor_00285660[1] = 0;
        mp_packet_cursor_00285660[2] = 0;
        mp_packet_cursor_00285660[3] = 0x50000006;
        packet = mp_packet_cursor_00285660 + 4;
        mp_packet_cursor_00285660 = (u32 *)((u8 *)mp_packet_cursor_00285660 + 0x70);
    } else {
        packet = localPacket;
    }
    sce_gs_set_def_load_image(packet, block, bufferWidth, format, 0, 0, 1 << widthLog2, 1 << heightLog2);
    if (immediate == 0) {
        mp_packet_cursor_00285660[0] = quadwords | 0x30000000;
        mp_packet_cursor_00285660[1] = pixels;
        mp_packet_cursor_00285660[2] = 0;
        mp_packet_cursor_00285660[3] = quadwords | 0x50000000;
        mp_packet_cursor_00285660 += 4;
    } else {
        func_001264E0(0);
        sce_gs_exec_load_image(packet, pixels);
    }
}
/* localdecomp:end mp_send_image */

LINKER_REMNANT("asm/mp_core/remnants", func_002857D0);
