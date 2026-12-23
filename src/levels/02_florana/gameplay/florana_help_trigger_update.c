#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/02_florana/gameplay/florana_help_trigger_update.h"

/* localdecomp:start func_L02_00313B38 */
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0xF]; u8 f30; u8 pad31[0x37]; void *p; } FloranaHelpTriggerMoby;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; f32 f38; s32 f3C, f40, f44, f48, f4C, f50, f54, f58; } FloranaHelpTriggerVars;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u16 h0; u8 pad2[0x16]; u16 h18; u8 pad1A[0x16]; u16 h30; u8 pad32[0xA]; u16 h3C; u8 pad3E[0x15A]; u16 h198; u8 pad19A[0x3A]; u16 h1D4; } FloranaHelpUsageView;
typedef struct { u8 pad0[0xD8]; u16 hD8; u8 padDA[0x6]; u32 wE0; u8 padE4[0x24]; u16 h108; u8 pad10A[0x2]; u32 w10C; u8 pad110[0x60]; u32 w170; u8 pad174[0x30]; u16 h1A4; u8 pad1A6[0x12]; u32 w1B8; u8 pad1BC[0x8]; u32 w1C4; u16 h1C8; u8 pad1CA[0xA]; u16 h1D4; u8 pad1D6[0x12]; u32 w1E8; u8 pad1EC[0x4]; u32 w1F0; u8 pad1F4[0x478]; u16 h66C; u8 pad66E[0xA]; u16 h678; u8 pad67A[0x9A]; u16 h714; u8 pad716[0x556]; u16 hC6C; u8 padC6E[0x6]; u32 wC74; u8 padC78[0x3E0]; u32 w1058; } FloranaHelpShownView;
typedef struct { u8 pad0[0x1298]; s32 w1298; u8 pad129C[0x12A8]; s32 w2544; } FloranaHelpHeroPositionView;
typedef struct { u8 pad0[0x25C4]; s32 w25C4; u8 pad25C8[0x288]; s32 w2850; } FloranaHelpHeroView;
extern FloranaHelpUsageView usage_records;
__asm__(".extern D_001A7C10, 16");
extern FloranaHelpHeroPositionView hero_position;
__asm__(".extern D_001A4C60, 16");
extern FloranaHelpShownView help_slots;
__asm__(".extern D_001A7E18, 16");
extern FloranaHelpHeroView hero;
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
void florana_help_trigger_update(FloranaHelpTriggerMoby *moby) {
    FloranaHelpTriggerVars *pvars = moby->p;
    s32 now;
    u32 last_shown;
    f32 bonus;
    f32 spot[4] __attribute__((aligned(16)));
    f32 tracked_total;

    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        pvars->f3C = 0;
        pvars->f54 = 0;
        pvars->f4C = 100;
        pvars->f50 = 150;
        pvars->f58 = 100;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (usage_records.h3C < 2 && point_in_cuboid(&hero_position, pvars->f0, 0)) {
            if (pvars->f18 < 100) pvars->f18++;
            if (pvars->f18 > 0x32) {
                if (hero_camera_allowed()) {
                    if (help_slots.h66C == 0) help_show(0xCE0, 0x89);
                } else {
                    if (help_slots.h1C8 == 0) help_show(0xB83, 0x26);
                }
            }
        }
        if (usage_records.h30 < 2 && point_in_cuboid(&hero_position, pvars->f4, 0)) {
            if (hero_camera_allowed()) {
                if (help_slots.h678 == 0) help_show(0xCE1, 0x8A);
            } else {
                if (help_slots.h1D4 == 0) help_show(0xB84, 0x27);
            }
        }
        if (usage_records.h18 < 2 && point_in_cuboid(&hero_position, pvars->fC, 0)) {
            if (hero_position.w1298 == 3) {
                if (!(help_slots.w1058 & (1 << level_current))) help_show(0x1863, 0x15C);
            } else {
                if (!(help_slots.w1E8 & (1 << level_current))) help_show(0xB85, 0x28);
            }
        }
        if (point_in_cuboid(&hero_position, pvars->f8, 0)) {
            if (timer_tick(&pvars->f54)) {
                now = (play_time_ticks_sda * 5 + 2) / 6;
                last_shown = help_slots.w10C;
                if ((u32)(now - last_shown) > 0x384 || last_shown == 0) help_show(0xB42, 0x16);
                else if (last_shown < now) help_slots.w10C = now;
            }
        }
        if (point_in_cuboid(&hero_position, pvars->f10, 0)) {
            help_slots.h108 = 0xFFFF;
            if (timer_tick(&pvars->f4C)) {
                if (!(help_slots.wE0 & (1 << level_current_sda))) help_show(0xA49, 0x12);
            }
        }
        if (hero.w25C4 == 0x76) help_slots.hD8 = 0xFFFF;
        if (point_in_cuboid((u8 *)&hero + 0x80, pvars->f28, 0)) {
            if (timer_tick(&pvars->f50)) {
                if (!(help_slots.wC74 & (1 << level_current))) help_show(0x1407, 0x109);
            }
        }
        if (point_in_cuboid(&hero_position, pvars->fC, 0)) help_slots.hC6C = 0xFFFF;
        point_in_cuboid(&hero_position, pvars->f40, 0);
        point_in_cuboid(&hero_position, pvars->f14, 0);
        if (help_slots.h1A4 == 0 && hero_position.w2544 != 0x65) timer_tick(&pvars->f58);
        if (point_in_cuboid(&hero_position, pvars->f1C, 0) && (&level_visited)[3] == 0) {
            now = (play_time_ticks * 5 + 2) / 6;
            last_shown = help_slots.w1F0;
            if ((u32)(now - last_shown) > 0x384 || last_shown == 0) help_show(0xB86, 0x29);
            else if (last_shown < now) help_slots.w1F0 = now;
        }
        if (usage_records.h0 < 2 && point_in_cuboid(&hero_position, pvars->f20, 0)) {
            if (!(help_slots.w1C4 & (1 << level_current))) help_show(0xB82, 0x25);
        }
        if (usage_records.h198 < 3 && point_in_cuboid(&hero_position, pvars->f24, 0) && !hero_camera_allowed()) {
            if (!(help_slots.w1B8 & (1 << level_current))) help_show(0xB81, 0x24);
        }
        if (area_deaths[level_current][pvars->f44] == 2 || area_deaths[level_current][pvars->f48] == 2) {
            if (!(help_slots.w170 & (1 << level_current))) help_show(0xB7B, 0x1E);
        }
        *(u128_t *)spot = 0;
        spot[0] = 501.0f;
        spot[1] = 553.89f;
        spot[2] = 315.4f;
        if (points_within_radius(spot, &hero_position, 7.0f)) {
            if (help_slots.h714 == 0) {
                if (usage_records.h1D4 == 0) {
                    help_show(0xCF0, 0x97);
                }
            }
        }
        bonus = florana_skill_point_drop_allowance;
        tracked_total = (f32)hero.w2850 + bonus;
        if (!point_in_cuboid((u8 *)&hero + 0x80, pvars->f34, 0)) pvars->f3C = 0;
        if (pvars->f3C == 0) {
            if (point_in_cuboid((u8 *)&hero + 0x80, pvars->f2C, 0)) {
                pvars->f3C = 1;
                pvars->f38 = (f32)hero.w2850;
            }
        }
        if (pvars->f3C == 1) {
            if (pvars->f38 < tracked_total) pvars->f38 = tracked_total;
            else if (tracked_total < pvars->f38) pvars->f3C = -1;
            if (pvars->f3C == 1) {
                if (point_in_cuboid(&hero_position, pvars->f30, 0)) skill_point_award(1);
            }
        }
    }
}
/* localdecomp:end func_L02_00313B38 */
