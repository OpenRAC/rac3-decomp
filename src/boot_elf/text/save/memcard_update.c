#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/memcard_update.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void memcard_update(void);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern s16 disc_read_state[];
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state_0039BEB8[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern s32 save_block_unpack();
extern void hero_gear_invalidate();
extern struct DiscToc disc_toc;
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern void temp_buffer_get();

/* localdecomp:start func_0039C7F0 */
typedef struct {
    struct MemoryCardStateCard card[2];
    s32 sync_command, sync_result, unk_148, active_card, level_index, waiting, file, state, step, request, request_card, message, message_card, io_buffer, io_size, unk_17C, poll_card, poll_delay, written_kb;
} MemcardWork;
extern MemcardWork memory_card_state_0039C7F0;
extern struct PlayerBolts player_bolts;
extern struct SaveCardDirEntries save_card_dir_entries[];
extern u8 save_card_dir_entry_name[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern u32 level_current;
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
__asm__(".extern D_001D6318, 4");
extern s32 save_net_section_table;
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
extern s32 mc_sync(s32, s32 *, s32 *);
extern s32 sce_mc_get_info(s32, s32, s32 *, s32 *, s32 *);
extern s32 mc_format(s32, s32);
extern s32 mc_unformat(s32, s32);
extern s32 mc_get_dir(s32, s32, char *, s32, s32, void *);
extern s32 mem_set(s32, s32, s32);
extern s32 libc_strcmp(u8 *, char *);
extern s32 libc_strncmp(u8 *, char *, s32);
extern void libc_strcpy();
extern s32 libc_sprintf();
extern s32 mc_open(s32, s32, char *, s32);
extern s32 mc_read(s32, void *, s32);
extern s32 mc_write(s32, void *, s32);
extern s32 mc_close(s32);
extern s32 sce_mc_mkdir(s32, s32, char *);
extern s32 mc_delete(s32, s32, char *);
extern s32 mc_seek(s32, s32, s32);
extern s32 disc_read_start(s32, s32, s32);
extern s32 save_section_pack();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();

/* Per-frame update of the memory card worker. Each call either waits for the outstanding card
   command or advances one step of the current state: polling both ports, formatting, checking,
   creating, deleting, loading and saving the game's files, and looking for saves of earlier
   games. Errors are reported as a message code with the card they belong to. */
void memcard_update(void) {
    s32 found[4];
    char path[0x40];
    s32 image_size;

    if (memory_card_state_0039C7F0.waiting != 0) {
        memory_card_state_0039C7F0.waiting = mc_sync(1, &memory_card_state_0039C7F0.sync_command, &memory_card_state_0039C7F0.sync_result) == 0;
        return;
    }
    memory_card_state_0039C7F0.waiting = 1;
    switch (memory_card_state_0039C7F0.state) {
    case 0:
        if ((u32)memory_card_state_0039C7F0.poll_card >= 2) memory_card_state_0039C7F0.poll_card = 0;
        if (sce_mc_get_info(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].slot, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].type, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].free, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].formatted) == 0) memory_card_state_0039C7F0.state = 1;
        break;
    case 1:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].save_file = -4;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].info_result = memory_card_state_0039C7F0.sync_result;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].load_errors = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].used_kb = 0;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].unk_30 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].unk_4C = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].unk_68 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].unk_84 = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.poll_card].old_save_bonus_count = 0;
        }
        memory_card_state_0039C7F0.poll_card++;
        if (memory_card_state_0039C7F0.request_card < memory_card_state_0039C7F0.poll_card && memory_card_state_0039C7F0.request >= 0) {
            memory_card_state_0039C7F0.state = 2;
            if (memory_card_state_0039C7F0.request_card >= 0) {
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.request_card].info_result == 0 || memory_card_state_0039C7F0.request == 0x18) {
                    memory_card_state_0039C7F0.active_card = memory_card_state_0039C7F0.request_card;
                    memory_card_state_0039C7F0.state = memory_card_state_0039C7F0.request;
                    memory_card_state_0039C7F0.message = 0;
                } else {
                    memory_card_state_0039C7F0.message = 0x271A;
                }
            } else {
                memory_card_state_0039C7F0.message = 0x271A;
            }
            memory_card_state_0039C7F0.request = -1;
            memory_card_state_0039C7F0.request_card = -1;
        } else {
            if (memory_card_state_0039C7F0.poll_card < 2) memory_card_state_0039C7F0.state = 0; else memory_card_state_0039C7F0.state = 2;
            memory_card_state_0039C7F0.waiting = 0;
        }
        break;
    case 2:
        memory_card_state_0039C7F0.poll_delay++;
        if (memory_card_state_0039C7F0.request >= 0 || memory_card_state_0039C7F0.poll_delay > 10) {
            memory_card_state_0039C7F0.poll_delay = 0;
            memory_card_state_0039C7F0.poll_card = 0;
            memory_card_state_0039C7F0.state = 0;
        }
        memory_card_state_0039C7F0.waiting = 0;
        break;
    /* State 3 formats the card. */
    case 3:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].formatted == 0) {
            if (mc_format(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot) == 0) memory_card_state_0039C7F0.state = 4;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 2;
        }
        break;
    case 4:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.message = 1;
            memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.state = 0;
        memory_card_state_0039C7F0.active_card = 0;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 5:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].formatted == 0) {
            if (mc_unformat(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot) == 0) memory_card_state_0039C7F0.state = 6;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 2;
        }
        break;
    case 6:
        if (memory_card_state_0039C7F0.sync_result != 0) {
            memory_card_state_0039C7F0.message = 2;
            memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.state = 0;
        memory_card_state_0039C7F0.active_card = 0;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    /* States 7 and 8 check that the save directory is complete and read the block sizes of the
       first save. */
    case 7:
        if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 0, 0xB, save_card_dir_entries) == 0) {
            memory_card_state_0039C7F0.step = 0;
            memory_card_state_0039C7F0.state = 8;
        }
        break;
    case 8:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.sync_result > 0) {
                s32 i, used_kb, has_file_a, has_file_b, has_file_c, has_file_d, n, used_kb_plus_one;
                has_file_a = 0;
                mem_set((s32)found, 0, 0x10);
                has_file_b = 0;
                has_file_c = 0;
                has_file_d = 0;
                i = 0;
                used_kb = 0;
                for (; i < memory_card_state_0039C7F0.sync_result; i++) {
                    struct SaveCardDirEntries *entry = &save_card_dir_entries[i];
                    used_kb += (u32)(entry->size + 0x3FF) >> 10;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_icon_sys_name) == 0) has_file_a = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_icon_name) == 0) has_file_b = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_padding_name) == 0) has_file_c = 1;
                    if (libc_strcmp(save_card_dir_entries[i].name, save_card_net_name) == 0) has_file_d = 1;
                    if (libc_strncmp(save_card_dir_entries[i].name, memcard_save_file_prefix, 4) == 0 && libc_strncmp(save_card_dir_entries[i].name + 5, memcard_save_file_extension, 4) == 0) {
                        n = entry->unk_24 - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                used_kb_plus_one = used_kb + 1;
                used_kb = used_kb_plus_one + (memory_card_state_0039C7F0.sync_result + 1) / 2;
                if ((used_kb == 0x257 || used_kb == 0x258) && memory_card_state_0039C7F0.sync_result == 10 && has_file_a && has_file_b && has_file_c && has_file_d
                    && found[0] && found[1] && found[2] && found[3]) {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb = 0;
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -1;
                    memory_card_state_0039C7F0.step = 1;
                    memory_card_state_0039C7F0.waiting = 0;
                    break;
                }
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb = used_kb;
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                if (memory_card_state_0039C7F0.sync_result == -2) {
                    memory_card_state_0039C7F0.message = 3;
                    memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                } else if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                } else if (memory_card_state_0039C7F0.sync_result != -4) {
                    memory_card_state_0039C7F0.message = 4;
                    memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                }
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 1:
            libc_sprintf(path, save_card_slot_path_format, 0);
            if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, path, 1) == 0) memory_card_state_0039C7F0.step++;
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x2710;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x2711;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x2712;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x2713;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 3;
                else memory_card_state_0039C7F0.message = 4;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 3:
            memory_card_state_0039C7F0.io_size = 8;
            if (mc_read(memory_card_state_0039C7F0.file, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size, 8) == 0) memory_card_state_0039C7F0.step = 4;
            break;
        case 4:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = 0;
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size != savegame_block_size(save_global_section_table)) memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors++;
                if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size != savegame_block_size(save_level_section_table)) memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors++;
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.step = 5;
            } else {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x2716;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x2711;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x2714;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x2715;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 3;
                    else memory_card_state_0039C7F0.message = 4;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 5:
            if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.state = 0x15;
            }
            break;
        }
        break;
    /* States 9 and 10 create the save directory and its files, 600 KB in all. */
    case 9:
        memory_card_state_0039C7F0.state = 10;
        memory_card_state_0039C7F0.written_kb = 6;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = 0;
    case 10:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].free + memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].used_kb >= 0x258) {
                memory_card_state_0039C7F0.step = 1;
            } else {
                memory_card_state_0039C7F0.message = 7;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 1:
            if (sce_mc_mkdir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_name) == 0) memory_card_state_0039C7F0.step = 2;
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result == 0 || memory_card_state_0039C7F0.sync_result == -4) {
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 7;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 6;
                else memory_card_state_0039C7F0.message = 0xD;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 3: {
            struct MemcardDiscData *disc_data;
            ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &disc_data);
            ((void (*)(s32, s32, s32))disc_read_start)((s32)disc_data, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
            memory_card_state_0039C7F0.step = 4;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        case 4:
            if (disc_read_state[0] == 0) memory_card_state_0039C7F0.step = 5;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (memory_card_state_0039C7F0.step) {
            case 5: libc_strcpy(found, save_card_icon_sys_path); break;
            case 9: libc_strcpy(found, save_card_icon_path); break;
            case 22: libc_strcpy(found, save_card_padding_path); break;
            case 13: libc_strcpy(found, save_card_net_path); break;
            case 17: libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file); break;
            }
            if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 0x203) == 0) {
                memory_card_state_0039C7F0.file = -1;
                memory_card_state_0039C7F0.step++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                struct MemcardDiscData *disc_data;
                if (memory_card_state_0039C7F0.file < 0) memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &disc_data);
                switch (memory_card_state_0039C7F0.step) {
                case 6:
                    memory_card_state_0039C7F0.io_size = 0x3C4;
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data->unk_00;
                    memory_card_state_0039C7F0.written_kb++;
                    break;
                case 10:
                    memory_card_state_0039C7F0.io_size = disc_data->io_size;
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data->unk_08;
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                case 23:
                    memory_card_state_0039C7F0.io_buffer = (s32)&level_current;
                    memory_card_state_0039C7F0.io_size = (0x258 - memory_card_state_0039C7F0.written_kb) << 10;
                    break;
                case 14: {
                    s32 n = save_section_pack(save_global_image, 0, &save_net_section_table);
                    memory_card_state_0039C7F0.io_buffer = (s32)save_global_image;
                    memory_card_state_0039C7F0.io_size = n;
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = savegame_block_size(save_global_section_table);
                    n += savegame_block_size(save_level_section_table) * 0x25;
                    memory_card_state_0039C7F0.io_size = n + 8;
                    memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data->unk_10;
                    memory_card_state_0039C7F0.written_kb += (memory_card_state_0039C7F0.io_size + 0x3FF) >> 10;
                    break;
                }
                }
                if (mc_write(memory_card_state_0039C7F0.file, (void *)memory_card_state_0039C7F0.io_buffer, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message = 0xA;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (mc_close(memory_card_state_0039C7F0.file) == 0) memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0xB;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 8;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 7;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 6;
                    else memory_card_state_0039C7F0.message = 0xD;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (memory_card_state_0039C7F0.sync_result == 0) {
                memory_card_state_0039C7F0.step++;
            } else {
                memory_card_state_0039C7F0.message = 0xC;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 21:
            if (++memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 4) memory_card_state_0039C7F0.step = 0x11;
            else memory_card_state_0039C7F0.step++;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 25:
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size = savegame_block_size(save_global_section_table);
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size = savegame_block_size(save_level_section_table);
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -1;
            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = 0;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            break;
        }
        break;
    /* States 11 and 12 delete the save directory. */
    case 11:
        memory_card_state_0039C7F0.state = 12;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file = -2;
    case 12:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 0, 1, save_card_dir_entries) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result == 1) {
                libc_sprintf(found, save_card_delete_path_format, save_card_dir_name, save_card_dir_entry_name);
                if (mc_delete(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found) == 0) memory_card_state_0039C7F0.step = 2;
                break;
            }
            if (memory_card_state_0039C7F0.sync_result == 0) {
                memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x10;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0xF;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0xE;
                else memory_card_state_0039C7F0.message = 0x12;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            if (mc_get_dir(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_pattern, 1, 1, save_card_dir_entries) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 3:
            if (mc_delete(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, save_card_dir_name) == 0) memory_card_state_0039C7F0.step = 4;
            break;
        case 4:
            if (memory_card_state_0039C7F0.sync_result != 0) {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -6) memory_card_state_0039C7F0.message = 0x11;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x10;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0xF;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0xE;
                else memory_card_state_0039C7F0.message = 0x12;
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        break;
    case 21:
        memory_card_state_0039C7F0.state = 0x16;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file = -1;
        memory_card_state_0039C7F0.level_index = 0;
        break;
    case 22:
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file++;
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file < 4) {
            memory_card_state_0039C7F0.step = 0;
            memory_card_state_0039C7F0.state = 0x17;
        } else {
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
        }
        break;
    /* States 13 and 14 load the selected save file; 21 to 23 use the same steps to read the
       summary of each of the four files. */
    case 13:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x13;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.level_index = 0;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 14;
    case 14:
    case 23:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            if (memory_card_state_0039C7F0.state == 0x17) libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file);
            else libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) memory_card_state_0039C7F0.step++;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x14;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x16;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x17;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                else memory_card_state_0039C7F0.message = 0x1C;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            memory_card_state_0039C7F0.io_size = 8;
            if (mc_read(memory_card_state_0039C7F0.file, &memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size, 8) == 0) memory_card_state_0039C7F0.step = 3;
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.waiting = 0;
                memory_card_state_0039C7F0.step = 4;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 4:
            memory_card_state_0039C7F0.io_size = memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].global_block_size;
            if (mc_read(memory_card_state_0039C7F0.file, save_global_image, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 5;
            break;
        case 5:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (memory_card_state_0039C7F0.state == 0x17) {
                    memcard_read_slot_summary(save_global_image, memory_card_state_0039C7F0.active_card, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].summary_file);
                    memory_card_state_0039C7F0.step = 8;
                } else {
                    memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors = ((s32 (*)())save_block_unpack)(save_global_image, save_global_image + memory_card_state_0039C7F0.sync_result, 0, save_global_section_table);
                    memory_card_state_0039C7F0.step = 6;
                }
                memory_card_state_0039C7F0.waiting = 0;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 6:
            memory_card_state_0039C7F0.io_size = memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].level_block_size;
            if (mc_read(memory_card_state_0039C7F0.file, save_level_image, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 7;
            break;
        case 7:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors += ((s32 (*)())save_block_unpack)(save_level_image, save_level_image + memory_card_state_0039C7F0.sync_result, memory_card_state_0039C7F0.level_index, save_level_section_table);
                memory_card_state_0039C7F0.level_index++;
                if (memory_card_state_0039C7F0.level_index < 0x25) memory_card_state_0039C7F0.step = 6;
                else memory_card_state_0039C7F0.step = 8;
                memory_card_state_0039C7F0.waiting = 0;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x1B;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x15;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x19;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x1A;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 8:
            if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                if (memory_card_state_0039C7F0.state == 0x17) {
                    memory_card_state_0039C7F0.waiting = 0;
                    memory_card_state_0039C7F0.state = 0x16;
                } else {
                    hero_gear_invalidate();
                    if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                }
            }
            break;
        }
        break;
    /* States 15 and 16 save only the global block and the block of one level. */
    case 15:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) {
            memory_card_state_0039C7F0.message = 0x2717;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x1D;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 0x10;
    case 16:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 2) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result == -7) memory_card_state_0039C7F0.message = 0x1E;
                else if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x20;
                else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x21;
                else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x22;
                else memory_card_state_0039C7F0.message = 0x26;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            memory_card_state_0039C7F0.waiting = 0;
            break;
        case 2:
            if (mc_seek(memory_card_state_0039C7F0.file, 8, 0) == 0) memory_card_state_0039C7F0.step = 3;
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.step = 4;
            } else if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.message = 0x26;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 4:
            if (mc_write(memory_card_state_0039C7F0.file, save_global_image, savegame_block_size(save_global_section_table)) == 0) memory_card_state_0039C7F0.step = 5;
            break;
        case 5:
            if (memory_card_state_0039C7F0.sync_result == savegame_block_size(save_global_section_table)) {
                memory_card_state_0039C7F0.step = 6;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x25;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x23;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x24;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x22;
                    else memory_card_state_0039C7F0.message = 0x26;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 6:
            if (mc_seek(memory_card_state_0039C7F0.file, memory_card_state_0039C7F0.card[0].global_block_size + 8 + memory_card_state_0039C7F0.level_index * memory_card_state_0039C7F0.card[0].level_block_size, 0) == 0) memory_card_state_0039C7F0.step = 7;
            break;
        case 7:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.card[0].global_block_size + 8 + memory_card_state_0039C7F0.level_index * memory_card_state_0039C7F0.card[0].level_block_size) {
                memory_card_state_0039C7F0.step = 8;
            } else if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 8:
            if (mc_write(memory_card_state_0039C7F0.file, save_level_image, savegame_block_size(save_level_section_table)) == 0) memory_card_state_0039C7F0.step = 9;
            break;
        case 9:
            if (memory_card_state_0039C7F0.sync_result == savegame_block_size(save_level_section_table)) {
                memory_card_state_0039C7F0.step = 0xA;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0x25;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -5) memory_card_state_0039C7F0.message = 0x1F;
                    else if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x23;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x24;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x18;
                    else memory_card_state_0039C7F0.message = 0x1C;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 10:
            if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
            }
            break;
        }
        break;
    /* States 17 to 20 write a whole save file; 17 and 18 first fetch the initial save image from
       disc. */
    case 17: {
        struct MemcardDiscData *disc_data;
        ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &disc_data);
        ((void (*)(s32, s32, s32))disc_read_start)((s32)disc_data, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
        memory_card_state_0039C7F0.step = 0x12;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    }
    case 18:
        if (disc_read_state[0] == 0) {
            struct MemcardDiscData *disc_data;
            ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &disc_data);
            memory_card_state_0039C7F0.step = 0x13;
            memory_card_state_0039C7F0.io_buffer = (s32)disc_data + disc_data->unk_10;
        }
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 19:
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].load_errors != 0) {
            memory_card_state_0039C7F0.message = 0x2718;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        if (memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file < 0) {
            memory_card_state_0039C7F0.message = 0x27;
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        memory_card_state_0039C7F0.level_index = 0;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.state = 0x14;
    case 20:
        switch (memory_card_state_0039C7F0.step) {
        case 0:
            libc_sprintf(found, save_card_slot_path_format, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].save_file);
            if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 2) == 0) memory_card_state_0039C7F0.step = 1;
            break;
        case 1:
            if (memory_card_state_0039C7F0.sync_result >= 0) {
                memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
                image_size = savegame_block_size(save_global_section_table);
                image_size += savegame_block_size(save_level_section_table) * 0x25;
                memory_card_state_0039C7F0.io_size = image_size + 8;
                if (mc_write(memory_card_state_0039C7F0.file, (void *)memory_card_state_0039C7F0.io_buffer, memory_card_state_0039C7F0.io_size) == 0) memory_card_state_0039C7F0.step = 2;
            } else {
                memory_card_state_0039C7F0.message = 0x2B;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                memory_card_state_0039C7F0.state = 0;
                memory_card_state_0039C7F0.active_card = 0;
                memory_card_state_0039C7F0.waiting = 0;
            }
            break;
        case 2:
            if (memory_card_state_0039C7F0.sync_result == memory_card_state_0039C7F0.io_size) {
                if (mc_close(memory_card_state_0039C7F0.file) == 0) memory_card_state_0039C7F0.step = 3;
            } else {
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
                if (memory_card_state_0039C7F0.sync_result >= 0) {
                    memory_card_state_0039C7F0.message = 0xB;
                    if (mc_close(memory_card_state_0039C7F0.file) == 0) {
                        memory_card_state_0039C7F0.state = 0;
                        memory_card_state_0039C7F0.active_card = 0;
                        memory_card_state_0039C7F0.waiting = 0;
                    }
                } else {
                    if (memory_card_state_0039C7F0.sync_result == -4) memory_card_state_0039C7F0.message = 0x28;
                    else if (memory_card_state_0039C7F0.sync_result == -3) memory_card_state_0039C7F0.message = 0x29;
                    else if (memory_card_state_0039C7F0.sync_result == -2) memory_card_state_0039C7F0.message = 0x2A;
                    else memory_card_state_0039C7F0.message = 0x2D;
                    memory_card_state_0039C7F0.state = 0;
                    memory_card_state_0039C7F0.active_card = 0;
                    memory_card_state_0039C7F0.waiting = 0;
                }
            }
            break;
        case 3:
            if (memory_card_state_0039C7F0.sync_result != 0) {
                memory_card_state_0039C7F0.message = 0x2C;
                memory_card_state_0039C7F0.message_card = memory_card_state_0039C7F0.active_card;
            }
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
            break;
        }
        break;
    /* States 24 to 31 look for saves of two earlier games and set flags in `player_bolts`.f48 for what
       they contain. */
    case 24:
        memory_card_state_0039C7F0.state = 0x19;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count = 1;
    case 25: {
        s32 name_group = memory_card_state_0039C7F0.step / 5;
        s32 name_index = memory_card_state_0039C7F0.step % 5;
        switch (name_group) {
        case 0: libc_sprintf(found, rac1_save_path_us, name_index); break;
        case 1: libc_sprintf(found, rac1_save_path_eu, name_index); break;
        case 2: libc_sprintf(found, rac1_save_path_jp, name_index); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            memory_card_state_0039C7F0.state = 0x1C;
            memory_card_state_0039C7F0.waiting = 0;
        } else if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) {
            memory_card_state_0039C7F0.state = 0x1A;
        }
        break;
    }
    case 26:
        if (memory_card_state_0039C7F0.sync_result >= 0) {
            memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
            if (mc_read(memory_card_state_0039C7F0.file, save_global_image, 0x2800) == 0) memory_card_state_0039C7F0.state = 0x1B;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 0x19;
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        break;
    case 27:
        if (memory_card_state_0039C7F0.sync_result >= 0x2800) {
            SaveChunk *ent;
            if (mc_close(memory_card_state_0039C7F0.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        player_bolts.unk_48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            player_bolts.unk_48 |= 1;
                            memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++;
                        }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state_0039C7F0.step++;
        } else {
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        memory_card_state_0039C7F0.state = 0x19;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    case 28:
        memory_card_state_0039C7F0.state = 0x1D;
        memory_card_state_0039C7F0.step = 0;
        memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++;
    case 29:
        switch (memory_card_state_0039C7F0.step / 5) {
        case 0: libc_sprintf(found, rac2_save_path_us, memory_card_state_0039C7F0.step % 4); break;
        case 1: libc_sprintf(found, rac2_save_path_eu, memory_card_state_0039C7F0.step % 4); break;
        case 2: libc_sprintf(found, rac2_save_path_jp, memory_card_state_0039C7F0.step % 4); break;
        case 3: libc_sprintf(found, rac2_save_path_kr, memory_card_state_0039C7F0.step % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            memory_card_state_0039C7F0.state = 0;
            memory_card_state_0039C7F0.active_card = 0;
            memory_card_state_0039C7F0.waiting = 0;
        } else if (mc_open(memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].port, memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].slot, (char *)found, 1) == 0) {
            memory_card_state_0039C7F0.state = 0x1E;
        }
        break;
    case 30:
        if (memory_card_state_0039C7F0.sync_result >= 0) {
            memory_card_state_0039C7F0.file = memory_card_state_0039C7F0.sync_result;
            if (mc_read(memory_card_state_0039C7F0.file, save_global_image, 0x2800) == 0) memory_card_state_0039C7F0.state = 0x1F;
        } else {
            memory_card_state_0039C7F0.waiting = 0;
            memory_card_state_0039C7F0.state = 0x1D;
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        break;
    case 31:
        if (memory_card_state_0039C7F0.sync_result >= 0x2800) {
            SaveChunk *ent;
            if (mc_close(memory_card_state_0039C7F0.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        struct MemcardRecord3 *d = ent->d;
                        player_bolts.unk_48 |= 0x80;
                        if (d->unk_29 != 0) { player_bolts.unk_48 |= 2; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d->unk_1D != 0) { player_bolts.unk_48 |= 4; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d->unk_25 != 0) { player_bolts.unk_48 |= 8; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d->unk_2D != 0) { player_bolts.unk_48 |= 0x10; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        if (d->unk_1C != 0) { player_bolts.unk_48 |= 0x20; memory_card_state_0039C7F0.card[memory_card_state_0039C7F0.active_card].old_save_bonus_count++; }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state_0039C7F0.step++;
        } else {
            memory_card_state_0039C7F0.step = (memory_card_state_0039C7F0.step / 5 + 1) * 5;
        }
        memory_card_state_0039C7F0.state = 0x1D;
        memory_card_state_0039C7F0.waiting = 0;
        break;
    }
}
/* localdecomp:end func_0039C7F0 */
