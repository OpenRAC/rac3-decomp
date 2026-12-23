#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L03_003A2C68 */
typedef struct PhoenixHelpControllerVars {
    s32 w0, w4, w8; u8 c, d, e, pad0F; s32 w10; f32 f14; s32 pad18; s16 h1C; u8 f1E, f1F; u8 pad20[4]; s32 w24;
} PhoenixHelpControllerVars;
typedef struct PhoenixHelpControllerMoby { char pad[0x20]; u8 f20; } PhoenixHelpControllerMoby;
typedef struct HelpMessageShownCounts { char p0[0x30C]; u16 h30C; char p1[0xA]; u16 h318; char p2[4]; u16 h31E_; char p3[4]; u16 h324; char p4[0x226]; u16 h54C; char p5[0xAD2]; u16 h1020; } HelpMessageShownCounts;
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
void func_L03_003A2C68(PhoenixHelpControllerMoby *a) {
    PhoenixHelpControllerVars *p = *(PhoenixHelpControllerVars **)((char *)a + 0x68);
    s32 n;
    u8 *q;
    if (a->f20 == 0) { p->f14 = D_L03_001DF630; a->f20 = 1; }
    if (story_flags_us[0x85] == 0) {
        if (help_slots_us.h324 == 0 && p->c == 0) {
            if (func_U_0042DA90(hero_position_us, p->w0, 0)) { help_queue_add(0xBA0, 0x43); p->c = 1; }
        }
        if (help_slots_us.h30C == 0 && help_slots_us.h1020 == 0 && p->d == 0 && func_U_0042DA90(hero_position_us, p->w4, 0)) {
            if (hero_camera_allowed()) { help_queue_add(0x185F, 0x158); } else { help_queue_add(0xB9E, 0x41); }
            p->d = 1;
            n = D_L03_001DF540_003A2C68;
        } else n = level_frame_count_us;
        if (n < 0x1E && help_slots_us.h318 == 0 && (story_flags_us[0xDE] & 1) && !(story_flags_us[0xDE] & 2)) help_show(0xB9F, 0x42);
        if (func_U_0042DA90(hero_position_us, p->w8, 0)) { story_flags_us[0xDE] |= 2; func_U_00421B20(); }
        q = hero_position_us;
        q -= 0x80;
        if (*(s32 *)(q + 0xA48) != 0) { p->h1C = 0xB4; *(s32 *)(q + 0xA48) = 0; }
        if (func_U_003F8C48(&p->h1C) == 0 && *(s32 *)(q + 0x25C4) == 0x79) { story_flags_us[0xDE] |= 1; func_U_00421B20(); }
        if (func_U_0042DA90(hero_position_us, p->w24, 0)) dismiss_help();
        if (help_slots_us.h54C == 0 && p->e == 0 && func_U_0042DA90(hero_position_us, p->w8, 0)) { help_queue_add(0xCC7, 0x71); p->e = 1; }
    }
    if (func_U_0042DA90(hero_position_us, p->w10, 0)) {
        D_L03_001DF630 = 92.0f;
        if (p->f1E == 0) { hero_item_request(0xB); p->f1E = 1; }
    } else { D_L03_001DF630 = p->f14; p->f1E = 0; }
}
/* localdecomp:end func_L03_003A2C68 */
