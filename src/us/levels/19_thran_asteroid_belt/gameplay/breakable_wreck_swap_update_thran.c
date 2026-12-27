#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `breakable_wreck_swap_update_thran`. Constants changed from PAL to NTSC-U:
 * 0.04 -> 0.0333333.
 */
/* localdecomp:start func_L19_003CBA80 */
extern void moby_class_bangles(struct Moby *, u16 *, s32 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 enemy_take_hit_from_pvars(struct Moby *, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(struct BreakableWreckSwapRecord *);
extern void moby_remove_us(struct Moby *);


/* Moby update: on first run reads its settings and enters state 1. When its health value drops to 0
 * it spawns debris, creates a replacement moby (class 0x1DF4) copying its position, orientation and
 * colour, and removes itself. */
void thran_breakable_replace_update_us(struct Moby *self) {
    struct BreakableWreckSwapUpdateThranVars *d = self->pvar;
    struct Moby *n;
    vu0_v4 v;
    vu0_v4 *pv;

    if (self->state == 0) {
        u16 a;
        s32 b;
        moby_class_bangles(self, &a, &b);
        self->bangles = a;
        if (d->damage.health <= 0.0f) d->damage.health = 30.0f;
        if (d->damage.max_health <= 0) d->damage.health = 30.0f;
        moby_set_state(self, 1, -1);
    }
    if (enemy_take_hit_from_pvars(self, 0, 0, 0) != 0) {
        d->damage.hit_delay = d->unk_150;
    }
    if (d->damage.health <= 0.0f) {
        pv = &v;
        *pv = *(vu0_v4 *)&self->matrix[2];
        vec_set_length_us(pv, pv, 0.0333333351f);
        crate_debris_spawn_us(self, self->bangles, pv, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        n = moby_spawn_us(0x1DF4, 0x80);
        n->position = self->position;
        n->rotation = self->rotation;
        n->matrix[0] = self->matrix[0];
        n->matrix[1] = self->matrix[1];
        n->matrix[2] = self->matrix[2];
        n->update_dist = self->update_dist;
        n->draw_dist = self->draw_dist;
        n->mode_flags &= 0xFFFE;
        n->in_view = 1;
        n->collision = ((BreakableWreckSwapRecordUnk24 *)n->pclass)->unk_10;
        moby_update_bounds_us(n);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L19_003CBA80 */
