#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/nanotech_holder_spawn.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* declared by functions of L01_003002A8.c, which this file was cut from */
extern u8 *moby_spawn(s32, s32);

/* localdecomp:start func_L01_00301798 */
extern u8 *moby_spawn(s32, s32);
extern s32 hero_max_health[];

/* Spawns the nanotech holder (class 0x326) inside a crate, with a color variant and three health
   amounts; when all three are 0 they default to a third, a quarter and a fifth of maximum
   health. Returns 0 if the crate's state is negative or no moby is free. */
u8 *func_L01_00301798(u8 *crate, s32 variant, s32 amount_1, s32 amount_2, s32 amount_3) {
    u8 *moby;
    u8 *pvars;
    s32 max_health;

    if ((s8)crate[32] < 0)
        return 0;
    moby = moby_spawn(806, 192);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 104);
        moby[48] = 64;
        moby[32] = 0;
        *(u8 **)(moby + 184) = crate;
        pvars[87] = variant;
        *(s32 *)(pvars + 128) = amount_1;
        *(s32 *)(pvars + 132) = amount_2;
        *(s32 *)(pvars + 136) = amount_3;
        if (amount_1 == 0 && amount_2 == 0 && amount_3 == 0) {
            max_health = hero_max_health[0];
            *(s32 *)(pvars + 140) = 0;
            *(s32 *)(pvars + 132) = max_health / 4;
            *(s32 *)(pvars + 128) = max_health / 3;
            *(s32 *)(pvars + 136) = max_health / 5;
        } else {
            *(s32 *)(pvars + 140) = 1;
        }
        *(u16 *)(moby + 52) |= 65;
        *(s32 *)(moby + 152) = 0;
        *(u128_t *)(moby + 16) = *(u128_t *)(crate + 16);
    }
    return moby;
}
/* localdecomp:end func_L01_00301798 */

LINKER_REMNANT("asm/levels", func_L01_003018B0);

/* localdecomp:start func_L01_003018B8 */
typedef struct {
    u8 pad0[0x18];
    u8 *object;
    u8 pad1c[0xc];
    f32 height;
} NanotechFallHit;
extern NanotechFallHit coll_result;
extern f32 coll_hit_z[];
/* Makes a freed nanotech holder fall: rides a moving platform it has landed on, finds the ground
   with a collision line, and accelerates downward until it rests there. Outside the current
   level chunk it is put in state 5. */
void nanotech_holder_fall(u8 *moby)
{
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void offset_down_gravity(Vec4 *, Vec4 *, Vec4 *, f32);
    extern s32 coll_line(Vec4 *, s32 *, s32, s32, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 moby_moving_collision(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    Vec4 bottom, top, zero;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Vec4 *position = (Vec4 *)(moby + 0x10);
    s32 hit_found = 0;
    f32 floor_z;
    if (!level_chunk_is_current_at(position)) {
        moby_set_state(moby, 5, -1);
        return;
    }
    if (*(void **)(pvars + 0xc)) {
        qzero(&zero);
        moby_pin_apply(moby, *(void **)(pvars + 0xc), pvars + 0x70, &zero, position, &zero);
    }
    bottom = *position;
    offset_down_gravity(position, &bottom, &bottom, -0.5f);
    top = bottom;
    offset_down_gravity(position, &top, &top, 1.5f);
    if (coll_line(&bottom, (s32 *)&top, 2, (s32)moby, 0)) {
        hit_found = 1;
        floor_z = coll_hit_z[0];
    } else {
        floor_z = top.f[2];
    }
    if (hit_found && coll_result.object) {
        if (moby_is_class_500_to_540(coll_result.object)) {
            *(f32 *)(pvars + 0x10) = *(f32 *)(coll_result.object + 0x10);
            *(f32 *)(moby + 0x10) = *(f32 *)(pvars + 0x10);
            *(f32 *)(pvars + 0x14) = *(f32 *)(coll_result.object + 0x14);
            *(f32 *)(moby + 0x14) = *(f32 *)(pvars + 0x14);
            *(f32 *)(moby + 0x18) = coll_result.height;
            *(Vec4 *)(pvars + 0x10) = *(Vec4 *)(moby + 0x10);
            offset_down_gravity((Vec4 *)(moby + 0x10), (Vec4 *)(pvars + 0x10), (Vec4 *)(pvars + 0x10), -0.5f);
        } else if (!*(void **)(pvars + 0xc) && moby_moving_collision(coll_result.object)) {
            void *hit = coll_result.object;
            *(void **)(pvars + 0xc) = hit;
            moby_pin_set(moby, hit, moby + 0x10, moby + 0xf0, pvars + 0x70, &zero);
        }
    }
    if (*(f32 *)(moby + 0x18) <= floor_z) {
        *(f32 *)(moby + 0x18) = floor_z;
        moby[0xbc] = 0;
        *(s32 *)(pvars + 0x50) = 0;
    } else {
        moby[0xbc] = 1;
        if (*(void **)(pvars + 0xc)) *(f32 *)(pvars + 0x78) -= *(f32 *)(pvars + 0x50);
        else *(f32 *)(moby + 0x18) -= *(f32 *)(pvars + 0x50);
        *(f32 *)(pvars + 0x50) += 0.00392f;
        *(f32 *)(pvars + 0x50) = *(f32 *)(pvars + 0x50) > 0.3f ? 0.3f : *(f32 *)(pvars + 0x50);
    }
}
/* localdecomp:end func_L01_003018B8 */
