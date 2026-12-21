#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_gs_exec_load_image */
extern int func_00128BF0();
extern char mp_gs_upload_timeout[];

/* sce_gs_exec_load_image: Send the six quadword upload packet through GIF DMA, then start the
 * pixels transfer. Return zero on submission or -1 on timeout. */
int sce_gs_exec_load_image(u64 *packet, u64 *pixels)
{
    u32 polls;

    polls = 0;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (polls++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = 6;
    if (((u32)packet & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x1000A010 = ((u32)packet & 0x0FFFFFFF) | 0x80000000;
    } else {
        *(volatile u32 *)0x1000A010 = (u32)packet & 0x0FFFFFFF;
    }
    *(volatile u32 *)0x1000A000 = 0x101;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
        if (polls++ > 0x1000000) {
            goto timeout;
        }
    }
    *(volatile u32 *)0x1000A020 = packet[10] & 0x7FFF;
    if (((u32)pixels & 0x70000000) != 0x70000000) {
        goto other;
    }
    *(volatile u32 *)0x1000A010 = ((u32)pixels & 0x0FFFFFFF) | 0x80000000;
    goto kick;
timeout:
    func_00128BF0(mp_gs_upload_timeout);
    return -1;
other:
    *(volatile u32 *)0x1000A010 = (u32)pixels & 0x0FFFFFFF;
kick:
    *(volatile u32 *)0x1000A000 = 0x101;
    return 0;
}
/* localdecomp:end sce_gs_exec_load_image */
TEXT_FILL(1);
