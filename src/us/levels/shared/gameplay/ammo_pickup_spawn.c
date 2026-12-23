#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_0030EF98 */
typedef int s128_0030F288 __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s32 i[0xA80]; u8 *ptr[0xA80]; s128_0030F288 q[0x2A0]; } AmmoSpawnHero;
typedef struct { u8 pad0[0x88]; u16 w88; u8 pad8A[0xF0 - 0x8A]; } AmmoSpawnWeaponRow;
extern AmmoSpawnHero hero_us;
extern AmmoSpawnWeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern s32 level_custom_gravity_us;
extern s32 item_ammo_owner(s32);
extern f32 func_0037E2A8(void);
extern void func_003BFC18(void *, void *, s32);
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern void moby_vec_set_vertical(void *, void *, void *, s32, f32);
extern u8 *func_L01_003F5830(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 gravity_height_at(void *);
extern void func_003C26C8(void *);
extern void moby_lights_from_hero(void *);
extern void ammo_pickup_update_us(void);

u8 *ammo_pickup_spawn_us(void *a0, s32 a1, s32 a2, s32 a3) {
    AmmoSpawnWeaponRow *row;
    f32 v20[4];
    f32 v30[4];
    f32 f20;
    u8 *r;
    u8 *s1;
    s32 t;

    row = &weapon_table_l01_us[item_weapon_rows_us[item_ammo_owner(a1)]];
    *(s128_0030F288 *)v30 = 0;
    v30[2] = func_0037E2A8();
    *(s128_0030F288 *)v20 = *(s128_0030F288 *)v30;
    if (level_custom_gravity_us != 0) {
        func_003BFC18(a0, v30, 1);
        v20[1] = func_00388A28(v30[2], func_003887A0(v30));
        v20[2] = func_00388A28(v30[0], v30[1]);
    }
    vec_random_direction_length(v30, 0.0333333351f, 0.0666666701f);
    moby_vec_set_vertical(hero_us.ptr[0x25C0 / 4], v30, v30, 0, func_0037E250(4.0f, 8.0f) * 0.0166666675f);
    f20 = func_0037E250(180.0f, 360.0f);
    r = func_L01_003F5830(hero_us.ptr[0x25C0 / 4], 2, 0xCDB, 0, a0, v20, v30, 0xFF, f20,
                          func_0037E250(10.0f, 15.0f), 0xB4, 0, 0x80);
    if (r != 0) {
        r[0x20] = 1;
        *(void (**)(void))(r + 0x64) = ammo_pickup_update_us;
        s1 = *(u8 **)(r + 0x68);
        if (a2 == -1) {
            *(s32 *)(s1 + 0x60) = weapon_table_l01_us[item_weapon_rows_us[item_ammo_owner(a1)]].w88;
        } else {
            *(s32 *)(s1 + 0x60) = a2;
        }
        t = level_custom_gravity_us;
        *(s32 *)(s1 + 0x68) = a1;
        *(f32 *)(s1 + 0x6C) = (f32)a3;
        if (t != 0) {
            *(f32 *)(s1 + 0x74) = gravity_height_at(r + 0x10);
        } else {
            *(f32 *)(s1 + 0x74) = *(f32 *)(r + 0x18);
        }
        func_003C26C8(r);
        moby_lights_from_hero(r);
    }
    return r;
}
/* localdecomp:end func_L01_0030EF98 */
