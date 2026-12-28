#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A43D8 */
/*
 * Needs @ps2as: retail builds `current_level_mp_us`'s address with lui/addiu although gcc treats
 * the sized word as small data (Ps2EeAs learns the size only at the end of the file), which keeps
 * it one insn until reload and gives the 0x258 chain $v0 in state 23. In a run of independent zero
 * stores sched1 emits the last first, so the source order is state, cur, busy (and sub before
 * index in states 32 and 34).
 */
extern struct { u8 pad[0x64C]; s32 f64C; s32 pad650[4]; s32 f660; s32 f664; } mp_disc_directory_level_us;
extern s32 display_list_tail_reserve_mp();
extern void mp_transition_words_reset(void);
extern u8 mp_save_global_sections_us[], mp_save_level_sections_us[];
typedef struct {
    MemcardPortState c[2];
    s32 unk_140, result, unk_148, port, block_index, pending, file, step, state, next_step, next_port, message, selected_port, transfer_data, size, unk_17C, poll_port, retries, size_kb;
} MemcardState;
extern MemcardState mp_memcard_block_us;
extern struct MpCardUnlockState mp_card_unlock_state_us;
extern struct MpCardDirEntries mp_card_dir_entries_us[];
extern u8 mp_card_dir_entry_name_us[];
extern char mp_card_directory_us[], mp_card_search_path_us[], mp_card_icon_info_path_us[], mp_icon_metadata_filename_us[], mp_card_icon_path_us[], mp_icon_image_filename_us[], mp_card_padding_path_us[];
extern char mp_padding_filename_us[], mp_card_settings_path_us[], mp_settings_filename_us[], mp_card_slot_path_format_us[];
extern u32 current_level_mp_us;
extern char mp_card_save_name_prefix_us[], mp_card_save_name_suffix_us[], D_L39_00243248[], D_L39_00243250[], D_L39_00243270[], mp_explosion_second_colours[];
extern char D_L39_002432B0_005A43D8[], D_L39_002432D0[], D_L39_002432F0[], D_L39_00243310[];
__asm__(".extern D_001D7978_sda, 4");
extern s32 D_001D7978_sda;
extern s16 D_L39_002257E4[];
extern u8 mp_card_io_buffer_us[], mp_unlock_record_buffer_us[], mp_card_record_buffer_us[];
extern s32 sce_mc_sync_us(s32, s32 *, s32 *);
extern s32 mp_sce_mc_get_info_us(s32, s32, s32 *, s32 *, s32 *);
extern s32 sce_mc_format_us(s32, s32);
extern s32 sce_mc_unformat_us(s32, s32);
extern s32 sce_mc_get_dir_us(s32, s32, char *, s32, s32, void *);
extern s32 mp_memset_us(s32, s32, s32);
extern s32 mp_strcmp_us(u8 *, char *);
extern s32 mp_strncmp_us(u8 *, char *, s32);
extern void mp_strcpy_us();
extern s32 mp_sprintf_us();
extern s32 sce_mc_open_us(s32, s32, char *, s32);
extern s32 sce_mc_read_us(s32, void *, s32);
extern s32 sce_mc_write_us(s32, void *, s32);
extern s32 sce_mc_close_us(s32);
extern s32 mp_sce_mc_mkdir_us(s32, s32, char *);
extern s32 sce_mc_delete_us(s32, s32, char *);
extern s32 sce_mc_seek_us(s32, s32, s32);
extern s32 disc_read_start_mp_us(s32, s32, s32);
extern s32 func_0039E7C8_005A43D8();
extern s32 func_0039E788_005A43D8();
extern void fill_save_slot_info_us();
extern s32 memcard_restore_data_us();

/* Runs the memory-card state machine: waits while a card operation is busy, then switches on the
 * current state to check the ports, read directories, restore data and save, using
 * `fill_save_slot_info_us` (probably FillSaveSlotInfo) and MemcardRestoreData. */
void memcard_l39_update_us(void) {
    s32 found[4];
    char path[0x40];
    s32 t;

    if (mp_memcard_block_us.pending != 0) {
        mp_memcard_block_us.pending = sce_mc_sync_us(1, &mp_memcard_block_us.unk_140, &mp_memcard_block_us.result) == 0;
        return;
    }
    mp_memcard_block_us.pending = 1;
    switch (mp_memcard_block_us.step) {
    case 0:
        if ((u32)mp_memcard_block_us.poll_port >= 2) mp_memcard_block_us.poll_port = 0;
        if (mp_sce_mc_get_info_us(mp_memcard_block_us.c[mp_memcard_block_us.poll_port].port, mp_memcard_block_us.c[mp_memcard_block_us.poll_port].slot, &mp_memcard_block_us.c[mp_memcard_block_us.poll_port].type, &mp_memcard_block_us.c[mp_memcard_block_us.poll_port].free, &mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_14) == 0) mp_memcard_block_us.step = 1;
        break;
    case 1:
        if (mp_memcard_block_us.result != 0) {
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_18 = -4;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_10 = mp_memcard_block_us.result;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_24 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].total = 0;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_30 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_4C = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_68 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_84 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.poll_port].unk_1C = 0;
        }
        mp_memcard_block_us.poll_port++;
        if (mp_memcard_block_us.next_port < mp_memcard_block_us.poll_port && mp_memcard_block_us.next_step >= 0) {
            mp_memcard_block_us.step = 2;
            if (mp_memcard_block_us.next_port >= 0) {
                if (mp_memcard_block_us.c[mp_memcard_block_us.next_port].unk_10 == 0 || mp_memcard_block_us.next_step == 0x18) {
                    mp_memcard_block_us.port = mp_memcard_block_us.next_port;
                    mp_memcard_block_us.step = mp_memcard_block_us.next_step;
                    mp_memcard_block_us.message = 0;
                } else {
                    mp_memcard_block_us.message = 0x271A;
                }
            } else {
                mp_memcard_block_us.message = 0x271A;
            }
            mp_memcard_block_us.next_step = -1;
            mp_memcard_block_us.next_port = -1;
        } else {
            if (mp_memcard_block_us.poll_port < 2) mp_memcard_block_us.step = 0; else mp_memcard_block_us.step = 2;
            mp_memcard_block_us.pending = 0;
        }
        break;
    case 2:
        mp_memcard_block_us.retries++;
        if (mp_memcard_block_us.next_step >= 0 || mp_memcard_block_us.retries > 10) {
            mp_memcard_block_us.retries = 0;
            mp_memcard_block_us.poll_port = 0;
            mp_memcard_block_us.step = 0;
        }
        mp_memcard_block_us.pending = 0;
        break;
    case 3:
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_14 == 0) {
            if (sce_mc_format_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot) == 0) mp_memcard_block_us.step = 4;
        } else {
            mp_memcard_block_us.pending = 0;
            mp_memcard_block_us.step = 2;
        }
        break;
    case 4:
        if (mp_memcard_block_us.result != 0) {
            mp_memcard_block_us.message = 1;
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        mp_memcard_block_us.step = 0;
        mp_memcard_block_us.port = 0;
        mp_memcard_block_us.pending = 0;
        break;
    case 5:
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_14 == 0) {
            if (sce_mc_unformat_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot) == 0) mp_memcard_block_us.step = 6;
        } else {
            mp_memcard_block_us.pending = 0;
            mp_memcard_block_us.step = 2;
        }
        break;
    case 6:
        if (mp_memcard_block_us.result != 0) {
            mp_memcard_block_us.message = 2;
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        mp_memcard_block_us.step = 0;
        mp_memcard_block_us.port = 0;
        mp_memcard_block_us.pending = 0;
        break;
    case 7:
        if (sce_mc_get_dir_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_search_path_us, 0, 0xB, mp_card_dir_entries_us) == 0) {
            mp_memcard_block_us.state = 0;
            mp_memcard_block_us.step = 8;
        }
        break;
    case 8:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (mp_memcard_block_us.result > 0) {
                s32 i, total, fa, fb, fc, fd, n, total2;
                fa = 0;
                mp_memset_us((s32)found, 0, 0x10);
                fb = 0;
                fc = 0;
                fd = 0;
                i = 0;
                total = 0;
                for (; i < mp_memcard_block_us.result; i++) {
                    struct MpCardDirEntries *de = &mp_card_dir_entries_us[i];
                    total += (u32)(de->size + 0x3FF) >> 10;
                    if (mp_strcmp_us(mp_card_dir_entries_us[i].name, mp_icon_metadata_filename_us) == 0) fa = 1;
                    if (mp_strcmp_us(mp_card_dir_entries_us[i].name, mp_icon_image_filename_us) == 0) fb = 1;
                    if (mp_strcmp_us(mp_card_dir_entries_us[i].name, mp_padding_filename_us) == 0) fc = 1;
                    if (mp_strcmp_us(mp_card_dir_entries_us[i].name, mp_settings_filename_us) == 0) fd = 1;
                    if (mp_strncmp_us(mp_card_dir_entries_us[i].name, mp_card_save_name_prefix_us, 4) == 0 && mp_strncmp_us(mp_card_dir_entries_us[i].name + 5, mp_card_save_name_suffix_us, 4) == 0) {
                        n = de->unk_24 - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                total2 = total + 1;
                total = total2 + (mp_memcard_block_us.result + 1) / 2;
                if ((total == 0x257 || total == 0x258) && mp_memcard_block_us.result == 10 && fa && fb && fc && fd
                    && found[0] && found[1] && found[2] && found[3]) {
                    mp_memcard_block_us.c[mp_memcard_block_us.port].total = 0;
                    mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -1;
                    mp_memcard_block_us.state = 1;
                    mp_memcard_block_us.pending = 0;
                    break;
                }
                mp_memcard_block_us.c[mp_memcard_block_us.port].total = total;
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
                if (mp_memcard_block_us.result == -2) {
                    mp_memcard_block_us.message = 3;
                    mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                } else if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
                } else if (mp_memcard_block_us.result != -4) {
                    mp_memcard_block_us.message = 4;
                    mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                }
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        case 1:
            mp_sprintf_us(path, mp_card_slot_path_format_us, 0);
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, path, 1) == 0) mp_memcard_block_us.state++;
            break;
        case 2:
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.file = mp_memcard_block_us.result;
                mp_memcard_block_us.state = 3;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -7) mp_memcard_block_us.message = 0x2710;
                else if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x2711;
                else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x2712;
                else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x2713;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 3;
                else mp_memcard_block_us.message = 4;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 3:
            mp_memcard_block_us.size = 8;
            if (sce_mc_read_us(mp_memcard_block_us.file, &mp_memcard_block_us.c[mp_memcard_block_us.port].size, 8) == 0) mp_memcard_block_us.state = 4;
            break;
        case 4:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 = 0;
                if (mp_memcard_block_us.c[mp_memcard_block_us.port].size != func_0039E6A8_005A43D8(mp_save_global_sections_us)) mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24++;
                if (mp_memcard_block_us.c[mp_memcard_block_us.port].size2 != func_0039E6A8_005A43D8(mp_save_level_sections_us)) mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24++;
                mp_memcard_block_us.pending = 0;
                mp_memcard_block_us.state = 5;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x2716;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x2711;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x2714;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x2715;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 3;
                    else mp_memcard_block_us.message = 4;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 5:
            if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                mp_memcard_block_us.pending = 0;
                mp_memcard_block_us.step = 0x15;
            }
            break;
        }
        break;
    case 9:
        mp_memcard_block_us.step = 10;
        mp_memcard_block_us.size_kb = 6;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = 0;
    case 10:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (mp_memcard_block_us.c[mp_memcard_block_us.port].free + mp_memcard_block_us.c[mp_memcard_block_us.port].total >= 0x258) {
                mp_memcard_block_us.state = 1;
            } else {
                mp_memcard_block_us.message = 7;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 1:
            if (mp_sce_mc_mkdir_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_directory_us) == 0) mp_memcard_block_us.state = 2;
            break;
        case 2:
            if (mp_memcard_block_us.result == 0 || mp_memcard_block_us.result == -4) {
                mp_memcard_block_us.state = 3;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 7;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 6;
                else mp_memcard_block_us.message = 0xD;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
                mp_memcard_block_us.pending = 0;
            }
            break;
        case 3: {
            struct MemcardRecord2 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
            ((void (*)(s32, s32, s32))disc_read_start_mp_us)((s32)ptr, mp_disc_directory_level_us.f660 + mp_disc_directory_level_us.f64C, mp_disc_directory_level_us.f664);
            mp_memcard_block_us.state = 4;
            mp_memcard_block_us.pending = 0;
            break;
        }
        case 4:
            if (D_L39_002257E4[0] == 0) mp_memcard_block_us.state = 5;
            mp_memcard_block_us.pending = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (mp_memcard_block_us.state) {
            case 5: mp_strcpy_us(found, mp_card_icon_info_path_us); break;
            case 9: mp_strcpy_us(found, mp_card_icon_path_us); break;
            case 22: mp_strcpy_us(found, mp_card_padding_path_us); break;
            case 13: mp_strcpy_us(found, mp_card_settings_path_us); break;
            case 17: mp_sprintf_us(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18); break;
            }
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 0x203) == 0) {
                mp_memcard_block_us.file = -1;
                mp_memcard_block_us.state++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (mp_memcard_block_us.result >= 0) {
                struct MemcardRecord2 *ptr;
                if (mp_memcard_block_us.file < 0) mp_memcard_block_us.file = mp_memcard_block_us.result;
                ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
                switch (mp_memcard_block_us.state) {
                case 6:
                    mp_memcard_block_us.size = 0x3C4;
                    mp_memcard_block_us.transfer_data = (s32)ptr + ptr->unk_00;
                    mp_memcard_block_us.size_kb++;
                    break;
                case 10:
                    mp_memcard_block_us.size = ptr->size;
                    mp_memcard_block_us.transfer_data = (s32)ptr + ptr->unk_08;
                    mp_memcard_block_us.size_kb += (mp_memcard_block_us.size + 0x3FF) >> 10;
                    break;
                case 23:
                    mp_memcard_block_us.size = (0x258 - mp_memcard_block_us.size_kb) << 10;
                    mp_memcard_block_us.transfer_data = (s32)&current_level_mp_us;
                    break;
                case 14: {
                    s32 n = func_0039E7C8_005A43D8(mp_card_io_buffer_us, 0, &D_001D7978_sda);
                    mp_memcard_block_us.transfer_data = (s32)mp_card_io_buffer_us;
                    mp_memcard_block_us.size = n;
                    mp_memcard_block_us.size_kb += (mp_memcard_block_us.size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = func_0039E6A8_005A43D8(mp_save_global_sections_us);
                    n += func_0039E6A8_005A43D8(mp_save_level_sections_us) * 0x25;
                    mp_memcard_block_us.size = n + 8;
                    mp_memcard_block_us.transfer_data = (s32)ptr + ptr->unk_10;
                    mp_memcard_block_us.size_kb += (mp_memcard_block_us.size + 0x3FF) >> 10;
                    break;
                }
                }
                if (sce_mc_write_us(mp_memcard_block_us.file, (void *)mp_memcard_block_us.transfer_data, mp_memcard_block_us.size) == 0) mp_memcard_block_us.state++;
            } else {
                mp_memcard_block_us.message = 0xA;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
                mp_memcard_block_us.pending = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) mp_memcard_block_us.state++;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0xB;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 8;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 7;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 6;
                    else mp_memcard_block_us.message = 0xD;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (mp_memcard_block_us.result == 0) {
                mp_memcard_block_us.state++;
            } else {
                mp_memcard_block_us.message = 0xC;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 21:
            if (++mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 < 4) mp_memcard_block_us.state = 0x11;
            else mp_memcard_block_us.state++;
            mp_memcard_block_us.pending = 0;
            break;
        case 25:
            mp_memcard_block_us.c[mp_memcard_block_us.port].size = func_0039E6A8_005A43D8(mp_save_global_sections_us);
            mp_memcard_block_us.c[mp_memcard_block_us.port].size2 = func_0039E6A8_005A43D8(mp_save_level_sections_us);
            mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 = 0;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            break;
        }
        break;
    case 11:
        mp_memcard_block_us.step = 12;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 = -2;
    case 12:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (sce_mc_get_dir_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_search_path_us, 0, 1, mp_card_dir_entries_us) == 0) mp_memcard_block_us.state = 1;
            break;
        case 1:
            if (mp_memcard_block_us.result == 1) {
                mp_sprintf_us(found, D_L39_00243248, mp_card_directory_us, mp_card_dir_entry_name_us);
                if (sce_mc_delete_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found) == 0) mp_memcard_block_us.state = 2;
                break;
            }
            if (mp_memcard_block_us.result == 0) {
                mp_memcard_block_us.state = 3;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x10;
                else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0xF;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0xE;
                else mp_memcard_block_us.message = 0x12;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 2:
            if (sce_mc_get_dir_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_search_path_us, 1, 1, mp_card_dir_entries_us) == 0) mp_memcard_block_us.state = 1;
            break;
        case 3:
            if (sce_mc_delete_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_directory_us) == 0) mp_memcard_block_us.state = 4;
            break;
        case 4:
            if (mp_memcard_block_us.result != 0) {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -6) mp_memcard_block_us.message = 0x11;
                else if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x10;
                else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0xF;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0xE;
                else mp_memcard_block_us.message = 0x12;
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        break;
    case 21:
        mp_memcard_block_us.step = 0x16;
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1A = -1;
        mp_memcard_block_us.block_index = 0;
        break;
    case 22:
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1A++;
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1A < 4) {
            mp_memcard_block_us.state = 0;
            mp_memcard_block_us.step = 0x17;
        } else {
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
        }
        break;
    case 13:
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 < 0) {
            mp_memcard_block_us.message = 0x13;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        mp_memcard_block_us.block_index = 0;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.step = 14;
    case 14:
    case 23:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (mp_memcard_block_us.step == 0x17) mp_sprintf_us(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1A);
            else mp_sprintf_us(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18);
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 1) == 0) mp_memcard_block_us.state++;
            break;
        case 1:
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.file = mp_memcard_block_us.result;
                mp_memcard_block_us.state = 2;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -7) mp_memcard_block_us.message = 0x14;
                else if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x15;
                else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x16;
                else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x17;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x18;
                else mp_memcard_block_us.message = 0x1C;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 2:
            mp_memcard_block_us.size = 8;
            if (sce_mc_read_us(mp_memcard_block_us.file, &mp_memcard_block_us.c[mp_memcard_block_us.port].size, 8) == 0) mp_memcard_block_us.state = 3;
            break;
        case 3:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                mp_memcard_block_us.pending = 0;
                mp_memcard_block_us.state = 4;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x1B;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x15;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x19;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x1A;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x18;
                    else mp_memcard_block_us.message = 0x1C;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 4:
            mp_memcard_block_us.size = mp_memcard_block_us.c[mp_memcard_block_us.port].size;
            if (sce_mc_read_us(mp_memcard_block_us.file, mp_card_io_buffer_us, mp_memcard_block_us.size) == 0) mp_memcard_block_us.state = 5;
            break;
        case 5:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                if (mp_memcard_block_us.step == 0x17) {
                    fill_save_slot_info_us(mp_card_io_buffer_us, mp_memcard_block_us.port, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1A);
                    mp_memcard_block_us.state = 8;
                } else {
                    mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 = ((s32 (*)())memcard_restore_data_us)(mp_card_io_buffer_us, mp_card_io_buffer_us + mp_memcard_block_us.result, 0, mp_save_global_sections_us);
                    mp_memcard_block_us.state = 6;
                }
                mp_memcard_block_us.pending = 0;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x1B;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x15;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x19;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x1A;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x18;
                    else mp_memcard_block_us.message = 0x1C;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 6:
            mp_memcard_block_us.size = mp_memcard_block_us.c[mp_memcard_block_us.port].size2;
            if (sce_mc_read_us(mp_memcard_block_us.file, mp_card_record_buffer_us, mp_memcard_block_us.size) == 0) mp_memcard_block_us.state = 7;
            break;
        case 7:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 += ((s32 (*)())memcard_restore_data_us)(mp_card_record_buffer_us, mp_card_record_buffer_us + mp_memcard_block_us.result, mp_memcard_block_us.block_index, mp_save_level_sections_us);
                mp_memcard_block_us.block_index++;
                if (mp_memcard_block_us.block_index < 0x25) mp_memcard_block_us.state = 6;
                else mp_memcard_block_us.state = 8;
                mp_memcard_block_us.pending = 0;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x1B;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x15;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x19;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x1A;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x18;
                    else mp_memcard_block_us.message = 0x1C;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 8:
            if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                if (mp_memcard_block_us.step == 0x17) {
                    mp_memcard_block_us.pending = 0;
                    mp_memcard_block_us.step = 0x16;
                } else {
                    mp_transition_words_reset();
                    if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 != 0) mp_memcard_block_us.message = 0x1C;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 != 0) {
            mp_memcard_block_us.message = 0x2717;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 < 0) {
            mp_memcard_block_us.message = 0x1D;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.step = 0x10;
    case 16:
        switch (mp_memcard_block_us.state) {
        case 0:
            mp_sprintf_us(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18);
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 2) == 0) mp_memcard_block_us.state = 1;
            break;
        case 1:
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.file = mp_memcard_block_us.result;
                mp_memcard_block_us.state = 2;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result == -7) mp_memcard_block_us.message = 0x1E;
                else if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x1F;
                else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x20;
                else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x21;
                else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x22;
                else mp_memcard_block_us.message = 0x26;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            mp_memcard_block_us.pending = 0;
            break;
        case 2:
            if (sce_mc_seek_us(mp_memcard_block_us.file, 8, 0) == 0) mp_memcard_block_us.state = 3;
            break;
        case 3:
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.state = 4;
            } else if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                mp_memcard_block_us.message = 0x26;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
                mp_memcard_block_us.pending = 0;
            }
            break;
        case 4:
            if (sce_mc_write_us(mp_memcard_block_us.file, mp_card_io_buffer_us, func_0039E6A8_005A43D8(mp_save_global_sections_us)) == 0) mp_memcard_block_us.state = 5;
            break;
        case 5:
            if (mp_memcard_block_us.result == func_0039E6A8_005A43D8(mp_save_global_sections_us)) {
                mp_memcard_block_us.state = 6;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x25;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x1F;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x23;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x24;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x22;
                    else mp_memcard_block_us.message = 0x26;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 6:
            if (sce_mc_seek_us(mp_memcard_block_us.file, mp_memcard_block_us.c[0].size + 8 + mp_memcard_block_us.block_index * mp_memcard_block_us.c[0].size2, 0) == 0) mp_memcard_block_us.state = 7;
            break;
        case 7:
            if (mp_memcard_block_us.result == mp_memcard_block_us.c[0].size + 8 + mp_memcard_block_us.block_index * mp_memcard_block_us.c[0].size2) {
                mp_memcard_block_us.state = 8;
            } else if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
                mp_memcard_block_us.pending = 0;
            }
            break;
        case 8:
            if (sce_mc_write_us(mp_memcard_block_us.file, mp_card_record_buffer_us, func_0039E6A8_005A43D8(mp_save_level_sections_us)) == 0) mp_memcard_block_us.state = 9;
            break;
        case 9:
            if (mp_memcard_block_us.result == func_0039E6A8_005A43D8(mp_save_level_sections_us)) {
                mp_memcard_block_us.state = 0xA;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0x25;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -5) mp_memcard_block_us.message = 0x1F;
                    else if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x23;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x24;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x18;
                    else mp_memcard_block_us.message = 0x1C;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 10:
            if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
            }
            break;
        }
        break;
    case 17: {
        struct MemcardRecord2 *ptr;
        ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
        ((void (*)(s32, s32, s32))disc_read_start_mp_us)((s32)ptr, mp_disc_directory_level_us.f660 + mp_disc_directory_level_us.f64C, mp_disc_directory_level_us.f664);
        mp_memcard_block_us.state = 0x12;
        mp_memcard_block_us.pending = 0;
        break;
    }
    case 18:
        if (D_L39_002257E4[0] == 0) {
            struct MemcardRecord2 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
            mp_memcard_block_us.state = 0x13;
            mp_memcard_block_us.transfer_data = (s32)ptr + ptr->unk_10;
        }
        mp_memcard_block_us.pending = 0;
        break;
    case 19:
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 != 0) {
            mp_memcard_block_us.message = 0x2718;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        if (mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18 < 0) {
            mp_memcard_block_us.message = 0x27;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        mp_memcard_block_us.block_index = 0;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.step = 0x14;
    case 20:
        switch (mp_memcard_block_us.state) {
        case 0:
            mp_sprintf_us(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.port].unk_18);
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 2) == 0) mp_memcard_block_us.state = 1;
            break;
        case 1:
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.file = mp_memcard_block_us.result;
                t = func_0039E6A8_005A43D8(mp_save_global_sections_us);
                t += func_0039E6A8_005A43D8(mp_save_level_sections_us) * 0x25;
                mp_memcard_block_us.size = t + 8;
                if (sce_mc_write_us(mp_memcard_block_us.file, (void *)mp_memcard_block_us.transfer_data, mp_memcard_block_us.size) == 0) mp_memcard_block_us.state = 2;
            } else {
                mp_memcard_block_us.message = 0x2B;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                mp_memcard_block_us.step = 0;
                mp_memcard_block_us.port = 0;
                mp_memcard_block_us.pending = 0;
            }
            break;
        case 2:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) mp_memcard_block_us.state = 3;
            } else {
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
                if (mp_memcard_block_us.result >= 0) {
                    mp_memcard_block_us.message = 0xB;
                    if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                        mp_memcard_block_us.step = 0;
                        mp_memcard_block_us.port = 0;
                        mp_memcard_block_us.pending = 0;
                    }
                } else {
                    if (mp_memcard_block_us.result == -4) mp_memcard_block_us.message = 0x28;
                    else if (mp_memcard_block_us.result == -3) mp_memcard_block_us.message = 0x29;
                    else if (mp_memcard_block_us.result == -2) mp_memcard_block_us.message = 0x2A;
                    else mp_memcard_block_us.message = 0x2D;
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
            }
            break;
        case 3:
            if (mp_memcard_block_us.result != 0) {
                mp_memcard_block_us.message = 0x2C;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        break;
    case 32:
        mp_memcard_block_us.step = 33;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.block_index = 0;
    case 33:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_settings_path_us, 1) == 0) {
                mp_memcard_block_us.state = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_us.result >= 0) {
                s32 n;

                mp_memcard_block_us.file = mp_memcard_block_us.result;
                mp_memcard_block_us.transfer_data = (s32)mp_card_io_buffer_us;
                n = func_0039E6A8_005A43D8(&D_001D7978_sda);
                mp_memcard_block_us.size = n;
                if (sce_mc_read_us(mp_memcard_block_us.file, (void *)mp_memcard_block_us.transfer_data, n) == 0) {
                    mp_memcard_block_us.state = 2;
                }
                break;
            }
            mp_memcard_block_us.message = 0x2E;
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        case 2:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                    mp_memcard_block_us.state = 3;
                }
                break;
            }
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.message = 0x2F;
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
                break;
            }
            if (mp_memcard_block_us.result == -5) {
                mp_memcard_block_us.message = 0x30;
            } else if (mp_memcard_block_us.result == -4) {
                mp_memcard_block_us.message = 0x31;
            } else if (mp_memcard_block_us.result == -3) {
                mp_memcard_block_us.message = 0x32;
            } else if (mp_memcard_block_us.result == -2) {
                mp_memcard_block_us.message = 0x33;
            } else {
                mp_memcard_block_us.message = 0x34;
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        case 3:
            if (mp_memcard_block_us.result != 0) {
                mp_memcard_block_us.message = 0x35;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.port].unk_24 = memcard_restore_data_us(mp_card_io_buffer_us, mp_card_io_buffer_us + mp_memcard_block_us.size, 0, &D_001D7978_sda);
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        break;

    case 34:
        mp_memcard_block_us.step = 35;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.block_index = 0;
    case 35:
        switch (mp_memcard_block_us.state) {
        case 0:
            if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, mp_card_settings_path_us, 2) == 0) {
                mp_memcard_block_us.state = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_us.result >= 0) {
                s32 n;

                mp_memcard_block_us.file = mp_memcard_block_us.result;
                n = func_0039E6A8_005A43D8(&D_001D7978_sda) + 8;
                mp_memcard_block_us.size = n;
                if (sce_mc_write_us(mp_memcard_block_us.file, (void *)mp_memcard_block_us.transfer_data, n) == 0) {
                    mp_memcard_block_us.state = 2;
                }
                break;
            }
            mp_memcard_block_us.message = 0x36;
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        case 2:
            if (mp_memcard_block_us.result == mp_memcard_block_us.size) {
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                    mp_memcard_block_us.state = 3;
                }
                break;
            }
            mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            if (mp_memcard_block_us.result >= 0) {
                mp_memcard_block_us.message = 0x37;
                if (sce_mc_close_us(mp_memcard_block_us.file) == 0) {
                    mp_memcard_block_us.step = 0;
                    mp_memcard_block_us.port = 0;
                    mp_memcard_block_us.pending = 0;
                }
                break;
            }
            if (mp_memcard_block_us.result == -4) {
                mp_memcard_block_us.message = 0x38;
            } else if (mp_memcard_block_us.result == -3) {
                mp_memcard_block_us.message = 0x39;
            } else if (mp_memcard_block_us.result == -2) {
                mp_memcard_block_us.message = 0x3A;
            } else {
                mp_memcard_block_us.message = 0x3B;
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        case 3:
            if (mp_memcard_block_us.result != 0) {
                mp_memcard_block_us.message = 0x3C;
                mp_memcard_block_us.selected_port = mp_memcard_block_us.port;
            }
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
            break;
        }
        break;
    case 24:
        mp_memcard_block_us.step = 0x19;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C = 1;
    case 25: {
        s32 q = mp_memcard_block_us.state / 5;
        s32 m = mp_memcard_block_us.state % 5;
        switch (q) {
        case 0: mp_sprintf_us(found, D_L39_00243250, m); break;
        case 1: mp_sprintf_us(found, D_L39_00243270, m); break;
        case 2: mp_sprintf_us(found, mp_explosion_second_colours, m); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block_us.step = 0x1C;
            mp_memcard_block_us.pending = 0;
        } else if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 1) == 0) {
            mp_memcard_block_us.step = 0x1A;
        }
        break;
    }
    case 26:
        if (mp_memcard_block_us.result >= 0) {
            mp_memcard_block_us.file = mp_memcard_block_us.result;
            if (sce_mc_read_us(mp_memcard_block_us.file, mp_card_io_buffer_us, 0x2800) == 0) mp_memcard_block_us.step = 0x1B;
        } else {
            mp_memcard_block_us.pending = 0;
            mp_memcard_block_us.step = 0x19;
            mp_memcard_block_us.state = (mp_memcard_block_us.state / 5 + 1) * 5;
        }
        break;
    case 27:
        if (mp_memcard_block_us.result >= 0x2800) {
            MemcardL39UpdateMemcardRecord *ent;
            if (sce_mc_close_us(mp_memcard_block_us.file) != 0) return;
            if (func_0039E788_005A43D8(mp_unlock_record_buffer_us) != 0) {
                ent = (MemcardL39UpdateMemcardRecord *)(mp_unlock_record_buffer_us + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        mp_card_unlock_state_us.unlock_bits |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            mp_card_unlock_state_us.unlock_bits |= 1;
                            mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++;
                        }
                        break;
                    }
                    ent = (MemcardL39UpdateMemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_us.state++;
        } else {
            mp_memcard_block_us.state = (mp_memcard_block_us.state / 5 + 1) * 5;
        }
        mp_memcard_block_us.step = 0x19;
        mp_memcard_block_us.pending = 0;
        break;
    case 28:
        mp_memcard_block_us.step = 0x1D;
        mp_memcard_block_us.state = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++;
    case 29:
        switch (mp_memcard_block_us.state / 5) {
        case 0: mp_sprintf_us(found, D_L39_002432B0_005A43D8, mp_memcard_block_us.state % 4); break;
        case 1: mp_sprintf_us(found, D_L39_002432D0, mp_memcard_block_us.state % 4); break;
        case 2: mp_sprintf_us(found, D_L39_002432F0, mp_memcard_block_us.state % 4); break;
        case 3: mp_sprintf_us(found, D_L39_00243310, mp_memcard_block_us.state % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block_us.step = 0;
            mp_memcard_block_us.port = 0;
            mp_memcard_block_us.pending = 0;
        } else if (sce_mc_open_us(mp_memcard_block_us.c[mp_memcard_block_us.port].port, mp_memcard_block_us.c[mp_memcard_block_us.port].slot, (char *)found, 1) == 0) {
            mp_memcard_block_us.step = 0x1E;
        }
        break;
    case 30:
        if (mp_memcard_block_us.result >= 0) {
            mp_memcard_block_us.file = mp_memcard_block_us.result;
            if (sce_mc_read_us(mp_memcard_block_us.file, mp_card_io_buffer_us, 0x2800) == 0) mp_memcard_block_us.step = 0x1F;
        } else {
            mp_memcard_block_us.pending = 0;
            mp_memcard_block_us.step = 0x1D;
            mp_memcard_block_us.state = (mp_memcard_block_us.state / 5 + 1) * 5;
        }
        break;
    case 31:
        if (mp_memcard_block_us.result >= 0x2800) {
            MemcardL39UpdateMemcardRecord *ent;
#ifdef VERSION_KR
            /* The Korean version gives these two bits to every save of this size. */
            mp_card_unlock_state_us.unlock_bits |= 0x41;
            mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++;
#endif
            if (sce_mc_close_us(mp_memcard_block_us.file) != 0) return;
            if (func_0039E788_005A43D8(mp_unlock_record_buffer_us) != 0) {
                ent = (MemcardL39UpdateMemcardRecord *)(mp_unlock_record_buffer_us + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        struct MemcardRecord *d = ent->d;
                        mp_card_unlock_state_us.unlock_bits |= 0x80;
                        if (d->unk_29 != 0) { mp_card_unlock_state_us.unlock_bits |= 2; mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++; }
                        if (d->unk_1D != 0) { mp_card_unlock_state_us.unlock_bits |= 4; mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++; }
                        if (d->unk_25 != 0) { mp_card_unlock_state_us.unlock_bits |= 8; mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++; }
                        if (d->unk_2D != 0) { mp_card_unlock_state_us.unlock_bits |= 0x10; mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++; }
                        if (d->unk_1C != 0) { mp_card_unlock_state_us.unlock_bits |= 0x20; mp_memcard_block_us.c[mp_memcard_block_us.port].unk_1C++; }
                        break;
                    }
                    ent = (MemcardL39UpdateMemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_us.state++;
        } else {
            mp_memcard_block_us.state = (mp_memcard_block_us.state / 5 + 1) * 5;
        }
        mp_memcard_block_us.step = 0x1D;
        mp_memcard_block_us.pending = 0;
        break;
    }
}
/* localdecomp:end func_L39_005A43D8 */
