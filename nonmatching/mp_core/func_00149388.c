/* Near miss of func_00149388 (src/mp_core/149270.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 10 diff (tools/check.py --target mp_core).
   What differs: one register swap: retail keeps total in $s7 and src1 in $fp; this C gives
   src1 $s7 and total $fp, which also changes the order of the two adds after the first
   memcpy. Control flow, the stack slot for src2 and every load match. The seventh argument
   (func_00161560 passes 2) is unused. Same 10 with a for loop, and (draft notes) with every
   declaration order, initialisation order and order of the updates after each memcpy;
   returning 0 directly in the flag-4 case gives 84. */
#include "common.h"

typedef struct Packet_149388 {
    u8 pad00[0x14];
    u32 flags;
    u8 *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    s32 offset;
    struct Packet_149388 *next;
} Packet_149388;

typedef struct {
    u8 pad00[4];
    u32 flags;
    u8 pad08[0x24];
    Packet_149388 *head;
} Socket_149388;

extern void *D_001A1B28;
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00148460(void *, void *, s32);

s32 func_00149388(s32 arg0, s32 arg1, Socket_149388 *sock, u8 *buf, s32 len, u32 *flags, s32 arg6) {
    Packet_149388 *pkt;
    u8 *src1;
    u8 *src2;
    s32 n1;
    s32 n2;
    s32 total;
    s32 skip;
    s32 n;

    n2 = 0;
    n1 = 0;
    total = 0;
    src1 = 0;
    src2 = 0;
    pkt = sock->head;
    while (pkt != 0 && len > 0) {
        if (pkt->offset + 0x30 < pkt->len1) {
            n1 = pkt->len1 - pkt->offset - 0x30;
            src2 = pkt->data2;
            src1 = pkt->data1 + pkt->offset + 0x30;
            n2 = pkt->len2;
        } else if (pkt->len2 > 0) {
            skip = pkt->offset - pkt->len1;
            src2 = 0;
            n1 = pkt->len2 - skip - 0x30;
            src1 = pkt->data2 + skip + 0x30;
            n2 = 0;
        }
        if (src1 != 0 && n1 > 0) {
            n = n1 < len ? n1 : len;
            func_0011D380(buf, src1, n);
            total += n;
            len -= n;
            pkt->offset += n;
            buf += n;
            if (src2 != 0 && n2 > 0 && len > 0) {
                n = n2 < len ? n2 : len;
                func_0011D380(buf, src2, n);
                buf += n;
                len -= n;
                total += n;
                pkt->offset += n;
            }
        }
        sock->flags = pkt->flags;
        *flags = pkt->flags;
        if (pkt->len1 + pkt->len2 <= pkt->offset + 0x30) {
            func_00148460(D_001A1B28, pkt->data1, (s32)pkt->data2);
            sock->head = sock->head->next;
        }
        pkt = sock->head;
    }
    if (sock->flags & 4) {
        total = 0;
        *flags = sock->flags;
    }
    return total;
}
