#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_00332598 (src/levels/05_daxx/L05_00332598.c) */
/* localdecomp:start func_L05_00331C48 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_332598;
extern u8 hero_us[];
extern u8 hero_position_us[];
extern u8 usage_records_us[];
extern s32 D_001D4C38_sda_00331C48;
extern s32 moby_set_state(u8 *, s32, s32);
extern s32 func_0037E0F0(u8 *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 float_within(f32, f32, f32);

/* Steps a trigger moby's state machine: when the hero is inside its box and a help message
 * condition holds, shows help via help_show and switches state, then moves the hero's view to a set
 * position. */
void help_zone_update_us(u8 *self) {
    u8 flag;
    u8 *c;
    u8 *b;
    if (*(u8 **)(self + 0x68) == 0) {
        return;
    }
    flag = self[0x20];
    if (flag == 0) {
        *(u16 *)(self + 0x34) |= 0x100;
        self[0x30] = 0xFF;
        *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)hero_position_us;
        moby_set_state(self, 1, -1);
    } else if (flag == 1) {
        if (func_0037E0F0(hero_position_us, *(s32 *)*(u8 **)(self + 0x68), 0) == 0) {
            goto tail;
        }
        c = usage_records_us;
        if (*(u16 *)(c + 0x60) == 0) {
            goto l670;
        }
        if ((u32)(D_001D4C38_sda_00331C48 - *(s32 *)(c + 0x64)) < 0xE11) {
            goto tail;
        }
        if (*(u16 *)(c + 0x60) >= 5) {
            goto tail;
        }
l670:
        if (help_show(0xB7D, 0x20) == 0) {
            goto tail;
        }
        moby_set_state(self, 2, -1);
    } else if (flag == 2) {
        f32 f20 = 0.01f;
        b = hero_us;
        self[0x95] = 1;
        if (float_within(*(f32 *)(b + 0x80), *(f32 *)(self + 0xF0), f20)) {
            if (float_within(*(f32 *)(b + 0x84), *(f32 *)(self + 0xF4), f20)) {
                if (float_within(*(f32 *)(b + 0x88), *(f32 *)(self + 0xF8), f20)) {
                    if (*(u16 *)(self + 0x96) != 0) {
                        *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) - 1;
                    }
                }
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x1C21) {
            moby_set_state(self, 1, -1);
        }
    }
tail:
    *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)hero_position_us;
    *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) + 1;
}
/* localdecomp:end func_L05_00331C48 */
