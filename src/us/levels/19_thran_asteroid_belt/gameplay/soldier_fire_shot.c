#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003B2538 (src/levels/19_thran_asteroid_belt/L19_003B1A80.c) */
#include "vu0.h"
extern s32 func_0037E1D8(s32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern void func_00388830(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L19_003B08B0 */
extern f32 moby_anim_frame_number(void *);
extern void vec_random_direction_length(f32 *, f32, f32);
extern s32 soldier_line_of_fire_clear(u8 *obj);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern u8 *shot_spawn_us(void *, void *, void *, f32, s32);

/* At certain animation frames, spawns a projectile from a joint of the moby, aimed at a target
 * point with random jitter; returns 1 when it is not time yet and 0 when the spawn check fails. */
s32 soldier_fire_shot_us(u8 *obj) {
    vu0_v4 f;
    vu0_v4 g;
    vu0_v4 e;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c[4];
    u8 *v;
    u8 *p;
    s32 t;
    s32 n;

    v = *(u8 **)(obj + 0x68);
    t = (s32)moby_anim_frame_number(obj);
    if (*(s16 *)(v + 0x382) == 4) {
        if (t < 4 || t >= 12)
            return 1;
        *(s16 *)(v + 0x382) = 12;
        n = 3;
    } else {
        if (t < 12)
            return 1;
        *(s16 *)(v + 0x382) = 4;
        n = 2;
    }
    a = *(vu0_v4 *)(v + 0x220);
    p = *(u8 **)(v + 0x230);
    if (p != 0 && a.z + 5.0f < *(f32 *)(obj + 0x18))
        a = *(vu0_v4 *)(p + 0x10);
    if (func_0037E1D8(4) == 0) {
        vec_random_direction_length(&b.x, 0.8f, 1.2f);
        if (func_0037E1D8(2))
            b.x = -b.x;
        if (func_0037E1D8(2))
            b.y = -b.y;
        vec_add_ab(&a, &a, &b);
    }
    if (soldier_line_of_fire_clear(obj) == 0)
        return 0;
    func_003BD9A0(obj, n, c);
    func_003886E8(&e, &c[0], 0.1f);
    vec_add_ba(&f, &c[3], &e);
    vec_sub_ba(&g, &a, &f);
    func_00388830(&b, &g, 0.3f);
    vec_add_ab(&f, &b, &f);
    func_00388830(&g, &g, 0.25f);
    p = shot_spawn_us(obj, &f, &g, *(u8 *)(v + 0x44), 0);
    if (p != 0)
        *(u8 **)(p + 0xB8) = obj;
    return 1;
}
/* localdecomp:end func_L19_003B08B0 */
