#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DBDA0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003DBDA0 */
#include "vu0.h"
extern u8 ryno_weapon_row_index_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern f32 zero_vector_us_l01;
/* The RY3NO missile's blast at center: damages a 1.25-unit radius with the current weapon row's
   damage and spawns sparks and five rings. */
void ryno_missile_v2_burst_us(u8 *owner, f32 *origin) {
    extern f32 fast_atan2_us(f32, f32);
    extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_burst(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 delta;
    f32 velocity[4], point[4];
    f32 heading, speed, pitch, angle;
    struct WeaponRow *row;
    f32 *v, *p;
    s32 spin, i;
    vec_sub_ab(&delta, &D_L01_001E2A40_003DBDA0, origin);
    heading = fast_atan2_us(delta.x, delta.y);
    row = &weapon_table_l01_us[ryno_weapon_row_index_us[0]];
    ball_damage_pushed(owner, origin, 0x08110000, 1.25f, row->damage, 1.0f, 0, 1, 0);
    p = point;
    v = velocity;
    for (i = 0; i < 4; i++) {
        speed = rand_range_us(0.5f, 1.0f);
        spin = (s32)rand_range_signed_us(1.0f, 2.0f);
        rand_range_us(0.05f, 0.2f);
        {
            f32 units = 210000.0f;
            pitch = rand_range_us(0.0f, 1.3962633609771729f);
            angle = angle_add_us(heading, rand_range_signed_us(0.0f, 1.3962633609771729f));
            dir_from_angles_us(v, speed * 0.0166666675f, angle, pitch);
            point[0] = origin[0] + rand_range_signed_us(0.0f, 0.1f);
            point[1] = origin[1] + rand_range_signed_us(0.0f, 0.1f);
            point[2] = origin[2] + rand_range_signed_us(0.0f, 0.1f);
            particle_spawn_ember_us(p, v, 30, 127, 0x20207F, spin, rand_range_us(0.05f, 0.2f) * units, 500.0f, 1.0f, 0.0f, 1.0f);
        }
    }
    particle_spawn_burst(origin, 80, 0x64A0A0FF, 2, 4, &zero_vector_us_l01, 0, 1, 6, 1, 0.1f, 1.05f);
    particle_spawn_burst(origin, 60, 0x3C0A32F7, 2, 0, &zero_vector_us_l01, 0, 0, 6, 1, 0.4f, 2.05f);
    particle_spawn_burst(origin, 80, 0x320A32F7, 0, 2, &zero_vector_us_l01, 0, 4, 6, 1, 0.15f, 1.65f);
    particle_spawn_burst(origin, 54, 0x3C0014F7, 2, 0, &zero_vector_us_l01, 3, 0, 6, 1, 0.5f, 2.35f);
    particle_spawn_burst(origin, 54, 0x1E0014F7, 1, -2, &zero_vector_us_l01, 3, 4, 6, 1, 0.3f, 1.75f);
}
/* localdecomp:end func_L01_003DBDA0 */
