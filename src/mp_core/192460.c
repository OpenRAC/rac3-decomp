#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00192460(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00192460 */
typedef struct {
    s32 pid;
    void *pkt_table;
    s32 pkt_table_len;
    s32 unk0C;
    s32 unk10;
} RingRpcData_192460;

extern s32 D_001A37F0;
extern RingRpcData_192460 D_001EA580;
extern u8 D_001E9D80[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_00129018();
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
extern s32 func_00128D20(s32);
extern void func_0012E5B0();
extern void func_00192668();
extern void func_00192548(s32 mode);

/* Ring RPC set-up, once: command handler 0x18, a request 1 packet, then the 0x14 handler. */
void func_00192460(s32 mode) {
    s32 *packet;

    if (D_001A37F0 != 0) {
        return;
    }
    D_001A37F0 = 1;
    func_0012CD60();
    D_001EA580.pkt_table = (void *)((u32)D_001E9D80 | 0x20000000);
    D_001EA580.pkt_table_len = 32;
    D_001EA580.pid = 1;
    D_001EA580.unk0C = 0;
    D_001EA580.unk10 = 0;
    func_00129018(0x80000018, func_00192668, &D_001EA580);
    func_0012CDB0();
    packet = (s32 *)(D_001E9D80 + 64);
    packet[4] = 1;
    packet[5] = 1;
    func_00129218(0x80000001, (s32)packet, 24, 0, 0, 0);
    while (func_00128D20(1) == 0) {
    }
    func_0012E5B0(0x80000014, func_00192548, 0);
}
/* localdecomp:end func_00192460 */
