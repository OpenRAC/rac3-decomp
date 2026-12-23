#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_help_controller_update.h"

/* localdecomp:start func_L03_003A4550 */
typedef struct PhoenixHelpControllerVars {
    s32 w0, w4, w8; u8 c, d, e, pad0F; s32 w10; f32 f14; s32 pad18; s16 h1C; u8 f1E, f1F; u8 pad20[4]; s32 w24;
} PhoenixHelpControllerVars;
typedef struct PhoenixHelpControllerMoby { char pad[0x20]; u8 f20; } PhoenixHelpControllerMoby;
typedef struct HelpMessageShownCounts { char p0[0x30C]; u16 h30C; char p1[0xA]; u16 h318; char p2[4]; u16 h31E_; char p3[4]; u16 h324; char p4[0x226]; u16 h54C; char p5[0xAD2]; u16 h1020; } HelpMessageShownCounts;
extern u8 story_flags[]; extern HelpMessageShownCounts help_slots; extern u8 hero_position[];
extern f32 D_001DF5B0; __asm__(".extern D_001DF5B0, 16");
extern s32 level_frame_count; __asm__(".extern D_001DF4C0_sda, 4");
extern s32 level_frame_count_003A4550; __asm__(".extern D_L03_001DF4C0_003A4550, 16");
extern s32 point_in_cuboid();
extern void help_queue_add();
extern s32 hero_camera_allowed();
extern void help_show();
extern void objectives_refresh_all();
extern s32 timer_tick_short();
extern void dismiss_help();
extern s32 hero_item_request();
/* Level help controller: shows tutorial messages as the hero enters marked cuboids, depending on
   which were seen and on progress flags. In one cuboid it also sets the value at D_001DF5B0 to
   92 and requests item 0xB. */
void phoenix_help_controller_update(PhoenixHelpControllerMoby *moby) {
    PhoenixHelpControllerVars *pvars = *(PhoenixHelpControllerVars **)((char *)moby + 0x68);
    s32 count;
    u8 *hero_base;
    if (moby->f20 == 0) { pvars->f14 = D_001DF5B0; moby->f20 = 1; }
    if (story_flags[0x85] == 0) {
        if (help_slots.h324 == 0 && pvars->c == 0) {
            if (point_in_cuboid(hero_position, pvars->w0, 0)) { help_queue_add(0xBA0, 0x43); pvars->c = 1; }
        }
        if (help_slots.h30C == 0 && help_slots.h1020 == 0 && pvars->d == 0 && point_in_cuboid(hero_position, pvars->w4, 0)) {
            if (hero_camera_allowed()) { help_queue_add(0x185F, 0x158); } else { help_queue_add(0xB9E, 0x41); }
            pvars->d = 1;
            count = level_frame_count_003A4550;
        } else count = level_frame_count;
        if (count < 0x1E && help_slots.h318 == 0 && (story_flags[0xDE] & 1) && !(story_flags[0xDE] & 2)) help_show(0xB9F, 0x42);
        if (point_in_cuboid(hero_position, pvars->w8, 0)) { story_flags[0xDE] |= 2; objectives_refresh_all(); }
        hero_base = hero_position;
        hero_base -= 0x80;
        if (*(s32 *)(hero_base + 0xA48) != 0) { pvars->h1C = 0x96; *(s32 *)(hero_base + 0xA48) = 0; }
        if (timer_tick_short(&pvars->h1C) == 0 && *(s32 *)(hero_base + 0x25C4) == 0x79) { story_flags[0xDE] |= 1; objectives_refresh_all(); }
        if (point_in_cuboid(hero_position, pvars->w24, 0)) dismiss_help();
        if (help_slots.h54C == 0 && pvars->e == 0 && point_in_cuboid(hero_position, pvars->w8, 0)) { help_queue_add(0xCC7, 0x71); pvars->e = 1; }
    }
    if (point_in_cuboid(hero_position, pvars->w10, 0)) {
        D_001DF5B0 = 92.0f;
        if (pvars->f1E == 0) { hero_item_request(0xB); pvars->f1E = 1; }
    } else { D_001DF5B0 = pvars->f14; pvars->f1E = 0; }
}
/* localdecomp:end func_L03_003A4550 */
