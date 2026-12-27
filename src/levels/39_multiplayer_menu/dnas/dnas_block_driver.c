#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
/* localdecomp:start func_L39_004BD350 */
extern void dnas_block_info(u32, s32 *, s32 *, s32 *);
extern void dnas_block_exit(s32, s32, s32, s32, s32, s32);
extern void dnas_block_entry(s32, s32, s32, s32, s32, s32);
extern void mp_flush_cache(s32);

/*
 * Handle entry or exit at a protected block boundary. The tags describe the range and flags
 * identify the block and direction.
 */
void dnas_block_driver(s32 boundary, s32 length_tag, s32 selector, u32 flags) {
    s32 record[3];
    s32 length = length_tag ^ selector;
    s32 *marker;
    u32 block_id = flags >> 1;

    if (!(flags & 1)) marker = (s32 *)(boundary - 0x14); else marker = (s32 *)(boundary - length - 0x14);
    if (!(flags & 1)) {
        *marker = (s32)marker;
        dnas_block_info(block_id, &record[0], &record[1], &record[2]);
        dnas_block_entry(boundary, boundary + length, boundary - record[0], selector, record[1], record[2]);
    } else {
        *marker = 0;
        dnas_block_info(block_id, &record[0], &record[1], &record[2]);
        dnas_block_exit(boundary - length, boundary, (boundary - length) - record[0], selector, record[1], record[2]);
    }
    mp_flush_cache(0);
    mp_flush_cache(2);
}
/* localdecomp:end func_L39_004BD350 */

/* localdecomp:start func_L39_004BD428 */
typedef struct {
    /* 0x00 */ u32 key;
    /* 0x04 */ s32 offset;
} DnasBlockIndexEntry;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ DnasBlockIndexEntry entries[1];
} DnasBlockIndex;
extern DnasBlockIndex dnas_block_key_table __attribute__((section(".sdata")));

/* Look up the block ID and fill the offset, count and entries outputs. Clear them when absent. */
void dnas_block_info(u32 id, s32 *offset, s32 *count, s32 *entries) {
    DnasBlockIndex *table;
    u32 zero = 0;
    s32 record_offset;
    s32 i;
    struct DnasBlockInfoRecord *record = 0;
    DnasBlockIndex *header;
    if (id > zero) {
        table = &dnas_block_key_table;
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
            record = (struct DnasBlockInfoRecord *)header;
            record = (struct DnasBlockInfoRecord *)&((DnasBlockIndex *)record)->entries[record->unk_00];
            record = (struct DnasBlockInfoRecord *)((u8 *)record + record_offset);
            *offset = record->unk_00;
            *count = record->unk_04;
            *entries = (s32)&record->unk_08;
            return;
        }
    }
    *offset = 0;
    *count = 0;
    *entries = 0;
}
/* localdecomp:end func_L39_004BD428 */
