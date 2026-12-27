#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/savegame_pack_all.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/shared_network_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void memcard_library_init(void);
extern void save_data_build();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void copy_memory_aligned();
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];

/* localdecomp:start func_0039E9C0 */
extern s32 savegame_block_size();
extern s32 save_section_pack();
/* Packs the whole game state into the save image at save_data: the sizes of the global and
   per-level blocks, then the global block and the 37 level blocks. */
void save_data_build(struct GuberEventRecord2 *save_data) {
    s32 level;
    *(s32 *)save_data = savegame_block_size(save_global_section_table);
    save_data->unk_04 = savegame_block_size(save_level_section_table);
    save_data = (struct GuberEventRecord2 *)(save_data->unk_08);
    save_data = (struct GuberEventRecord2 *)((u8 *)save_data + save_section_pack(save_data, 0, save_global_section_table));
    for (level = 0; level < 0x25; level++) {
        save_data = (struct GuberEventRecord2 *)((u8 *)save_data + save_section_pack(save_data, level, save_level_section_table));
    }
}
/* localdecomp:end func_0039E9C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039EA68);

/* localdecomp:start func_0039EA88 */
/* Returns the size in bytes of the save block described by a table of 4-word records (address
   first, length second): an 8-byte header, each record's 8-byte tag and data rounded up to 4
   bytes, and an 8-byte end marker. */
s32 savegame_block_size(s32 *table) {
    s32 size = 8;
    if (table[0] != 0) {
        do {
            size += 8;
            size += table[1];
            table += 4;
            size = (size + 3) & ~3;
        } while (table[0] != 0);
    }
    return size + 8;
}
/* localdecomp:end func_0039EA88 */

/* localdecomp:start func_0039EAC0 */
/* Returns the 16-bit checksum of length bytes at data (CRC-style, polynomial 0x1F45), or 0 when
   length is larger than the global save block. */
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
/* localdecomp:end func_0039EAC0 */

/* localdecomp:start func_0039EB68 */
s32 save_checksum_0039EB68(void *, s32);

/* Returns 1 if the save block's stored checksum is nonzero and matches its contents, 0
   otherwise. The block starts with the payload length and the checksum. */
s32 save_checksum_ok(struct SaveRecord *block) {
    s32 valid = 0;
    s32 stored_checksum = block->copy_size;
    s32 length = block->length;

    if (stored_checksum != 0) {
        valid = save_checksum_0039EB68(block->unk_08, length) == stored_checksum;
    }
    return valid;
}
/* localdecomp:end func_0039EB68 */

/* localdecomp:start func_0039EBA8 */
extern u16 save_checksum(u8 *p, u32 n);
/* Writes the save block for one index (the level, or 0 for the global block) of the table's
   records to dst, with its length and checksum, and returns the total size. Records with id
   0x1770 are written as zeros. */
s32 save_section_pack(struct GuberEventRecord2 *dst, s32 index, s32 *table) {
    s32 size = 0;
    struct GuberEventRecord2 *out = (struct GuberEventRecord2 *)((u8 *)dst + 8);
    s32 *record;
    s32 src, base, offset;
    if (table[0] != 0) {
        record = table;
        do {
            size += 8;
            offset = index * record[1];
            base = record[0];
            src = base + offset;
            *(s32 *)out = record[2];
            out->unk_04 = record[1];
            out = (struct GuberEventRecord2 *)(out->unk_08);
            if (record[2] == 0x1770) {
                fill_words(out, 0, record[1]);
            } else {
                copy_memory_aligned(out, src, record[1]);
            }
            out = (struct GuberEventRecord2 *)((u8 *)out + record[1]);
            size += record[1];
            record += 4;
            out = (struct GuberEventRecord2 *)((s32)out + 3 & ~3);
            size = (size + 3) & ~3;
        } while (record[0] != 0);
    }
    size += 8;
    out->unk_04 = 0;
    *(s32 *)out = -1;
    dst->unk_04 = save_checksum((u8 *)dst + 8, size);
    *(s32 *)dst = size;
    return size + 8;
}
/* localdecomp:end func_0039EBA8 */

/* localdecomp:start func_0039ECC0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct MemoryCardStateSlots e[4];
} SavegamePackAllMemcardSaveSummaries;
extern SavegamePackAllMemcardSaveSummaries memory_card_state_0039ECC0[];
/* The end of a save block's summary, from its progress word on. */
typedef struct {
    /* 0x00 */ s32 progress;
    /* 0x04 */ u8 pad_04[8];
    /* 0x0C */ ChallengeClockStamp stamp;
} SaveSummaryTail;

/* Fills the summary of one save file on one card from its save block, taking fixed offsets for
   the level, a few other values and an 8-byte field (probably the save time), and flags it when
   the checksum is wrong. */
void memcard_read_slot_summary(u8 *block, s32 card, s32 save_file) {
    s32 corrupt = save_checksum_ok(block) == 0;
    block += 0x10;
    memory_card_state_0039ECC0[card].e[save_file].corrupt = corrupt;
    memory_card_state_0039ECC0[card].e[save_file].state = *(s32 *)block;
    block += 0xC;
    memory_card_state_0039ECC0[card].e[save_file].score = *(s32 *)block;
    memory_card_state_0039ECC0[card].e[save_file].count = block[0x32];
    block += 0x88;
    memory_card_state_0039ECC0[card].e[save_file].time = *(s32 *)block;
    *(ChallengeClockStamp *)((u8 *)memory_card_state_0039ECC0 + 0x40 + save_file * 0x1C + card * 0xA0) = ((SaveSummaryTail *)block)->stamp;
}
/* localdecomp:end func_0039ECC0 */
