#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_data_build.h"
#include "structs/frontbin_records.h"
#include "structs/shared_network_records.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_data_build();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();
extern s32 save_block_unpack();
/* --- end of declarations from other files --- */

extern struct MemoryCardState memory_card_state_0039C410;

/* localdecomp:start func_0039E5E0 */
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_section_pack();
/* Builds the main save data at out: the sizes of the two section kinds, then the main section
   followed by the 37 per-level sections. */
void save_data_build(struct GuberEventRecord2 *out) {
    s32 i;
    *(s32 *)out = savegame_block_size(save_global_section_table);
    out->unk_04 = savegame_block_size(save_level_section_table);
    out = (struct GuberEventRecord2 *)(out->unk_08);
    out = (struct GuberEventRecord2 *)((u8 *)out + save_section_pack(out, 0, save_global_section_table));
    for (i = 0; i < 0x25; i++) {
        out = (struct GuberEventRecord2 *)((u8 *)out + save_section_pack(out, i, save_level_section_table));
    }
}
/* localdecomp:end func_0039E5E0 */

/* localdecomp:start func_0039E688 */
extern void mc_init(void);
/* Initializes the memory card library. */
void memcard_library_init(void) {
    mc_init();
}
/* localdecomp:end func_0039E688 */

/* localdecomp:start func_0039E6A8 */
/* Returns the packed size in bytes of a save section described by table (16-byte entries ending
   with a zero first word, data size in the second word), counting entry headers, 4-byte padding
   and the section's header and terminator. */
s32 savegame_block_size(s32 *table) {
    s32 total = 8;
    if (table[0] != 0) {
        do {
            total += 8;
            total += table[1];
            table += 4;
            total = (total + 3) & ~3;
        } while (table[0] != 0);
    }
    return total + 8;
}
/* localdecomp:end func_0039E6A8 */

/* localdecomp:start func_0039E6E0 */
/* Returns a 16-bit CRC (polynomial 0x1F45, initial value 0x8320) over length bytes of data, or 0
   if length is larger than the main save section. */
u16 save_checksum(u8 *data, u32 length) {
    u8 *end;
    s32 crc;
    s32 bit;
    if (savegame_block_size((s32 *)save_global_section_table) < length) return 0;
    end = data + length;
    crc = 0xEDB88320;
    for (; data < end; data++) {
        crc ^= *data << 8;
        for (bit = 7; bit >= 0; bit--) {
            if (crc & 0x8000) crc = (crc << 1) ^ 0x1F45;
            else crc = crc << 1;
        }
    }
    return crc;
}
/* localdecomp:end func_0039E6E0 */

/* localdecomp:start func_0039E788 */
s32 save_checksum_0039E788(void *, s32);

/* Returns 1 if a save section's stored checksum is non-zero and matches its data. The section
   starts with the data size and the checksum. */
s32 save_checksum_ok(struct SaveSection *section) {
    s32 valid = 0;
    s32 stored_crc = section->stored_crc;
    s32 size = section->section;

    if (stored_crc != 0) {
        valid = save_checksum_0039E788(section->unk_08, size) == stored_crc;
    }
    return valid;
}
/* localdecomp:end func_0039E788 */

/* localdecomp:start func_0039E7C8 */
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned();
extern u16 save_checksum(u8 *p, u32 n);
/* Packs one save section at dst from the entry table, taking element number index of each
   entry's data array, then writes the section's size and checksum. Entries tagged 0x1770 are
   written as zeros. Returns the bytes written. */
s32 save_section_pack(struct GuberEventRecord2 *dst, s32 index, s32 *table) {
    s32 size = 0;
    struct GuberEventRecord2 *out = (struct GuberEventRecord2 *)(dst->unk_08);
    s32 *entry;
    s32 t, u, w;
    if (table[0] != 0) {
        entry = table;
        do {
            size += 8;
            w = index * entry[1];
            u = entry[0];
            t = u + w;
            *(s32 *)out = entry[2];
            out->unk_04 = entry[1];
            out = (struct GuberEventRecord2 *)(out->unk_08);
            if (entry[2] == 0x1770) {
                fill_words(out, 0, entry[1]);
            } else {
                copy_memory_aligned(out, t, entry[1]);
            }
            out = (struct GuberEventRecord2 *)((u8 *)out + entry[1]);
            size += entry[1];
            entry += 4;
            out = (struct GuberEventRecord2 *)((s32)out + 3 & ~3);
            size = (size + 3) & ~3;
        } while (entry[0] != 0);
    }
    size += 8;
    out->unk_04 = 0;
    *(s32 *)out = -1;
    dst->unk_04 = save_checksum(dst->unk_08, size);
    *(s32 *)dst = size;
    return size + 8;
}
/* localdecomp:end func_0039E7C8 */

/* localdecomp:start func_0039E8E0 */
extern SaveDataBuildMemcardSaveHeaders memory_card_state_0039E8E0[];
/* The end of a save block's summary, from its progress word on. */
typedef struct {
    /* 0x00 */ s32 progress;
    /* 0x04 */ u8 pad_04[8];
    /* 0x0C */ ChallengeClockStamp stamp;
} SaveSummaryTail;

/* Fills the header of one save on one card from the loaded save data: a few values and an 8-byte
   time stamp, plus a flag set when the checksum fails. */
void memcard_read_slot_summary(u8 *data, s32 port, s32 save) {
    s32 corrupt = save_checksum_ok(data) == 0;
    data += 0x10;
    memory_card_state_0039E8E0[port].e[save].corrupt = corrupt;
    memory_card_state_0039E8E0[port].e[save].state = *(s32 *)data;
    data += 0xC;
    memory_card_state_0039E8E0[port].e[save].score = *(s32 *)data;
    memory_card_state_0039E8E0[port].e[save].count = data[0x32];
    data += 0x88;
    memory_card_state_0039E8E0[port].e[save].time = *(s32 *)data;
    *(ChallengeClockStamp *)((u8 *)memory_card_state_0039E8E0 + 0x40 + save * 0x1C + port * 0xA0) = ((SaveSummaryTail *)data)->stamp;
}
/* localdecomp:end func_0039E8E0 */

/* From the NTSC decomp's func_00399A00. */


/* localdecomp:start func_0039E998 */
typedef struct {
    /* 0x00 */ u8 *data;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 tag;
    /* 0x0C */ s32 status;
} SaveSectionEntry;
extern s32 save_restore_changed_entries;
extern s32 mem_compare();
/* Unpacks a save section back into the data arrays of its entry table, element number index.
   Returns the number of problems found (unknown, short or missing entries, size mismatch) and
   adds it to the current card's load error count; returns 1 if the checksum fails. */
s32 save_block_unpack(u8 *section, u8 *end, s32 index, SaveSectionEntry *table) {
    s32 errors, total, i, n;
    u8 *dest, *src;
    s32 *slot;
    s32 val;

    if (save_checksum_ok(section) == 0) return 1;
    section += 8;
    errors = 0;
    total = 8;
    for (i = 0; table[i].data != 0; i++) table[i].status = 0;
    while (section < end && *(s32 *)section != -1) {
        for (i = 0; table[i].data != 0; i++) {
            if (table[i].tag == *(s32 *)section) break;
        }
        if (table[i].data != 0) {
            dest = table[i].data + index * table[i].size;
            if (((s32 *)section)[1] == table[i].size) {
                table[i].status = 1;
                n = table[i].size;
            } else if (((s32 *)section)[1] < table[i].size) {
                n = ((s32 *)section)[1];
                table[i].status = -1;
            } else {
                table[i].status = -2;
                n = table[i].size;
            }
            src = section + 8;
            if (mem_compare(dest, src, n)) save_restore_changed_entries++;
            if (table[i].tag != 0x1770) {
                copy_memory_aligned(dest, src, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)section)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        section += 8 + ((((s32 *)section)[1] + 3) & ~3);
    }
    total += 8;
    if (total != savegame_block_size(table)) errors++;
    section += 8;
    for (i = 0; table[i].data != 0 && table[i].tag != *(s32 *)section; i++) {
        if (table[i].status <= 0) errors++;
    }
    slot = &((struct MemoryCardStateCard *)&memory_card_state_0039C410.unk_00)[memory_card_state_0039C410.active_card].load_errors;
    val = *slot;
    val += errors;
    *slot = val;
    return errors;
}
/* localdecomp:end func_0039E998 */
