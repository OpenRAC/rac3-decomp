#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_block_unpack.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 save_block_unpack();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern s32 savegame_block_size();
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void copy_memory_aligned();
typedef struct {
    struct MemoryCardStateCard c[2];
    s32 unk_140, result, unk_148, port, block_index, pending, file, step, unk_160, next_step, next_port, message, selected_port, transfer_data, transfer_size, unk_17C, poll_port, retries, size_kb;
} MemcardWork;
extern MemcardWork memory_card_state_0039C7F0;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
extern s32 save_checksum_ok();
s32 save_checksum(void *, s32);

/* localdecomp:start func_0039ED78 */
typedef struct {
    /* 0x00 */ u8 *dest;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 status;
} SaveBlockRow;
extern s32 save_restore_changed_entries;
extern s32 mem_compare();
/* Unpacks a saved data block into the destinations listed in table (ended by a null
   destination): each chunk is matched to a row by its id and copied to the row's buffer plus
   index times the row size. Returns 1 if the checksum is bad, otherwise the number of problems
   found (unknown ids, size mismatch of the whole block, rows not properly filled), which is also
   added to the memory card record's error count. */
s32 save_block_unpack(u8 *cursor, u8 *end, s32 index, SaveBlockRow *table) {
    s32 errors, consumed_size, i, copy_size;
    u8 *dest, *payload;

    if (save_checksum_ok(cursor) == 0) return 1;
    cursor += 8;
    errors = 0;
    consumed_size = 8;
    /* Row status: 1 exact size, -1 chunk shorter than the row, -2 longer (truncated), 0 not
       seen. */
    for (i = 0; table[i].dest != 0; i++) table[i].status = 0;
    while (cursor < end && *(s32 *)cursor != -1) {
        for (i = 0; table[i].dest != 0; i++) {
            if (table[i].id == *(s32 *)cursor) break;
        }
        if (table[i].dest != 0) {
            dest = table[i].dest + index * table[i].size;
            if (((s32 *)cursor)[1] == table[i].size) {
                table[i].status = 1;
                copy_size = table[i].size;
            } else if (((s32 *)cursor)[1] < table[i].size) {
                copy_size = ((s32 *)cursor)[1];
                table[i].status = -1;
            } else {
                table[i].status = -2;
                copy_size = table[i].size;
            }
            payload = cursor + 8;
            if (mem_compare(dest, payload, copy_size)) save_restore_changed_entries++;
            /* Chunk 0x1770 is counted but not copied back. */
            if (table[i].id != 0x1770) {
                copy_memory_aligned(dest, payload, copy_size);
                consumed_size += 8 + ((copy_size + 3) & ~3);
            } else {
                consumed_size += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        cursor += 8 + ((((s32 *)cursor)[1] + 3) & ~3);
    }
    consumed_size += 8;
    if (consumed_size != savegame_block_size(table)) errors++;
    cursor += 8;
    for (i = 0; table[i].dest != 0 && table[i].id != *(s32 *)cursor; i++) {
        if (table[i].status <= 0) errors++;
    }
    memory_card_state_0039C7F0.c[memory_card_state_0039C7F0.port].load_errors += errors;
    return errors;
}
/* localdecomp:end func_0039ED78 */
