#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L03_00321C80 */
typedef struct S_00322160 {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x24];
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    u8 pad54[0x10];
    s32 f64;
    u16 f68;
} S_00322160;

typedef struct PhoenixStoryMoby {
    u8 pad0[0x68];
    S_00322160 *f68;
} PhoenixStoryMoby;

extern s32 D_00142C10[];
__asm__(".extern D_00142C10, 16");
extern u8 story_flags_us[];
__asm__(".extern D_001426E0, 16");
extern s16 armor_worn_us[];
__asm__(".extern D_001426A0, 16");
typedef struct HelpSlotCounts {
    u8 pad0[0x30]; u16 f30; u8 pad32[0x16]; u16 f48; u8 pad4A[0xA]; u16 f54;
    u8 pad56[0xA]; u16 f60; u8 pad62[0x2E]; u16 f90; u8 pad92[0xA]; u16 f9C; u8 pad9E[0xA]; u16 fA8;
    u8 padAA[0x156]; u32 f200; u8 pad204[0x630]; u16 f834;
} HelpSlotCounts;
extern HelpSlotCounts help_slots_us;
extern u16 D_001A7D00[];
__asm__(".extern D_001A7D00, 16");
extern u8 hero_position_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 vidcomic_issue_1_available_us;
__asm__(".extern D_001D554F, 16");
extern u8 vidcomic_issue_2_available_us[3];
__asm__(".extern D_001D5550, 16");
extern u8 D_001D5588;
__asm__(".extern D_001D5588, 16");
extern void help_show(s32, s32);
extern void help_queue_add(s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_00399F90(void);

void phoenix_area_help_update_us(void *arg) {
    PhoenixStoryMoby *a = arg;
    S_00322160 *p = a->f68;
    s32 i;
    u8 *q;

    if (D_00142C10[0] & 0x10000) {
        p->f68++;
        if ((s16)p->f68 >= 0x385) {
            if (!(help_slots_us.f200 & (1 << level_current_us)) && D_001A7D00[0] == 0) {
                help_show(0xB87, 0x2A);
            }
        }
        if (help_slots_us.f90 == 0 && vidcomic_issue_1_available_us == 0) {
            if (func_0037E0F0(hero_position_us, p->f10, 0)) {
                help_show(0xA1F, 0xC);
            }
        }
        if (help_slots_us.fA8 == 0) {
            if (func_0037E0F0(hero_position_us, p->f48, 0)) {
                help_show(0xA21, 0xE);
            }
        }
    }
    if (help_slots_us.f834 == 0) {
        if (func_0037E0F0(hero_position_us, p->f44, 0)) {
            help_show(0xEF5, 0xAF);
        }
    }
    if (help_slots_us.f9C == 0) {
        if (func_0037E0F0(hero_position_us, p->f8, 0)) {
            help_show(0xA20, 0xD);
        }
    }
    if (help_slots_us.f54 == 0) {
        if (func_0037E0F0(hero_position_us, p->f14, 0)) {
            help_show(0xA1A, 7);
        }
    }
    if (help_slots_us.f48 == 0) {
        if (func_0037E0F0(hero_position_us, p->f18, 0)) {
            help_show(0xA19, 6);
        }
    }
    if (help_slots_us.f30 == 0) {
        if (func_0037E0F0(hero_position_us, p->f1C, 0)) {
            help_show(0xA17, 4);
        }
    }
    if (func_0037E0F0(hero_position_us, p->f50, 0)) {
        for (i = 0; i < 3; i++) {
            s32 u = (u32)i < 8;

            q = (u8 *)((s32)vidcomic_issue_2_available_us + i);
            if (!u) {
                if (!*q) {
                    continue;
                }
            } else {
                if (!(((story_flags_us[0x76] >> i) ^ 1) & 1)) continue;
                if (!*q) {
                    continue;
                }
            }
            do {
                switch (i) {
                case 0:
                    break;
                case 1:
                    help_show(0x1602, 0x136);
                    break;
                case 2:
                    help_show(0x1603, 0x137);
                    break;
                }
            } while (0);
            if (u) {
                story_flags_us[0x76] |= 1 << i;
            }
            func_00399F90();
        }
    }
    if ((story_flags_us[0x3E] & 8) && !(story_flags_us[0x75] & 8) && armor_worn_us[0] < 3) {
        if ((&D_001D5588)[8]) {
            if (func_0037E0F0(hero_position_us, p->f4C, 0)) {
                story_flags_us[0x75] |= 8;
                func_00399F90();
                help_show(0xC9A, 0x5D);
                help_queue_add(0x15FB, 0x132);
            }
        }
    }
    if (story_flags_us[9]) {
        if (help_slots_us.f60 == 0) {
            if (func_0037E0F0(hero_position_us, p->f64, 0)) {
                help_show(0xA1B, 8);
            }
        }
    }
}
/* localdecomp:end func_L03_00321C80 */
