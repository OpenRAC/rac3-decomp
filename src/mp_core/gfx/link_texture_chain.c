#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_link_texture_chain */
extern u32 *mp_packet_cursor_0027E240;
extern u32 *mp_texture_chain_head_0027E240;
extern u32 *mp_texture_chain_tail;
extern void func_0028B9A8();
extern s32 mp_queue_texture_upload_tail_0027E240();
/* mp_link_texture_chain: Patch DMA NEXT tags so the setup appended after the draw commands
   executes first, then skips over itself on the way out. */
void mp_link_texture_chain(void) {
    mp_texture_chain_tail = mp_packet_cursor_0027E240;
    mp_packet_cursor_0027E240 += 4;
    mp_texture_chain_head_0027E240[0] = 0x20000000;
    mp_texture_chain_head_0027E240[1] = (u32)mp_packet_cursor_0027E240;
    mp_texture_chain_head_0027E240[2] = 0;
    mp_texture_chain_head_0027E240[3] = 0;
    func_0028B9A8();
    mp_queue_texture_upload_tail_0027E240();
    mp_packet_cursor_0027E240[0] = 0x20000000;
    mp_packet_cursor_0027E240[1] = (u32)(mp_texture_chain_head_0027E240 + 4);
    mp_packet_cursor_0027E240[2] = 0;
    mp_packet_cursor_0027E240[3] = 0;
    mp_packet_cursor_0027E240 += 4;
    mp_texture_chain_tail[0] = 0x20000000;
    mp_texture_chain_tail[1] = (u32)mp_packet_cursor_0027E240;
    mp_texture_chain_tail[2] = 0;
    mp_texture_chain_tail[3] = 0;
}
/* localdecomp:end mp_link_texture_chain */
TEXT_PADDING(2);

LINKER_REMNANT("asm/mp_core/remnants", func_0027E350);
