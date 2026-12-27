#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F2B60 */
#include "vu0.h"
extern s32 final_boss_defeated_us;
extern void moby_sounds_stop(void *, s32);
extern s32 moby_is_triggered(void *);
extern void vec_set_length_us(void *, void *, f32);

/*
 * Hides the moby until the final boss is beaten. Then it becomes solid again and slides forward
 * once it is triggered.
 */
void final_boss_sliding_moby_update_us(struct Moby *self) {
    struct FinalBossL20Vars *p;
    struct MobyClass *q;
    vu0_v4 d;
    p = self->pvar;
    if (p->unk_00 != 0 && self->state == 0) {
        self->mode_flags = (self->mode_flags | 0x41) & ~0x1000;
        self->collision = 0;
        moby_sounds_stop(self, 1);
        self->state = 1;
    }
    if (self->state == 1 && final_boss_defeated_us != 0) {
        q = self->pclass;
        self->mode_flags &= ~0x41;
        self->mode_flags |= q->mode_flags & 0x1000;
        self->collision = q->collision;
        p->unk_00 = 0;
        self->state = 0;
    }
    if (moby_is_triggered(self) != 0) {
        self->state = 2;
    }
    if (self->state == 2) {
        vec_set_length_us(&d, self->matrix, -0.13333334028720856f);
        vec_add_ba(&self->position, &d, &self->position);
        if (++self->state_time > 60) {
            self->state = 3;
        }
    }
    if (self->state == 3 && final_boss_defeated_us != 0) {
        self->state = 4;
    }
    if (self->state == 4) {
        vec_set_length_us(&d, self->matrix, 0.13333334028720856f);
        vec_add_ba(&self->position, &d, &self->position);
        if (--self->state_time == 0) {
            self->state = 5;
        }
    }
}
/* localdecomp:end func_L20_003F2B60 */
