#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/memcard_l39_update.h"
#include "structs/shared_save_records.h"
#include "structs/globals_save.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_005A61D8 */
/*
 * Needs @ps2as: retail builds `mp_current_level`'s address with lui/addiu although gcc treats the
 * sized word as small data (Ps2EeAs learns the size only at the end of the file), which keeps it
 * one insn until reload and gives the 0x258 chain $v0 in state 23. In a run of independent zero
 * stores sched1 emits the last first, so the source order is state, cur, busy (and sub before
 * index in states 32 and 34).
 */
extern struct { u8 pad[0x64C]; s32 f64C; s32 pad650[4]; s32 f660; s32 f664; } D_1F0A00;
extern s32 display_list_tail_reserve_mp();
extern void mp_transition_words_reset(void);
extern u8 mp_save_global_sections[], mp_save_level_sections[];
typedef struct {
    struct MpMemcardBlockCards c[2];
    s32 command, result, unk_148, port, level_index, busy, descriptor, state, step, queued_state, queued_port, error_code, error_port, buffer, size, unk_17C, poll_port, idle_frames, used_kb;
} MemcardState;
extern MemcardState mp_memcard_block;
extern struct MpCardUnlockState mp_card_unlock_state;
extern struct MpCardDirEntries mp_card_dir_entries[];
extern u8 mp_card_dir_entry_name[];
extern char mp_card_directory[], mp_card_search_path[], mp_card_icon_info_path[], mp_icon_metadata_filename[], mp_card_icon_path[], mp_icon_image_filename[], mp_card_padding_path[];
extern char mp_padding_filename[], mp_card_settings_path[], mp_settings_filename[], mp_card_slot_path_format[];
extern u32 mp_current_level;
extern char mp_card_save_name_prefix[], mp_card_save_name_suffix[], D_L39_00243108[], D_L39_00243110[], D_L39_00243130[], D_L39_00243150[];
extern char D_L39_00243170[], D_L39_00243190[], D_L39_002431B0[], D_L39_002431D0[];
__asm__(".extern D_001D79B8_sda, 4");
extern s32 D_001D79B8_sda;
extern s16 mp_disc_read_state[];
extern u8 mp_card_io_buffer[], mp_unlock_record_buffer[], mp_card_record_buffer[];
extern s32 sce_mc_sync(s32, s32 *, s32 *);
extern s32 mp_sce_mc_get_info(s32, s32, s32 *, s32 *, s32 *);
extern s32 sce_mc_format(s32, s32);
extern s32 sce_mc_unformat(s32, s32);
extern s32 sce_mc_get_dir(s32, s32, char *, s32, s32, void *);
extern s32 mp_memset(s32, s32, s32);
extern s32 mp_strcmp(u8 *, char *);
extern s32 mp_strncmp(u8 *, char *, s32);
extern void mp_strcpy();
extern s32 mp_sprintf();
extern s32 sce_mc_open(s32, s32, char *, s32);
extern s32 sce_mc_read(s32, void *, s32);
extern s32 sce_mc_write(s32, void *, s32);
extern s32 sce_mc_close(s32);
extern s32 mp_sce_mc_mkdir(s32, s32, char *);
extern s32 sce_mc_delete(s32, s32, char *);
extern s32 sce_mc_seek(s32, s32, s32);
extern s32 disc_read_start_mp(s32, s32, s32);
extern s32 save_section_pack();
extern s32 save_checksum_ok();
extern void fill_save_slot_info();
extern s32 memcard_restore_data();

/* Runs the current step of the memory card: checks, formats, loads, saves and shows what
   happened. */
void memcard_l39_update(void) {
    s32 found[4];
    char path[0x40];
    s32 t;

    if (mp_memcard_block.busy != 0) {
        mp_memcard_block.busy = sce_mc_sync(1, &mp_memcard_block.command, &mp_memcard_block.result) == 0;
        return;
    }
    mp_memcard_block.busy = 1;
    switch (mp_memcard_block.state) {
    case 0:
        if ((u32)mp_memcard_block.poll_port >= 2) mp_memcard_block.poll_port = 0;
        if (mp_sce_mc_get_info(mp_memcard_block.c[mp_memcard_block.poll_port].port, mp_memcard_block.c[mp_memcard_block.poll_port].slot, &mp_memcard_block.c[mp_memcard_block.poll_port].type, &mp_memcard_block.c[mp_memcard_block.poll_port].free_clusters_out, &mp_memcard_block.c[mp_memcard_block.poll_port].format) == 0) mp_memcard_block.state = 1;
        break;
    case 1:
        if (mp_memcard_block.result != 0) {
            mp_memcard_block.c[mp_memcard_block.poll_port].save_index = -4;
            mp_memcard_block.c[mp_memcard_block.poll_port].result = mp_memcard_block.result;
            mp_memcard_block.c[mp_memcard_block.poll_port].record_errors = -1;
            mp_memcard_block.c[mp_memcard_block.poll_port].used_kb = 0;
            mp_memcard_block.c[mp_memcard_block.poll_port].unk_30 = -1;
            mp_memcard_block.c[mp_memcard_block.poll_port].unk_4C = -1;
            mp_memcard_block.c[mp_memcard_block.poll_port].unk_68 = -1;
            mp_memcard_block.c[mp_memcard_block.poll_port].unk_84 = -1;
            mp_memcard_block.c[mp_memcard_block.poll_port].bonus_count = 0;
        }
        mp_memcard_block.poll_port++;
        if (mp_memcard_block.queued_port < mp_memcard_block.poll_port && mp_memcard_block.queued_state >= 0) {
            mp_memcard_block.state = 2;
            if (mp_memcard_block.queued_port >= 0) {
                if (mp_memcard_block.c[mp_memcard_block.queued_port].result == 0 || mp_memcard_block.queued_state == 0x18) {
                    mp_memcard_block.port = mp_memcard_block.queued_port;
                    mp_memcard_block.state = mp_memcard_block.queued_state;
                    mp_memcard_block.error_code = 0;
                } else {
                    mp_memcard_block.error_code = 0x271A;
                }
            } else {
                mp_memcard_block.error_code = 0x271A;
            }
            mp_memcard_block.queued_state = -1;
            mp_memcard_block.queued_port = -1;
        } else {
            if (mp_memcard_block.poll_port < 2) mp_memcard_block.state = 0; else mp_memcard_block.state = 2;
            mp_memcard_block.busy = 0;
        }
        break;
    case 2:
        mp_memcard_block.idle_frames++;
        if (mp_memcard_block.queued_state >= 0 || mp_memcard_block.idle_frames > 10) {
            mp_memcard_block.idle_frames = 0;
            mp_memcard_block.poll_port = 0;
            mp_memcard_block.state = 0;
        }
        mp_memcard_block.busy = 0;
        break;
    case 3:
        if (mp_memcard_block.c[mp_memcard_block.port].format == 0) {
            if (sce_mc_format(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot) == 0) mp_memcard_block.state = 4;
        } else {
            mp_memcard_block.busy = 0;
            mp_memcard_block.state = 2;
        }
        break;
    case 4:
        if (mp_memcard_block.result != 0) {
            mp_memcard_block.error_code = 1;
            mp_memcard_block.error_port = mp_memcard_block.port;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        mp_memcard_block.state = 0;
        mp_memcard_block.port = 0;
        mp_memcard_block.busy = 0;
        break;
    case 5:
        if (mp_memcard_block.c[mp_memcard_block.port].format == 0) {
            if (sce_mc_unformat(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot) == 0) mp_memcard_block.state = 6;
        } else {
            mp_memcard_block.busy = 0;
            mp_memcard_block.state = 2;
        }
        break;
    case 6:
        if (mp_memcard_block.result != 0) {
            mp_memcard_block.error_code = 2;
            mp_memcard_block.error_port = mp_memcard_block.port;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        mp_memcard_block.state = 0;
        mp_memcard_block.port = 0;
        mp_memcard_block.busy = 0;
        break;
    case 7:
        if (sce_mc_get_dir(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_search_path, 0, 0xB, mp_card_dir_entries) == 0) {
            mp_memcard_block.step = 0;
            mp_memcard_block.state = 8;
        }
        break;
    case 8:
        switch (mp_memcard_block.step) {
        case 0:
            if (mp_memcard_block.result > 0) {
                s32 i, total, has_file1, has_file2, has_file3, has_file4, n, total2;
                has_file1 = 0;
                mp_memset((s32)found, 0, 0x10);
                has_file2 = 0;
                has_file3 = 0;
                has_file4 = 0;
                i = 0;
                total = 0;
                for (; i < mp_memcard_block.result; i++) {
                    struct MpCardDirEntries *entry = &mp_card_dir_entries[i];
                    total += (u32)(entry->size + 0x3FF) >> 10;
                    if (mp_strcmp(mp_card_dir_entries[i].name, mp_icon_metadata_filename) == 0) has_file1 = 1;
                    if (mp_strcmp(mp_card_dir_entries[i].name, mp_icon_image_filename) == 0) has_file2 = 1;
                    if (mp_strcmp(mp_card_dir_entries[i].name, mp_padding_filename) == 0) has_file3 = 1;
                    if (mp_strcmp(mp_card_dir_entries[i].name, mp_settings_filename) == 0) has_file4 = 1;
                    if (mp_strncmp(mp_card_dir_entries[i].name, mp_card_save_name_prefix, 4) == 0 && mp_strncmp(mp_card_dir_entries[i].name + 5, mp_card_save_name_suffix, 4) == 0) {
                        n = entry->unk_24 - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                total2 = total + 1;
                total = total2 + (mp_memcard_block.result + 1) / 2;
                if ((total == 0x257 || total == 0x258) && mp_memcard_block.result == 10 && has_file1 && has_file2 && has_file3 && has_file4
                    && found[0] && found[1] && found[2] && found[3]) {
                    mp_memcard_block.c[mp_memcard_block.port].used_kb = 0;
                    mp_memcard_block.c[mp_memcard_block.port].save_index = -1;
                    mp_memcard_block.step = 1;
                    mp_memcard_block.busy = 0;
                    break;
                }
                mp_memcard_block.c[mp_memcard_block.port].used_kb = total;
                mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
            } else {
                mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
                if (mp_memcard_block.result == -2) {
                    mp_memcard_block.error_code = 3;
                    mp_memcard_block.error_port = mp_memcard_block.port;
                } else if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
                } else if (mp_memcard_block.result != -4) {
                    mp_memcard_block.error_code = 4;
                    mp_memcard_block.error_port = mp_memcard_block.port;
                }
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        case 1:
            mp_sprintf(path, mp_card_slot_path_format, 0);
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, path, 1) == 0) mp_memcard_block.step++;
            break;
        case 2:
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.descriptor = mp_memcard_block.result;
                mp_memcard_block.step = 3;
            } else {
                mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -7) mp_memcard_block.error_code = 0x2710;
                else if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x2711;
                else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x2712;
                else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x2713;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 3;
                else mp_memcard_block.error_code = 4;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 3:
            mp_memcard_block.size = 8;
            if (sce_mc_read(mp_memcard_block.descriptor, &mp_memcard_block.c[mp_memcard_block.port].main_size, 8) == 0) mp_memcard_block.step = 4;
            break;
        case 4:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                mp_memcard_block.c[mp_memcard_block.port].record_errors = 0;
                if (mp_memcard_block.c[mp_memcard_block.port].main_size != savegame_block_size(mp_save_global_sections)) mp_memcard_block.c[mp_memcard_block.port].record_errors++;
                if (mp_memcard_block.c[mp_memcard_block.port].level_size != savegame_block_size(mp_save_level_sections)) mp_memcard_block.c[mp_memcard_block.port].record_errors++;
                mp_memcard_block.busy = 0;
                mp_memcard_block.step = 5;
            } else {
                mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x2716;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x2711;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x2714;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x2715;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 3;
                    else mp_memcard_block.error_code = 4;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 5:
            if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                mp_memcard_block.busy = 0;
                mp_memcard_block.state = 0x15;
            }
            break;
        }
        break;
    case 9:
        mp_memcard_block.state = 10;
        mp_memcard_block.used_kb = 6;
        mp_memcard_block.step = 0;
        mp_memcard_block.c[mp_memcard_block.port].save_index = 0;
    case 10:
        switch (mp_memcard_block.step) {
        case 0:
            if (mp_memcard_block.c[mp_memcard_block.port].free_clusters_out + mp_memcard_block.c[mp_memcard_block.port].used_kb >= 0x258) {
                mp_memcard_block.step = 1;
            } else {
                mp_memcard_block.error_code = 7;
                mp_memcard_block.error_port = mp_memcard_block.port;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 1:
            if (mp_sce_mc_mkdir(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_directory) == 0) mp_memcard_block.step = 2;
            break;
        case 2:
            if (mp_memcard_block.result == 0 || mp_memcard_block.result == -4) {
                mp_memcard_block.step = 3;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 7;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 6;
                else mp_memcard_block.error_code = 0xD;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
                mp_memcard_block.busy = 0;
            }
            break;
        case 3: {
            struct MemcardRecord2 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(D_1F0A00.f664 << 11, &ptr);
            ((void (*)(s32, s32, s32))disc_read_start_mp)((s32)ptr, D_1F0A00.f660 + D_1F0A00.f64C, D_1F0A00.f664);
            mp_memcard_block.step = 4;
            mp_memcard_block.busy = 0;
            break;
        }
        case 4:
            if (mp_disc_read_state[0] == 0) mp_memcard_block.step = 5;
            mp_memcard_block.busy = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (mp_memcard_block.step) {
            case 5: mp_strcpy(found, mp_card_icon_info_path); break;
            case 9: mp_strcpy(found, mp_card_icon_path); break;
            case 22: mp_strcpy(found, mp_card_padding_path); break;
            case 13: mp_strcpy(found, mp_card_settings_path); break;
            case 17: mp_sprintf(found, mp_card_slot_path_format, mp_memcard_block.c[mp_memcard_block.port].save_index); break;
            }
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 0x203) == 0) {
                mp_memcard_block.descriptor = -1;
                mp_memcard_block.step++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (mp_memcard_block.result >= 0) {
                struct MemcardRecord2 *ptr;
                if (mp_memcard_block.descriptor < 0) mp_memcard_block.descriptor = mp_memcard_block.result;
                ((s32 (*)())display_list_tail_reserve_mp)(D_1F0A00.f664 << 11, &ptr);
                switch (mp_memcard_block.step) {
                case 6:
                    mp_memcard_block.size = 0x3C4;
                    mp_memcard_block.buffer = (s32)ptr + ptr->unk_00;
                    mp_memcard_block.used_kb++;
                    break;
                case 10:
                    mp_memcard_block.size = ptr->size;
                    mp_memcard_block.buffer = (s32)ptr + ptr->unk_08;
                    mp_memcard_block.used_kb += (mp_memcard_block.size + 0x3FF) >> 10;
                    break;
                case 23:
                    mp_memcard_block.size = (0x258 - mp_memcard_block.used_kb) << 10;
                    mp_memcard_block.buffer = (s32)&mp_current_level;
                    break;
                case 14: {
                    s32 n = save_section_pack(mp_card_io_buffer, 0, &D_001D79B8_sda);
                    mp_memcard_block.buffer = (s32)mp_card_io_buffer;
                    mp_memcard_block.size = n;
                    mp_memcard_block.used_kb += (mp_memcard_block.size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = savegame_block_size(mp_save_global_sections);
                    n += savegame_block_size(mp_save_level_sections) * 0x25;
                    mp_memcard_block.size = n + 8;
                    mp_memcard_block.buffer = (s32)ptr + ptr->unk_10;
                    mp_memcard_block.used_kb += (mp_memcard_block.size + 0x3FF) >> 10;
                    break;
                }
                }
                if (sce_mc_write(mp_memcard_block.descriptor, (void *)mp_memcard_block.buffer, mp_memcard_block.size) == 0) mp_memcard_block.step++;
            } else {
                mp_memcard_block.error_code = 0xA;
                mp_memcard_block.error_port = mp_memcard_block.port;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
                mp_memcard_block.busy = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) mp_memcard_block.step++;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0xB;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 8;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 7;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 6;
                    else mp_memcard_block.error_code = 0xD;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (mp_memcard_block.result == 0) {
                mp_memcard_block.step++;
            } else {
                mp_memcard_block.error_code = 0xC;
                mp_memcard_block.error_port = mp_memcard_block.port;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 21:
            if (++mp_memcard_block.c[mp_memcard_block.port].save_index < 4) mp_memcard_block.step = 0x11;
            else mp_memcard_block.step++;
            mp_memcard_block.busy = 0;
            break;
        case 25:
            mp_memcard_block.c[mp_memcard_block.port].main_size = savegame_block_size(mp_save_global_sections);
            mp_memcard_block.c[mp_memcard_block.port].level_size = savegame_block_size(mp_save_level_sections);
            mp_memcard_block.c[mp_memcard_block.port].save_index = -1;
            mp_memcard_block.c[mp_memcard_block.port].record_errors = 0;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            break;
        }
        break;
    case 11:
        mp_memcard_block.state = 12;
        mp_memcard_block.step = 0;
        mp_memcard_block.c[mp_memcard_block.port].save_index = -2;
    case 12:
        switch (mp_memcard_block.step) {
        case 0:
            if (sce_mc_get_dir(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_search_path, 0, 1, mp_card_dir_entries) == 0) mp_memcard_block.step = 1;
            break;
        case 1:
            if (mp_memcard_block.result == 1) {
                mp_sprintf(found, D_L39_00243108, mp_card_directory, mp_card_dir_entry_name);
                if (sce_mc_delete(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found) == 0) mp_memcard_block.step = 2;
                break;
            }
            if (mp_memcard_block.result == 0) {
                mp_memcard_block.step = 3;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x10;
                else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0xF;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0xE;
                else mp_memcard_block.error_code = 0x12;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 2:
            if (sce_mc_get_dir(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_search_path, 1, 1, mp_card_dir_entries) == 0) mp_memcard_block.step = 1;
            break;
        case 3:
            if (sce_mc_delete(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_directory) == 0) mp_memcard_block.step = 4;
            break;
        case 4:
            if (mp_memcard_block.result != 0) {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -6) mp_memcard_block.error_code = 0x11;
                else if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x10;
                else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0xF;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0xE;
                else mp_memcard_block.error_code = 0x12;
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        break;
    case 21:
        mp_memcard_block.state = 0x16;
        mp_memcard_block.c[mp_memcard_block.port].scan_slot = -1;
        mp_memcard_block.level_index = 0;
        break;
    case 22:
        mp_memcard_block.c[mp_memcard_block.port].scan_slot++;
        if (mp_memcard_block.c[mp_memcard_block.port].scan_slot < 4) {
            mp_memcard_block.step = 0;
            mp_memcard_block.state = 0x17;
        } else {
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
        }
        break;
    case 13:
        if (mp_memcard_block.c[mp_memcard_block.port].save_index < 0) {
            mp_memcard_block.error_code = 0x13;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        mp_memcard_block.level_index = 0;
        mp_memcard_block.step = 0;
        mp_memcard_block.state = 14;
    case 14:
    case 23:
        switch (mp_memcard_block.step) {
        case 0:
            if (mp_memcard_block.state == 0x17) mp_sprintf(found, mp_card_slot_path_format, mp_memcard_block.c[mp_memcard_block.port].scan_slot);
            else mp_sprintf(found, mp_card_slot_path_format, mp_memcard_block.c[mp_memcard_block.port].save_index);
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 1) == 0) mp_memcard_block.step++;
            break;
        case 1:
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.descriptor = mp_memcard_block.result;
                mp_memcard_block.step = 2;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -7) mp_memcard_block.error_code = 0x14;
                else if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x15;
                else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x16;
                else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x17;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x18;
                else mp_memcard_block.error_code = 0x1C;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 2:
            mp_memcard_block.size = 8;
            if (sce_mc_read(mp_memcard_block.descriptor, &mp_memcard_block.c[mp_memcard_block.port].main_size, 8) == 0) mp_memcard_block.step = 3;
            break;
        case 3:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                mp_memcard_block.busy = 0;
                mp_memcard_block.step = 4;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x1B;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x15;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x19;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x1A;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x18;
                    else mp_memcard_block.error_code = 0x1C;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 4:
            mp_memcard_block.size = mp_memcard_block.c[mp_memcard_block.port].main_size;
            if (sce_mc_read(mp_memcard_block.descriptor, mp_card_io_buffer, mp_memcard_block.size) == 0) mp_memcard_block.step = 5;
            break;
        case 5:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                if (mp_memcard_block.state == 0x17) {
                    fill_save_slot_info(mp_card_io_buffer, mp_memcard_block.port, mp_memcard_block.c[mp_memcard_block.port].scan_slot);
                    mp_memcard_block.step = 8;
                } else {
                    mp_memcard_block.c[mp_memcard_block.port].record_errors = ((s32 (*)())memcard_restore_data)(mp_card_io_buffer, mp_card_io_buffer + mp_memcard_block.result, 0, mp_save_global_sections);
                    mp_memcard_block.step = 6;
                }
                mp_memcard_block.busy = 0;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x1B;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x15;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x19;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x1A;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x18;
                    else mp_memcard_block.error_code = 0x1C;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 6:
            mp_memcard_block.size = mp_memcard_block.c[mp_memcard_block.port].level_size;
            if (sce_mc_read(mp_memcard_block.descriptor, mp_card_record_buffer, mp_memcard_block.size) == 0) mp_memcard_block.step = 7;
            break;
        case 7:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                mp_memcard_block.c[mp_memcard_block.port].record_errors += ((s32 (*)())memcard_restore_data)(mp_card_record_buffer, mp_card_record_buffer + mp_memcard_block.result, mp_memcard_block.level_index, mp_save_level_sections);
                mp_memcard_block.level_index++;
                if (mp_memcard_block.level_index < 0x25) mp_memcard_block.step = 6;
                else mp_memcard_block.step = 8;
                mp_memcard_block.busy = 0;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x1B;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x15;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x19;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x1A;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x18;
                    else mp_memcard_block.error_code = 0x1C;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 8:
            if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                if (mp_memcard_block.state == 0x17) {
                    mp_memcard_block.busy = 0;
                    mp_memcard_block.state = 0x16;
                } else {
                    mp_transition_words_reset();
                    if (mp_memcard_block.c[mp_memcard_block.port].record_errors != 0) mp_memcard_block.error_code = 0x1C;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (mp_memcard_block.c[mp_memcard_block.port].record_errors != 0) {
            mp_memcard_block.error_code = 0x2717;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        if (mp_memcard_block.c[mp_memcard_block.port].save_index < 0) {
            mp_memcard_block.error_code = 0x1D;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        mp_memcard_block.step = 0;
        mp_memcard_block.state = 0x10;
    case 16:
        switch (mp_memcard_block.step) {
        case 0:
            mp_sprintf(found, mp_card_slot_path_format, mp_memcard_block.c[mp_memcard_block.port].save_index);
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 2) == 0) mp_memcard_block.step = 1;
            break;
        case 1:
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.descriptor = mp_memcard_block.result;
                mp_memcard_block.step = 2;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result == -7) mp_memcard_block.error_code = 0x1E;
                else if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x1F;
                else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x20;
                else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x21;
                else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x22;
                else mp_memcard_block.error_code = 0x26;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            mp_memcard_block.busy = 0;
            break;
        case 2:
            if (sce_mc_seek(mp_memcard_block.descriptor, 8, 0) == 0) mp_memcard_block.step = 3;
            break;
        case 3:
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.step = 4;
            } else if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                mp_memcard_block.error_code = 0x26;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
                mp_memcard_block.busy = 0;
            }
            break;
        case 4:
            if (sce_mc_write(mp_memcard_block.descriptor, mp_card_io_buffer, savegame_block_size(mp_save_global_sections)) == 0) mp_memcard_block.step = 5;
            break;
        case 5:
            if (mp_memcard_block.result == savegame_block_size(mp_save_global_sections)) {
                mp_memcard_block.step = 6;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x25;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x1F;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x23;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x24;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x22;
                    else mp_memcard_block.error_code = 0x26;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 6:
            if (sce_mc_seek(mp_memcard_block.descriptor, mp_memcard_block.c[0].main_size + 8 + mp_memcard_block.level_index * mp_memcard_block.c[0].level_size, 0) == 0) mp_memcard_block.step = 7;
            break;
        case 7:
            if (mp_memcard_block.result == mp_memcard_block.c[0].main_size + 8 + mp_memcard_block.level_index * mp_memcard_block.c[0].level_size) {
                mp_memcard_block.step = 8;
            } else if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
                mp_memcard_block.busy = 0;
            }
            break;
        case 8:
            if (sce_mc_write(mp_memcard_block.descriptor, mp_card_record_buffer, savegame_block_size(mp_save_level_sections)) == 0) mp_memcard_block.step = 9;
            break;
        case 9:
            if (mp_memcard_block.result == savegame_block_size(mp_save_level_sections)) {
                mp_memcard_block.step = 0xA;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0x25;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -5) mp_memcard_block.error_code = 0x1F;
                    else if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x23;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x24;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x18;
                    else mp_memcard_block.error_code = 0x1C;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 10:
            if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
            }
            break;
        }
        break;
    case 17: {
        struct MemcardRecord2 *ptr;
        ((s32 (*)())display_list_tail_reserve_mp)(D_1F0A00.f664 << 11, &ptr);
        ((void (*)(s32, s32, s32))disc_read_start_mp)((s32)ptr, D_1F0A00.f660 + D_1F0A00.f64C, D_1F0A00.f664);
        mp_memcard_block.step = 0x12;
        mp_memcard_block.busy = 0;
        break;
    }
    case 18:
        if (mp_disc_read_state[0] == 0) {
            struct MemcardRecord2 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(D_1F0A00.f664 << 11, &ptr);
            mp_memcard_block.step = 0x13;
            mp_memcard_block.buffer = (s32)ptr + ptr->unk_10;
        }
        mp_memcard_block.busy = 0;
        break;
    case 19:
        if (mp_memcard_block.c[mp_memcard_block.port].record_errors != 0) {
            mp_memcard_block.error_code = 0x2718;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        if (mp_memcard_block.c[mp_memcard_block.port].save_index < 0) {
            mp_memcard_block.error_code = 0x27;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        mp_memcard_block.level_index = 0;
        mp_memcard_block.step = 0;
        mp_memcard_block.state = 0x14;
    case 20:
        switch (mp_memcard_block.step) {
        case 0:
            mp_sprintf(found, mp_card_slot_path_format, mp_memcard_block.c[mp_memcard_block.port].save_index);
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 2) == 0) mp_memcard_block.step = 1;
            break;
        case 1:
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.descriptor = mp_memcard_block.result;
                t = savegame_block_size(mp_save_global_sections);
                t += savegame_block_size(mp_save_level_sections) * 0x25;
                mp_memcard_block.size = t + 8;
                if (sce_mc_write(mp_memcard_block.descriptor, (void *)mp_memcard_block.buffer, mp_memcard_block.size) == 0) mp_memcard_block.step = 2;
            } else {
                mp_memcard_block.error_code = 0x2B;
                mp_memcard_block.error_port = mp_memcard_block.port;
                mp_memcard_block.state = 0;
                mp_memcard_block.port = 0;
                mp_memcard_block.busy = 0;
            }
            break;
        case 2:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) mp_memcard_block.step = 3;
            } else {
                mp_memcard_block.error_port = mp_memcard_block.port;
                if (mp_memcard_block.result >= 0) {
                    mp_memcard_block.error_code = 0xB;
                    if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                        mp_memcard_block.state = 0;
                        mp_memcard_block.port = 0;
                        mp_memcard_block.busy = 0;
                    }
                } else {
                    if (mp_memcard_block.result == -4) mp_memcard_block.error_code = 0x28;
                    else if (mp_memcard_block.result == -3) mp_memcard_block.error_code = 0x29;
                    else if (mp_memcard_block.result == -2) mp_memcard_block.error_code = 0x2A;
                    else mp_memcard_block.error_code = 0x2D;
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
            }
            break;
        case 3:
            if (mp_memcard_block.result != 0) {
                mp_memcard_block.error_code = 0x2C;
                mp_memcard_block.error_port = mp_memcard_block.port;
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        break;
    case 32:
        mp_memcard_block.state = 33;
        mp_memcard_block.step = 0;
        mp_memcard_block.level_index = 0;
    case 33:
        switch (mp_memcard_block.step) {
        case 0:
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_settings_path, 1) == 0) {
                mp_memcard_block.step = 1;
            }
            break;
        case 1:
            if (mp_memcard_block.result >= 0) {
                s32 n;

                mp_memcard_block.descriptor = mp_memcard_block.result;
                mp_memcard_block.buffer = (s32)mp_card_io_buffer;
                n = savegame_block_size(&D_001D79B8_sda);
                mp_memcard_block.size = n;
                if (sce_mc_read(mp_memcard_block.descriptor, (void *)mp_memcard_block.buffer, n) == 0) {
                    mp_memcard_block.step = 2;
                }
                break;
            }
            mp_memcard_block.error_code = 0x2E;
            mp_memcard_block.error_port = mp_memcard_block.port;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        case 2:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                    mp_memcard_block.step = 3;
                }
                break;
            }
            mp_memcard_block.error_port = mp_memcard_block.port;
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.error_code = 0x2F;
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
                break;
            }
            if (mp_memcard_block.result == -5) {
                mp_memcard_block.error_code = 0x30;
            } else if (mp_memcard_block.result == -4) {
                mp_memcard_block.error_code = 0x31;
            } else if (mp_memcard_block.result == -3) {
                mp_memcard_block.error_code = 0x32;
            } else if (mp_memcard_block.result == -2) {
                mp_memcard_block.error_code = 0x33;
            } else {
                mp_memcard_block.error_code = 0x34;
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        case 3:
            if (mp_memcard_block.result != 0) {
                mp_memcard_block.error_code = 0x35;
                mp_memcard_block.error_port = mp_memcard_block.port;
            } else {
                mp_memcard_block.c[mp_memcard_block.port].record_errors = memcard_restore_data(mp_card_io_buffer, mp_card_io_buffer + mp_memcard_block.size, 0, &D_001D79B8_sda);
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        break;

    case 34:
        mp_memcard_block.state = 35;
        mp_memcard_block.step = 0;
        mp_memcard_block.level_index = 0;
    case 35:
        switch (mp_memcard_block.step) {
        case 0:
            if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, mp_card_settings_path, 2) == 0) {
                mp_memcard_block.step = 1;
            }
            break;
        case 1:
            if (mp_memcard_block.result >= 0) {
                s32 n;

                mp_memcard_block.descriptor = mp_memcard_block.result;
                n = savegame_block_size(&D_001D79B8_sda) + 8;
                mp_memcard_block.size = n;
                if (sce_mc_write(mp_memcard_block.descriptor, (void *)mp_memcard_block.buffer, n) == 0) {
                    mp_memcard_block.step = 2;
                }
                break;
            }
            mp_memcard_block.error_code = 0x36;
            mp_memcard_block.error_port = mp_memcard_block.port;
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        case 2:
            if (mp_memcard_block.result == mp_memcard_block.size) {
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                    mp_memcard_block.step = 3;
                }
                break;
            }
            mp_memcard_block.error_port = mp_memcard_block.port;
            if (mp_memcard_block.result >= 0) {
                mp_memcard_block.error_code = 0x37;
                if (sce_mc_close(mp_memcard_block.descriptor) == 0) {
                    mp_memcard_block.state = 0;
                    mp_memcard_block.port = 0;
                    mp_memcard_block.busy = 0;
                }
                break;
            }
            if (mp_memcard_block.result == -4) {
                mp_memcard_block.error_code = 0x38;
            } else if (mp_memcard_block.result == -3) {
                mp_memcard_block.error_code = 0x39;
            } else if (mp_memcard_block.result == -2) {
                mp_memcard_block.error_code = 0x3A;
            } else {
                mp_memcard_block.error_code = 0x3B;
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        case 3:
            if (mp_memcard_block.result != 0) {
                mp_memcard_block.error_code = 0x3C;
                mp_memcard_block.error_port = mp_memcard_block.port;
            }
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
            break;
        }
        break;
    case 24:
        mp_memcard_block.state = 0x19;
        mp_memcard_block.step = 0;
        mp_memcard_block.c[mp_memcard_block.port].bonus_count = 1;
    case 25: {
        s32 group = mp_memcard_block.step / 5;
        s32 file_number = mp_memcard_block.step % 5;
        switch (group) {
        case 0: mp_sprintf(found, D_L39_00243110, file_number); break;
        case 1: mp_sprintf(found, D_L39_00243130, file_number); break;
        case 2: mp_sprintf(found, D_L39_00243150, file_number); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block.state = 0x1C;
            mp_memcard_block.busy = 0;
        } else if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 1) == 0) {
            mp_memcard_block.state = 0x1A;
        }
        break;
    }
    case 26:
        if (mp_memcard_block.result >= 0) {
            mp_memcard_block.descriptor = mp_memcard_block.result;
            if (sce_mc_read(mp_memcard_block.descriptor, mp_card_io_buffer, 0x2800) == 0) mp_memcard_block.state = 0x1B;
        } else {
            mp_memcard_block.busy = 0;
            mp_memcard_block.state = 0x19;
            mp_memcard_block.step = (mp_memcard_block.step / 5 + 1) * 5;
        }
        break;
    case 27:
        if (mp_memcard_block.result >= 0x2800) {
            MemcardL39UpdateMemcardRecord *ent;
            if (sce_mc_close(mp_memcard_block.descriptor) != 0) return;
            if (save_checksum_ok(mp_unlock_record_buffer) != 0) {
                ent = (MemcardL39UpdateMemcardRecord *)(mp_unlock_record_buffer + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        mp_card_unlock_state.unlock_bits |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            mp_card_unlock_state.unlock_bits |= 1;
                            mp_memcard_block.c[mp_memcard_block.port].bonus_count++;
                        }
                        break;
                    }
                    ent = (MemcardL39UpdateMemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block.step++;
        } else {
            mp_memcard_block.step = (mp_memcard_block.step / 5 + 1) * 5;
        }
        mp_memcard_block.state = 0x19;
        mp_memcard_block.busy = 0;
        break;
    case 28:
        mp_memcard_block.state = 0x1D;
        mp_memcard_block.step = 0;
        mp_memcard_block.c[mp_memcard_block.port].bonus_count++;
    case 29:
        switch (mp_memcard_block.step / 5) {
        case 0: mp_sprintf(found, D_L39_00243170, mp_memcard_block.step % 4); break;
        case 1: mp_sprintf(found, D_L39_00243190, mp_memcard_block.step % 4); break;
        case 2: mp_sprintf(found, D_L39_002431B0, mp_memcard_block.step % 4); break;
        case 3: mp_sprintf(found, D_L39_002431D0, mp_memcard_block.step % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block.state = 0;
            mp_memcard_block.port = 0;
            mp_memcard_block.busy = 0;
        } else if (sce_mc_open(mp_memcard_block.c[mp_memcard_block.port].port, mp_memcard_block.c[mp_memcard_block.port].slot, (char *)found, 1) == 0) {
            mp_memcard_block.state = 0x1E;
        }
        break;
    case 30:
        if (mp_memcard_block.result >= 0) {
            mp_memcard_block.descriptor = mp_memcard_block.result;
            if (sce_mc_read(mp_memcard_block.descriptor, mp_card_io_buffer, 0x2800) == 0) mp_memcard_block.state = 0x1F;
        } else {
            mp_memcard_block.busy = 0;
            mp_memcard_block.state = 0x1D;
            mp_memcard_block.step = (mp_memcard_block.step / 5 + 1) * 5;
        }
        break;
    case 31:
        if (mp_memcard_block.result >= 0x2800) {
            MemcardL39UpdateMemcardRecord *ent;
            if (sce_mc_close(mp_memcard_block.descriptor) != 0) return;
            if (save_checksum_ok(mp_unlock_record_buffer) != 0) {
                ent = (MemcardL39UpdateMemcardRecord *)(mp_unlock_record_buffer + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        struct MemcardRecord *d = ent->d;
                        mp_card_unlock_state.unlock_bits |= 0x80;
                        if (d->unk_29 != 0) { mp_card_unlock_state.unlock_bits |= 2; mp_memcard_block.c[mp_memcard_block.port].bonus_count++; }
                        if (d->unk_1D != 0) { mp_card_unlock_state.unlock_bits |= 4; mp_memcard_block.c[mp_memcard_block.port].bonus_count++; }
                        if (d->unk_25 != 0) { mp_card_unlock_state.unlock_bits |= 8; mp_memcard_block.c[mp_memcard_block.port].bonus_count++; }
                        if (d->unk_2D != 0) { mp_card_unlock_state.unlock_bits |= 0x10; mp_memcard_block.c[mp_memcard_block.port].bonus_count++; }
                        if (d->unk_1C != 0) { mp_card_unlock_state.unlock_bits |= 0x20; mp_memcard_block.c[mp_memcard_block.port].bonus_count++; }
                        break;
                    }
                    ent = (MemcardL39UpdateMemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block.step++;
        } else {
            mp_memcard_block.step = (mp_memcard_block.step / 5 + 1) * 5;
        }
        mp_memcard_block.state = 0x1D;
        mp_memcard_block.busy = 0;
        break;
    }
}
/* localdecomp:end func_L39_005A61D8 */

/* localdecomp:start func_L39_005A8658 */
void sce_mc_init();

/* Initializes the memory card library. */
void memcard_init(void) {
    sce_mc_init();
}
/* localdecomp:end func_L39_005A8658 */
