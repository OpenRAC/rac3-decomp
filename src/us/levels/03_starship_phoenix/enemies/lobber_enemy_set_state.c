#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"

/* localdecomp:start func_L03_0039F970 */
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void func_L03_0032D348_0039F970(void *);
extern void enemy_group_spread_angle(void *);
extern s32 rand_below_us(s32);
extern void moby_set_state(void *, s32, s32);

/* Handles a moby's switch to a new state: per state it blends to an animation and sets spring
 * constants or a random timer, then calls moby_set_state. */
void lobber_enemy_set_state_us(struct Moby *self, s32 state) {
    struct LobberEnemyL03Vars *s = self->pvar;

    switch (state) {
    case 1:
    case 2:
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0);
        }
        break;
    case 3:
        self->mode_flags |= 0x5000;
        break;
    case 5:
        func_L03_0032D348_0039F970(self);
        s->walker_flags &= ~0x10;
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 3);
        }
        break;
    case 6: {
        struct LobberEnemyRecord *g = &s->unk_00[336];
        g->unk_20 = 0.013888889f;
        g->unk_28 = 0.16666667f;
        g->unk_24 = 0.013888889f;
        if (self->cur_seq != 2) {
            moby_anim_blend_us(self, 2, 0, 3);
        }
        break;
    }
    case 7:
        enemy_group_spread_angle(self);
        if (self->cur_seq != 3) {
            moby_anim_blend_us(self, 3, 0, 3);
        }
        break;
    case 8:
        if (self->cur_seq != 4) {
            moby_anim_blend_us(self, 4, 0, 3);
        }
        break;
    case 9: {
        struct LobberEnemyRecord *g = &s->unk_00[336];
        g->unk_20 = 0.00083333335f;
        g->unk_38 |= 0x10;
        g->unk_28 = 0.050000004f;
        g->unk_24 = 0.00083333335f;
        enemy_group_spread_angle(self);
        if (self->cur_seq != 1) {
            moby_anim_blend_us(self, 1, 0, 8);
        }
        break;
    }
    case 10:
        self->class_byte = 0xFF;
        s->unk_310 = rand_below_us(0x3C) + 0x3C;
        s->unk_304 = 0;
        break;
    case 11:
        if (self->cur_seq != 5) {
            moby_anim_blend_us(self, 5, 0, 3);
        }
        break;
    case 12:
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 3);
        }
        break;
    case 13:
        if (self->cur_seq != 6) {
            moby_anim_blend_us(self, 6, 5, 3);
        }
        break;
    case 14: {
        struct LobberEnemyRecord *g = &s->unk_00[336];
        g->unk_20 = 0.00055555557f;
        g->unk_38 |= 0x10;
        g->unk_28 = 0.033333335f;
        g->unk_24 = 0.00055555557f;
        if (self->cur_seq != 1) {
            moby_anim_blend_us(self, 1, 0, 3);
        }
        break;
    }
    }
    moby_set_state(self, state, -1);
}
/* localdecomp:end func_L03_0039F970 */
