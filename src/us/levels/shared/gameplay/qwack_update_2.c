#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/shared_weapons_records.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00382A08 */
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 hero_gravity_down_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures_us[];
extern u8 *sparkle_textures_us[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern s32 random_next_us(void);
extern void vec_jitter_us(void *, f32);
extern u8 *func_L01_00466F98_00382A08(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct Particle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Leaves the Suck Cannon shot's trail between its old and new positions: a line of puffs (fewer
   and smaller from V2) and now and then a fiery one. */
void suck_shot_trail_us(struct Moby *moby, void *first, void *second) {
    vu0_v4 start, end, velocity, point, step, smoke;
    struct ClassL01_00382a08Vars *vars;
    u8 *particle;
    struct Particle *puff;
    s32 tint, count, i, level, life, spin, color, alpha;
    f32 size, length, speed;

    *(vu0_q *)&start = *(vu0_q *)first;
    *(vu0_q *)&end = *(vu0_q *)second;
    vars = moby->pvar;
    size = rand_range_us(0.75f, 1.0f) * 210000.0f;
    length = vec_length_us(vars);
    count = (s32)(length / 0.1f);
    point = end;
    vec_sub_ab(&step, &start, &end);
    vec_set_length_us(&step, &step, length / (f32)count);
    level = weapon_table_l01_us[item_weapon_rows_us[0x87]].level;
    if (level >= 2) {
        count -= 5;
        size = rand_range_us(0.2f, 0.4f) * 210000.0f;
        if (count < 0) {
            count = 0;
        }
    }
    for (i = 0; i < count; i++) {
        spin = (s32)rand_range_signed_us(1.0f, 3.0f);
        speed = rand_range_us(0.1f, 0.2f) * NTSC_FRAME_TIME;
        vec_scale_us((vu0_q *)&velocity, (vu0_q *)hero_gravity_down_us, -speed);
        life = rand_int_us(12, 15);
        if (random_next_us() & 2) {
            alpha = 95;
            color = 0x404040;
        } else {
            alpha = 79;
            color = 0x404050;
        }
        point.x += rand_range_us(0.35f, -0.35f);
        point.y += rand_range_us(0.35f, -0.35f);
        point.z += rand_range_us(0.35f, -0.35f);
        particle = func_L01_00466F98_00382A08(&point, zero_vector_us_l01, life, alpha, color, spin, size, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&point, &point, &step);
        if (particle) {
            particle[2] = level >= 2 ? *particle_type_textures_us[0x5B] : *particle_type_textures_us[0x17];
            if (alpha == 0x40) {
                particle[3] = 0x48;
            }
        }
    }
    if (vars->timer < 60 && rand_below_us(2)) {
        vec_scale_us((vu0_q *)&smoke, (vu0_q *)vars, -0.033333335f);
        vec_jitter_us(&smoke, 0.100000009f);
        smoke.z += 0.0500000045f;
        tint = 0x7F80DFFF;
        if (rand_below_us(2)) {
            tint = 0x7F407FFF;
        }
        puff = particle_spawn_fire_puff_us(&moby->position, &smoke, tint, 255, rand_int_us(10, 20), 0, -1, -1, 0, 94500.0f);
        if (puff) {
            puff->data.fire_puff.velocity.w = 0.0016666667f;
            puff->texture = *sparkle_textures_us[0];
        }
    }
}
/* localdecomp:end func_L01_00382A08 */
