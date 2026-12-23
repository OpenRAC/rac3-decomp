#include "common.h"
/* localdecomp:start func_L39_004BD350 */
extern void func_L39_004BD428(u32, s32 *, s32 *, s32 *);
extern void func_L39_004BD4E0(s32, s32, s32, s32, s32, s32);
extern void func_L39_004BDC08(s32, s32, s32, s32, s32, s32);
extern void func_001264E0(s32);

/* dnas_block_driver: Handle entry or exit at a protected block boundary. The tags describe the
 * range and flags identify the block and direction. */
void func_L39_004BD350(s32 boundary, s32 length_tag, s32 selector, u32 flags) {
    s32 record[3];
    s32 length = length_tag ^ selector;
    s32 *marker;
    u32 block_id = flags >> 1;

    if (!(flags & 1)) marker = (s32 *)(boundary - 0x14); else marker = (s32 *)(boundary - length - 0x14);
    if (!(flags & 1)) {
        *marker = (s32)marker;
        func_L39_004BD428(block_id, &record[0], &record[1], &record[2]);
        func_L39_004BDC08(boundary, boundary + length, boundary - record[0], selector, record[1], record[2]);
    } else {
        *marker = 0;
        func_L39_004BD428(block_id, &record[0], &record[1], &record[2]);
        func_L39_004BD4E0(boundary - length, boundary, (boundary - length) - record[0], selector, record[1], record[2]);
    }
    func_001264E0(0);
    func_001264E0(2);
}
/* localdecomp:end func_L39_004BD350 */

/* localdecomp:start func_L39_004BD428 */
typedef struct { u32 key; s32 offset; } BlockIndexEntry_004BD428;
typedef struct { s32 count; BlockIndexEntry_004BD428 entries[1]; } BlockIndex_004BD428;
extern BlockIndex_004BD428 func_L39_004BE388 __attribute__((section(".sdata")));

/* dnas_block_info: Look up the block ID and fill the offset, count and entries outputs. Clear
 * them when absent. */
void func_L39_004BD428(u32 id, s32 *offset, s32 *count, s32 *entries) {
    BlockIndex_004BD428 *table;
    u32 zero = 0;
    s32 record_offset;
    s32 i;
    s32 *record = 0;
    BlockIndex_004BD428 *header;
    if (id > zero) {
        table = &func_L39_004BE388;
        if (table == 0) table = 0;
        record_offset = -1;
        header = table;
        for (i = 0; i < header->count; i++) {
            if ((table->entries[i].key >> 1) == id) {
                record_offset = table->entries[i].offset;
                break;
            }
        }
        if (record_offset >= 0) {
            record = (s32 *)header;
            record = (s32 *)&((BlockIndex_004BD428 *)record)->entries[((BlockIndex_004BD428 *)record)->count];
            record = (s32 *)((u8 *)record + record_offset);
            *offset = record[0];
            *count = record[1];
            *entries = (s32)&record[2];
            return;
        }
    }
    *offset = 0;
    *count = 0;
    *entries = 0;
}
/* localdecomp:end func_L39_004BD428 */
