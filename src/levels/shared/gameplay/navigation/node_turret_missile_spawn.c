#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00561D28 */
/* from `homing_projectile_spawn` (rac3, level 22), the same object spawner */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern u8 *moby_damage_record(s32);
/* Spawns a homing projectile (class 0x1B1E) at pos with velocity vel and returns it. The
   lifetime is given in 60 Hz frames; a target moby with no special flag is remembered for
   homing. */
u8 *node_turret_missile_spawn(s32 owner, u128_t *pos, u128_t *vel, s32 damage, s32 a4, f32 trail_scale, s32 target, f32 turn_limit, s32 lifetime, f32 blast_radius) {
    u8 *moby = moby_spawn(0x1B1E, 0x80);
    u8 *pvars;
    u8 *target_record;
    u128_t tmp;
    u8 *c0;
    u8 *d0;
    u8 *e0;
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        moby_follow_parent(moby, owner);
        c0 = moby + 0xC0;
        d0 = moby + 0xD0;
        e0 = moby + 0xE0;
        *(u128_t *)(moby + 0x10) = *pos;
        tmp = *vel;
        vec_set_length(&tmp, &tmp, 1.0f);
        *(u128_t *)c0 = tmp;
        vec3_cross(d0, c0, e0);
        vec3_cross(e0, d0, c0);
        *(u128_t *)pvars = *vel;
        *(s32 *)(pvars + 0x14) = owner;
        *(s32 *)(pvars + 0x18) = damage;
        *(s32 *)(pvars + 0x1C) = a4;
        *(f32 *)(pvars + 0x20) = trail_scale;
        *(f32 *)(pvars + 0x28) = turn_limit;
        *(f32 *)(pvars + 0x2C) = blast_radius;
        *(u16 *)(pvars + 0x12) = 0;
        *(u16 *)(pvars + 0x10) = (lifetime * 5 + 2) / 6;
        if (target != 0) {
            target_record = moby_damage_record(target);
            *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x100;
            if (target_record != 0) {
                *(u16 *)(target_record + 0x1E) = *(u16 *)(target_record + 0x1E) | 0x80;
                if (target_record[0xB] != 0) {
                    *(s32 *)(pvars + 0x24) = 0;
                } else {
                    *(s32 *)(pvars + 0x24) = target;
                }
            }
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.5f;
    }
    return moby;
}
/* localdecomp:end func_L39_00561D28 */
