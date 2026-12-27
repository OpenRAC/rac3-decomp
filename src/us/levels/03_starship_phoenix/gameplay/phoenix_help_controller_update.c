#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003A2C68 */
extern u8 story_flags_us[]; extern HelpMessageShownCounts help_slots_us; extern u8 hero_position_us[];
extern f32 D_L03_001DF630; __asm__(".extern D_L03_001DF630, 16");
extern s32 level_frame_count_us; __asm__(".extern D_L03_001DF540, 4");
extern s32 D_L03_001DF540_003A2C68; __asm__(".extern D_L03_001DF540_003A2C68, 16");
extern s32 func_U_0042DA90();
extern void help_queue_add();
extern s32 hero_camera_allowed();
extern void help_show();
extern void func_U_00421B20();
extern s32 func_U_003F8C48();
extern void dismiss_help();
extern s32 hero_item_request();

/*
 * Level help controller: shows tutorial messages as the hero enters marked cuboids, depending on
 * which were seen and on progress flags. In one cuboid it also sets the value at the flag to 92
 * and requests item 0xB.
 */
void phoenix_help_controller_update_us(struct Moby *a) {
    PhoenixHelpControllerVars *p = a->pvar;
    s32 n;
    struct ClassL03_003A2C68Record *q;
    if (a->state == 0) { p->unk_14 = D_L03_001DF630; a->state = 1; }
    if (story_flags_us[0x85] == 0) {
        if (help_slots_us.unk_324 == 0 && p->c == 0) {
            if (func_U_0042DA90(hero_position_us, p->cuboid_index, 0)) { help_queue_add(0xBA0, 0x43); p->c = 1; }
        }
        if (help_slots_us.unk_30C == 0 && help_slots_us.unk_1020 == 0 && p->d == 0 && func_U_0042DA90(hero_position_us, p->cuboid_index2, 0)) {
            if (hero_camera_allowed()) { help_queue_add(0x185F, 0x158); } else { help_queue_add(0xB9E, 0x41); }
            p->d = 1;
            n = D_L03_001DF540_003A2C68;
        } else n = level_frame_count_us;
        if (n < 0x1E && help_slots_us.unk_318 == 0 && (story_flags_us[0xDE] & 1) && !(story_flags_us[0xDE] & 2)) help_show(0xB9F, 0x42);
        if (func_U_0042DA90(hero_position_us, p->cuboid_index3, 0)) { story_flags_us[0xDE] |= 2; func_U_00421B20(); }
        q = (struct ClassL03_003A2C68Record *)hero_position_us;
        q = (struct ClassL03_003A2C68Record *)((u8 *)q - 0x80);
        if (q->swingshot_released != 0) { p->timer = 0xB4; q->swingshot_released = 0; }
        if (func_U_003F8C48(&p->timer) == 0 && q->state == 0x79) { story_flags_us[0xDE] |= 1; func_U_00421B20(); }
        if (func_U_0042DA90(hero_position_us, p->cuboid_index5, 0)) dismiss_help();
        if (help_slots_us.unk_54C == 0 && p->e == 0 && func_U_0042DA90(hero_position_us, p->cuboid_index3, 0)) { help_queue_add(0xCC7, 0x71); p->e = 1; }
    }
    if (func_U_0042DA90(hero_position_us, p->cuboid_index4, 0)) {
        D_L03_001DF630 = 92.0f;
        if (p->unk_1E == 0) { hero_item_request(0xB); p->unk_1E = 1; }
    } else { D_L03_001DF630 = p->unk_14; p->unk_1E = 0; }
}
/* localdecomp:end func_L03_003A2C68 */
