#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_emit_draw_environment(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_emit_draw_environment */
/* Port of frontbin's func_00387F68: three DMA tags into the packet at D_002446A8, the view's
 * scissor rectangle as a GS SCISSOR value in the two register blocks of D_002411B0, copied into
 * the packet, then GS register 0x3D from the colour at 0x250. */
typedef struct { s32 x0, x1, y0, y1; } ScissorRect;
typedef struct { u8 pad[0x240]; ScissorRect scissor; s32 fogRed, fogGreen, fogBlue; } ViewEnvironment;
extern u32 *mp_packet_cursor;
extern u8 mp_draw_setup_packet[];
extern u8 mp_draw_environment_packet[];
extern unsigned long mp_scissor_packet[];
extern ViewEnvironment mp_view_parameters;
extern void func_00280180(void *, void *, s32);
extern void mp_queue_gs_register(s32, unsigned long);

/* mp_emit_draw_environment: Append the GS setup and frame packets, both scissor rectangles and
   the current fog colour to the frame chain. */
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
    mp_scissor_packet[2] = (long)mp_view_parameters.scissor.x0 | ((long)mp_view_parameters.scissor.x1 << 16)
                  | ((long)mp_view_parameters.scissor.y0 << 32) | ((long)mp_view_parameters.scissor.y1 << 48);
    mp_packet_cursor += 4;
    mp_scissor_packet[4] = (long)mp_view_parameters.scissor.x0 | ((long)mp_view_parameters.scissor.x1 << 16)
                  | ((long)mp_view_parameters.scissor.y0 << 32) | ((long)mp_view_parameters.scissor.y1 << 48);
    func_00280180(mp_packet_cursor, mp_scissor_packet, 0x30);
    mp_packet_cursor = (u32 *)((u8 *)mp_packet_cursor + 0x30);
    mp_queue_gs_register(0x3D, (long)mp_view_parameters.fogRed | ((long)mp_view_parameters.fogGreen << 8) | ((long)mp_view_parameters.fogBlue << 16));
    mp_queue_gs_register(0x51, 0);
}
/* localdecomp:end mp_emit_draw_environment */
