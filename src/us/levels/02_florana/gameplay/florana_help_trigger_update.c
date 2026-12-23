#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00313B38 (src/levels/02_florana/L02_00313B38.c) */
/* localdecomp:start func_L02_003137E8 */
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0xF]; u8 f30; u8 pad31[0x37]; void *p; } FloranaHelpTriggerMoby;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; f32 f38; s32 f3C, f40, f44, f48, f4C, f50, f54, f58; } FloranaHelpTriggerVars;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u16 h0; u8 pad2[0x16]; u16 h18; u8 pad1A[0x16]; u16 h30; u8 pad32[0xA]; u16 h3C; u8 pad3E[0x15A]; u16 h198; u8 pad19A[0x3A]; u16 h1D4; } FloranaHelpUsageView;
typedef struct { u8 pad0[0xD8]; u16 hD8; u8 padDA[0x6]; u32 wE0; u8 padE4[0x24]; u16 h108; u8 pad10A[0x2]; u32 w10C; u8 pad110[0x60]; u32 w170; u8 pad174[0x30]; u16 h1A4; u8 pad1A6[0x12]; u32 w1B8; u8 pad1BC[0x8]; u32 w1C4; u16 h1C8; u8 pad1CA[0xA]; u16 h1D4; u8 pad1D6[0x12]; u32 w1E8; u8 pad1EC[0x4]; u32 w1F0; u8 pad1F4[0x478]; u16 h66C; u8 pad66E[0xA]; u16 h678; u8 pad67A[0x9A]; u16 h714; u8 pad716[0x556]; u16 hC6C; u8 padC6E[0x6]; u32 wC74; u8 padC78[0x3E0]; u32 w1058; } FloranaHelpShownView;
typedef struct { u8 pad0[0x1298]; s32 w1298; u8 pad129C[0x12A8]; s32 w2544; } FloranaHelpHeroPositionView;
typedef struct { u8 pad0[0x25C4]; s32 w25C4; u8 pad25C8[0x288]; s32 w2850; } FloranaHelpHeroView;
extern FloranaHelpUsageView usage_records_us;
__asm__(".extern D_001A7C10, 16");
extern FloranaHelpHeroPositionView hero_position_us;
__asm__(".extern D_001A4C60, 16");
extern FloranaHelpShownView help_slots_us;
__asm__(".extern D_001A7E18, 16");
extern FloranaHelpHeroView hero_us;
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
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);
extern s32 func_00388398(void *);
extern s32 points_within_radius(void *, void *, f32);
extern void skill_point_award(s32);

void florana_help_trigger_update(FloranaHelpTriggerMoby *a) {
    FloranaHelpTriggerVars *p = a->p;
    s32 n;
    u32 v;
    f32 fv;
    f32 vec[4] __attribute__((aligned(16)));
    f32 lim;

    switch (a->state) {
    case 0:
        a->f30 = 0xFF;
        p->f3C = 0;
        p->f54 = 0;
        p->f4C = 120;
        p->f50 = 180;
        p->f58 = 120;
        moby_set_state(a, 1, -1);
        break;
    case 1:
        if (usage_records_us.h3C < 2 && func_0037E0F0(&hero_position_us, p->f0, 0)) {
            if (p->f18 < 100) p->f18++;
            if (p->f18 > 0x3C) {
                if (hero_camera_allowed()) {
                    if (help_slots_us.h66C == 0) help_show(0xCE0, 0x89);
                } else {
                    if (help_slots_us.h1C8 == 0) help_show(0xB83, 0x26);
                }
            }
        }
        if (usage_records_us.h30 < 2 && func_0037E0F0(&hero_position_us, p->f4, 0)) {
            if (hero_camera_allowed()) {
                if (help_slots_us.h678 == 0) help_show(0xCE1, 0x8A);
            } else {
                if (help_slots_us.h1D4 == 0) help_show(0xB84, 0x27);
            }
        }
        if (usage_records_us.h18 < 2 && func_0037E0F0(&hero_position_us, p->fC, 0)) {
            if (hero_position_us.w1298 == 3) {
                if (!(help_slots_us.w1058 & (1 << level_current_us))) help_show(0x1863, 0x15C);
            } else {
                if (!(help_slots_us.w1E8 & (1 << level_current_us))) help_show(0xB85, 0x28);
            }
        }
        if (func_0037E0F0(&hero_position_us, p->f8, 0)) {
            if (func_00388398(&p->f54)) {
                n = play_time_ticks_us;
                v = help_slots_us.w10C;
                if ((u32)(n - v) > 0x438 || v == 0) help_show(0xB42, 0x16);
                else if (v < n) help_slots_us.w10C = n;
            }
        }
        if (func_0037E0F0(&hero_position_us, p->f10, 0)) {
            help_slots_us.h108 = 0xFFFF;
            if (func_00388398(&p->f4C)) {
                if (!(help_slots_us.wE0 & (1 << D_001D545C_sda_003137E8))) help_show(0xA49, 0x12);
            }
        }
        if (hero_us.w25C4 == 0x76) help_slots_us.hD8 = 0xFFFF;
        if (func_0037E0F0((u8 *)&hero_us + 0x80, p->f28, 0)) {
            if (func_00388398(&p->f50)) {
                if (!(help_slots_us.wC74 & (1 << level_current_us))) help_show(0x1407, 0x109);
            }
        }
        if (func_0037E0F0(&hero_position_us, p->fC, 0)) help_slots_us.hC6C = 0xFFFF;
        func_0037E0F0(&hero_position_us, p->f40, 0);
        func_0037E0F0(&hero_position_us, p->f14, 0);
        if (help_slots_us.h1A4 == 0 && hero_position_us.w2544 != 0x65) func_00388398(&p->f58);
        if (func_0037E0F0(&hero_position_us, p->f1C, 0) && (&level_visited_us)[3] == 0) {
            n = play_time_ticks_us;
            v = help_slots_us.w1F0;
            if ((u32)(n - v) > 0x438 || v == 0) help_show(0xB86, 0x29);
            else if (v < n) help_slots_us.w1F0 = n;
        }
        if (usage_records_us.h0 < 2 && func_0037E0F0(&hero_position_us, p->f20, 0)) {
            if (!(help_slots_us.w1C4 & (1 << level_current_us))) help_show(0xB82, 0x25);
        }
        if (usage_records_us.h198 < 3 && func_0037E0F0(&hero_position_us, p->f24, 0) && !hero_camera_allowed()) {
            if (!(help_slots_us.w1B8 & (1 << level_current_us))) help_show(0xB81, 0x24);
        }
        if (area_deaths_us[level_current_us][p->f44] == 2 || area_deaths_us[level_current_us][p->f48] == 2) {
            if (!(help_slots_us.w170 & (1 << level_current_us))) help_show(0xB7B, 0x1E);
        }
        *(u128_t *)vec = 0;
        vec[0] = 501.0f;
        vec[1] = 553.89f;
        vec[2] = 315.4f;
        if (points_within_radius(vec, &hero_position_us, 7.0f)) {
            if (help_slots_us.h714 == 0) {
                if (usage_records_us.h1D4 == 0) {
                    help_show(0xCF0, 0x97);
                }
            }
        }
        fv = florana_skill_point_drop_allowance_us;
        lim = (f32)hero_us.w2850 + fv;
        if (!func_0037E0F0((u8 *)&hero_us + 0x80, p->f34, 0)) p->f3C = 0;
        if (p->f3C == 0) {
            if (func_0037E0F0((u8 *)&hero_us + 0x80, p->f2C, 0)) {
                p->f3C = 1;
                p->f38 = (f32)hero_us.w2850;
            }
        }
        if (p->f3C == 1) {
            if (p->f38 < lim) p->f38 = lim;
            else if (lim < p->f38) p->f3C = -1;
            if (p->f3C == 1) {
                if (func_0037E0F0(&hero_position_us, p->f30, 0)) skill_point_award(1);
            }
        }
    }
}
/* localdecomp:end func_L02_003137E8 */
