#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_003137E8 */

extern FloranaHelpUsageView usage_records_us;
__asm__(".extern D_001A7C10, 16");
extern struct HeroPosition hero_position_us;
__asm__(".extern D_001A4C60, 16");
extern FloranaHelpShownView help_slots_us;
__asm__(".extern D_001A7E18, 16");
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern s32 area_deaths_us[][16];
__asm__(".extern D_001C5290, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C_sda_003137E8;
__asm__(".extern D_001D545C_sda_003137E8, 4");
extern s32 play_time_ticks_us;
__asm__(".extern D_001D4C38, 16");
extern u8 level_visited_us;
__asm__(".extern D_001D5570, 16");
extern f32 florana_skill_point_drop_allowance_us;
__asm__(".extern D_L02_001DFB40, 16");

extern void moby_set_state(void *, s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);
extern s32 timer_tick_us(void *);
extern s32 points_within_radius(void *, void *, f32);
extern void skill_point_award(s32);

/* Update of the level 2 helper moby that watches which cuboid the hero is in and asks for the
   matching help messages (some only after two deaths in an area, or not too soon after the last
   time). It also probably awards skill point 1 for getting through a section without a tracked
   value dropping. */
void florana_help_trigger_update_us(struct Moby *a) {
    FloranaHelpTriggerVars *p = a->pvar;
    s32 n;
    u32 v;
    f32 fv;
    f32 vec[4] __attribute__((aligned(16)));
    f32 lim;

    switch (a->state) {
    case 0:
        a->update_dist = 0xFF;
        p->unk_3C = 0;
        p->timer3 = 0;
        p->timer = 120;
        p->timer2 = 180;
        p->timer4 = 120;
        moby_set_state(a, 1, -1);
        break;
    case 1:
        if (usage_records_us.unk_3C < 2 && point_in_cuboid_us(&hero_position_us, p->cuboid_index, 0)) {
            if (p->counter < 100) p->counter++;
            if (p->counter > 0x3C) {
                if (hero_camera_allowed()) {
                    if (help_slots_us.unk_66C == 0) help_show(0xCE0, 0x89);
                } else {
                    if (help_slots_us.unk_1C8 == 0) help_show(0xB83, 0x26);
                }
            }
        }
        if (usage_records_us.unk_30 < 2 && point_in_cuboid_us(&hero_position_us, p->cuboid_index2, 0)) {
            if (hero_camera_allowed()) {
                if (help_slots_us.unk_678 == 0) help_show(0xCE1, 0x8A);
            } else {
                if (help_slots_us.unk_1D4 == 0) help_show(0xB84, 0x27);
            }
        }
        if (usage_records_us.unk_18 < 2 && point_in_cuboid_us(&hero_position_us, p->cuboid_index4, 0)) {
            if (hero_position_us.unk_1298 == 3) {
                if (!(help_slots_us.unk_1058 & (1 << level_current_us))) help_show(0x1863, 0x15C);
            } else {
                if (!(help_slots_us.unk_1E8 & (1 << level_current_us))) help_show(0xB85, 0x28);
            }
        }
        if (point_in_cuboid_us(&hero_position_us, p->cuboid_index3, 0)) {
            if (timer_tick_us(&p->timer3)) {
                n = play_time_ticks_us;
                v = help_slots_us.last_shown;
                if ((u32)(n - v) > 0x438 || v == 0) help_show(0xB42, 0x16);
                else if (v < n) help_slots_us.last_shown = n;
            }
        }
        if (point_in_cuboid_us(&hero_position_us, p->cuboid_index5, 0)) {
            help_slots_us.unk_108 = 0xFFFF;
            if (timer_tick_us(&p->timer)) {
                if (!(help_slots_us.unk_E0 & (1 << D_001D545C_sda_003137E8))) help_show(0xA49, 0x12);
            }
        }
        if (hero_us.state == 0x76) help_slots_us.unk_D8 = 0xFFFF;
        if (point_in_cuboid_us(&hero_us.pos, p->unk_28, 0)) {
            if (timer_tick_us(&p->timer2)) {
                if (!(help_slots_us.unk_C74 & (1 << level_current_us))) help_show(0x1407, 0x109);
            }
        }
        if (point_in_cuboid_us(&hero_position_us, p->cuboid_index4, 0)) help_slots_us.unk_C6C = 0xFFFF;
        point_in_cuboid_us(&hero_position_us, p->unk_40, 0);
        point_in_cuboid_us(&hero_position_us, p->unk_14, 0);
        if (help_slots_us.unk_1A4 == 0 && hero_position_us.state != 0x65) timer_tick_us(&p->timer4);
        if (point_in_cuboid_us(&hero_position_us, p->unk_1C, 0) && (&level_visited_us)[3] == 0) {
            n = play_time_ticks_us;
            v = help_slots_us.last_shown2;
            if ((u32)(n - v) > 0x438 || v == 0) help_show(0xB86, 0x29);
            else if (v < n) help_slots_us.last_shown2 = n;
        }
        if (usage_records_us.unk_00 < 2 && point_in_cuboid_us(&hero_position_us, p->unk_20, 0) ASIA_ONLY(&& hero_camera_allowed() != 2)) {
            if (!(help_slots_us.unk_1C4 & (1 << level_current_us))) help_show(0xB82, 0x25);
        }
        if (usage_records_us.unk_198 < 3 && point_in_cuboid_us(&hero_position_us, p->unk_24, 0) && !hero_camera_allowed()) {
            if (!(help_slots_us.unk_1B8 & (1 << level_current_us))) help_show(0xB81, 0x24);
        }
        if (area_deaths_us[level_current_us][p->unk_44] == 2 || area_deaths_us[level_current_us][p->unk_48] == 2) {
            if (!(help_slots_us.unk_170 & (1 << level_current_us))) help_show(0xB7B, 0x1E);
        }
        *(vu0_q *)vec = 0;
        vec[0] = 501.0f;
        vec[1] = 553.89f;
        vec[2] = 315.4f;
        if (points_within_radius(vec, &hero_position_us, 7.0f)) {
            if (help_slots_us.unk_714 == 0) {
                if (usage_records_us.unk_1D4 == 0) {
                    help_show(0xCF0, 0x97);
                }
            }
        }
        fv = florana_skill_point_drop_allowance_us;
        lim = (f32)hero_us.health + fv;
        if (!point_in_cuboid_us(&hero_us.pos, p->unk_34, 0)) p->unk_3C = 0;
        if (p->unk_3C == 0) {
            if (point_in_cuboid_us(&hero_us.pos, p->unk_2C, 0)) {
                p->unk_3C = 1;
                p->health = (f32)hero_us.health;
            }
        }
        if (p->unk_3C == 1) {
            if (p->health < lim) p->health = lim;
            else if (lim < p->health) p->unk_3C = -1;
            if (p->unk_3C == 1) {
                if (point_in_cuboid_us(&hero_position_us, p->unk_30, 0)) skill_point_award(1);
            }
        }
    }
}
/* localdecomp:end func_L02_003137E8 */
