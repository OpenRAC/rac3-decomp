#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern u32 func_00126670();
/* --- end of declarations from other files --- */

extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
extern s32 func_00126660(s32, s32);

/* localdecomp:start func_00129490 */
typedef struct {
    s32 pid;
    void *pkt_table;
    s32 pkt_table_len;
    s32 unk0C;
    s32 unk10;
    void *rdata_table;
    s32 rdata_table_len;
    void *client_table;
    s32 client_table_len;
    s32 rdata_table_idx;
} SifRpcData;
extern s32 D_0019DD0C[];
extern u8 D_001C3A80[];
extern u8 D_001C4280[];
extern u8 D_001C4A80[];
extern SifRpcData D_001C5280;

void func_00129490(s32 mode) {
    extern s32 func_0012CD60(void);
    extern s32 func_0012CDB0(void);
    extern void func_00128D60(void);
    extern void func_00129018();
    extern s32 func_00128D20(s32);
    extern void func_00129790();
    extern void func_00129B68();
    extern void func_00129D88();
    extern void func_001298A0();
    s32 *packet;

    func_0012CD60();
    if (D_0019DD0C[0]) {
        func_0012CDB0();
        return;
    }
    D_0019DD0C[0] = 1;
    func_0012CDB0();
    func_00128D60();
    func_0012CD60();
    D_001C5280.pkt_table = (void *)((u32)D_001C3A80 | 0x20000000);
    D_001C5280.pkt_table_len = 32;
    D_001C5280.unk0C = 0;
    D_001C5280.unk10 = 0;
    D_001C5280.rdata_table = (void *)((u32)D_001C4280 | 0x20000000);
    D_001C5280.rdata_table_len = 32;
    D_001C5280.client_table = (void *)((u32)D_001C4A80 | 0x20000000);
    D_001C5280.client_table_len = 32;
    D_001C5280.rdata_table_idx = 0;
    D_001C5280.pid = 1;
    func_00129018(0x80000008, func_00129790, &D_001C5280);
    func_00129018(0x80000009, func_00129B68, &D_001C5280);
    func_00129018(0x8000000A, func_00129D88, &D_001C5280);
    func_00129018(0x8000000C, func_001298A0, &D_001C5280);
    func_0012CDB0();
    if (func_00126670(0x80000002)) {
        return;
    }
    packet = (s32 *)(D_001C3A80 + 64);
    packet[3] = 1;
    func_00129218(0x80000002, (s32)packet, 16, 0, 0, 0);
    while (func_00128D20(0) == 0) {
    }
    func_00126660(0x80000002, 1);
}
/* localdecomp:end func_00129490 */
