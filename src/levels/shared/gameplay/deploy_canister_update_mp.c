#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054D078 */
#include "vu0.h"

typedef struct CanisterMoby CanisterMoby;
typedef struct { u8 pad0[0x46]; u8 f46; } CanisterHitClass;
typedef struct { u8 pad0[0x2544]; s32 f2544; } CanisterOwner;
typedef struct {
    u128_t vel;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u128_t f20;
    s32 f30;
    s32 f34;
    s32 f38;
    CanisterMoby *f3C;
    CanisterOwner *f40;
} CanisterVars;
struct CanisterMoby {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    CanisterHitClass *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    CanisterVars *f68;
    u8 pad6C[0xB8 - 0x6C];
    s32 fB8;
    u8 padBC[0xF0 - 0xBC];
    f32 fF0;
    f32 fF4;
};
typedef struct { s32 a; s32 b; s32 pad[2]; } CanisterSweepFilter;
typedef struct {
    u128_t q0;
    u128_t q1;
    u128_t q2;
    CanisterMoby *hit;
    CanisterSweepFilter *filter;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 pad50[2];
    s32 f58;
    s32 pad5C;
} CanisterSweep;
typedef struct { u128_t q0; u128_t q1; u128_t q2; } CanisterHitPoint;
typedef struct { u8 pad0[0x28]; CanisterMoby *f28; } CanisterShotEvent;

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
extern s32 func_L39_00577818(void);
extern CanisterShotEvent *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern void blob_shadow_add(void *, f32);

/* Per-frame update of a lobbed canister: moves it under gravity and tests for collisions; in
   state 2 it spawns the class 0x1091 moby where it landed and removes itself. */
void deploy_canister_update_mp(CanisterMoby *canister) {
    CanisterVars *pvars = canister->f68;
    vu0_v4 start;
    CanisterSweepFilter filter;
    vu0_v4 up;
    CanisterSweep sweep;
    vu0_v4 splash_from;
    vu0_v4 normal;
    vu0_v4 height_offset;
    s32 r;
    void *damage_record;
    CanisterMoby *deployed;

    switch (canister->state) {
    case 0:
        canister->state = 1;
    case 1:
        *(u128_t *)&start = canister->pos;
        gravity_up_at_mp(&start, &up, 1);
        vec_add_ba(&canister->pos, &canister->pos, pvars);
        func_L19_003B1A70(pvars->f34, pvars, 0);
        gravity_apply_mp(pvars->f40, &canister->pos, pvars, 0.008f);
        filter.b = 0x107F;
        sweep.q0 = *(u128_t *)&start;
        sweep.q1 = canister->pos;
        filter.a = 0;
        sweep.q2 = pvars->vel;
        sweep.f40 = canister_bounce_restitution;
        sweep.f44 = canister_bounce_normal_up_limit;
        sweep.hit = canister;
        sweep.filter = &filter;
        sweep.f38 = 2;
        sweep.f3C = 0.25f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f58 = 0;
        r = projectile_collide_step_mp(&sweep, pvars->f40->f2544);
        if (sweep.hit != 0 && sweep.hit == pvars->f3C) {
            sweep.q0 = *(u128_t *)&start;
            sweep.q1 = canister->pos;
            sweep.q2 = pvars->vel;
            sweep.filter = &filter;
            sweep.f38 = 2;
            sweep.f3C = 0.25f;
            sweep.f40 = canister_bounce_restitution;
            sweep.f44 = canister_bounce_normal_up_limit;
            sweep.hit = 0;
            sweep.f48 = 0;
            sweep.f4C = 0;
            sweep.f58 = 0;
        } else if (r == 2) {
            canister->state = r;
        }
        canister->pos = sweep.q1;
        pvars->vel = sweep.q2;
        pvars->f20 = sweep.q0;
        if (sweep.hit != 0 && sweep.hit != pvars->f3C) {
            if (sweep.hit->f24->f46 == 5 || sweep.hit->f24->f46 == 9 || (sweep.hit->f34 & 0x4000)) {
                damage_record = (void *)moby_damage_record(sweep.hit);
                gravity_up_mp(pvars->f40, &sweep.hit->pos, &normal);
                *(u128_t *)&splash_from = canister->pos;
                if (damage_record != 0) {
                    vec_scale(&height_offset, &normal, *(f32 *)((u8 *)damage_record + 0x10));
                    vec_add_ab(&splash_from, &splash_from, &height_offset);
                }
                vec_scale(&normal, &normal, -3.0f);
                canister->state = 2;
                vec_add_ab(&normal, &normal, &splash_from);
                canister->pos = coll_hit_point_mp.q0;
                pvars->f20 = coll_hit_point_mp.q2;
                vec_set_length(&pvars->f20, &pvars->f20, 1.0f);
                if (coll_line(&splash_from, &normal, 6, sweep.hit, 0) != 0) {
                    canister->pos = coll_hit_point_mp.q0;
                    pvars->f20 = coll_hit_point_mp.q2;
                    vec_set_length(&pvars->f20, &pvars->f20, 1.0f);
                }
            }
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, canister);
        deployed = mp_dome_blast_spawn(&canister->pos, &pvars->f20, pvars->f38, pvars->f40);
        if (func_L39_00577818() != 0 && deployed != 0) {
            CanisterShotEvent *p = shot_event_find(pvars->f38);
            if (p != 0) {
                p->f28 = deployed;
            }
        }
        deployed->fB8 = pvars->f30;
        projectile_curve_release(pvars->f34);
        moby_remove(canister);
        return;
    }
    canister->fF0 = angle_add(canister->fF0, pvars->f10);
    canister->fF4 = angle_add(canister->fF4, pvars->f14);
    blob_shadow_add(canister, 0.2f);
    if (((f32 *)&canister->pos)[0] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[0] ||
        ((f32 *)&canister->pos)[1] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[1] ||
        ((f32 *)&canister->pos)[2] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[2]) {
        projectile_curve_release(pvars->f34);
        moby_remove(canister);
    }
}
/* localdecomp:end func_L39_0054D078 */
