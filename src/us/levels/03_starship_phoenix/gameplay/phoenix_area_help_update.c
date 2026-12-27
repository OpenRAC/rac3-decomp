#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L03_00321C80 */


extern s32 D_00142C10[];
__asm__(".extern D_00142C10, 16");
extern u8 story_flags_us[];
__asm__(".extern D_001426E0, 16");
extern s16 armor_worn_us[];
__asm__(".extern D_001426A0, 16");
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
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void objectives_refresh_all_us(void);

/* Shows the area help messages: each plays when the hero is inside its cuboid and its help slot
   has not been shown yet. */
void phoenix_area_help_update_us(void *arg) {
    struct Moby *a = arg;
    PhoenixAreaHelpUpdateView *p = a->pvar;
    s32 i;
    u8 *q;

    if (D_00142C10[0] & 0x10000) {
        p->counter++;
        if ((s16)p->counter >= 0x385) {
            if (!(help_slots_us.unk_200 & (1 << level_current_us)) && D_001A7D00[0] == 0) {
                help_show(0xB87, 0x2A);
            }
        }
        if (help_slots_us.unk_90 == 0 && vidcomic_issue_1_available_us == 0) {
            if (point_in_cuboid_us(hero_position_us, p->cuboid_index2, 0)) {
                help_show(0xA1F, 0xC);
            }
        }
        if (help_slots_us.unk_A8 == 0) {
            if (point_in_cuboid_us(hero_position_us, p->unk_48, 0)) {
                help_show(0xA21, 0xE);
            }
        }
    }
    if (help_slots_us.unk_834 == 0) {
        if (point_in_cuboid_us(hero_position_us, p->unk_44, 0)) {
            help_show(0xEF5, 0xAF);
        }
    }
    if (help_slots_us.unk_9C == 0) {
        if (point_in_cuboid_us(hero_position_us, p->cuboid_index, 0)) {
            help_show(0xA20, 0xD);
        }
    }
    if (help_slots_us.unk_54 == 0) {
        if (point_in_cuboid_us(hero_position_us, p->cuboid_index3, 0)) {
            help_show(0xA1A, 7);
        }
    }
    if (help_slots_us.unk_48 == 0) {
        if (point_in_cuboid_us(hero_position_us, p->cuboid_index4, 0)) {
            help_show(0xA19, 6);
        }
    }
    if (help_slots_us.unk_30 == 0) {
        if (point_in_cuboid_us(hero_position_us, p->cuboid_index5, 0)) {
            help_show(0xA17, 4);
        }
    }
    if (point_in_cuboid_us(hero_position_us, p->unk_50, 0)) {
        for (i = 0; i < 3; i++) {
            s32 u = (u32)i < 8;

            q = (vidcomic_issue_2_available_us + i);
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
            objectives_refresh_all_us();
        }
    }
    if ((story_flags_us[0x3E] & 8) && !(story_flags_us[0x75] & 8) && armor_worn_us[0] < 3) {
        if ((&D_001D5588)[8]) {
            if (point_in_cuboid_us(hero_position_us, p->unk_4C, 0)) {
                story_flags_us[0x75] |= 8;
                objectives_refresh_all_us();
                help_show(0xC9A, 0x5D);
                help_queue_add(0x15FB, 0x132);
            }
        }
    }
    if (story_flags_us[9]) {
        if (help_slots_us.unk_60 == 0) {
            if (point_in_cuboid_us(hero_position_us, p->unk_64, 0)) {
                help_show(0xA1B, 8);
            }
        }
    }
}
/* localdecomp:end func_L03_00321C80 */
