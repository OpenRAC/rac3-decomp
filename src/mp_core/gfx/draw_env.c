#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_emit_draw_environment(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_emit_draw_environment */
extern u32 *mp_packet_cursor;
extern u8 mp_draw_setup_packet[];
extern u8 mp_draw_environment_packet[];
extern unsigned long mp_scissor_packet[];
extern struct MpViewParameters mp_view_parameters;
extern void func_00280180(void *, void *, s32);
extern void mp_queue_gs_register(s32, unsigned long);

/*
 * Append the GS setup and frame packets, both scissor rectangles and the current fog colour to the
 * frame chain.
 */
void mp_emit_draw_environment(void) {
    mp_packet_cursor[0] = 0x30000013;
    mp_packet_cursor[1] = (u32)mp_draw_setup_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000013;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x30000009;
    mp_packet_cursor[1] = (u32)mp_draw_environment_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000009;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x10000003;
    mp_packet_cursor[1] = 0;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000003;
    mp_scissor_packet[2] = mp_view_parameters.left | ((long)mp_view_parameters.right << 16)
                  | ((long)mp_view_parameters.top << 32) | ((long)mp_view_parameters.bottom << 48);
    mp_packet_cursor += 4;
    mp_scissor_packet[4] = (long)mp_view_parameters.left | ((long)mp_view_parameters.right << 16)
                  | ((long)mp_view_parameters.top << 32) | ((long)mp_view_parameters.bottom << 48);
    func_00280180(mp_packet_cursor, mp_scissor_packet, 0x30);
    mp_packet_cursor = (u32 *)((u8 *)mp_packet_cursor + 0x30);
    mp_queue_gs_register(0x3D, (long)mp_view_parameters.fog_red_ | ((long)mp_view_parameters.green << 8) | ((long)mp_view_parameters.blue << 16));
    mp_queue_gs_register(0x51, 0);
}
/* localdecomp:end mp_emit_draw_environment */
