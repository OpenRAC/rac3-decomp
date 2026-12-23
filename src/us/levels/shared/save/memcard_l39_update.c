#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A61D8 (src/levels/shared/L39_005A61D8.c) */
/* localdecomp:start func_L39_005A43D8 */
/* The memory-card state machine (the frontbin's func_0039C410 with four more states, 32 to 35,
   and rac2's func_00298F00). Needs @ps2as: retail builds `current_level_mp_us`'s address with lui/addiu although
   gcc treats the sized word as small data (Ps2EeAs learns the size only at the end of the file),
   which keeps it one insn until reload and gives the 0x258 chain $v0 in state 23. In a run of
   independent zero stores sched1 emits the last first, so the source order is state, cur, busy
   (and sub before index in states 32 and 34). */
extern struct { u8 pad[0x64C]; s32 f64C; s32 pad650[4]; s32 f660; s32 f664; } mp_disc_directory_level_us;
extern s32 display_list_tail_reserve_mp();
extern void func_L39_005A6EB0(void);
extern u8 mp_save_global_sections_us[], mp_save_level_sections_us[];
typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20;   s32 f24;   s32 f28;   s32 f2C;   s32 f30;
    u8 p34[0x18]; s32 f4C; u8 p50[0x18]; s32 f68; u8 p6C[0x18]; s32 f84; u8 p88[0x18];
} MemcardPortState;
typedef struct {
    MemcardPortState c[2];
    s32 f140, f144, f148, f14C, f150, f154, f158, f15C, f160, f164, f168, f16C, f170, f174, f178, f17C, f180, f184, f188;
} MemcardState;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } MemcardDirEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } MemcardRecord;
typedef struct { u8 p0[0x48]; s32 f48; } MemcardUnlockState;
extern MemcardState mp_memcard_block_us;
extern MemcardUnlockState mp_card_unlock_state_us;
extern MemcardDirEntry mp_card_dir_entries_us[];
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
extern s32 func_0013B838(s32, s32 *, s32 *);
extern s32 func_0013B958(s32, s32, s32 *, s32 *, s32 *);
extern s32 func_0013BC30(s32, s32);
extern s32 func_0013BE30(s32, s32);
extern s32 func_0013BAD8(s32, s32, char *, s32, s32, void *);
extern s32 func_0011D534(s32, s32, s32);
extern s32 func_001205B0(u8 *, char *);
extern s32 func_00120B70(u8 *, char *, s32);
extern void func_001206F4();
extern s32 func_00120048();
extern s32 func_0013B1F8(s32, s32, char *, s32);
extern s32 func_0013B5A8(s32, void *, s32);
extern s32 func_0013B6C0(s32, void *, s32);
extern s32 func_0013B358(s32);
extern s32 func_0013B320(s32, s32, char *);
extern s32 func_0013BD00(s32, s32, char *);
extern s32 func_0013B418(s32, s32, s32);
extern s32 disc_read_start_mp_us(s32, s32, s32);
extern s32 func_0039E7C8_005A43D8();
extern s32 func_0039E788_005A43D8();
extern void func_L39_005A6A98();
extern s32 func_L39_005A6B50();

/* Runs the memory-card state machine: waits while a card operation is busy, then switches on the
 * current state to check the ports, read directories, restore data and save, using
 * func_L39_005A6A98 (probably FillSaveSlotInfo) and MemcardRestoreData. */
void memcard_l39_update(void) {
    s32 found[4];
    char path[0x40];
    s32 t;

    if (mp_memcard_block_us.f154 != 0) {
        mp_memcard_block_us.f154 = func_0013B838(1, &mp_memcard_block_us.f140, &mp_memcard_block_us.f144) == 0;
        return;
    }
    mp_memcard_block_us.f154 = 1;
    switch (mp_memcard_block_us.f15C) {
    case 0:
        if ((u32)mp_memcard_block_us.f180 >= 2) mp_memcard_block_us.f180 = 0;
        if (func_0013B958(mp_memcard_block_us.c[mp_memcard_block_us.f180].port, mp_memcard_block_us.c[mp_memcard_block_us.f180].slot, &mp_memcard_block_us.c[mp_memcard_block_us.f180].type, &mp_memcard_block_us.c[mp_memcard_block_us.f180].free, &mp_memcard_block_us.c[mp_memcard_block_us.f180].f14) == 0) mp_memcard_block_us.f15C = 1;
        break;
    case 1:
        if (mp_memcard_block_us.f144 != 0) {
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f18 = -4;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f10 = mp_memcard_block_us.f144;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f24 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f20 = 0;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f30 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f4C = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f68 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f84 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f180].f1C = 0;
        }
        mp_memcard_block_us.f180++;
        if (mp_memcard_block_us.f168 < mp_memcard_block_us.f180 && mp_memcard_block_us.f164 >= 0) {
            mp_memcard_block_us.f15C = 2;
            if (mp_memcard_block_us.f168 >= 0) {
                if (mp_memcard_block_us.c[mp_memcard_block_us.f168].f10 == 0 || mp_memcard_block_us.f164 == 0x18) {
                    mp_memcard_block_us.f14C = mp_memcard_block_us.f168;
                    mp_memcard_block_us.f15C = mp_memcard_block_us.f164;
                    mp_memcard_block_us.f16C = 0;
                } else {
                    mp_memcard_block_us.f16C = 0x271A;
                }
            } else {
                mp_memcard_block_us.f16C = 0x271A;
            }
            mp_memcard_block_us.f164 = -1;
            mp_memcard_block_us.f168 = -1;
        } else {
            if (mp_memcard_block_us.f180 < 2) mp_memcard_block_us.f15C = 0; else mp_memcard_block_us.f15C = 2;
            mp_memcard_block_us.f154 = 0;
        }
        break;
    case 2:
        mp_memcard_block_us.f184++;
        if (mp_memcard_block_us.f164 >= 0 || mp_memcard_block_us.f184 > 10) {
            mp_memcard_block_us.f184 = 0;
            mp_memcard_block_us.f180 = 0;
            mp_memcard_block_us.f15C = 0;
        }
        mp_memcard_block_us.f154 = 0;
        break;
    case 3:
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f14 == 0) {
            if (func_0013BC30(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot) == 0) mp_memcard_block_us.f15C = 4;
        } else {
            mp_memcard_block_us.f154 = 0;
            mp_memcard_block_us.f15C = 2;
        }
        break;
    case 4:
        if (mp_memcard_block_us.f144 != 0) {
            mp_memcard_block_us.f16C = 1;
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        mp_memcard_block_us.f15C = 0;
        mp_memcard_block_us.f14C = 0;
        mp_memcard_block_us.f154 = 0;
        break;
    case 5:
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f14 == 0) {
            if (func_0013BE30(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot) == 0) mp_memcard_block_us.f15C = 6;
        } else {
            mp_memcard_block_us.f154 = 0;
            mp_memcard_block_us.f15C = 2;
        }
        break;
    case 6:
        if (mp_memcard_block_us.f144 != 0) {
            mp_memcard_block_us.f16C = 2;
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        mp_memcard_block_us.f15C = 0;
        mp_memcard_block_us.f14C = 0;
        mp_memcard_block_us.f154 = 0;
        break;
    case 7:
        if (func_0013BAD8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_search_path_us, 0, 0xB, mp_card_dir_entries_us) == 0) {
            mp_memcard_block_us.f160 = 0;
            mp_memcard_block_us.f15C = 8;
        }
        break;
    case 8:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (mp_memcard_block_us.f144 > 0) {
                s32 i, total, fa, fb, fc, fd, n, total2;
                fa = 0;
                func_0011D534((s32)found, 0, 0x10);
                fb = 0;
                fc = 0;
                fd = 0;
                i = 0;
                total = 0;
                for (; i < mp_memcard_block_us.f144; i++) {
                    MemcardDirEntry *de = &mp_card_dir_entries_us[i];
                    total += (u32)(de->size + 0x3FF) >> 10;
                    if (func_001205B0(mp_card_dir_entries_us[i].name, mp_icon_metadata_filename_us) == 0) fa = 1;
                    if (func_001205B0(mp_card_dir_entries_us[i].name, mp_icon_image_filename_us) == 0) fb = 1;
                    if (func_001205B0(mp_card_dir_entries_us[i].name, mp_padding_filename_us) == 0) fc = 1;
                    if (func_001205B0(mp_card_dir_entries_us[i].name, mp_settings_filename_us) == 0) fd = 1;
                    if (func_00120B70(mp_card_dir_entries_us[i].name, mp_card_save_name_prefix_us, 4) == 0 && func_00120B70(mp_card_dir_entries_us[i].name + 5, mp_card_save_name_suffix_us, 4) == 0) {
                        n = de->name[4] - '0';
                        if (n >= 0) {
                            if (n < 4) found[n] = 1;
                        }
                    }
                }
                total2 = total + 1;
                total = total2 + (mp_memcard_block_us.f144 + 1) / 2;
                if ((total == 0x257 || total == 0x258) && mp_memcard_block_us.f144 == 10 && fa && fb && fc && fd
                    && found[0] && found[1] && found[2] && found[3]) {
                    mp_memcard_block_us.c[mp_memcard_block_us.f14C].f20 = 0;
                    mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -1;
                    mp_memcard_block_us.f160 = 1;
                    mp_memcard_block_us.f154 = 0;
                    break;
                }
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f20 = total;
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
                if (mp_memcard_block_us.f144 == -2) {
                    mp_memcard_block_us.f16C = 3;
                    mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                } else if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
                } else if (mp_memcard_block_us.f144 != -4) {
                    mp_memcard_block_us.f16C = 4;
                    mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                }
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        case 1:
            func_00120048(path, mp_card_slot_path_format_us, 0);
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, path, 1) == 0) mp_memcard_block_us.f160++;
            break;
        case 2:
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                mp_memcard_block_us.f160 = 3;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -7) mp_memcard_block_us.f16C = 0x2710;
                else if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x2711;
                else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x2712;
                else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x2713;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 3;
                else mp_memcard_block_us.f16C = 4;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 3:
            mp_memcard_block_us.f178 = 8;
            if (func_0013B5A8(mp_memcard_block_us.f158, &mp_memcard_block_us.c[mp_memcard_block_us.f14C].f28, 8) == 0) mp_memcard_block_us.f160 = 4;
            break;
        case 4:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 = 0;
                if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f28 != func_0039E6A8_005A43D8(mp_save_global_sections_us)) mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24++;
                if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f2C != func_0039E6A8_005A43D8(mp_save_level_sections_us)) mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24++;
                mp_memcard_block_us.f154 = 0;
                mp_memcard_block_us.f160 = 5;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x2716;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x2711;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x2714;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x2715;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 3;
                    else mp_memcard_block_us.f16C = 4;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 5:
            if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                mp_memcard_block_us.f154 = 0;
                mp_memcard_block_us.f15C = 0x15;
            }
            break;
        }
        break;
    case 9:
        mp_memcard_block_us.f15C = 10;
        mp_memcard_block_us.f188 = 6;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = 0;
    case 10:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].free + mp_memcard_block_us.c[mp_memcard_block_us.f14C].f20 >= 0x258) {
                mp_memcard_block_us.f160 = 1;
            } else {
                mp_memcard_block_us.f16C = 7;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 1:
            if (func_0013B320(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_directory_us) == 0) mp_memcard_block_us.f160 = 2;
            break;
        case 2:
            if (mp_memcard_block_us.f144 == 0 || mp_memcard_block_us.f144 == -4) {
                mp_memcard_block_us.f160 = 3;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 7;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 6;
                else mp_memcard_block_us.f16C = 0xD;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
                mp_memcard_block_us.f154 = 0;
            }
            break;
        case 3: {
            s32 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
            ((void (*)(s32, s32, s32))disc_read_start_mp_us)((s32)ptr, mp_disc_directory_level_us.f660 + mp_disc_directory_level_us.f64C, mp_disc_directory_level_us.f664);
            mp_memcard_block_us.f160 = 4;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        case 4:
            if (D_L39_002257E4[0] == 0) mp_memcard_block_us.f160 = 5;
            mp_memcard_block_us.f154 = 0;
            break;
        case 5: case 9: case 13: case 17: case 22:
            switch (mp_memcard_block_us.f160) {
            case 5: func_001206F4(found, mp_card_icon_info_path_us); break;
            case 9: func_001206F4(found, mp_card_icon_path_us); break;
            case 22: func_001206F4(found, mp_card_padding_path_us); break;
            case 13: func_001206F4(found, mp_card_settings_path_us); break;
            case 17: func_00120048(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18); break;
            }
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 0x203) == 0) {
                mp_memcard_block_us.f158 = -1;
                mp_memcard_block_us.f160++;
            }
            break;
        case 6: case 10: case 14: case 18: case 23:
            if (mp_memcard_block_us.f144 >= 0) {
                s32 *ptr;
                if (mp_memcard_block_us.f158 < 0) mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
                switch (mp_memcard_block_us.f160) {
                case 6:
                    mp_memcard_block_us.f178 = 0x3C4;
                    mp_memcard_block_us.f174 = (s32)ptr + ptr[0];
                    mp_memcard_block_us.f188++;
                    break;
                case 10:
                    mp_memcard_block_us.f178 = ptr[3];
                    mp_memcard_block_us.f174 = (s32)ptr + ptr[2];
                    mp_memcard_block_us.f188 += (mp_memcard_block_us.f178 + 0x3FF) >> 10;
                    break;
                case 23:
                    mp_memcard_block_us.f178 = (0x258 - mp_memcard_block_us.f188) << 10;
                    mp_memcard_block_us.f174 = (s32)&current_level_mp_us;
                    break;
                case 14: {
                    s32 n = func_0039E7C8_005A43D8(mp_card_io_buffer_us, 0, &D_001D7978_sda);
                    mp_memcard_block_us.f174 = (s32)mp_card_io_buffer_us;
                    mp_memcard_block_us.f178 = n;
                    mp_memcard_block_us.f188 += (mp_memcard_block_us.f178 + 0x3FF) >> 10;
                    break;
                }
                case 18: {
                    s32 n = func_0039E6A8_005A43D8(mp_save_global_sections_us);
                    n += func_0039E6A8_005A43D8(mp_save_level_sections_us) * 0x25;
                    mp_memcard_block_us.f178 = n + 8;
                    mp_memcard_block_us.f174 = (s32)ptr + ptr[4];
                    mp_memcard_block_us.f188 += (mp_memcard_block_us.f178 + 0x3FF) >> 10;
                    break;
                }
                }
                if (func_0013B6C0(mp_memcard_block_us.f158, (void *)mp_memcard_block_us.f174, mp_memcard_block_us.f178) == 0) mp_memcard_block_us.f160++;
            } else {
                mp_memcard_block_us.f16C = 0xA;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
                mp_memcard_block_us.f154 = 0;
            }
            break;
        case 7: case 11: case 15: case 19: case 24:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                if (func_0013B358(mp_memcard_block_us.f158) == 0) mp_memcard_block_us.f160++;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0xB;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 8;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 7;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 6;
                    else mp_memcard_block_us.f16C = 0xD;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 8: case 12: case 16: case 20:
            if (mp_memcard_block_us.f144 == 0) {
                mp_memcard_block_us.f160++;
            } else {
                mp_memcard_block_us.f16C = 0xC;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 21:
            if (++mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 < 4) mp_memcard_block_us.f160 = 0x11;
            else mp_memcard_block_us.f160++;
            mp_memcard_block_us.f154 = 0;
            break;
        case 25:
            mp_memcard_block_us.c[mp_memcard_block_us.f14C].f28 = func_0039E6A8_005A43D8(mp_save_global_sections_us);
            mp_memcard_block_us.c[mp_memcard_block_us.f14C].f2C = func_0039E6A8_005A43D8(mp_save_level_sections_us);
            mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -1;
            mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 = 0;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            break;
        }
        break;
    case 11:
        mp_memcard_block_us.f15C = 12;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 = -2;
    case 12:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (func_0013BAD8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_search_path_us, 0, 1, mp_card_dir_entries_us) == 0) mp_memcard_block_us.f160 = 1;
            break;
        case 1:
            if (mp_memcard_block_us.f144 == 1) {
                func_00120048(found, D_L39_00243248, mp_card_directory_us, mp_card_dir_entry_name_us);
                if (func_0013BD00(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found) == 0) mp_memcard_block_us.f160 = 2;
                break;
            }
            if (mp_memcard_block_us.f144 == 0) {
                mp_memcard_block_us.f160 = 3;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x10;
                else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0xF;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0xE;
                else mp_memcard_block_us.f16C = 0x12;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 2:
            if (func_0013BAD8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_search_path_us, 1, 1, mp_card_dir_entries_us) == 0) mp_memcard_block_us.f160 = 1;
            break;
        case 3:
            if (func_0013BD00(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_directory_us) == 0) mp_memcard_block_us.f160 = 4;
            break;
        case 4:
            if (mp_memcard_block_us.f144 != 0) {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -6) mp_memcard_block_us.f16C = 0x11;
                else if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x10;
                else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0xF;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0xE;
                else mp_memcard_block_us.f16C = 0x12;
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        break;
    case 21:
        mp_memcard_block_us.f15C = 0x16;
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1A = -1;
        mp_memcard_block_us.f150 = 0;
        break;
    case 22:
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1A++;
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1A < 4) {
            mp_memcard_block_us.f160 = 0;
            mp_memcard_block_us.f15C = 0x17;
        } else {
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
        }
        break;
    case 13:
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 < 0) {
            mp_memcard_block_us.f16C = 0x13;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        mp_memcard_block_us.f150 = 0;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.f15C = 14;
    case 14:
    case 23:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (mp_memcard_block_us.f15C == 0x17) func_00120048(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1A);
            else func_00120048(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18);
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 1) == 0) mp_memcard_block_us.f160++;
            break;
        case 1:
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                mp_memcard_block_us.f160 = 2;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -7) mp_memcard_block_us.f16C = 0x14;
                else if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x15;
                else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x16;
                else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x17;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x18;
                else mp_memcard_block_us.f16C = 0x1C;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 2:
            mp_memcard_block_us.f178 = 8;
            if (func_0013B5A8(mp_memcard_block_us.f158, &mp_memcard_block_us.c[mp_memcard_block_us.f14C].f28, 8) == 0) mp_memcard_block_us.f160 = 3;
            break;
        case 3:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                mp_memcard_block_us.f154 = 0;
                mp_memcard_block_us.f160 = 4;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x1B;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x15;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x19;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x1A;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x18;
                    else mp_memcard_block_us.f16C = 0x1C;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 4:
            mp_memcard_block_us.f178 = mp_memcard_block_us.c[mp_memcard_block_us.f14C].f28;
            if (func_0013B5A8(mp_memcard_block_us.f158, mp_card_io_buffer_us, mp_memcard_block_us.f178) == 0) mp_memcard_block_us.f160 = 5;
            break;
        case 5:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                if (mp_memcard_block_us.f15C == 0x17) {
                    func_L39_005A6A98(mp_card_io_buffer_us, mp_memcard_block_us.f14C, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1A);
                    mp_memcard_block_us.f160 = 8;
                } else {
                    mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 = ((s32 (*)())func_L39_005A6B50)(mp_card_io_buffer_us, mp_card_io_buffer_us + mp_memcard_block_us.f144, 0, mp_save_global_sections_us);
                    mp_memcard_block_us.f160 = 6;
                }
                mp_memcard_block_us.f154 = 0;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x1B;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x15;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x19;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x1A;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x18;
                    else mp_memcard_block_us.f16C = 0x1C;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 6:
            mp_memcard_block_us.f178 = mp_memcard_block_us.c[mp_memcard_block_us.f14C].f2C;
            if (func_0013B5A8(mp_memcard_block_us.f158, mp_card_record_buffer_us, mp_memcard_block_us.f178) == 0) mp_memcard_block_us.f160 = 7;
            break;
        case 7:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 += ((s32 (*)())func_L39_005A6B50)(mp_card_record_buffer_us, mp_card_record_buffer_us + mp_memcard_block_us.f144, mp_memcard_block_us.f150, mp_save_level_sections_us);
                mp_memcard_block_us.f150++;
                if (mp_memcard_block_us.f150 < 0x25) mp_memcard_block_us.f160 = 6;
                else mp_memcard_block_us.f160 = 8;
                mp_memcard_block_us.f154 = 0;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x1B;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x15;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x19;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x1A;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x18;
                    else mp_memcard_block_us.f16C = 0x1C;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 8:
            if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                if (mp_memcard_block_us.f15C == 0x17) {
                    mp_memcard_block_us.f154 = 0;
                    mp_memcard_block_us.f15C = 0x16;
                } else {
                    func_L39_005A6EB0();
                    if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 != 0) mp_memcard_block_us.f16C = 0x1C;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                }
            }
            break;
        }
        break;
    case 15:
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 != 0) {
            mp_memcard_block_us.f16C = 0x2717;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 < 0) {
            mp_memcard_block_us.f16C = 0x1D;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.f15C = 0x10;
    case 16:
        switch (mp_memcard_block_us.f160) {
        case 0:
            func_00120048(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18);
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 2) == 0) mp_memcard_block_us.f160 = 1;
            break;
        case 1:
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                mp_memcard_block_us.f160 = 2;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 == -7) mp_memcard_block_us.f16C = 0x1E;
                else if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x1F;
                else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x20;
                else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x21;
                else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x22;
                else mp_memcard_block_us.f16C = 0x26;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            mp_memcard_block_us.f154 = 0;
            break;
        case 2:
            if (func_0013B418(mp_memcard_block_us.f158, 8, 0) == 0) mp_memcard_block_us.f160 = 3;
            break;
        case 3:
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f160 = 4;
            } else if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                mp_memcard_block_us.f16C = 0x26;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
                mp_memcard_block_us.f154 = 0;
            }
            break;
        case 4:
            if (func_0013B6C0(mp_memcard_block_us.f158, mp_card_io_buffer_us, func_0039E6A8_005A43D8(mp_save_global_sections_us)) == 0) mp_memcard_block_us.f160 = 5;
            break;
        case 5:
            if (mp_memcard_block_us.f144 == func_0039E6A8_005A43D8(mp_save_global_sections_us)) {
                mp_memcard_block_us.f160 = 6;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x25;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x1F;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x23;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x24;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x22;
                    else mp_memcard_block_us.f16C = 0x26;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 6:
            if (func_0013B418(mp_memcard_block_us.f158, mp_memcard_block_us.c[0].f28 + 8 + mp_memcard_block_us.f150 * mp_memcard_block_us.c[0].f2C, 0) == 0) mp_memcard_block_us.f160 = 7;
            break;
        case 7:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.c[0].f28 + 8 + mp_memcard_block_us.f150 * mp_memcard_block_us.c[0].f2C) {
                mp_memcard_block_us.f160 = 8;
            } else if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
                mp_memcard_block_us.f154 = 0;
            }
            break;
        case 8:
            if (func_0013B6C0(mp_memcard_block_us.f158, mp_card_record_buffer_us, func_0039E6A8_005A43D8(mp_save_level_sections_us)) == 0) mp_memcard_block_us.f160 = 9;
            break;
        case 9:
            if (mp_memcard_block_us.f144 == func_0039E6A8_005A43D8(mp_save_level_sections_us)) {
                mp_memcard_block_us.f160 = 0xA;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0x25;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -5) mp_memcard_block_us.f16C = 0x1F;
                    else if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x23;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x24;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x18;
                    else mp_memcard_block_us.f16C = 0x1C;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 10:
            if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
            }
            break;
        }
        break;
    case 17: {
        s32 *ptr;
        ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
        ((void (*)(s32, s32, s32))disc_read_start_mp_us)((s32)ptr, mp_disc_directory_level_us.f660 + mp_disc_directory_level_us.f64C, mp_disc_directory_level_us.f664);
        mp_memcard_block_us.f160 = 0x12;
        mp_memcard_block_us.f154 = 0;
        break;
    }
    case 18:
        if (D_L39_002257E4[0] == 0) {
            s32 *ptr;
            ((s32 (*)())display_list_tail_reserve_mp)(mp_disc_directory_level_us.f664 << 11, &ptr);
            mp_memcard_block_us.f160 = 0x13;
            mp_memcard_block_us.f174 = (s32)ptr + ptr[4];
        }
        mp_memcard_block_us.f154 = 0;
        break;
    case 19:
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 != 0) {
            mp_memcard_block_us.f16C = 0x2718;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        if (mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18 < 0) {
            mp_memcard_block_us.f16C = 0x27;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        mp_memcard_block_us.f150 = 0;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.f15C = 0x14;
    case 20:
        switch (mp_memcard_block_us.f160) {
        case 0:
            func_00120048(found, mp_card_slot_path_format_us, mp_memcard_block_us.c[mp_memcard_block_us.f14C].f18);
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 2) == 0) mp_memcard_block_us.f160 = 1;
            break;
        case 1:
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                t = func_0039E6A8_005A43D8(mp_save_global_sections_us);
                t += func_0039E6A8_005A43D8(mp_save_level_sections_us) * 0x25;
                mp_memcard_block_us.f178 = t + 8;
                if (func_0013B6C0(mp_memcard_block_us.f158, (void *)mp_memcard_block_us.f174, mp_memcard_block_us.f178) == 0) mp_memcard_block_us.f160 = 2;
            } else {
                mp_memcard_block_us.f16C = 0x2B;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                mp_memcard_block_us.f15C = 0;
                mp_memcard_block_us.f14C = 0;
                mp_memcard_block_us.f154 = 0;
            }
            break;
        case 2:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                if (func_0013B358(mp_memcard_block_us.f158) == 0) mp_memcard_block_us.f160 = 3;
            } else {
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
                if (mp_memcard_block_us.f144 >= 0) {
                    mp_memcard_block_us.f16C = 0xB;
                    if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                        mp_memcard_block_us.f15C = 0;
                        mp_memcard_block_us.f14C = 0;
                        mp_memcard_block_us.f154 = 0;
                    }
                } else {
                    if (mp_memcard_block_us.f144 == -4) mp_memcard_block_us.f16C = 0x28;
                    else if (mp_memcard_block_us.f144 == -3) mp_memcard_block_us.f16C = 0x29;
                    else if (mp_memcard_block_us.f144 == -2) mp_memcard_block_us.f16C = 0x2A;
                    else mp_memcard_block_us.f16C = 0x2D;
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
            }
            break;
        case 3:
            if (mp_memcard_block_us.f144 != 0) {
                mp_memcard_block_us.f16C = 0x2C;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        break;
    case 32:
        mp_memcard_block_us.f15C = 33;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.f150 = 0;
    case 33:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_settings_path_us, 1) == 0) {
                mp_memcard_block_us.f160 = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_us.f144 >= 0) {
                s32 n;

                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                mp_memcard_block_us.f174 = (s32)mp_card_io_buffer_us;
                n = func_0039E6A8_005A43D8(&D_001D7978_sda);
                mp_memcard_block_us.f178 = n;
                if (func_0013B5A8(mp_memcard_block_us.f158, (void *)mp_memcard_block_us.f174, n) == 0) {
                    mp_memcard_block_us.f160 = 2;
                }
                break;
            }
            mp_memcard_block_us.f16C = 0x2E;
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        case 2:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                    mp_memcard_block_us.f160 = 3;
                }
                break;
            }
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f16C = 0x2F;
                if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
                break;
            }
            if (mp_memcard_block_us.f144 == -5) {
                mp_memcard_block_us.f16C = 0x30;
            } else if (mp_memcard_block_us.f144 == -4) {
                mp_memcard_block_us.f16C = 0x31;
            } else if (mp_memcard_block_us.f144 == -3) {
                mp_memcard_block_us.f16C = 0x32;
            } else if (mp_memcard_block_us.f144 == -2) {
                mp_memcard_block_us.f16C = 0x33;
            } else {
                mp_memcard_block_us.f16C = 0x34;
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        case 3:
            if (mp_memcard_block_us.f144 != 0) {
                mp_memcard_block_us.f16C = 0x35;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            } else {
                mp_memcard_block_us.c[mp_memcard_block_us.f14C].f24 = func_L39_005A6B50(mp_card_io_buffer_us, mp_card_io_buffer_us + mp_memcard_block_us.f178, 0, &D_001D7978_sda);
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        break;

    case 34:
        mp_memcard_block_us.f15C = 35;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.f150 = 0;
    case 35:
        switch (mp_memcard_block_us.f160) {
        case 0:
            if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, mp_card_settings_path_us, 2) == 0) {
                mp_memcard_block_us.f160 = 1;
            }
            break;
        case 1:
            if (mp_memcard_block_us.f144 >= 0) {
                s32 n;

                mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
                n = func_0039E6A8_005A43D8(&D_001D7978_sda) + 8;
                mp_memcard_block_us.f178 = n;
                if (func_0013B6C0(mp_memcard_block_us.f158, (void *)mp_memcard_block_us.f174, n) == 0) {
                    mp_memcard_block_us.f160 = 2;
                }
                break;
            }
            mp_memcard_block_us.f16C = 0x36;
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        case 2:
            if (mp_memcard_block_us.f144 == mp_memcard_block_us.f178) {
                if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                    mp_memcard_block_us.f160 = 3;
                }
                break;
            }
            mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            if (mp_memcard_block_us.f144 >= 0) {
                mp_memcard_block_us.f16C = 0x37;
                if (func_0013B358(mp_memcard_block_us.f158) == 0) {
                    mp_memcard_block_us.f15C = 0;
                    mp_memcard_block_us.f14C = 0;
                    mp_memcard_block_us.f154 = 0;
                }
                break;
            }
            if (mp_memcard_block_us.f144 == -4) {
                mp_memcard_block_us.f16C = 0x38;
            } else if (mp_memcard_block_us.f144 == -3) {
                mp_memcard_block_us.f16C = 0x39;
            } else if (mp_memcard_block_us.f144 == -2) {
                mp_memcard_block_us.f16C = 0x3A;
            } else {
                mp_memcard_block_us.f16C = 0x3B;
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        case 3:
            if (mp_memcard_block_us.f144 != 0) {
                mp_memcard_block_us.f16C = 0x3C;
                mp_memcard_block_us.f170 = mp_memcard_block_us.f14C;
            }
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
            break;
        }
        break;
    case 24:
        mp_memcard_block_us.f15C = 0x19;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C = 1;
    case 25: {
        s32 q = mp_memcard_block_us.f160 / 5;
        s32 m = mp_memcard_block_us.f160 % 5;
        switch (q) {
        case 0: func_00120048(found, D_L39_00243250, m); break;
        case 1: func_00120048(found, D_L39_00243270, m); break;
        case 2: func_00120048(found, mp_explosion_second_colours, m); break;
        case 3: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block_us.f15C = 0x1C;
            mp_memcard_block_us.f154 = 0;
        } else if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 1) == 0) {
            mp_memcard_block_us.f15C = 0x1A;
        }
        break;
    }
    case 26:
        if (mp_memcard_block_us.f144 >= 0) {
            mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
            if (func_0013B5A8(mp_memcard_block_us.f158, mp_card_io_buffer_us, 0x2800) == 0) mp_memcard_block_us.f15C = 0x1B;
        } else {
            mp_memcard_block_us.f154 = 0;
            mp_memcard_block_us.f15C = 0x19;
            mp_memcard_block_us.f160 = (mp_memcard_block_us.f160 / 5 + 1) * 5;
        }
        break;
    case 27:
        if (mp_memcard_block_us.f144 >= 0x2800) {
            MemcardRecord *ent;
            if (func_0013B358(mp_memcard_block_us.f158) != 0) return;
            if (func_0039E788_005A43D8(mp_unlock_record_buffer_us) != 0) {
                ent = (MemcardRecord *)(mp_unlock_record_buffer_us + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        mp_card_unlock_state_us.f48 |= 0x40;
                        if (ent->d[0x1F] != 0) {
                            mp_card_unlock_state_us.f48 |= 1;
                            mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++;
                        }
                        break;
                    }
                    ent = (MemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_us.f160++;
        } else {
            mp_memcard_block_us.f160 = (mp_memcard_block_us.f160 / 5 + 1) * 5;
        }
        mp_memcard_block_us.f15C = 0x19;
        mp_memcard_block_us.f154 = 0;
        break;
    case 28:
        mp_memcard_block_us.f15C = 0x1D;
        mp_memcard_block_us.f160 = 0;
        mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++;
    case 29:
        switch (mp_memcard_block_us.f160 / 5) {
        case 0: func_00120048(found, D_L39_002432B0_005A43D8, mp_memcard_block_us.f160 % 4); break;
        case 1: func_00120048(found, D_L39_002432D0, mp_memcard_block_us.f160 % 4); break;
        case 2: func_00120048(found, D_L39_002432F0, mp_memcard_block_us.f160 % 4); break;
        case 3: func_00120048(found, D_L39_00243310, mp_memcard_block_us.f160 % 4); break;
        case 4: *(u8 *)found = 0; break;
        }
        if (*(u8 *)found == 0) {
            mp_memcard_block_us.f15C = 0;
            mp_memcard_block_us.f14C = 0;
            mp_memcard_block_us.f154 = 0;
        } else if (func_0013B1F8(mp_memcard_block_us.c[mp_memcard_block_us.f14C].port, mp_memcard_block_us.c[mp_memcard_block_us.f14C].slot, (char *)found, 1) == 0) {
            mp_memcard_block_us.f15C = 0x1E;
        }
        break;
    case 30:
        if (mp_memcard_block_us.f144 >= 0) {
            mp_memcard_block_us.f158 = mp_memcard_block_us.f144;
            if (func_0013B5A8(mp_memcard_block_us.f158, mp_card_io_buffer_us, 0x2800) == 0) mp_memcard_block_us.f15C = 0x1F;
        } else {
            mp_memcard_block_us.f154 = 0;
            mp_memcard_block_us.f15C = 0x1D;
            mp_memcard_block_us.f160 = (mp_memcard_block_us.f160 / 5 + 1) * 5;
        }
        break;
    case 31:
        if (mp_memcard_block_us.f144 >= 0x2800) {
            MemcardRecord *ent;
            if (func_0013B358(mp_memcard_block_us.f158) != 0) return;
            if (func_0039E788_005A43D8(mp_unlock_record_buffer_us) != 0) {
                ent = (MemcardRecord *)(mp_unlock_record_buffer_us + 8);
                while (ent->type != -1) {
                    if (ent->type == 10) {
                        u8 *d = ent->d;
                        mp_card_unlock_state_us.f48 |= 0x80;
                        if (d[0x29] != 0) { mp_card_unlock_state_us.f48 |= 2; mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++; }
                        if (d[0x1D] != 0) { mp_card_unlock_state_us.f48 |= 4; mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++; }
                        if (d[0x25] != 0) { mp_card_unlock_state_us.f48 |= 8; mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++; }
                        if (d[0x2D] != 0) { mp_card_unlock_state_us.f48 |= 0x10; mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++; }
                        if (d[0x1C] != 0) { mp_card_unlock_state_us.f48 |= 0x20; mp_memcard_block_us.c[mp_memcard_block_us.f14C].f1C++; }
                        break;
                    }
                    ent = (MemcardRecord *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                }
            }
            mp_memcard_block_us.f160++;
        } else {
            mp_memcard_block_us.f160 = (mp_memcard_block_us.f160 / 5 + 1) * 5;
        }
        mp_memcard_block_us.f15C = 0x1D;
        mp_memcard_block_us.f154 = 0;
        break;
    }
}
/* localdecomp:end func_L39_005A43D8 */
