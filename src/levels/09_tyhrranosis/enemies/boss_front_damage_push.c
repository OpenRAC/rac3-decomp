#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void ball_damage(void *, s32, void *, void *, f32);

/* localdecomp:start func_L09_003BE228 */
extern void damage_info_fill(void *, void *, s32, f32, void *);

/* Damages whatever is in a radius 3.5 sphere just ahead of the boss and pushes it forwards. */
void boss_front_damage_push(u8 *boss) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 push;
    u8 damage_info[0x30];
    u8 *pvars = *(u8 **)(boss + 0x68);
    position = *(vu0_v4 *)(boss + 0x10);
    offset.x = fast_cos(*(f32 *)(boss + 0xF8));
    offset.y = fast_sin(*(f32 *)(boss + 0xF8));
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    push.x = fast_cos(*(f32 *)(boss + 0xF8)) * 3.0f;
    push.y = fast_sin(*(f32 *)(boss + 0xF8)) * 3.0f;
    push.z = 0.5f;
    push.w = 5627.9248f;
    damage_info_fill(damage_info, boss, 0x10001, pvars[0x44], &push);
    ball_damage(&position, 0, boss, damage_info, 3.5f);
}
/* localdecomp:end func_L09_003BE228 */
