#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/daxx_records.h"

/* localdecomp:start func_L05_00331C48 */
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 usage_records_us[];
extern s32 D_001D4C38_sda_00331C48;
extern s32 moby_set_state(struct Moby *, s32, s32);
extern s32 point_in_cuboid_us(u8 *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 float_within(f32, f32, f32);

/* Steps a trigger moby's state machine: when the hero is inside its box and a help message
 * condition holds, shows help via help_show and switches state, then moves the hero's view to a set
 * position. */
void help_zone_update_us(struct Moby *self) {
    u8 flag;
    struct HelpZoneHelpRecord *c;
    struct Hero *b;
    if (self->pvar == 0) {
        return;
    }
    flag = self->state;
    if (flag == 0) {
        self->mode_flags |= 0x100;
        self->update_dist = 0xFF;
        *(vu0_v4 *)&self->rotation = *(vu0_v4 *)hero_position_us;
        moby_set_state(self, 1, -1);
    } else if (flag == 1) {
        if (point_in_cuboid_us(hero_position_us, *(s32 *)self->pvar, 0) == 0) {
            goto tail;
        }
        c = usage_records_us;
        if (c->unk_60 == 0) {
            goto l670;
        }
        if ((u32)(D_001D4C38_sda_00331C48 - c->unk_64) < 0xE11) {
            goto tail;
        }
        if (c->unk_60 >= 5) {
            goto tail;
        }
l670:
        if (help_show(0xB7D, 0x20) == 0) {
            goto tail;
        }
        moby_set_state(self, 2, -1);
    } else if (flag == 2) {
        f32 f20 = 0.01f;
        b = &hero_us;
        self->behavior = 1;
        if (float_within(b->pos.x, self->rotation.x, f20)) {
            if (float_within(b->pos.y, self->rotation.y, f20)) {
                if (float_within(b->pos.z, self->rotation.z, f20)) {
                    if (self->state_time != 0) {
                        self->state_time = self->state_time - 1;
                    }
                }
            }
        }
        if (self->state_time >= 0x1C21) {
            moby_set_state(self, 1, -1);
        }
    }
tail:
    *(vu0_v4 *)&self->rotation = *(vu0_v4 *)hero_position_us;
    self->state_time = self->state_time + 1;
}
/* localdecomp:end func_L05_00331C48 */
