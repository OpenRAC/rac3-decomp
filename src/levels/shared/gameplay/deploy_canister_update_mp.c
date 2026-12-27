#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L39_0054D078 */
#include "vu0.h"

typedef struct CanisterMoby CanisterMoby;

extern f32 canister_bounce_restitution;
__asm__(".extern D_L39_0024B088, 4");
extern f32 canister_bounce_normal_up_limit;
__asm__(".extern D_L39_0024B08C, 4");
extern CanisterHitPoint coll_hit_point_mp;
extern void gravity_up_at_mp(void *, void *, s32);
extern void func_L19_003B1A70(s32, void *, s32);
extern void gravity_apply_mp(void *, void *, void *, f32);
extern s32 projectile_collide_step_mp(CanisterSweep *, s32);
extern s32 moby_damage_record(void *);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern CanisterMoby *mp_dome_blast_spawn(void *, void *, s32, void *);
extern s32 mp_level_has_class_106a(void);
extern CanisterShotEvent *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern void blob_shadow_add(void *, f32);

/* Per-frame update of a lobbed canister: moves it under gravity and tests for collisions; in
   state 2 it spawns the class 0x1091 moby where it landed and removes itself. */
void deploy_canister_update_mp(CanisterMoby *canister) {
    CanisterVars *pvars = canister->pvars;
    vu0_v4 start;
    CanisterSweepFilter filter;
    vu0_v4 up;
    CanisterSweep sweep;
    vu0_v4 splash_from;
    vu0_v4 normal;
    vu0_v4 height_offset;
    s32 r;
    struct Moby *damage_record;
    CanisterMoby *deployed;

    switch (canister->state) {
    case 0:
        canister->state = 1;
    case 1:
        *(vu0_q *)&start = canister->pos;
        gravity_up_at_mp(&start, &up, 1);
        vec_add_ba(&canister->pos, &canister->pos, pvars);
        func_L19_003B1A70(pvars->unk_34, pvars, 0);
        gravity_apply_mp(pvars->ratchet, &canister->pos, pvars, 0.008f);
        filter.b = 0x107F;
        sweep.dir = *(vu0_q *)&start;
        sweep.pos = canister->pos;
        filter.a = 0;
        sweep.vel = pvars->vel;
        sweep.unk_40 = canister_bounce_restitution;
        sweep.unk_44 = canister_bounce_normal_up_limit;
        sweep.hit = canister;
        sweep.filter = &filter;
        sweep.unk_38 = 2;
        sweep.unk_3C = 0.25f;
        sweep.unk_48 = 0;
        sweep.unk_4C = 0;
        sweep.unk_58 = 0;
        r = projectile_collide_step_mp(&sweep, pvars->ratchet->unk_2544);
        if (sweep.hit != 0 && sweep.hit == pvars->unk_3C) {
            sweep.dir = *(vu0_q *)&start;
            sweep.pos = canister->pos;
            sweep.vel = pvars->vel;
            sweep.filter = &filter;
            sweep.unk_38 = 2;
            sweep.unk_3C = 0.25f;
            sweep.unk_40 = canister_bounce_restitution;
            sweep.unk_44 = canister_bounce_normal_up_limit;
            sweep.hit = 0;
            sweep.unk_48 = 0;
            sweep.unk_4C = 0;
            sweep.unk_58 = 0;
        } else if (r == 2) {
            canister->state = r;
        }
        canister->pos = sweep.pos;
        pvars->vel = sweep.vel;
        pvars->dir = sweep.dir;
        if (sweep.hit != 0 && sweep.hit != pvars->unk_3C) {
            if (sweep.hit->pclass->unk_46 == 5 || sweep.hit->pclass->unk_46 == 9 || (sweep.hit->mode_flags & 0x4000)) {
                damage_record = (void *)moby_damage_record(sweep.hit);
                gravity_up_mp(pvars->ratchet, &sweep.hit->pos, &normal);
                *(vu0_q *)&splash_from = canister->pos;
                if (damage_record != 0) {
                    vec_scale(&height_offset, &normal, damage_record->position.x);
                    vec_add_ab(&splash_from, &splash_from, &height_offset);
                }
                vec_scale(&normal, &normal, -3.0f);
                canister->state = 2;
                vec_add_ab(&normal, &normal, &splash_from);
                canister->pos = coll_hit_point_mp.pos;
                pvars->dir = coll_hit_point_mp.dir;
                vec_set_length(&pvars->dir, &pvars->dir, 1.0f);
                if (coll_line(&splash_from, &normal, 6, sweep.hit, 0) != 0) {
                    canister->pos = coll_hit_point_mp.pos;
                    pvars->dir = coll_hit_point_mp.dir;
                    vec_set_length(&pvars->dir, &pvars->dir, 1.0f);
                }
            }
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, canister);
        deployed = mp_dome_blast_spawn(&canister->pos, &pvars->dir, pvars->damage, pvars->ratchet);
        if (mp_level_has_class_106a() != 0 && deployed != 0) {
            CanisterShotEvent *p = shot_event_find(pvars->damage);
            if (p != 0) {
                p->deployed = deployed;
            }
        }
        deployed->parent = pvars->parent;
        projectile_curve_release(pvars->unk_34);
        moby_remove(canister);
        return;
    }
    canister->angle = angle_add(canister->angle, pvars->angle);
    canister->angle2 = angle_add(canister->angle2, pvars->angle2);
    blob_shadow_add(canister, 0.2f);
    if (((f32 *)&canister->pos)[0] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[0] ||
        ((f32 *)&canister->pos)[1] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[1] ||
        ((f32 *)&canister->pos)[2] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[2]) {
        projectile_curve_release(pvars->unk_34);
        moby_remove(canister);
    }
}
/* localdecomp:end func_L39_0054D078 */
