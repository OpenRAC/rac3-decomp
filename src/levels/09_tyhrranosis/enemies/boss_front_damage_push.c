#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);

/* localdecomp:start func_L09_003BE228 */
extern void func_L01_00446760(void *, void *, s32, f32, void *);

/* Damages whatever is in a radius 3.5 sphere just ahead of the boss and pushes it forwards. */
void func_L09_003BE228(u8 *boss) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 push;
    u8 damage_info[0x30];
    u8 *pvars = *(u8 **)(boss + 0x68);
    position = *(vu0_v4 *)(boss + 0x10);
    offset.x = func_0038D098(*(f32 *)(boss + 0xF8));
    offset.y = func_0038D0B0(*(f32 *)(boss + 0xF8));
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    push.x = func_0038D098(*(f32 *)(boss + 0xF8)) * 3.0f;
    push.y = func_0038D0B0(*(f32 *)(boss + 0xF8)) * 3.0f;
    push.z = 0.5f;
    push.w = 5627.9248f;
    func_L01_00446760(damage_info, boss, 0x10001, pvars[0x44], &push);
    func_003D4D00(&position, 0, boss, damage_info, 3.5f);
}
/* localdecomp:end func_L09_003BE228 */
