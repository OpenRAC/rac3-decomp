#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_0034F080 (src/levels/24_insomniac_museum/L24_0034F040.c): 0.2 -> 0.166667 */
#include "vu0.h"
typedef struct {
    u8 p0[0x80];
    vu0_q x80;
    vu0_q x90;
    u8 pA0[0x30];
    vu0_q xD0;
    u8 pE0[0x108 - 0xE0];
    f32 x108;
    u8 p10C[0x19E0 - 0x10C];
    s32 x19E0;
    s16 x19E4;
    u8 p19E6[0x25C0 - 0x19E6];
    u8 *x25C0;
    u8 p25C4[0x25E5 - 0x25C4];
    u8 x25E5;
} VehicleRiderHero;
extern VehicleRiderHero hero_us;

/* localdecomp:start func_L24_0034E1A0 */
#include "vu0.h"
typedef struct {
    vu0_q x0;
    u8 p10[0x2540 - 0x10];
    u8 *x2540;
} VehicleDismountHero;
extern VehicleDismountHero hero_position_us;
extern vu0_q D_L24_001E21A0_0034E1A0;
extern vu0_q D_L24_001E8F60_0034E1A0;
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Resets the hero for a spawn at the moby: clears hero fields, builds a point 2.5 units along a
 * fixed direction from the moby, pushes it out of collision and stores it as the hero position. */
void vehicle_unseat_hero(u8 *obj) {
    VehicleRiderHero *g;
    f32 v[4];
    vu0_q a, c, r;

    hud_draw_callback_set(0, 0, 1);
    g = &hero_us;
    g->x25E5 = 0;
    hero_change_state_us(0, 1);
    *(vu0_q *)v = D_L24_001E21A0_0034E1A0;
    g->x19E4 = -1;
    g->x108 = 0.166666672f;
    g->x19E0 = 0;
    v[2] = 0.0f;
    func_00388830(v, v, 2.5f);
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(obj + 0x10)));
    *(s32 *)(obj + 0x98) = 0;
    v[2] = 0.7f;
    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_v4 *)v));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(c));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)v) : "j"(r));
    if (func_003CE740(&g->x80, v, 2, g->x25C0, 0) != 0) {
        *(vu0_q *)v = D_L24_001E8F60_0034E1A0;
        if (coll_sphere_push(v, 2, g->x25C0, 0.4f) != 0) {
            *(vu0_q *)v = D_L24_001E8F60_0034E1A0;
        }
    }
    hero_position_us.x0 = *(vu0_q *)v;
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    *(s32 *)(hero_position_us.x2540 + 0x9C) = 0;
}
/* localdecomp:end func_L24_0034E1A0 */
