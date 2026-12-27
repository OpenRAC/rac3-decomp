#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "pvars/crash_site.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L17_003B3018 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 owner;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 amount;
} H_3B4B88;
extern s32 hero_moby[];
extern void moby_class_bangles(struct Moby *, u16 *, s32 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_us(void *);
extern H_3B4B88 *damage_queue_get(struct Moby *, s32, s32);
extern void moby_bangles_break_by_health_us(struct Moby *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove_us(struct Moby *);

/* Per-frame update of a damageable moby: on first run sets its hit points (default 30) and state 1;
 * each frame it reads the damage hit, scales it when the owner is the hero, subtracts it, and on
 * zero health spawns debris and removes itself. */
void breakable_health_update_crash_site_us(struct Moby *self) {
    struct BreakableHealthUpdateCrashSiteVars *d = self->pvar;
    H_3B4B88 *h;
    f32 dmg;
    u8 *q;
    u8 *hp;
    vu0_v4 v;
    vu0_v4 *pv;

    if (self->state == 0) {
        u16 a;
        s32 b;
        moby_class_bangles(self, &a, &b);
        self->bangles = a | 0x8000;
        if (d->unk_30 <= 0.0f) d->unk_30 = 30.0f;
        if (d->unk_34 <= 0) d->unk_30 = 30.0f;
        moby_set_state(self, 1, -1);
    }
    dmg = 0.0f;
    if (timer_tick_us(&d->timer) == 0) return;
    h = damage_queue_get(self, 0x10000, 0);
    if (h == 0) return;
    if (h->amount != dmg) {
        if (h->owner == hero_moby[0]) h->amount = h->amount * d->unk_154;
        dmg += h->amount;
    }
    self->hit = 0xFF;
    if (0.0f < dmg) {
        d->unk_30 -= dmg;
        hp = &d->unk_30;
        q = &d->unk_36[250];
        d->timer = d->timer2;
        if (q != 0) moby_bangles_break_by_health_us(self, q, hp);
    }
    if (d->unk_30 <= 0.0f) {
        pv = &v;
        *pv = *(vu0_v4 *)&self->matrix[2];
        vec_set_length_us(pv, pv, 0.0333333351f);
        crate_debris_spawn_us(self, self->bangles, pv, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L17_003B3018 */
