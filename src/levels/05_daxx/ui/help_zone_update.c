#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/ui/help_zone_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/daxx_records.h"

/* localdecomp:start func_L05_00332598 */
extern struct Hero hero;
extern u8 hero_position[];
extern u8 usage_records[];
extern s32 play_time_ticks;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 moby_set_state(struct Moby *, s32, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 float_within(f32, f32, f32);

/* Update of a help message trigger. When the hero is in the cuboid at pvars+0, it asks for help
   message 0xB7D, unless that was shown in the last 3000 frames or at least five times. After
   showing it, it waits until a counter of frames in which the hero moved passes 6000 before
   arming again. */
void help_zone_update(struct Moby *self) {
    u8 state;
    struct HelpZoneHelpRecord *help_record;
    struct Hero *ratchet;
    if (self->pvar == 0) {
        return;
    }
    state = self->state;
    if (state == 0) {
        /* +0xF0 and +0x96 serve as scratch storage here: the hero's last position and the
           movement counter. */
        self->mode_flags |= 0x100;
        self->update_dist = 0xFF;
        *(vu0_v4 *)&self->rotation = *(vu0_v4 *)hero_position;
        moby_set_state(self, 1, -1);
    } else if (state == 1) {
        if (point_in_cuboid(hero_position, *(s32 *)self->pvar, 0) == 0) {
            goto tail;
        }
        help_record = usage_records;
        if (help_record->unk_60 == 0) {
            goto l670;
        }
        if ((u32)((play_time_ticks * 5 + 2) / 6 - help_record->unk_64) < 0xBB9) {
            goto tail;
        }
        if (help_record->unk_60 >= 5) {
            goto tail;
        }
l670:
        if (help_show(0xB7D, 0x20) == 0) {
            goto tail;
        }
        moby_set_state(self, 2, -1);
    } else if (state == 2) {
        f32 tolerance = 0.01f;
        ratchet = &hero;
        self->behavior = 1;
        if (float_within(ratchet->pos.x, self->rotation.x, tolerance)) {
            /* A still hero cancels the increment made at the end of the frame. */
            if (float_within(ratchet->pos.y, self->rotation.y, tolerance)) {
                if (float_within(ratchet->pos.z, self->rotation.z, tolerance)) {
                    if (self->state_time != 0) {
                        self->state_time = self->state_time - 1;
                    }
                }
            }
        }
        if (self->state_time >= 0x1771) {
            moby_set_state(self, 1, -1);
        }
    }
tail:
    *(vu0_v4 *)&self->rotation = *(vu0_v4 *)hero_position;
    self->state_time = self->state_time + 1;
}
/* localdecomp:end func_L05_00332598 */
