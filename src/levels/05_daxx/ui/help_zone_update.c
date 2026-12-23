#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/ui/help_zone_update.h"

/* localdecomp:start func_L05_00332598 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_332598;
extern u8 hero[];
extern u8 hero_position[];
extern u8 usage_records[];
extern s32 play_time_ticks;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 moby_set_state(u8 *, s32, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 float_within(f32, f32, f32);

/* Update of a help message trigger. When the hero is in the cuboid at pvars+0, it asks for help
   message 0xB7D, unless that was shown in the last 3000 frames or at least five times. After
   showing it, it waits until a counter of frames in which the hero moved passes 6000 before
   arming again. */
void help_zone_update(u8 *self) {
    u8 state;
    u8 *help_record;
    u8 *ratchet;
    if (*(u8 **)(self + 0x68) == 0) {
        return;
    }
    state = self[0x20];
    if (state == 0) {
        /* +0xF0 and +0x96 serve as scratch storage here: the hero's last position and the
           movement counter. */
        *(u16 *)(self + 0x34) |= 0x100;
        self[0x30] = 0xFF;
        *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)hero_position;
        moby_set_state(self, 1, -1);
    } else if (state == 1) {
        if (point_in_cuboid(hero_position, *(s32 *)*(u8 **)(self + 0x68), 0) == 0) {
            goto tail;
        }
        help_record = usage_records;
        if (*(u16 *)(help_record + 0x60) == 0) {
            goto l670;
        }
        if ((u32)((play_time_ticks * 5 + 2) / 6 - *(s32 *)(help_record + 0x64)) < 0xBB9) {
            goto tail;
        }
        if (*(u16 *)(help_record + 0x60) >= 5) {
            goto tail;
        }
l670:
        if (help_show(0xB7D, 0x20) == 0) {
            goto tail;
        }
        moby_set_state(self, 2, -1);
    } else if (state == 2) {
        f32 tolerance = 0.01f;
        ratchet = hero;
        self[0x95] = 1;
        if (float_within(*(f32 *)(ratchet + 0x80), *(f32 *)(self + 0xF0), tolerance)) {
            /* A still hero cancels the increment made at the end of the frame. */
            if (float_within(*(f32 *)(ratchet + 0x84), *(f32 *)(self + 0xF4), tolerance)) {
                if (float_within(*(f32 *)(ratchet + 0x88), *(f32 *)(self + 0xF8), tolerance)) {
                    if (*(u16 *)(self + 0x96) != 0) {
                        *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) - 1;
                    }
                }
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x1771) {
            moby_set_state(self, 1, -1);
        }
    }
tail:
    *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)hero_position;
    *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) + 1;
}
/* localdecomp:end func_L05_00332598 */
