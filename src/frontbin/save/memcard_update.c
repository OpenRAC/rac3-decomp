#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/memcard_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void memcard_update(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern u8 save_global_section_table[];
extern u8 save_level_section_table[];
extern s32 savegame_block_size();
extern void hero_gear_invalidate();
typedef struct { u8 pad[0x64C]; s32 f64C; u8 p650[0x10]; s32 f660; s32 f664; } DefaultSaveDiscToc;
extern DefaultSaveDiscToc disc_toc;
extern void temp_buffer_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039C410 */
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MemcardSlot;
typedef struct {
    MemcardSlot c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} MemcardWork;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } MemcardDirEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } SaveChunk;
typedef struct { u8 p0[0x48]; s32 f48; } OldSaveBonusView;
extern MemcardWork memory_card_state;
extern OldSaveBonusView old_save_bonus_record;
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
extern s32 func_0011A264(s32, s32, s32);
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

    if (memory_card_state.f154 != 0) {
        memory_card_state.f154 = mc_sync(1, &memory_card_state.f140, &memory_card_state.f144) == 0;
        return;
    }
    memory_card_state.f154 = 1;
    switch (memory_card_state.f15C) {
    case 0:
        if ((u32)memory_card_state.f180 >= 2) memory_card_state.f180 = 0;
        if (sce_mc_get_info(memory_card_state.c[memory_card_state.f180].port, memory_card_state.c[memory_card_state.f180].slot, &memory_card_state.c[memory_card_state.f180].type, &memory_card_state.c[memory_card_state.f180].free, &memory_card_state.c[memory_card_state.f180].f14) == 0) memory_card_state.f15C = 1;
        break;
    case 1:
        if (memory_card_state.f144 != 0) {
            memory_card_state.c[memory_card_state.f180].f18 = -4;
            memory_card_state.c[memory_card_state.f180].f10 = memory_card_state.f144;
            memory_card_state.c[memory_card_state.f180].f24 = -1;
            memory_card_state.c[memory_card_state.f180].f20 = 0;
            memory_card_state.c[memory_card_state.f180].f30 = -1;
            memory_card_state.c[memory_card_state.f180].f4C = -1;
            memory_card_state.c[memory_card_state.f180].f68 = -1;
            memory_card_state.c[memory_card_state.f180].f84 = -1;
            memory_card_state.c[memory_card_state.f180].f1C = 0;
        }
        memory_card_state.f180++;
        if (memory_card_state.f168 < memory_card_state.f180 && memory_card_state.f164 >= 0) {
            memory_card_state.f15C = 2;
            if (memory_card_state.f168 >= 0) {
                if (memory_card_state.c[memory_card_state.f168].f10 == 0 || memory_card_state.f164 == 0x18) {
                    memory_card_state.f14C = memory_card_state.f168;
                    memory_card_state.f15C = memory_card_state.f164;
                    memory_card_state.f16C = 0;
                } else {
                    memory_card_state.f16C = 0x271A;
                }
            } else {
                memory_card_state.f16C = 0x271A;
            }
            memory_card_state.f164 = -1;
            memory_card_state.f168 = -1;
        } else {
            if (memory_card_state.f180 < 2) memory_card_state.f15C = 0; else memory_card_state.f15C = 2;
            memory_card_state.f154 = 0;
        }
        break;
    case 2:
        memory_card_state.f184++;
        if (memory_card_state.f164 >= 0 || memory_card_state.f184 > 10) {
            memory_card_state.f184 = 0;
            memory_card_state.f180 = 0;
            memory_card_state.f15C = 0;
        }
        memory_card_state.f154 = 0;
        break;
    case 3:
        if (memory_card_state.c[memory_card_state.f14C].f14 == 0) {
            if (mc_format(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot) == 0) memory_card_state.f15C = 4;
        } else {
            memory_card_state.f154 = 0;
            memory_card_state.f15C = 2;
        }
        break;
    case 4:
        if (memory_card_state.f144 != 0) {
            memory_card_state.f16C = 1;
            memory_card_state.f170 = memory_card_state.f14C;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        memory_card_state.f15C = 0;
        memory_card_state.f14C = 0;
        memory_card_state.f154 = 0;
        break;
    case 5:
        if (memory_card_state.c[memory_card_state.f14C].f14 == 0) {
            if (mc_unformat(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot) == 0) memory_card_state.f15C = 6;
        } else {
            memory_card_state.f154 = 0;
            memory_card_state.f15C = 2;
        }
        break;
    case 6:
        if (memory_card_state.f144 != 0) {
            memory_card_state.f16C = 2;
            memory_card_state.f170 = memory_card_state.f14C;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        memory_card_state.f15C = 0;
        memory_card_state.f14C = 0;
        memory_card_state.f154 = 0;
        break;
    case 7:
        if (mc_get_dir(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, save_card_dir_pattern, 0, 0xB, D_0022CCC0) == 0) {
            memory_card_state.f160 = 0;
            memory_card_state.f15C = 8;
        }
        break;
    case 8:
        switch (memory_card_state.f160) {
        case 0:
            if (memory_card_state.f144 > 0) {
                s32 i, total, fa, fb, fc, fd, n, total2;
                fa = 0;
                func_0011A264((s32)scratch, 0, 0x10);
                fb = 0;
                fc = 0;
                fd = 0;
                i = 0;
                total = 0;
                for (; i < memory_card_state.f144; i++) {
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
                total = total2 + (memory_card_state.f144 + 1) / 2;
                if ((total == 0x257 || total == 0x258) && memory_card_state.f144 == 10 && fa && fb && fc && fd
                    && scratch[0] && scratch[1] && scratch[2] && scratch[3]) {
                    memory_card_state.c[memory_card_state.f14C].f20 = 0;
                    memory_card_state.c[memory_card_state.f14C].f18 = -1;
                    memory_card_state.f160 = 1;
                    memory_card_state.f154 = 0;
                    break;
                }
                memory_card_state.c[memory_card_state.f14C].f20 = total;
                memory_card_state.c[memory_card_state.f14C].f18 = -2;
            } else {
                memory_card_state.c[memory_card_state.f14C].f18 = -2;
                if (memory_card_state.f144 == -2) {
                    memory_card_state.f16C = 3;
                    memory_card_state.f170 = memory_card_state.f14C;
                } else if (memory_card_state.f144 >= 0) {
                    memory_card_state.c[memory_card_state.f14C].f18 = -2;
                } else if (memory_card_state.f144 != -4) {
                    memory_card_state.f16C = 4;
                    memory_card_state.f170 = memory_card_state.f14C;
                }
            }
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        case 1:
            libc_sprintf(path, save_card_slot_path_format, 0);
            if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, path, 1) == 0) memory_card_state.f160++;
            break;
        case 2:
            if (memory_card_state.f144 >= 0) {
                memory_card_state.f158 = memory_card_state.f144;
                memory_card_state.f160 = 3;
            } else {
                memory_card_state.c[memory_card_state.f14C].f18 = -2;
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -7) memory_card_state.f16C = 0x2710;
                else if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x2711;
                else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x2712;
                else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x2713;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 3;
                else memory_card_state.f16C = 4;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 3:
            memory_card_state.f178 = 8;
            if (func_12E050(memory_card_state.f158, &memory_card_state.c[memory_card_state.f14C].f28, 8) == 0) memory_card_state.f160 = 4;
            break;
        case 4:
            if (memory_card_state.f144 == memory_card_state.f178) {
                memory_card_state.c[memory_card_state.f14C].f24 = 0;
                if (memory_card_state.c[memory_card_state.f14C].f28 != savegame_block_size(save_global_section_table)) memory_card_state.c[memory_card_state.f14C].f24++;
                if (memory_card_state.c[memory_card_state.f14C].f2C != savegame_block_size(save_level_section_table)) memory_card_state.c[memory_card_state.f14C].f24++;
                memory_card_state.f154 = 0;
                memory_card_state.f160 = 5;
            } else {
                memory_card_state.c[memory_card_state.f14C].f18 = -2;
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x2716;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x2711;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x2714;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x2715;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 3;
                    else memory_card_state.f16C = 4;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 5:
            if (func_12DE00(memory_card_state.f158) == 0) {
                memory_card_state.f154 = 0;
                memory_card_state.f15C = 0x15;
            }
            break;
        }
        break;
    case 9:
        memory_card_state.f15C = 10;
        memory_card_state.f188 = 6;
        memory_card_state.f160 = 0;
        memory_card_state.c[memory_card_state.f14C].f18 = 0;
    case 10:
        switch (memory_card_state.f160) {
        case 0:
            if (memory_card_state.c[memory_card_state.f14C].free + memory_card_state.c[memory_card_state.f14C].f20 >= 0x258) {
                memory_card_state.f160 = 1;
            } else {
                memory_card_state.f16C = 7;
                memory_card_state.f170 = memory_card_state.f14C;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 1:
            if (sce_mc_mkdir(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, save_card_dir_name) == 0) memory_card_state.f160 = 2;
            break;
        case 2:
            if (memory_card_state.f144 == 0 || memory_card_state.f144 == -4) {
                memory_card_state.f160 = 3;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -3) memory_card_state.f16C = 7;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 6;
                else memory_card_state.f16C = 0xD;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
                memory_card_state.f154 = 0;
            }
            break;
        case 3: {
            s32 *ptr;
            ((s32 (*)())temp_buffer_get)(disc_toc.f664 << 11, &ptr);
            ((void (*)(s32, s32, s32))disc_read_start)((s32)ptr, disc_toc.f660 + disc_toc.f64C, disc_toc.f664);
            memory_card_state.f160 = 4;
            memory_card_state.f154 = 0;
            break;
        }
        case 4:
            if (front_disc_read_state[0] == 0) memory_card_state.f160 = 5;
            memory_card_state.f154 = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (memory_card_state.f160) {
            case 5: libc_strcpy(scratch, save_card_icon_sys_path); break;
            case 9: libc_strcpy(scratch, save_card_icon_path); break;
            case 22: libc_strcpy(scratch, save_card_padding_path); break;
            case 13: libc_strcpy(scratch, save_card_net_path); break;
            case 17: libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.f14C].f18); break;
            }
            if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 0x203) == 0) {
                memory_card_state.f158 = -1;
                memory_card_state.f160++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (memory_card_state.f144 >= 0) {
                s32 *ptr;
                if (memory_card_state.f158 < 0) memory_card_state.f158 = memory_card_state.f144;
                ((s32 (*)())temp_buffer_get)(disc_toc.f664 << 11, &ptr);
                switch (memory_card_state.f160) {
                case 6:
                    memory_card_state.f178 = 0x3C4;
                    memory_card_state.f174 = (s32)ptr + ptr[0];
                    memory_card_state.f188++;
                    break;
                case 10:
                    memory_card_state.f178 = ptr[3];
                    memory_card_state.f174 = (s32)ptr + ptr[2];
                    memory_card_state.f188 += (memory_card_state.f178 + 0x3FF) >> 10;
                    break;
                case 23:
                    memory_card_state.f178 = (0x258 - memory_card_state.f188) << 10;
                    memory_card_state.f174 = (s32)&level_current;
                    break;
                case 14: {
                    s32 n = save_section_pack(save_global_image, 0, &D_001D6318);
                    memory_card_state.f174 = (s32)save_global_image;
                    memory_card_state.f178 = n;
                    memory_card_state.f188 += (memory_card_state.f178 + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = savegame_block_size(save_global_section_table);
                    n += savegame_block_size(save_level_section_table) * 0x25;
                    memory_card_state.f178 = n + 8;
                    memory_card_state.f174 = (s32)ptr + ptr[4];
                    memory_card_state.f188 += (memory_card_state.f178 + 0x3FF) >> 10;
                    break;
                }
                }
                if (func_12E168(memory_card_state.f158, (void *)memory_card_state.f174, memory_card_state.f178) == 0) memory_card_state.f160++;
            } else {
                memory_card_state.f16C = 0xA;
                memory_card_state.f170 = memory_card_state.f14C;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
                memory_card_state.f154 = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (memory_card_state.f144 == memory_card_state.f178) {
                if (func_12DE00(memory_card_state.f158) == 0) memory_card_state.f160++;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0xB;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -4) memory_card_state.f16C = 8;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 7;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 6;
                    else memory_card_state.f16C = 0xD;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (memory_card_state.f144 == 0) {
                memory_card_state.f160++;
            } else {
                memory_card_state.f16C = 0xC;
                memory_card_state.f170 = memory_card_state.f14C;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 21:
            if (++memory_card_state.c[memory_card_state.f14C].f18 < 4) memory_card_state.f160 = 0x11;
            else memory_card_state.f160++;
            memory_card_state.f154 = 0;
            break;
        case 25:
            memory_card_state.c[memory_card_state.f14C].f28 = savegame_block_size(save_global_section_table);
            memory_card_state.c[memory_card_state.f14C].f2C = savegame_block_size(save_level_section_table);
            memory_card_state.c[memory_card_state.f14C].f18 = -1;
            memory_card_state.c[memory_card_state.f14C].f24 = 0;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            break;
        }
        break;
    case 11:
        memory_card_state.f15C = 12;
        memory_card_state.f160 = 0;
        memory_card_state.c[memory_card_state.f14C].f18 = -2;
    case 12:
        switch (memory_card_state.f160) {
        case 0:
            if (mc_get_dir(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, save_card_dir_pattern, 0, 1, D_0022CCC0) == 0) memory_card_state.f160 = 1;
            break;
        case 1:
            if (memory_card_state.f144 == 1) {
                libc_sprintf(scratch, D_001D6358, save_card_dir_name, D_0022CCE0);
                if (mc_delete(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch) == 0) memory_card_state.f160 = 2;
                break;
            }
            if (memory_card_state.f144 == 0) {
                memory_card_state.f160 = 3;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x10;
                else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0xF;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0xE;
                else memory_card_state.f16C = 0x12;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 2:
            if (mc_get_dir(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, save_card_dir_pattern, 1, 1, D_0022CCC0) == 0) memory_card_state.f160 = 1;
            break;
        case 3:
            if (mc_delete(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, save_card_dir_name) == 0) memory_card_state.f160 = 4;
            break;
        case 4:
            if (memory_card_state.f144 != 0) {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -6) memory_card_state.f16C = 0x11;
                else if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x10;
                else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0xF;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0xE;
                else memory_card_state.f16C = 0x12;
            }
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        break;
    case 21:
        memory_card_state.f15C = 0x16;
        memory_card_state.c[memory_card_state.f14C].f1A = -1;
        memory_card_state.f150 = 0;
        break;
    case 22:
        memory_card_state.c[memory_card_state.f14C].f1A++;
        if (memory_card_state.c[memory_card_state.f14C].f1A < 4) {
            memory_card_state.f160 = 0;
            memory_card_state.f15C = 0x17;
        } else {
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
        }
        break;
    case 13:
        if (memory_card_state.c[memory_card_state.f14C].f18 < 0) {
            memory_card_state.f16C = 0x13;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        memory_card_state.f150 = 0;
        memory_card_state.f160 = 0;
        memory_card_state.f15C = 14;
    case 14:
    case 23:
        switch (memory_card_state.f160) {
        case 0:
            if (memory_card_state.f15C == 0x17) libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.f14C].f1A);
            else libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.f14C].f18);
            if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 1) == 0) memory_card_state.f160++;
            break;
        case 1:
            if (memory_card_state.f144 >= 0) {
                memory_card_state.f158 = memory_card_state.f144;
                memory_card_state.f160 = 2;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -7) memory_card_state.f16C = 0x14;
                else if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x15;
                else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x16;
                else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x17;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x18;
                else memory_card_state.f16C = 0x1C;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 2:
            memory_card_state.f178 = 8;
            if (func_12E050(memory_card_state.f158, &memory_card_state.c[memory_card_state.f14C].f28, 8) == 0) memory_card_state.f160 = 3;
            break;
        case 3:
            if (memory_card_state.f144 == memory_card_state.f178) {
                memory_card_state.f154 = 0;
                memory_card_state.f160 = 4;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x1B;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x15;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x19;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x1A;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x18;
                    else memory_card_state.f16C = 0x1C;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 4:
            memory_card_state.f178 = memory_card_state.c[memory_card_state.f14C].f28;
            if (func_12E050(memory_card_state.f158, save_global_image, memory_card_state.f178) == 0) memory_card_state.f160 = 5;
            break;
        case 5:
            if (memory_card_state.f144 == memory_card_state.f178) {
                if (memory_card_state.f15C == 0x17) {
                    memcard_read_slot_summary(save_global_image, memory_card_state.f14C, memory_card_state.c[memory_card_state.f14C].f1A);
                    memory_card_state.f160 = 8;
                } else {
                    memory_card_state.c[memory_card_state.f14C].f24 = ((s32 (*)())save_block_unpack)(save_global_image, save_global_image + memory_card_state.f144, 0, save_global_section_table);
                    memory_card_state.f160 = 6;
                }
                memory_card_state.f154 = 0;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x1B;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x15;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x19;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x1A;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x18;
                    else memory_card_state.f16C = 0x1C;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 6:
            memory_card_state.f178 = memory_card_state.c[memory_card_state.f14C].f2C;
            if (func_12E050(memory_card_state.f158, save_level_image, memory_card_state.f178) == 0) memory_card_state.f160 = 7;
            break;
        case 7:
            if (memory_card_state.f144 == memory_card_state.f178) {
                memory_card_state.c[memory_card_state.f14C].f24 += ((s32 (*)())save_block_unpack)(save_level_image, save_level_image + memory_card_state.f144, memory_card_state.f150, save_level_section_table);
                memory_card_state.f150++;
                if (memory_card_state.f150 < 0x25) memory_card_state.f160 = 6;
                else memory_card_state.f160 = 8;
                memory_card_state.f154 = 0;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x1B;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x15;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x19;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x1A;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x18;
                    else memory_card_state.f16C = 0x1C;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 8:
            if (func_12DE00(memory_card_state.f158) == 0) {
                if (memory_card_state.f15C == 0x17) {
                    memory_card_state.f154 = 0;
                    memory_card_state.f15C = 0x16;
                } else {
                    hero_gear_invalidate();
                    if (memory_card_state.c[memory_card_state.f14C].f24 != 0) memory_card_state.f16C = 0x1C;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (memory_card_state.c[memory_card_state.f14C].f24 != 0) {
            memory_card_state.f16C = 0x2717;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        if (memory_card_state.c[memory_card_state.f14C].f18 < 0) {
            memory_card_state.f16C = 0x1D;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        memory_card_state.f160 = 0;
        memory_card_state.f15C = 0x10;
    case 16:
        switch (memory_card_state.f160) {
        case 0:
            libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.f14C].f18);
            if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 2) == 0) memory_card_state.f160 = 1;
            break;
        case 1:
            if (memory_card_state.f144 >= 0) {
                memory_card_state.f158 = memory_card_state.f144;
                memory_card_state.f160 = 2;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 == -7) memory_card_state.f16C = 0x1E;
                else if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x1F;
                else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x20;
                else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x21;
                else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x22;
                else memory_card_state.f16C = 0x26;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            memory_card_state.f154 = 0;
            break;
        case 2:
            if (func_12DEC0(memory_card_state.f158, 8, 0) == 0) memory_card_state.f160 = 3;
            break;
        case 3:
            if (memory_card_state.f144 >= 0) {
                memory_card_state.f160 = 4;
            } else if (func_12DE00(memory_card_state.f158) == 0) {
                memory_card_state.f16C = 0x26;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
                memory_card_state.f154 = 0;
            }
            break;
        case 4:
            if (func_12E168(memory_card_state.f158, save_global_image, savegame_block_size(save_global_section_table)) == 0) memory_card_state.f160 = 5;
            break;
        case 5:
            if (memory_card_state.f144 == savegame_block_size(save_global_section_table)) {
                memory_card_state.f160 = 6;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x25;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x1F;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x23;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x24;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x22;
                    else memory_card_state.f16C = 0x26;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 6:
            if (func_12DEC0(memory_card_state.f158, memory_card_state.c[0].f28 + 8 + memory_card_state.f150 * memory_card_state.c[0].f2C, 0) == 0) memory_card_state.f160 = 7;
            break;
        case 7:
            if (memory_card_state.f144 == memory_card_state.c[0].f28 + 8 + memory_card_state.f150 * memory_card_state.c[0].f2C) {
                memory_card_state.f160 = 8;
            } else if (func_12DE00(memory_card_state.f158) == 0) {
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
                memory_card_state.f154 = 0;
            }
            break;
        case 8:
            if (func_12E168(memory_card_state.f158, save_level_image, savegame_block_size(save_level_section_table)) == 0) memory_card_state.f160 = 9;
            break;
        case 9:
            if (memory_card_state.f144 == savegame_block_size(save_level_section_table)) {
                memory_card_state.f160 = 0xA;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0x25;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -5) memory_card_state.f16C = 0x1F;
                    else if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x23;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x24;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x18;
                    else memory_card_state.f16C = 0x1C;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 10:
            if (func_12DE00(memory_card_state.f158) == 0) {
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
            }
            break;
        }
        break;
    case 17: {
        s32 *ptr;
        ((s32 (*)())temp_buffer_get)(disc_toc.f664 << 11, &ptr);
        ((void (*)(s32, s32, s32))disc_read_start)((s32)ptr, disc_toc.f660 + disc_toc.f64C, disc_toc.f664);
        memory_card_state.f160 = 0x12;
        memory_card_state.f154 = 0;
        break;
    }
    case 18:
        if (front_disc_read_state[0] == 0) {
            s32 *ptr;
            ((s32 (*)())temp_buffer_get)(disc_toc.f664 << 11, &ptr);
            memory_card_state.f160 = 0x13;
            memory_card_state.f174 = (s32)ptr + ptr[4];
        }
        memory_card_state.f154 = 0;
        break;
    case 19:
        if (memory_card_state.c[memory_card_state.f14C].f24 != 0) {
            memory_card_state.f16C = 0x2718;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        if (memory_card_state.c[memory_card_state.f14C].f18 < 0) {
            memory_card_state.f16C = 0x27;
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        memory_card_state.f150 = 0;
        memory_card_state.f160 = 0;
        memory_card_state.f15C = 0x14;
    case 20:
        switch (memory_card_state.f160) {
        case 0:
            libc_sprintf(scratch, save_card_slot_path_format, memory_card_state.c[memory_card_state.f14C].f18);
            if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 2) == 0) memory_card_state.f160 = 1;
            break;
        case 1:
            if (memory_card_state.f144 >= 0) {
                memory_card_state.f158 = memory_card_state.f144;
                total_size = savegame_block_size(save_global_section_table);
                total_size += savegame_block_size(save_level_section_table) * 0x25;
                memory_card_state.f178 = total_size + 8;
                if (func_12E168(memory_card_state.f158, (void *)memory_card_state.f174, memory_card_state.f178) == 0) memory_card_state.f160 = 2;
            } else {
                memory_card_state.f16C = 0x2B;
                memory_card_state.f170 = memory_card_state.f14C;
                memory_card_state.f15C = 0;
                memory_card_state.f14C = 0;
                memory_card_state.f154 = 0;
            }
            break;
        case 2:
            if (memory_card_state.f144 == memory_card_state.f178) {
                if (func_12DE00(memory_card_state.f158) == 0) memory_card_state.f160 = 3;
            } else {
                memory_card_state.f170 = memory_card_state.f14C;
                if (memory_card_state.f144 >= 0) {
                    memory_card_state.f16C = 0xB;
                    if (func_12DE00(memory_card_state.f158) == 0) {
                        memory_card_state.f15C = 0;
                        memory_card_state.f14C = 0;
                        memory_card_state.f154 = 0;
                    }
                } else {
                    if (memory_card_state.f144 == -4) memory_card_state.f16C = 0x28;
                    else if (memory_card_state.f144 == -3) memory_card_state.f16C = 0x29;
                    else if (memory_card_state.f144 == -2) memory_card_state.f16C = 0x2A;
                    else memory_card_state.f16C = 0x2D;
                    memory_card_state.f15C = 0;
                    memory_card_state.f14C = 0;
                    memory_card_state.f154 = 0;
                }
            }
            break;
        case 3:
            if (memory_card_state.f144 != 0) {
                memory_card_state.f16C = 0x2C;
                memory_card_state.f170 = memory_card_state.f14C;
            }
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
            break;
        }
        break;
    case 24:
        memory_card_state.f15C = 0x19;
        memory_card_state.f160 = 0;
        memory_card_state.c[memory_card_state.f14C].f1C = 1;
    case 25: {
        s32 q = memory_card_state.f160 / 5;
        s32 m = memory_card_state.f160 % 5;
        switch (q) {
        case 0: libc_sprintf(scratch, D_001D6360, m); break;
        case 1: libc_sprintf(scratch, D_001D6380, m); break;
        case 2: libc_sprintf(scratch, D_001D63A0, m); break;
        case 3: *(u8 *)scratch = 0; break;
        }
        if (*(u8 *)scratch == 0) {
            memory_card_state.f15C = 0x1C;
            memory_card_state.f154 = 0;
        } else if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 1) == 0) {
            memory_card_state.f15C = 0x1A;
        }
        break;
    }
    case 26:
        if (memory_card_state.f144 >= 0) {
            memory_card_state.f158 = memory_card_state.f144;
            if (func_12E050(memory_card_state.f158, save_global_image, 0x2800) == 0) memory_card_state.f15C = 0x1B;
        } else {
            memory_card_state.f154 = 0;
            memory_card_state.f15C = 0x19;
            memory_card_state.f160 = (memory_card_state.f160 / 5 + 1) * 5;
        }
        break;
    case 27:
        if (memory_card_state.f144 >= 0x2800) {
            SaveChunk *ent;
            if (func_12DE00(memory_card_state.f158) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        old_save_bonus_record.f48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            old_save_bonus_record.f48 |= 1;
                            memory_card_state.c[memory_card_state.f14C].f1C++;
                        }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state.f160++;
        } else {
            memory_card_state.f160 = (memory_card_state.f160 / 5 + 1) * 5;
        }
        memory_card_state.f15C = 0x19;
        memory_card_state.f154 = 0;
        break;
    case 28:
        memory_card_state.f15C = 0x1D;
        memory_card_state.f160 = 0;
        memory_card_state.c[memory_card_state.f14C].f1C++;
    case 29:
        switch (memory_card_state.f160 / 5) {
        case 0: libc_sprintf(scratch, D_001D63C0, memory_card_state.f160 % 4); break;
        case 1: libc_sprintf(scratch, D_001D63E0, memory_card_state.f160 % 4); break;
        case 2: libc_sprintf(scratch, D_001D6400, memory_card_state.f160 % 4); break;
        case 3: libc_sprintf(scratch, D_001D6420, memory_card_state.f160 % 4); break;
        case 4: *(u8 *)scratch = 0; break;
        }
        if (*(u8 *)scratch == 0) {
            memory_card_state.f15C = 0;
            memory_card_state.f14C = 0;
            memory_card_state.f154 = 0;
        } else if (func_12DCA0(memory_card_state.c[memory_card_state.f14C].port, memory_card_state.c[memory_card_state.f14C].slot, (char *)scratch, 1) == 0) {
            memory_card_state.f15C = 0x1E;
        }
        break;
    case 30:
        if (memory_card_state.f144 >= 0) {
            memory_card_state.f158 = memory_card_state.f144;
            if (func_12E050(memory_card_state.f158, save_global_image, 0x2800) == 0) memory_card_state.f15C = 0x1F;
        } else {
            memory_card_state.f154 = 0;
            memory_card_state.f15C = 0x1D;
            memory_card_state.f160 = (memory_card_state.f160 / 5 + 1) * 5;
        }
        break;
    case 31:
        if (memory_card_state.f144 >= 0x2800) {
            SaveChunk *ent;
            if (func_12DE00(memory_card_state.f158) != 0) return;
            if (save_checksum_ok(save_global_image_chunks) != 0) {
                ent = (SaveChunk *)(save_global_image_chunks + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        u8 *d = ent->d;
                        old_save_bonus_record.f48 |= 0x80;
                        if (d[0x29] != 0) { old_save_bonus_record.f48 |= 2; memory_card_state.c[memory_card_state.f14C].f1C++; }
                        if (d[0x1D] != 0) { old_save_bonus_record.f48 |= 4; memory_card_state.c[memory_card_state.f14C].f1C++; }
                        if (d[0x25] != 0) { old_save_bonus_record.f48 |= 8; memory_card_state.c[memory_card_state.f14C].f1C++; }
                        if (d[0x2D] != 0) { old_save_bonus_record.f48 |= 0x10; memory_card_state.c[memory_card_state.f14C].f1C++; }
                        if (d[0x1C] != 0) { old_save_bonus_record.f48 |= 0x20; memory_card_state.c[memory_card_state.f14C].f1C++; }
                        break;
                    }
                    ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            memory_card_state.f160++;
        } else {
            memory_card_state.f160 = (memory_card_state.f160 / 5 + 1) * 5;
        }
        memory_card_state.f15C = 0x1D;
        memory_card_state.f154 = 0;
        break;
    }
}
/* localdecomp:end func_0039C410 */
