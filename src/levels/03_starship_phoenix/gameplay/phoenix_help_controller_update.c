#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_help_controller_update.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003A4550 */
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
void phoenix_help_controller_update(struct Moby *moby) {
    PhoenixHelpControllerVars *pvars = moby->pvar;
    s32 count;
    struct PhoenixHelpControllerHeroBase *hero_base;
    if (moby->state == 0) { pvars->unk_14 = D_001DF5B0; moby->state = 1; }
    if (story_flags[0x85] == 0) {
        if (help_slots.unk_324 == 0 && pvars->c == 0) {
            if (point_in_cuboid(hero_position, pvars->cuboid_index, 0)) { help_queue_add(0xBA0, 0x43); pvars->c = 1; }
        }
        if (help_slots.unk_30C == 0 && help_slots.unk_1020 == 0 && pvars->d == 0 && point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
            if (hero_camera_allowed()) { help_queue_add(0x185F, 0x158); } else { help_queue_add(0xB9E, 0x41); }
            pvars->d = 1;
            count = level_frame_count_003A4550;
        } else count = level_frame_count;
        if (count < 0x1E && help_slots.unk_318 == 0 && (story_flags[0xDE] & 1) && !(story_flags[0xDE] & 2)) help_show(0xB9F, 0x42);
        if (point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) { story_flags[0xDE] |= 2; objectives_refresh_all(); }
        hero_base = (struct PhoenixHelpControllerHeroBase *)hero_position;
        hero_base = (struct PhoenixHelpControllerHeroBase *)((u8 *)hero_base - 0x80);
        if (hero_base->swingshot_released != 0) { pvars->timer = 0x96; hero_base->swingshot_released = 0; }
        if (timer_tick_short(&pvars->timer) == 0 && hero_base->state == 0x79) { story_flags[0xDE] |= 1; objectives_refresh_all(); }
        if (point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) dismiss_help();
        if (help_slots.unk_54C == 0 && pvars->e == 0 && point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) { help_queue_add(0xCC7, 0x71); pvars->e = 1; }
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
        D_001DF5B0 = 92.0f;
        if (pvars->unk_1E == 0) { hero_item_request(0xB); pvars->unk_1E = 1; }
    } else { D_001DF5B0 = pvars->unk_14; pvars->unk_1E = 0; }
}
/* localdecomp:end func_L03_003A4550 */
