#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"

#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
extern f32 rand_range_signed_us(f32, f32);

/* localdecomp:start func_L09_003DE818 */
#include "vu0.h"

extern f32 vehicle_bullet_trail_size_us;
__asm__(".extern D_L09_001DF0B4, 4");
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_tyhrranosis_us[];
extern u8 *particle_texture_lists_tyhrranosis_us[];
extern u8 *D_L09_0022016C[];
extern u8 hero_gravity_down_us[];
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern struct VehicleBulletTrailRecord *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(f32 *, f32);
extern struct VehicleBulletTrailRecord *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
/* Leaves a trail behind the bullet: ten glowing sprites spaced along this frame's path, blue or
   orange at random, and one fire puff. */
void vehicle_bullet_trail_us(struct Moby *m, vu0_v4 *pa, vu0_v4 *pb) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v30;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 v60;
    vu0_v4 *vel;
    f32 len;
    f32 sc;
    s32 n;
    s32 i;
    sc = vehicle_bullet_trail_size_us * 210000.0f;
    a = *pa;
    vel = m->pvar;
    b = *pb;
    len = vec_length_us(vel);
    n = (s32)(len / 0.1f);
    c = b;
    vec_sub_ab(&d, &a, &b);
    vec_set_length_us(&d, &d, len / (f32)n);
    for (i = 0; i < 10; i++) {
        s32 life = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct VehicleBulletTrailRecord *p;
        u8 v;
        struct WeaponRow *e;
        struct WeaponRow *e2;
        f32 s = rand_range_us(0.1f, 0.3f) * 0.01666666753590107f;
        vec_scale_us(&v30, hero_gravity_down_us, -s);
        r = rand_int_us(6, 0xC);
        if (random_next_us() & 2) {
            size = 0x40;
            color = 0x306FFF;
            e = &weapon_table_tyhrranosis_us[item_weapon_rows_us[0x2F]];
            if (e->level == 0) color = 0xFFFF;
        } else {
            size = 0x60;
            color = 0x2020FF;
            e2 = &weapon_table_tyhrranosis_us[item_weapon_rows_us[0x2F]];
            if (e2->level == 0) color = 0x207F7F;
        }
        p = particle_spawn_sprite_us(&c, &v30, r, color, life, size, 0, sc, sc * 0.05f, 0.0f, 0);
        vec_add_ab(&c, &c, &d);
        if (p != 0) {
            if (rand_below_us(2))
                p->unk_02 = particle_texture_lists_tyhrranosis_us[0x184 / 4][4];
            else
                p->unk_02 = particle_texture_lists_tyhrranosis_us[0x184 / 4][5];
            p->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    {
        s32 color;
        s32 x;
        struct VehicleBulletTrailRecord *p;
        vec_scale_us(&v60, vel, -0.033333335071802139f);
        color = 0x7F80DFFF;
        vec_jitter_us(&v60.x, 0.10000000894069672f);
        v60.z += 0.050000004470348358f;
        if (rand_below_us(2)) color = 0x7F407FFF;
        x = rand_int_us(10, 20);
        p = particle_spawn_fire_puff_us(&m->position, &v60, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->unk_2C = 0.0016666667070239782f;
            p->unk_02 = *D_L09_0022016C[0];
        }
    }
}
/* localdecomp:end func_L09_003DE818 */
