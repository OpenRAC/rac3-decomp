#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "pvars/crash_site.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L17_003B4B88 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 attacker;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 damage;
} CrashSiteBreakableHit;
extern s32 hero_moby[];
extern void moby_class_bangles(struct Moby *, u16 *, s32 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick(void *);
extern CrashSiteBreakableHit *damage_queue_get(struct Moby *, s32, s32);
extern s32 moby_bangles_break_by_health(struct Moby *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(struct Moby *);

/* Update of a breakable moby with health in its pvars: takes queued damage (the hero's scaled by
   a pvar factor), waits out a cooldown after each hit, breaks off bangles as health falls, and
   at zero throws its pieces and is deleted. */
void breakable_health_update_crash_site(struct Moby *moby) {
    struct BreakableHealthUpdateCrashSiteVars *pvars = moby->pvar;
    CrashSiteBreakableHit *hit;
    f32 damage;
    u8 *bangle_state;
    u8 *health;
    vu0_v4 velocity;
    vu0_v4 *velocity_ptr;

    if (moby->state == 0) {
        u16 bangle_mask;
        s32 bangle_count;
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        moby->bangles = bangle_mask | 0x8000;
        if (pvars->unk_30 <= 0.0f) pvars->unk_30 = 30.0f;
        if (pvars->unk_34 <= 0) pvars->unk_30 = 30.0f;
        moby_set_state(moby, 1, -1);
    }
    damage = 0.0f;
    if (timer_tick(&pvars->timer) == 0) return;
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit == 0) return;
    if (hit->damage != damage) {
        if (hit->attacker == hero_moby[0]) hit->damage = hit->damage * pvars->unk_154;
        damage += hit->damage;
    }
    moby->hit = 0xFF;
    if (0.0f < damage) {
        pvars->unk_30 -= damage;
        health = &pvars->unk_30;
        bangle_state = &pvars->unk_36[250];
        pvars->timer = (pvars->timer2 * 5 + 2) / 6;
        if (bangle_state != 0) moby_bangles_break_by_health(moby, bangle_state, health);
    }
    if (pvars->unk_30 <= 0.0f) {
        velocity_ptr = &velocity;
        *velocity_ptr = *(vu0_v4 *)&moby->matrix[2];
        vec_set_length(velocity_ptr, velocity_ptr, 0.040000003f);
        crate_debris_spawn(moby, moby->bangles, velocity_ptr, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L17_003B4B88 */
