#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D6248 (src/levels/shared/L40_003D6248.c): 0.0942478 -> 0.0785398; 76 -> 91 */
typedef struct { s32 id; s32 pad[5]; } AmmoPickupRow;

/* localdecomp:start func_L40_003D60B0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[4];
    vu0_v4 f20;
} AmmoPickupGroundHit;
extern AmmoPickupGroundHit coll_result_l40_us;
__asm__(".extern D_L40_002412A0, 16");
extern s32 *D_L40_002412A0;
__asm__(".extern D_L40_00246B04, 4");
extern f32 pickup_collect_range_sq_l40_us;
extern s32 pickup_spawn_allowed(u8 *);
extern void func_003BD360(void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 func_00389380(f32, f32);
extern void func_003BF2F8(f32 *out, u8 *axis, f32 angle);
extern void func_00389118(void *out, void *a, void *b);
extern void func_003BF360(void *, void *);
extern u8 *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(u8 *, u8 *);
extern void ammo_pickup_draw_sparkles(u8 *);

/* Steps a projectile-like moby: state 0 sets it up with a collision test and per-class values then
 * moves to state 1; state 1 clears flags and spins or rotates it by angle_add or
 * quat_from_axis_angle, removing itself when done. */
void ammo_pickup_update_mp(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    vu0_v4 a;
    vu0_v4 b;
    AmmoPickupRow *e;
    s32 i;
    u8 *p;

    switch (*(u8 *)(m + 0x20)) {
    case 0:
        if (pickup_spawn_allowed(m) == 0) {
            func_003BD360(m);
            break;
        }
        func_00388830(&a, m + 0xE0, 0.5f);
        vec_add_ba(&a, &a, m + 0x10);
        func_00388830(&b, m + 0xE0, -20.0f);
        vec_add_ab(&b, &b, m + 0x10);
        if (func_003CE740(&a, &b, 2, 0, 0) != 0 && coll_result_l40_us.f18 == 0) {
            func_00388830(m + 0x10, m + 0xE0, 0.75f);
            vec_add_ba(m + 0x10, m + 0x10, &coll_result_l40_us.f20);
        }
        *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.5f;
        *(s32 *)(v + 0x18) = 0;
        *(s32 *)(v + 0x14) *= 1000;
        e = mp_class_table_find(*(s16 *)(m + 0xAA));
        *(s32 *)(v + 0x10) = e->pad[0];
        *(s32 *)(v + 0x20) = e->pad[1];
        *(s32 *)(v + 0x24) = e->pad[2];
        *(s32 *)(v + 0x28) = e->pad[3];
        *(s32 *)(v + 0x2C) = e->pad[4];
        moby_make_guber(m, -1, 1);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            *(u16 *)(m + 0x34) &= ~0x41;
        }
        if (*(f32 *)(m + 0xF0) == 0.0f && *(f32 *)(m + 0xF4) == 0.0f) {
            *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 0.0785398185f);
        } else {
            func_003BF2F8((f32 *)&a, m + 0xE0, 0.0785398185f);
            func_00389118(m + 0xC0, m + 0xC0, &a);
            func_00389118(m + 0xD0, m + 0xD0, &a);
            func_003BF360(m + 0xC0, m + 0xF0);
        }
        if (*(u8 *)(m + 0x31) != 0) {
            ammo_pickup_draw_sparkles(m);
        }
        for (i = 0; i < *D_L40_002412A0; i++) {
            p = hero_local_get(i);
            if (p == 0) {
                continue;
            }
            if (vec_distance_squared(p + 0xA0, m + 0x10) < pickup_collect_range_sq_l40_us && pickup_player_can_take(p, m) != 0) {
                *(u16 *)(m + 0x34) |= 0x41;
                moby_set_state(m, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (++*(u16 *)(m + 0x96) >= 0x5B) {
            *(u16 *)(m + 0x34) &= ~0x41;
            moby_set_state(m, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            *(u16 *)(m + 0x34) |= 0x41;
        }
        break;
    }
}
/* localdecomp:end func_L40_003D60B0 */
