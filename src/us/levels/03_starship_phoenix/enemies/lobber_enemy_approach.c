#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A17D8 (src/levels/03_starship_phoenix/L03_003A13E8.c) */
#include "vu0.h"
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x47]; s32 *p68; } CoursePadMoby;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } CoursePadInput;
#include "vu0.h"

/* localdecomp:start func_L03_0039FFF0 */
extern u8 hero_position_us[];
extern u8 tyhrranosis_boss_defeated_flag_us[];
extern s32 D_00142C14[];
extern u8 *moby_array_us;
__asm__(".extern D_L03_001DFA1C, 16");
extern f32 screen_dim_level_l03_us;
__asm__(".extern D_L03_001DF350, 16");
extern f32 D_L03_001DF358;
__asm__(".extern D_L03_001DF358, 16");
extern s32 message_slot0_owner_us[];
__asm__(".extern D_L03_002D09F0, 16");
extern CoursePadInput *hero_pad_us;
__asm__(".extern D_001D52FC, 4");
extern s32 func_0037E0F0(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_change_state_us(s32, s32);
extern void vr_course_return_to_start(void *);
extern s32 hero_ready_on_moby();
extern void vr_course_pad_init();
extern void moby_set_state(void *, s32, s32);

void vr_course_pad_update_us(CoursePadMoby *a) {
    s32 *p;
    u8 *o;
    vr_course_pad_init(a);
    p = a->p68;
    if (tyhrranosis_boss_defeated_flag_us[0] != 0 && !(D_00142C14[2] & 0x20000000)
        && func_0037E0F0(hero_position_us, p[1], 0) != 0) {
        o = moby_array_us + (p[2] << 8);
        moby_set_triggered(o, 1);
        (*(void (**)(void *))(o + 0x64))(o);
    }
    switch (a->f20) {
    case 1:
        if (hero_ready_on_moby(a) != 0) {
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        message_slot_show(0, 12, 0xA24, 1, 0, 0, 0);
        if (message_slot0_owner_us[0] == 12 && (hero_pad_us->f1A4 & 0x10)) {
            moby_set_state(a, 5, -1);
        } else if (hero_ready_on_moby(a) == 0) {
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
        screen_dim_level_l03_us = screen_dim_level_l03_us - 0.1f;
        if (screen_dim_level_l03_us < 0.0f) {
            screen_dim_level_l03_us = 0.0f;
            hero_change_state_us(0, 1);
            moby_set_state(a, 1, -1);
        }
        break;
    case 5:
        screen_dim_level_l03_us = screen_dim_level_l03_us + 0.1f;
        if (screen_dim_level_l03_us >= 1.0f) {
            screen_dim_level_l03_us = 1.0f;
            moby_set_state(a, 6, -1);
        }
        break;
    case 6:
        vr_course_return_to_start(moby_array_us + (p[0] << 8));
        moby_set_state(a, 1, -1);
        break;
    case 7:
        screen_dim_level_l03_us = screen_dim_level_l03_us - 0.1f;
        if (screen_dim_level_l03_us <= 0.0f) {
            hero_change_state_us(0, 1);
            screen_dim_level_l03_us = 0.0f;
            moby_set_state(a, 1, -1);
        }
        break;
    case 8:
        D_L03_001DF358 = D_L03_001DF358 - 0.03f;
        if (D_L03_001DF358 <= 0.0f) {
            hero_change_state_us(0, 1);
            D_L03_001DF358 = 0.0f;
            moby_set_state(a, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_0039FFF0 */
