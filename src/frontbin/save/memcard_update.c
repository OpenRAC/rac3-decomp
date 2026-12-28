#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/memcard_update.h"
#include "structs/frontbin_records.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void memcard_update(void);
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern void hero_gear_invalidate();
extern struct DiscToc disc_toc;
extern void temp_buffer_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039C410 */
typedef struct {
    MemcardSlot c[2];
    s32 cmd, result, unk_148, port, block_index, pending, file, step, state, next_step, next_port, message, selected_port, transfer_data, transfer_size, unk_17C, poll_port, retries, size_kb;
} MemcardWork;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 size;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ u8 name[0x20];
} MemcardDirEntry;
extern MemcardWork memory_card_state;
extern struct OldSaveBonusRecord old_save_bonus_record;
extern MemcardDirEntry D_0022CCC0[];
extern u8 D_0022CCE0[];
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern u32 level_current;
extern char D_001D6348[], D_001D6350[], D_001D6358[], D_001D6360[], D_001D6380[], D_001D63A0[];
extern char D_001D63C0[], D_001D63E0[], D_001D6400[], D_001D6420[];
__asm__(".extern D_001D6318, 4");
extern s32 D_001D6318;
extern s16 front_disc_read_state[];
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
extern s32 func_12DCA0(s32, s32, char *, s32);
extern s32 func_12E050(s32, void *, s32);
extern s32 func_12E168(s32, void *, s32);
extern s32 func_12DE00(s32);
extern s32 sce_mc_mkdir(s32, s32, char *);
extern s32 mc_delete(s32, s32, char *);
extern s32 func_12DEC0(s32, s32, s32);
extern s32 disc_read_start(s32, s32, s32);
extern s32 save_section_pack();
extern s32 save_checksum_ok();
extern void memcard_read_slot_summary();
extern s32 save_block_unpack();

/* Per-frame memory card state machine. While a card command is pending it only polls it;
   otherwise it advances the current operation (card polling, format, unformat, directory check,
   create, delete, load, save and the scan for other games' saves) by one step and records an
   error code on failure. */
void memcard_update(void) {
    s32 scratch[4];
    char path[0x40];
    s32 total_size;

    if (memory_card_state.pending != 0) {
        memory_card_state.pending = mc_sync(1, &memory_card_state.cmd, &memory_card_state.result) == 0;
        return;
    }
    memory_card_state.pending = 1;
    switch (memory_card_state.step) {
    case 0:
        if ((u32)memory_card_state.poll_port >= 2) memory_card_state.poll_port = 0;
        if (sce_mc_get_info(memory_card_state.c[memory_card_state.poll_port].port, memory_card_state.c[memory_card_state.poll_port].slot, &memory_card_state.c[memory_card_state.poll_port].type, &memory_card_state.c[memory_card_state.poll_port].free, &memory_card_state.c[memory_card_state.poll_port].format) == 0) memory_card_state.step = 1;
        break;
    case 1:
        if (memory_card_state.result != 0) {
            memory_card_state.c[memory_card_state.poll_port].counter = -4;
            memory_card_state.c[memory_card_state.poll_port].unk_10 = memory_card_state.result;
            memory_card_state.c[memory_card_state.poll_port].counter3 = -1;
            memory_card_state.c[memory_card_state.poll_port].total = 0;
            memory_card_state.c[memory_card_state.poll_port].unk_30 = -1;
            memory_card_state.c[memory_card_state.poll_port].unk_4C = -1;
            memory_card_state.c[memory_card_state.poll_port].unk_68 = -1;
            memory_card_state.c[memory_card_state.poll_port].unk_84 = -1;
            memory_card_state.c[memory_card_state.poll_port].counter2 = 0;
        }
        memory_card_state.poll_port++;
        if (memory_card_state.next_port < memory_card_state.poll_port && memory_card_state.next_step >= 0) {
            memory_card_state.step = 2;
            if (memory_card_state.next_port >= 0) {
                if (memory_card_state.c[memory_card_state.next_port].unk_10 == 0 || memory_card_state.next_step == 0x18) {
                    memory_card_state.port = memory_card_state.next_port;
                    memory_card_state.step = memory_card_state.next_step;
                    memory_card_state.message = 0;
                } else {
                    memory_card_state.message = 0x271A;
                }
            } else {
                memory_card_state.message = 0x271A;
            }
            memory_card_state.next_step = -1;
            memory_card_state.next_port = -1;
        } else {
            if (memory_card_state.poll_port < 2) memory_card_state.step = 0; else memory_card_state.step = 2;
            memory_card_state.pending = 0;
        }
        break;
    case 2:
        memory_card_state.retries++;
        if (memory_card_state.next_step >= 0 || memory_card_state.retries > 10) {
            memory_card_state.retries = 0;
            memory_card_state.poll_port = 0;
            memory_card_state.step = 0;
        }
        memory_card_state.pending = 0;
        break;
    case 3:
        if (memory_card_state.c[memory_card_state.port].format == 0) {
            if (mc_format(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot) == 0) memory_card_state.step = 4;
        } else {
            memory_card_state.pending = 0;
            memory_card_state.step = 2;
        }
        break;
    case 4:
        if (memory_card_state.result != 0) {
            memory_card_state.message = 1;
            memory_card_state.selected_port = memory_card_state.port;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        memory_card_state.step = 0;
        memory_card_state.port = 0;
        memory_card_state.pending = 0;
        break;
    case 5:
        if (memory_card_state.c[memory_card_state.port].format == 0) {
            if (mc_unformat(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot) == 0) memory_card_state.step = 6;
        } else {
            memory_card_state.pending = 0;
            memory_card_state.step = 2;
        }
        break;
    case 6:
        if (memory_card_state.result != 0) {
            memory_card_state.message = 2;
            memory_card_state.selected_port = memory_card_state.port;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        memory_card_state.step = 0;
        memory_card_state.port = 0;
        memory_card_state.pending = 0;
        break;
    case 7:
        if (mc_get_dir(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, save_card_dir_pattern, 0, 0xB, D_0022CCC0) == 0) {
            memory_card_state.state = 0;
            memory_card_state.step = 8;
        }
        break;
    case 8:
        switch (memory_card_state.state) {
        case 0:
            if (memory_card_state.result > 0) {
                s32 i, total, fa, fb, fc, fd, n, total2;
                fa = 0;
                mem_set((s32)scratch, 0, 0x10);
                fb = 0;
                fc = 0;
                fd = 0;
                i = 0;
                total = 0;
                for (; i < memory_card_state.result; i++) {
                    MemcardDirEntry *de = &D_0022CCC0[i];
                    total += (u32)(de->size + 0x3FF) >> 10;
                    if (libc_strcmp(D_0022CCC0[i].name, save_card_icon_sys_name) == 0) fa = 1;
                    if (libc_strcmp(D_0022CCC0[i].name, save_card_icon_name) == 0) fb = 1;
                    if (libc_strcmp(D_0022CCC0[i].name, save_card_padding_name) == 0) fc = 1;
                    if (libc_strcmp(D_0022CCC0[i].name, save_card_net_name) == 0) fd = 1;
                    if (libc_strncmp(D_0022CCC0[i].name, D_001D6348, 4) == 0 && libc_strncmp(D_0022CCC0[i].name + 5, D_001D6350, 4) == 0) {
                        n = de->name[4] - '0';
                        if (n >= 0) {
                            if (n < 4) scratch[n] = 1;
                        }
                    }
                }
                total2 = total + 1;
                total = total2 + (memory_card_state.result + 1) / 2;
                if ((total == 0x257 || total == 0x258) && memory_card_state.result == 10 && fa && fb && fc && fd
                    && scratch[0] && scratch[1] && scratch[2] && scratch[3]) {
                    memory_card_state.c[memory_card_state.port].total = 0;
                    memory_card_state.c[memory_card_state.port].counter = -1;
                    memory_card_state.state = 1;
                    memory_card_state.pending = 0;
                    break;
                }
                memory_card_state.c[memory_card_state.port].total = total;
                memory_card_state.c[memory_card_state.port].counter = -2;
            } else {
                memory_card_state.c[memory_card_state.port].counter = -2;
                if (memory_card_state.result == -2) {
                    memory_card_state.message = 3;
                    memory_card_state.selected_port = memory_card_state.port;
                } else if (memory_card_state.result >= 0) {
                    memory_card_state.c[memory_card_state.port].counter = -2;
                } else if (memory_card_state.result != -4) {
                    memory_card_state.message = 4;
                    memory_card_state.selected_port = memory_card_state.port;
                }
            }
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        case 1:
            libc_sprintf(path, save_card_slot_path_format, 0);
            if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, path, 1) == 0) memory_card_state.state++;
            break;
        case 2:
            if (memory_card_state.result >= 0) {
                memory_card_state.file = memory_card_state.result;
                memory_card_state.state = 3;
            } else {
                memory_card_state.c[memory_card_state.port].counter = -2;
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -7) memory_card_state.message = 0x2710;
                else if (memory_card_state.result == -5) memory_card_state.message = 0x2711;
                else if (memory_card_state.result == -4) memory_card_state.message = 0x2712;
                else if (memory_card_state.result == -3) memory_card_state.message = 0x2713;
                else if (memory_card_state.result == -2) memory_card_state.message = 3;
                else memory_card_state.message = 4;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 3:
            memory_card_state.transfer_size = 8;
            if (func_12E050(memory_card_state.file, &memory_card_state.c[memory_card_state.port].transfer_size, 8) == 0) memory_card_state.state = 4;
            break;
        case 4:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                memory_card_state.c[memory_card_state.port].counter3 = 0;
                if (memory_card_state.c[memory_card_state.port].transfer_size != savegame_block_size(save_global_section_table)) memory_card_state.c[memory_card_state.port].counter3++;
                if (memory_card_state.c[memory_card_state.port].transfer_size2 != savegame_block_size(save_level_section_table)) memory_card_state.c[memory_card_state.port].counter3++;
                memory_card_state.pending = 0;
                memory_card_state.state = 5;
            } else {
                memory_card_state.c[memory_card_state.port].counter = -2;
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x2716;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x2711;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x2714;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x2715;
                    else if (memory_card_state.result == -2) memory_card_state.message = 3;
                    else memory_card_state.message = 4;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 5:
            if (func_12DE00(memory_card_state.file) == 0) {
                memory_card_state.pending = 0;
                memory_card_state.step = 0x15;
            }
            break;
        }
        break;
    case 9:
        memory_card_state.step = 10;
        memory_card_state.size_kb = 6;
        memory_card_state.state = 0;
        memory_card_state.c[memory_card_state.port].counter = 0;
    case 10:
        switch (memory_card_state.state) {
        case 0:
            if (memory_card_state.c[memory_card_state.port].free + memory_card_state.c[memory_card_state.port].total >= 0x258) {
                memory_card_state.state = 1;
            } else {
                memory_card_state.message = 7;
                memory_card_state.selected_port = memory_card_state.port;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 1:
            if (sce_mc_mkdir(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, save_card_dir_name) == 0) memory_card_state.state = 2;
            break;
        case 2:
            if (memory_card_state.result == 0 || memory_card_state.result == -4) {
                memory_card_state.state = 3;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -3) memory_card_state.message = 7;
                else if (memory_card_state.result == -2) memory_card_state.message = 6;
                else memory_card_state.message = 0xD;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
                memory_card_state.pending = 0;
            }
            break;
        case 3: {
            struct MemcardRecord5 *ptr;
            ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &ptr);
            ((void (*)(s32, s32, s32))disc_read_start)((s32)ptr, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
            memory_card_state.state = 4;
            memory_card_state.pending = 0;
            break;
        }
        case 4:
            if (front_disc_read_state[0] == 0) memory_card_state.state = 5;
            memory_card_state.pending = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (memory_card_state.state) {
            case 5: libc_strcpy(scratch, save_card_icon_sys_path); break;
            case 9: libc_strcpy(scratch, save_card_icon_path); break;
            case 22: libc_strcpy(scratch, save_card_padding_path); break;
            case 13: libc_strcpy(scratch, save_card_net_path); break;
            case 17: libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.port].counter); break;
            }
            if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 0x203) == 0) {
                memory_card_state.file = -1;
                memory_card_state.state++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (memory_card_state.result >= 0) {
                struct MemcardRecord5 *ptr;
                if (memory_card_state.file < 0) memory_card_state.file = memory_card_state.result;
                ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &ptr);
                switch (memory_card_state.state) {
                case 6:
                    memory_card_state.transfer_size = 0x3C4;
                    memory_card_state.transfer_data = (s32)ptr + ptr->unk_00;
                    memory_card_state.size_kb++;
                    break;
                case 10:
                    memory_card_state.transfer_size = ptr->transfer_size;
                    memory_card_state.transfer_data = (s32)ptr + ptr->unk_08;
                    memory_card_state.size_kb += (memory_card_state.transfer_size + 0x3FF) >> 10;
                    break;
                case 23:
                    memory_card_state.transfer_size = (0x258 - memory_card_state.size_kb) << 10;
                    memory_card_state.transfer_data = (s32)&level_current;
                    break;
                case 14: {
                    s32 n = save_section_pack(save_global_image, 0, &D_001D6318);
                    memory_card_state.transfer_data = (s32)save_global_image;
                    memory_card_state.transfer_size = n;
                    memory_card_state.size_kb += (memory_card_state.transfer_size + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = savegame_block_size(save_global_section_table);
                    n += savegame_block_size(save_level_section_table) * 0x25;
                    memory_card_state.transfer_size = n + 8;
                    memory_card_state.transfer_data = (s32)ptr + ptr->unk_10;
                    memory_card_state.size_kb += (memory_card_state.transfer_size + 0x3FF) >> 10;
                    break;
                }
                }
                if (func_12E168(memory_card_state.file, (void *)memory_card_state.transfer_data, memory_card_state.transfer_size) == 0) memory_card_state.state++;
            } else {
                memory_card_state.message = 0xA;
                memory_card_state.selected_port = memory_card_state.port;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
                memory_card_state.pending = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                if (func_12DE00(memory_card_state.file) == 0) memory_card_state.state++;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0xB;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -4) memory_card_state.message = 8;
                    else if (memory_card_state.result == -3) memory_card_state.message = 7;
                    else if (memory_card_state.result == -2) memory_card_state.message = 6;
                    else memory_card_state.message = 0xD;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (memory_card_state.result == 0) {
                memory_card_state.state++;
            } else {
                memory_card_state.message = 0xC;
                memory_card_state.selected_port = memory_card_state.port;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 21:
            if (++memory_card_state.c[memory_card_state.port].counter < 4) memory_card_state.state = 0x11;
            else memory_card_state.state++;
            memory_card_state.pending = 0;
            break;
        case 25:
            memory_card_state.c[memory_card_state.port].transfer_size = savegame_block_size(save_global_section_table);
            memory_card_state.c[memory_card_state.port].transfer_size2 = savegame_block_size(save_level_section_table);
            memory_card_state.c[memory_card_state.port].counter = -1;
            memory_card_state.c[memory_card_state.port].counter3 = 0;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            break;
        }
        break;
    case 11:
        memory_card_state.step = 12;
        memory_card_state.state = 0;
        memory_card_state.c[memory_card_state.port].counter = -2;
    case 12:
        switch (memory_card_state.state) {
        case 0:
            if (mc_get_dir(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, save_card_dir_pattern, 0, 1, D_0022CCC0) == 0) memory_card_state.state = 1;
            break;
        case 1:
            if (memory_card_state.result == 1) {
                libc_sprintf(scratch, D_001D6358, save_card_dir_name, D_0022CCE0);
                if (mc_delete(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch) == 0) memory_card_state.state = 2;
                break;
            }
            if (memory_card_state.result == 0) {
                memory_card_state.state = 3;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -5) memory_card_state.message = 0x10;
                else if (memory_card_state.result == -4) memory_card_state.message = 0xF;
                else if (memory_card_state.result == -2) memory_card_state.message = 0xE;
                else memory_card_state.message = 0x12;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 2:
            if (mc_get_dir(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, save_card_dir_pattern, 1, 1, D_0022CCC0) == 0) memory_card_state.state = 1;
            break;
        case 3:
            if (mc_delete(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, save_card_dir_name) == 0) memory_card_state.state = 4;
            break;
        case 4:
            if (memory_card_state.result != 0) {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -6) memory_card_state.message = 0x11;
                else if (memory_card_state.result == -5) memory_card_state.message = 0x10;
                else if (memory_card_state.result == -4) memory_card_state.message = 0xF;
                else if (memory_card_state.result == -2) memory_card_state.message = 0xE;
                else memory_card_state.message = 0x12;
            }
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        break;
    case 21:
        memory_card_state.step = 0x16;
        memory_card_state.c[memory_card_state.port].save_file = -1;
        memory_card_state.block_index = 0;
        break;
    case 22:
        memory_card_state.c[memory_card_state.port].save_file++;
        if (memory_card_state.c[memory_card_state.port].save_file < 4) {
            memory_card_state.state = 0;
            memory_card_state.step = 0x17;
        } else {
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
        }
        break;
    case 13:
        if (memory_card_state.c[memory_card_state.port].counter < 0) {
            memory_card_state.message = 0x13;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        memory_card_state.block_index = 0;
        memory_card_state.state = 0;
        memory_card_state.step = 14;
    case 14:
    case 23:
        switch (memory_card_state.state) {
        case 0:
            if (memory_card_state.step == 0x17) libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.port].save_file);
            else libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.port].counter);
            if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 1) == 0) memory_card_state.state++;
            break;
        case 1:
            if (memory_card_state.result >= 0) {
                memory_card_state.file = memory_card_state.result;
                memory_card_state.state = 2;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -7) memory_card_state.message = 0x14;
                else if (memory_card_state.result == -5) memory_card_state.message = 0x15;
                else if (memory_card_state.result == -4) memory_card_state.message = 0x16;
                else if (memory_card_state.result == -3) memory_card_state.message = 0x17;
                else if (memory_card_state.result == -2) memory_card_state.message = 0x18;
                else memory_card_state.message = 0x1C;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 2:
            memory_card_state.transfer_size = 8;
            if (func_12E050(memory_card_state.file, &memory_card_state.c[memory_card_state.port].transfer_size, 8) == 0) memory_card_state.state = 3;
            break;
        case 3:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                memory_card_state.pending = 0;
                memory_card_state.state = 4;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x1B;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x15;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x19;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x1A;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x18;
                    else memory_card_state.message = 0x1C;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 4:
            memory_card_state.transfer_size = memory_card_state.c[memory_card_state.port].transfer_size;
            if (func_12E050(memory_card_state.file, save_global_image, memory_card_state.transfer_size) == 0) memory_card_state.state = 5;
            break;
        case 5:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                if (memory_card_state.step == 0x17) {
                    memcard_read_slot_summary(save_global_image, memory_card_state.port, memory_card_state.c[memory_card_state.port].save_file);
                    memory_card_state.state = 8;
                } else {
                    memory_card_state.c[memory_card_state.port].counter3 = ((s32 (*)())save_block_unpack)(save_global_image, save_global_image + memory_card_state.result, 0, save_global_section_table);
                    memory_card_state.state = 6;
                }
                memory_card_state.pending = 0;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x1B;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x15;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x19;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x1A;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x18;
                    else memory_card_state.message = 0x1C;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 6:
            memory_card_state.transfer_size = memory_card_state.c[memory_card_state.port].transfer_size2;
            if (func_12E050(memory_card_state.file, save_level_image, memory_card_state.transfer_size) == 0) memory_card_state.state = 7;
            break;
        case 7:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                memory_card_state.c[memory_card_state.port].counter3 += ((s32 (*)())save_block_unpack)(save_level_image, save_level_image + memory_card_state.result, memory_card_state.block_index, save_level_section_table);
                memory_card_state.block_index++;
                if (memory_card_state.block_index < 0x25) memory_card_state.state = 6;
                else memory_card_state.state = 8;
                memory_card_state.pending = 0;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x1B;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x15;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x19;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x1A;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x18;
                    else memory_card_state.message = 0x1C;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 8:
            if (func_12DE00(memory_card_state.file) == 0) {
                if (memory_card_state.step == 0x17) {
                    memory_card_state.pending = 0;
                    memory_card_state.step = 0x16;
                } else {
                    hero_gear_invalidate();
                    if (memory_card_state.c[memory_card_state.port].counter3 != 0) memory_card_state.message = 0x1C;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (memory_card_state.c[memory_card_state.port].counter3 != 0) {
            memory_card_state.message = 0x2717;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        if (memory_card_state.c[memory_card_state.port].counter < 0) {
            memory_card_state.message = 0x1D;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        memory_card_state.state = 0;
        memory_card_state.step = 0x10;
    case 16:
        switch (memory_card_state.state) {
        case 0:
            libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.port].counter);
            if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 2) == 0) memory_card_state.state = 1;
            break;
        case 1:
            if (memory_card_state.result >= 0) {
                memory_card_state.file = memory_card_state.result;
                memory_card_state.state = 2;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result == -7) memory_card_state.message = 0x1E;
                else if (memory_card_state.result == -5) memory_card_state.message = 0x1F;
                else if (memory_card_state.result == -4) memory_card_state.message = 0x20;
                else if (memory_card_state.result == -3) memory_card_state.message = 0x21;
                else if (memory_card_state.result == -2) memory_card_state.message = 0x22;
                else memory_card_state.message = 0x26;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            memory_card_state.pending = 0;
            break;
        case 2:
            if (func_12DEC0(memory_card_state.file, 8, 0) == 0) memory_card_state.state = 3;
            break;
        case 3:
            if (memory_card_state.result >= 0) {
                memory_card_state.state = 4;
            } else if (func_12DE00(memory_card_state.file) == 0) {
                memory_card_state.message = 0x26;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
                memory_card_state.pending = 0;
            }
            break;
        case 4:
            if (func_12E168(memory_card_state.file, save_global_image, savegame_block_size(save_global_section_table)) == 0) memory_card_state.state = 5;
            break;
        case 5:
            if (memory_card_state.result == savegame_block_size(save_global_section_table)) {
                memory_card_state.state = 6;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x25;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x1F;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x23;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x24;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x22;
                    else memory_card_state.message = 0x26;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 6:
            if (func_12DEC0(memory_card_state.file, memory_card_state.c[0].transfer_size + 8 + memory_card_state.block_index * memory_card_state.c[0].transfer_size2, 0) == 0) memory_card_state.state = 7;
            break;
        case 7:
            if (memory_card_state.result == memory_card_state.c[0].transfer_size + 8 + memory_card_state.block_index * memory_card_state.c[0].transfer_size2) {
                memory_card_state.state = 8;
            } else if (func_12DE00(memory_card_state.file) == 0) {
                memory_card_state.step = 0;
                memory_card_state.port = 0;
                memory_card_state.pending = 0;
            }
            break;
        case 8:
            if (func_12E168(memory_card_state.file, save_level_image, savegame_block_size(save_level_section_table)) == 0) memory_card_state.state = 9;
            break;
        case 9:
            if (memory_card_state.result == savegame_block_size(save_level_section_table)) {
                memory_card_state.state = 0xA;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0x25;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -5) memory_card_state.message = 0x1F;
                    else if (memory_card_state.result == -4) memory_card_state.message = 0x23;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x24;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x18;
                    else memory_card_state.message = 0x1C;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 10:
            if (func_12DE00(memory_card_state.file) == 0) {
                memory_card_state.step = 0;
                memory_card_state.port = 0;
            }
            break;
        }
        break;
    case 17: {
        struct MemcardRecord5 *ptr;
        ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &ptr);
        ((void (*)(s32, s32, s32))disc_read_start)((s32)ptr, disc_toc.unk_660 + disc_toc.base_64C, disc_toc.unk_664);
        memory_card_state.state = 0x12;
        memory_card_state.pending = 0;
        break;
    }
    case 18:
        if (front_disc_read_state[0] == 0) {
            struct MemcardRecord5 *ptr;
            ((s32 (*)())temp_buffer_get)(disc_toc.unk_664 << 11, &ptr);
            memory_card_state.state = 0x13;
            memory_card_state.transfer_data = (s32)ptr + ptr->unk_10;
        }
        memory_card_state.pending = 0;
        break;
    case 19:
        if (memory_card_state.c[memory_card_state.port].counter3 != 0) {
            memory_card_state.message = 0x2718;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        if (memory_card_state.c[memory_card_state.port].counter < 0) {
            memory_card_state.message = 0x27;
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        memory_card_state.block_index = 0;
        memory_card_state.state = 0;
        memory_card_state.step = 0x14;
    case 20:
        switch (memory_card_state.state) {
        case 0:
            libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.port].counter);
            if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 2) == 0) memory_card_state.state = 1;
            break;
        case 1:
            if (memory_card_state.result >= 0) {
                memory_card_state.file = memory_card_state.result;
                total_size = savegame_block_size(save_global_section_table);
                total_size += savegame_block_size(save_level_section_table) * 0x25;
                memory_card_state.transfer_size = total_size + 8;
                if (func_12E168(memory_card_state.file, (void *)memory_card_state.transfer_data, memory_card_state.transfer_size) == 0) memory_card_state.state = 2;
            } else {
                memory_card_state.message = 0x2B;
                memory_card_state.selected_port = memory_card_state.port;
                memory_card_state.step = 0;
                memory_card_state.port = 0;
                memory_card_state.pending = 0;
            }
            break;
        case 2:
            if (memory_card_state.result == memory_card_state.transfer_size) {
                if (func_12DE00(memory_card_state.file) == 0) memory_card_state.state = 3;
            } else {
                memory_card_state.selected_port = memory_card_state.port;
                if (memory_card_state.result >= 0) {
                    memory_card_state.message = 0xB;
                    if (func_12DE00(memory_card_state.file) == 0) {
                        memory_card_state.step = 0;
                        memory_card_state.port = 0;
                        memory_card_state.pending = 0;
                    }
                } else {
                    if (memory_card_state.result == -4) memory_card_state.message = 0x28;
                    else if (memory_card_state.result == -3) memory_card_state.message = 0x29;
                    else if (memory_card_state.result == -2) memory_card_state.message = 0x2A;
                    else memory_card_state.message = 0x2D;
                    memory_card_state.step = 0;
                    memory_card_state.port = 0;
                    memory_card_state.pending = 0;
                }
            }
            break;
        case 3:
            if (memory_card_state.result != 0) {
                memory_card_state.message = 0x2C;
                memory_card_state.selected_port = memory_card_state.port;
            }
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
            break;
        }
        break;
    case 24:
        memory_card_state.step = 0x19;
        memory_card_state.state = 0;
        memory_card_state.c[memory_card_state.port].counter2 = 1;
    case 25: {
        s32 q = memory_card_state.state / 5;
        s32 m = memory_card_state.state % 5;
        switch (q) {
        case 0: libc_sprintf(scratch, D_001D6360, m); break;
        case 1: libc_sprintf(scratch, D_001D6380, m); break;
        case 2: libc_sprintf(scratch, D_001D63A0, m); break;
        case 3: *(u8 *)scratch = 0; break;
        }
        if (*(u8 *)scratch == 0) {
            memory_card_state.step = 0x1C;
            memory_card_state.pending = 0;
        } else if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 1) == 0) {
            memory_card_state.step = 0x1A;
        }
        break;
    }
    case 26:
        if (memory_card_state.result >= 0) {
            memory_card_state.file = memory_card_state.result;
            if (func_12E050(memory_card_state.file, save_global_image, 0x2800) == 0) memory_card_state.step = 0x1B;
        } else {
            memory_card_state.pending = 0;
            memory_card_state.step = 0x19;
            memory_card_state.state = (memory_card_state.state / 5 + 1) * 5;
        }
        break;
    case 27:
        if (memory_card_state.result >= 0x2800) {
            SaveChunk *ent;
            if (func_12DE00(memory_card_state.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        old_save_bonus_record.unk_48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            old_save_bonus_record.unk_48 |= 1;
                            memory_card_state.c[memory_card_state.port].counter2++;
                        }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state.state++;
        } else {
            memory_card_state.state = (memory_card_state.state / 5 + 1) * 5;
        }
        memory_card_state.step = 0x19;
        memory_card_state.pending = 0;
        break;
    case 28:
        memory_card_state.step = 0x1D;
        memory_card_state.state = 0;
        memory_card_state.c[memory_card_state.port].counter2++;
    case 29:
        switch (memory_card_state.state / 5) {
        case 0: libc_sprintf(scratch, D_001D63C0, memory_card_state.state % 4); break;
        case 1: libc_sprintf(scratch, D_001D63E0, memory_card_state.state % 4); break;
        case 2: libc_sprintf(scratch, D_001D6400, memory_card_state.state % 4); break;
        case 3: libc_sprintf(scratch, D_001D6420, memory_card_state.state % 4); break;
        case 4: *(u8 *)scratch = 0; break;
        }
        if (*(u8 *)scratch == 0) {
            memory_card_state.step = 0;
            memory_card_state.port = 0;
            memory_card_state.pending = 0;
        } else if (func_12DCA0(memory_card_state.c[memory_card_state.port].port, memory_card_state.c[memory_card_state.port].slot, (char *)scratch, 1) == 0) {
            memory_card_state.step = 0x1E;
        }
        break;
    case 30:
        if (memory_card_state.result >= 0) {
            memory_card_state.file = memory_card_state.result;
            if (func_12E050(memory_card_state.file, save_global_image, 0x2800) == 0) memory_card_state.step = 0x1F;
        } else {
            memory_card_state.pending = 0;
            memory_card_state.step = 0x1D;
            memory_card_state.state = (memory_card_state.state / 5 + 1) * 5;
        }
        break;
    case 31:
        if (memory_card_state.result >= 0x2800) {
            SaveChunk *ent;
#ifdef VERSION_KR
            /* The Korean version gives these two bits to every save of this size. */
            old_save_bonus_record.unk_48 |= 0x41;
            memory_card_state.c[memory_card_state.port].counter2++;
#endif
            if (func_12DE00(memory_card_state.file) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        struct MemcardRecord4 *d = ent->d;
                        old_save_bonus_record.unk_48 |= 0x80;
                        if (d->unk_29 != 0) { old_save_bonus_record.unk_48 |= 2; memory_card_state.c[memory_card_state.port].counter2++; }
                        if (d->unk_1D != 0) { old_save_bonus_record.unk_48 |= 4; memory_card_state.c[memory_card_state.port].counter2++; }
                        if (d->unk_25 != 0) { old_save_bonus_record.unk_48 |= 8; memory_card_state.c[memory_card_state.port].counter2++; }
                        if (d->unk_2D != 0) { old_save_bonus_record.unk_48 |= 0x10; memory_card_state.c[memory_card_state.port].counter2++; }
                        if (d->unk_1C != 0) { old_save_bonus_record.unk_48 |= 0x20; memory_card_state.c[memory_card_state.port].counter2++; }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state.state++;
        } else {
            memory_card_state.state = (memory_card_state.state / 5 + 1) * 5;
        }
        memory_card_state.step = 0x1D;
        memory_card_state.pending = 0;
        break;
    }
}
/* localdecomp:end func_0039C410 */
