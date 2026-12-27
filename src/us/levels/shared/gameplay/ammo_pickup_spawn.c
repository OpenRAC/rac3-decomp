#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
/* localdecomp:start func_L01_0030EF98 */
extern struct Hero hero_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern s32 level_custom_gravity_us;
extern s32 item_ammo_owner(s32);
extern f32 rand_angle_us(void);
extern void gravity_direction_us(void *, void *, s32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_vec_set_vertical(void *, void *, void *, s32, f32);
extern struct Moby *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 gravity_height_at(void *);
extern void moby_update_bounds_us(void *);
extern void moby_lights_from_hero(void *);
extern void ammo_pickup_update_us(void);

/* Throws a class 0xCDB ammo pickup for `item` at `pos` and returns it, or 0 if it could not be
   spawned. When `rounds` is -1 the amount comes from the item's weapon row. */
struct Moby *ammo_pickup_spawn_us(void *a0, s32 a1, s32 a2, s32 a3) {
    struct WeaponRow *row;
    f32 v20[4];
    f32 v30[4];
    f32 f20;
    struct Moby *r;
    struct AmmoPickupVars *s1;
    s32 t;

    row = &weapon_table_l01_us[item_weapon_rows_us[item_ammo_owner(a1)]];
    *(vu0_q *)v30 = 0;
    v30[2] = rand_angle_us();
    *(vu0_q *)v20 = *(vu0_q *)v30;
    if (level_custom_gravity_us != 0) {
        gravity_direction_us(a0, v30, 1);
        v20[1] = fast_atan2_us(v30[2], vec_length_xy_us(v30));
        v20[2] = fast_atan2_us(v30[0], v30[1]);
    }
    vec_random_direction_length(v30, 0.0333333351f, 0.0666666701f);
    moby_vec_set_vertical(hero_us.body_moby, v30, v30, 0, rand_range_us(4.0f, 8.0f) * 0.0166666675f);
    f20 = rand_range_us(180.0f, 360.0f);
    r = debris_moby_spawn_us(hero_us.body_moby, 2, 0xCDB, 0, a0, v20, v30, 0xFF, f20,
                          rand_range_us(10.0f, 15.0f), 0xB4, 0, 0x80);
    if (r != 0) {
        r->state = 1;
        r->update = ammo_pickup_update_us;
        s1 = r->pvar;
        if (a2 == -1) {
            s1->rounds = weapon_table_l01_us[item_weapon_rows_us[item_ammo_owner(a1)]].pickup_rounds;
        } else {
            s1->rounds = a2;
        }
        t = level_custom_gravity_us;
        s1->item = a1;
        s1->unk_6C = (f32)a3;
        if (t != 0) {
            s1->position_z = gravity_height_at(&r->position);
        } else {
            s1->position_z = r->position.z;
        }
        moby_update_bounds_us(r);
        moby_lights_from_hero(r);
    }
    return r;
}
/* localdecomp:end func_L01_0030EF98 */
