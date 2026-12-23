#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003C7828 (src/levels/08_aquatos/L08_003C7660.c): the timer is 30 frames, not 25 */
/* localdecomp:start func_L08_003C5510 */
#include "vu0.h"
#include "structs/hero.h"

typedef struct {
    u8 pad_0[0x68];
    s32 s68;
    u8 pad_6C[0x774 - 0x6C];
    s32 s774;
} G_003C7828;

typedef struct {
    u8 pad_0[0xBF4];
    u16 hBF4;
    u8 pad_BF6[0xC0C - 0xBF6];
    u16 hC0C;
    u8 pad_C0E[0xC18 - 0xC0E];
    u16 hC18;
    u8 pad_C1A[0xC24 - 0xC1A];
    u16 hC24;
    u8 pad_C26[0xD20 - 0xC26];
    u16 hD20;
} HelpSlotShownCounts;

extern struct Hero hero_us;
extern G_003C7828 D_L08_00242140;
extern HelpSlotShownCounts help_slots_us;
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern f32 sliding_door_hero_facing_dot;
extern f32 sliding_door_hero_direction_dot;
__asm__(".extern D_L08_001E1748, 4");
__asm__(".extern D_L08_001E174C, 4");

extern void func_00388BD0(void *, void *);
extern s32 func_00388398(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 func_00388730(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0039BEC0(s32, s32, s32, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 help_show(s32, s32);

void aquatos_help_terminal_update(u8 *a0) {
    s32 *p = *(s32 **)(a0 + 0x68);
    f32 f;
    vu0_v4 d;

    switch (a0[0x20]) {
    case 0:
        *(s32 *)(a0 + 0xF8) = 0;
        func_00388BD0(a0 + 0xC0, a0 + 0xF0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (func_00388398(p) == 0)
            break;
        if (points_within_radius(4.0f, &hero_us.pos, a0 + 0x10) == 0)
            break;
        sliding_door_hero_facing_dot = func_00388730(a0 + 0xD0, (u8 *)hero_us.body_moby + 0xC0);
        vec_sub_ab(&d, &hero_us.pos, a0 + 0x10);
        func_00388830(&d, &d, 1.0f);
        f = func_00388730(a0 + 0xD0, &d);
        sliding_door_hero_direction_dot = f;
        if (hero_us.body_kind != 0)
            break;
        if (hero_us.guise_timer != 0)
            break;
        if (sliding_door_hero_facing_dot > 0.25f && f < -0.25f) {
            if (*(s32 *)((u8 *)&hero_us + 0x360) != 0) {
                message_slot_show(0, 1, 0x856, 1, 0, 0, 0);
                if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                    func_0039BEC0(5, 1, 6, 0, 0);
                    p[0] = 0x1E;
                    moby_set_state(a0, 2, -1);
                }
            }
        }
        break;
    case 2:
        if (D_L08_00242140.s68 >= 0 && D_L08_00242140.s774 != 0) {
            if (help_slots_us.hBF4 == 0) {
                if (help_show(0x13CB, 0xFF) != 0)
                    p[1] = 1;
            } else if (help_slots_us.hD20 == 0) {
                if (help_show(0x149F, 0x118) != 0)
                    p[1] = 1;
            } else if (help_slots_us.hC0C == 0) {
                if (help_show(0x13CD, 0x101) != 0)
                    p[1] = 1;
            } else if (help_slots_us.hC18 == 0) {
                if (help_show(0x13CE, 0x102) != 0)
                    p[1] = 1;
            } else if (help_slots_us.hC24 == 0) {
                if (help_show(0x13CF, 0x103) != 0)
                    p[1] = 1;
            }
        }
        if (func_00388398(p) != 0 || p[1] != 0)
            moby_set_state(a0, 1, -1);
        break;
    }
}
/* localdecomp:end func_L08_003C5510 */
