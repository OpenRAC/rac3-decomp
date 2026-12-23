#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/gameplay/morphed_critter_update_mp.h"

/* localdecomp:start func_L39_00556D80 */
typedef int Q_00556D80 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00556D80;
typedef struct {
    u8 p00[0x10];
    V4_00556D80 pos;
    u8 state;
    u8 p21[0x21];
    u8 f42;
    u8 p43[5];
    f32 f48;
    u8 p4C[0x14];
    u8 f60;
    u8 p61[7];
    struct MorphedCritterVars *f68;
    u8 p6C[0x54];
    V4_00556D80 vC0;
    u8 pD0[0x28];
    f32 fF8;
} MorphedCritterMoby;
typedef struct {
    u8 p0[0xA0];
    V4_00556D80 posA0;
    u8 pB0[0x2474];
    s32 f2524;
} MorphedCritterOwner;
typedef struct MorphedCritterVars {
    u8 p0[0xB0];
    s32 fB0;
    u8 pB4[0xB4];
    u8 f168[0x18];
    s32 f180;
    u8 p184[8];
    MorphedCritterOwner *f18C;
} MorphedCritterVars;
typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1C[4];
    V4_00556D80 f20;
} MorphedCritterCollResult;

extern s32 damage_queue_get(void *, s32, s32);
extern void morphed_critter_burst_mp(void *);
extern f32 fast_atan2(f32, f32);
extern void blob_shadow_add(void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 walker_step(void *, void *, f32);
extern void moby_gravity_up(void *, void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 angle_between(f32, f32);
extern s32 D_001D72B0_sda; __asm__(".extern D_001D72B0_sda, 4");
extern s32 non_flat_gravity_mp_sda; __asm__(".extern D_001D72AC_sda, 4");
extern s32 D_L39_002429C0;
__asm__(".extern D_L39_002429C0, 16");
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern MorphedCritterCollResult coll_result;

/* Update of the animal (class 0x10AE) that a non-player object was turned into: it idles,
   wanders, runs from the player who changed it and settles onto the ground, and bursts when
   damaged or on some surfaces. */
void morphed_critter_update_mp(MorphedCritterMoby *moby) {
    V4_00556D80 goal;
    V4_00556D80 t1;
    V4_00556D80 pos;
    V4_00556D80 t30;
    V4_00556D80 t40;
    V4_00556D80 unused; /* never referenced: retail's frame has this 16-byte slot at 0x50 */
    Q_00556D80 x, y, r;
    MorphedCritterVars *pvars;
    MorphedCritterOwner *owner;
    f32 away_angle;
    f32 roll;
    f32 owner_dist;
    f32 ang;
    s32 material;
    void *walker;

    pvars = moby->f68;
    if (damage_queue_get(moby, 0x8010000, 0)) {
        morphed_critter_burst_mp(moby);
    }
    owner = pvars->f18C;
    away_angle = fast_atan2(moby->pos.x - owner->posA0.x, moby->pos.y - owner->posA0.y);
    blob_shadow_add(moby, 0.4f);
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->f60 & 2) {
            roll = rand_range_mp(0.0f, 100.0f);
            if (roll >= 0.0f && roll < 20.0f) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            if (roll >= 20.0f && roll < 40.0f) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            if (roll >= 40.0f && roll < 100.0f) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (moby->f42 == 2) {
            ang = angle_add(moby->fF8, 3.14159274f);
            moby_yaw_turn_towards(moby, ang, 0.000488692196f, pvars->f168, 0.000628318579f, 0.0314159282f);
        }
        owner_dist = vec_distance_xy(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f && D_001D72B0_sda == 0 && non_flat_gravity_mp_sda == 0) {
            moby_set_state(moby, 2, -1);
            moby_anim_blend(moby, 3, 0, 8);
            moby->f48 = 0.75f;
        }
        if (timer_tick(&pvars->f180)) {
            if (D_L39_002429C0 == 0 && non_flat_gravity_mp == 0) {
                if (rand_below_mp(2)) {
                    moby_set_state(moby, 5, -1);
                    pvars->f180 = (rand_int_mp(400, 600) * 5 + 2) / 6;
                    moby_anim_blend(moby, 3, 0, 8);
                    moby->f48 = 0.75f;
                } else {
                    moby_set_state(moby, 6, -1);
                    pvars->f180 = (rand_int_mp(180, 360) * 5 + 2) / 6;
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 6:
        if (moby->f60 & 2) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (timer_tick(&pvars->f180)) {
            moby_set_state(moby, 1, -1);
            pvars->f180 = (rand_int_mp(120, 600) * 5 + 2) / 6;
            moby_anim_blend(moby, rand_below_mp(2), 0, 8);
        }
        break;
    case 5:
        if (moby->f60 & 2) {
            moby_anim_blend(moby, 3, 0, 8);
            moby->f48 = 0.75f;
        }
        owner_dist = vec_distance_xy(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f) {
            moby_set_state(moby, 2, -1);
            moby->f48 = 0.1f;
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick(&pvars->f180)) {
            moby_set_state(moby, 1, -1);
            pvars->f180 = (rand_int_mp(400, 600) * 5 + 2) / 6;
        }
        walker = pvars->f168;
        moby_yaw_turn_towards(moby, angle_add(moby->fF8, rand_range_mp(-45.0f, 45.0f) * 0.0174532924f), 0.000209439531f, walker, 0.000628318579f, 0.0157079641f);
        vec_set_length(&t1, &moby->vC0, 10.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(goal) : "j"(r));
        pos = moby->pos;
        walker_step(moby, &goal, moby->fF8);
        if (pvars->fB0 >= 10) {
            moby_yaw_turn_towards(moby, angle_add(moby->fF8, 3.14159274f), 0.000558505359f, walker, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        owner_dist = vec_distance_xy(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f) {
            walker = pvars->f168;
            moby_yaw_turn_towards(moby, angle_add(moby->fF8, rand_range_mp(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, walker, 0.000628318579f, 0.0157079641f);
            vec_set_length(&t1, &moby->vC0, 10.0f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(goal) : "j"(r));
            pos = moby->pos;
            walker_step(moby, &goal, moby->fF8);
            if (pvars->fB0 >= 10) {
                moby_yaw_turn_towards(moby, angle_add(moby->fF8, 3.14159274f), 8.37758125e-05f, walker, 0.000628318579f, 0.0157079641f);
            } else if (angle_between(away_angle, moby->fF8) > 0.52359879f) {
                moby_yaw_turn_towards(moby, away_angle, 0.000558505359f, walker, 0.000628318579f, 0.0157079641f);
            }
        } else {
            moby->f48 = 1.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        moby_gravity_up(moby, &pos, 0);
        vec_set_length(&pos, &pos, 4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t30) : "j"(r));
        vec_set_length(&pos, &pos, -1.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t40) : "j"(r));
        if (coll_line(&t40, &t30, 0, moby, 0)) {
            if (coll_result.f18 != owner->f2524) {
                moby->pos = coll_result.f20;
            }
        }
        material = collision_hit_material();
        if (material > 0 && material != 10 && D_001D72B0_sda == 0) {
            morphed_critter_burst_mp(moby);
            return;
        }
        moby_set_state(moby, 0, -1);
        break;
    }
    pos = moby->pos;
    pos.z += 0.5f;
    moby->pos.z = raycast_down_height_front(&pos, 0, 0, 0.5f);
}
/* localdecomp:end func_L39_00556D80 */
