/* Near miss of func_00149590 (src/mp_core/149270.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 80 diff (tools/check.py --target mp_core).
   With -fno-strict-aliasing -fno-gcse added to 149270.c's line it gives 4 diff, but that line
   gives func_00149270 (matched, same file) 46 diff, so it would need a file cut at 0x00149590
   (1496E8.c, right after, already uses -fno-strict-aliasing); not done here. The data1
   reloads after the unaligned Value/Pair copies need -fno-strict-aliasing; total kept in its
   own register and the data2 reload before func_00148460 need -fno-gcse.
   What differs with those flags: the second min: retail copies len2 into n (move $s0, $a2),
   then slt/movn on n; this C compares the len2 register first (slt, move, movz/movn). Same
   with every if or ternary form of the min tried; a separate variable or assigning n inside
   the test is worse (31-36). The ninth argument (func_00161560 passes it) is unused. */
#include "common.h"

typedef struct { u8 bytes[4]; } Value_149590;
typedef struct { s8 x; s8 y; } Pair_149590;
typedef struct { u8 pad[0x30]; Value_149590 value; Pair_149590 pair; u8 payload[1]; } Data_149590;
typedef struct Packet_149590 {
    u8 pad00[0x18];
    Data_149590 *data1;
    u8 *data2;
    s32 len1;
    s32 len2;
    u8 pad28[4];
    struct Packet_149590 *next;
} Packet_149590;
typedef struct {
    u8 pad00[0x2C];
    Packet_149590 *head;
} Socket_149590;
typedef struct { u8 pad0[4]; Value_149590 value; u8 pad1[8]; } Output_149590;

extern void *D_001A1B28;
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00148460(void *, void *, s32);

s32 func_00149590(s32 arg0, s32 arg1, Socket_149590 *sock, u8 *buf, s32 len, s32 *out, Output_149590 *info, s32 *pair, s32 arg8) {
    Packet_149590 *pkt;
    s32 total;
    s32 n;

    *out = 0;
    *pair = 0;
    func_0011D534(info, 0, sizeof(Output_149590));
    total = 0;
    pkt = sock->head;
    if (pkt != 0 && len > 0) {
        func_0011D534(info, 0, sizeof(Output_149590));
        info->value = pkt->data1->value;
        *(Pair_149590 *)pair = pkt->data1->pair;
        n = pkt->len1 - 0x36;
        if (len < n)
            n = len;
        func_0011D380(buf, pkt->data1->payload, n);
        len -= n;
        buf += n;
        total += n;
        if (pkt->data2 != 0 && pkt->len2 > 0 && len > 0) {
            n = pkt->len2;
            if (len < n)
                n = len;
            func_0011D380(buf, pkt->data2, n);
            total += n;
        }
        func_00148460(D_001A1B28, pkt->data1, (s32)pkt->data2);
        sock->head = sock->head->next;
    }
    return total;
}
