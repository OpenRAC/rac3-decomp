#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_help_trigger_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_00313B38 */

extern FloranaHelpUsageView usage_records;
__asm__(".extern D_001A7C10, 16");
extern struct HeroPosition hero_position;
__asm__(".extern D_001A4C60, 16");
extern FloranaHelpShownView help_slots;
__asm__(".extern D_001A7E18, 16");
extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern s32 area_deaths[][16];
__asm__(".extern D_001C5290, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 play_time_ticks;
__asm__(".extern D_001D4C38, 16");
extern s32 play_time_ticks_sda;
__asm__(".extern D_001D4C38_sda, 4");
extern u8 level_visited;
__asm__(".extern D_001D5570, 16");
extern f32 florana_skill_point_drop_allowance;
__asm__(".extern D_L02_001DFAC0, 16");

extern void moby_set_state(void *, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);
extern s32 timer_tick(void *);
extern s32 points_within_radius(void *, void *, f32);
extern void skill_point_award(s32);

/* Update of the level 2 helper moby that watches which cuboid the hero is in and asks for the
   matching help messages (some only after two deaths in an area, or not too soon after the last
   time). It also probably awards skill point 1 for getting through a section without a tracked
   value dropping. */
void florana_help_trigger_update(struct Moby *moby) {
    FloranaHelpTriggerVars *pvars = moby->pvar;
    s32 now;
    u32 last_shown;
    f32 bonus;
    f32 spot[4] __attribute__((aligned(16)));
    f32 tracked_total;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        pvars->unk_3C = 0;
        pvars->timer3 = 0;
        pvars->timer = 100;
        pvars->timer2 = 150;
        pvars->timer4 = 100;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (usage_records.unk_3C < 2 && point_in_cuboid(&hero_position, pvars->cuboid_index, 0)) {
            if (pvars->counter < 100) pvars->counter++;
            if (pvars->counter > 0x32) {
                if (hero_camera_allowed()) {
                    if (help_slots.unk_66C == 0) help_show(0xCE0, 0x89);
                } else {
                    if (help_slots.unk_1C8 == 0) help_show(0xB83, 0x26);
                }
            }
        }
        if (usage_records.unk_30 < 2 && point_in_cuboid(&hero_position, pvars->cuboid_index2, 0)) {
            if (hero_camera_allowed()) {
                if (help_slots.unk_678 == 0) help_show(0xCE1, 0x8A);
            } else {
                if (help_slots.unk_1D4 == 0) help_show(0xB84, 0x27);
            }
        }
        if (usage_records.unk_18 < 2 && point_in_cuboid(&hero_position, pvars->cuboid_index4, 0)) {
            if (hero_position.unk_1298 == 3) {
                if (!(help_slots.unk_1058 & (1 << level_current))) help_show(0x1863, 0x15C);
            } else {
                if (!(help_slots.unk_1E8 & (1 << level_current))) help_show(0xB85, 0x28);
            }
        }
        if (point_in_cuboid(&hero_position, pvars->cuboid_index3, 0)) {
            if (timer_tick(&pvars->timer3)) {
                now = (play_time_ticks_sda * 5 + 2) / 6;
                last_shown = help_slots.last_shown;
                if ((u32)(now - last_shown) > 0x384 || last_shown == 0) help_show(0xB42, 0x16);
                else if (last_shown < now) help_slots.last_shown = now;
            }
        }
        if (point_in_cuboid(&hero_position, pvars->cuboid_index5, 0)) {
            help_slots.unk_108 = 0xFFFF;
            if (timer_tick(&pvars->timer)) {
                if (!(help_slots.unk_E0 & (1 << level_current_sda))) help_show(0xA49, 0x12);
            }
        }
        if (hero.state == 0x76) help_slots.unk_D8 = 0xFFFF;
        if (point_in_cuboid(&hero.pos, pvars->unk_28, 0)) {
            if (timer_tick(&pvars->timer2)) {
                if (!(help_slots.unk_C74 & (1 << level_current))) help_show(0x1407, 0x109);
            }
        }
        if (point_in_cuboid(&hero_position, pvars->cuboid_index4, 0)) help_slots.unk_C6C = 0xFFFF;
        point_in_cuboid(&hero_position, pvars->unk_40, 0);
        point_in_cuboid(&hero_position, pvars->unk_14, 0);
        if (help_slots.unk_1A4 == 0 && hero_position.state != 0x65) timer_tick(&pvars->timer4);
        if (point_in_cuboid(&hero_position, pvars->unk_1C, 0) && (&level_visited)[3] == 0) {
            now = (play_time_ticks * 5 + 2) / 6;
            last_shown = help_slots.last_shown2;
            if ((u32)(now - last_shown) > 0x384 || last_shown == 0) help_show(0xB86, 0x29);
            else if (last_shown < now) help_slots.last_shown2 = now;
        }
        if (usage_records.unk_00 < 2 && point_in_cuboid(&hero_position, pvars->unk_20, 0)) {
            if (!(help_slots.unk_1C4 & (1 << level_current))) help_show(0xB82, 0x25);
        }
        if (usage_records.unk_198 < 3 && point_in_cuboid(&hero_position, pvars->unk_24, 0) && !hero_camera_allowed()) {
            if (!(help_slots.unk_1B8 & (1 << level_current))) help_show(0xB81, 0x24);
        }
        if (area_deaths[level_current][pvars->unk_44] == 2 || area_deaths[level_current][pvars->unk_48] == 2) {
            if (!(help_slots.unk_170 & (1 << level_current))) help_show(0xB7B, 0x1E);
        }
        *(vu0_q *)spot = 0;
        spot[0] = 501.0f;
        spot[1] = 553.89f;
        spot[2] = 315.4f;
        if (points_within_radius(spot, &hero_position, 7.0f)) {
            if (help_slots.unk_714 == 0) {
                if (usage_records.unk_1D4 == 0) {
                    help_show(0xCF0, 0x97);
                }
            }
        }
        bonus = florana_skill_point_drop_allowance;
        tracked_total = (f32)hero.health + bonus;
        if (!point_in_cuboid(&hero.pos, pvars->unk_34, 0)) pvars->unk_3C = 0;
        if (pvars->unk_3C == 0) {
            if (point_in_cuboid(&hero.pos, pvars->unk_2C, 0)) {
                pvars->unk_3C = 1;
                pvars->health = (f32)hero.health;
            }
        }
        if (pvars->unk_3C == 1) {
            if (pvars->health < tracked_total) pvars->health = tracked_total;
            else if (tracked_total < pvars->health) pvars->unk_3C = -1;
            if (pvars->unk_3C == 1) {
                if (point_in_cuboid(&hero_position, pvars->unk_30, 0)) skill_point_award(1);
            }
        }
    }
}
/* localdecomp:end func_L02_00313B38 */
