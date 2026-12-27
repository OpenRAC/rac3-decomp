#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "vu0.h"

/* localdecomp:start func_L01_00344A88 */
#include "structs/moby.h"
/* The small missile's pvars (class 0xA82). Named from open-rac-engine docs/research/weapons.md,
   "The small missile", and from what this spawner and its update (`small_missile_flight`) do with them;
   unk_ fields are ones neither says more about. */
typedef struct {
    Vec4f velocity;                /* 0x00: the direction times speed / 50 */
    u8 pad_10[0x50 - 0x10];
    struct Moby *target;           /* 0x50: the first target (the Decimator passes its parent missile) */
    s32 unk_54;                    /* 0x54 */
    f32 wander_a;                  /* 0x58: probably the aim point's wander angles */
    f32 wander_b;                  /* 0x5C */
    f32 speed;                     /* 0x60 */
    u8 pad_64[0x68 - 0x64];
    f32 max_speed;                    /* 0x68 */
    u8 pad_6C[0x6E - 0x6C];
    s16 light;                     /* 0x6E: `projectile_curve_acquire`'s handle (effects.md: a light on the missile) */
    f32 acceleration;              /* 0x70 */
    f32 damage;                    /* 0x74 */
    u8 rgba[4];                    /* 0x78 */
    u8 search;                     /* 0x7C: set when it is spawned without a target */
    u8 pad_7D[0x7E - 0x7D];
    u16 flags;                     /* 0x7E */
    u8 weave;                      /* 0x80: also picks the scale, 0.025 when set, else 0.015 */
    u8 hit_as_owner;               /* 0x81 */
    u8 pad_82[0x84 - 0x82];
    f32 weave_phase;               /* 0x84: weapons.md: a phase moving 3-5 degrees a frame */
    f32 weave_rate;                /* 0x88 */
} SmallMissileVars;
extern s32 free_moby_count;
/*
 * Spawns a class-0xA82 small missile, the Decimator's seekers and the missiles of the V5 agents
 * and the Megaturret (open-rac-engine docs/research/weapons.md).
 */
struct Moby *small_missile_spawn(vu0_q *position, Vec4f *direction, u8 r, u8 g, u8 puff_delay, u8 tight_homing, u16 flags, struct Moby *target, f32 speed, f32 max_speed, f32 acceleration, f32 damage, s32 weave, s32 hit_as_owner)
{
    extern struct Moby *moby_spawn(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    extern void moby_update_bounds(void *);
    struct Moby *missile;
    struct SmallMissileVars *vars;
    if (free_moby_count < 17) return 0;
    missile = moby_spawn(0xA82, 0xC0);
    if (missile) {
        vars = missile->pvar;
        *(vu0_q *)&missile->position = *position;
        vec_set_length(&((SmallMissileVars *)vars)->velocity, direction, speed * 0.020000001f);
        missile->state = 0;
        {
            s32 full = 0xFF;
            missile->draw_dist = full;
            missile->update_dist = full;
        }
        vars->target = target;
        vars->unk_54 = 0;
        missile->mode_flags |= 0x100;
        vars->speed = speed;
        vars->max_speed = max_speed;
        vars->acceleration = acceleration;
        vars->rgba_78 = r;
        vars->rgba_79 = g;
        vars->rgba_7A = puff_delay;
        vars->rgba_7B = tight_homing;
        vars->damage = damage;
        vars->flags = flags;
        vars->wander_b = 0;
        vars->wander_a = 0;
        vars->hit_as_owner = hit_as_owner;
        vars->weave = weave;
        missile->scale = weave ? 0.025f : 0.015f;
        missile->state_time = 0;
        vars->weave_phase = rand_angle();
        vars->weave_rate = rand_range_signed(3.0f, 5.0f);
        if (target == 0) vars->search = 1;
        else vars->search = 0;
        vars->light = projectile_curve_acquire(missile, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(missile);
    }
    return missile;
}
/* localdecomp:end func_L01_00344A88 */
