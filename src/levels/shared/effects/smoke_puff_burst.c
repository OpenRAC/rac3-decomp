#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_0041B350 */
__asm__(".extern D_00241120, 16");
extern s32 *local_player_count_ptr;
extern s32 mp_map_id;
__asm__(".extern D_L41_00247700, 4");
__asm__(".extern D_L41_002476FC, 4");
extern s32 smoke_burst_colour;
extern s32 smoke_burst_alt_colour;
extern u8 *particle_texture_table[];
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);

/* smoke_puff_burst: spawns count sprite particles (smoke or dust) at a moby, each with a random
   velocity, size and life, and a color that depends on the current map. With 3 or more local
   players it spawns a third as many. size_gain is the growth of the sprite, size_min/max its
   size range, speed_min/max the speed range and rise_min/max the upward speed range. */
void smoke_puff_burst(void *moby, s32 count, f32 size_gain, f32 size_min, f32 size_max, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max) {
    f32 velocity[4];
    s32 i;
    u8 *particle;
    s32 colour;
    f32 size;
    f32 k;

    s32 spawn_count = count;
    if (*local_player_count_ptr >= 3) {
        spawn_count = count / 3;
    }
    count = spawn_count;
    i = 0;
    if (count > i) do {
        k = 0.020000001f;
        vec_random_direction_length(velocity, speed_min * k, speed_max * k);
        velocity[2] = rand_range_mp(rise_min, rise_max) * k;
        k = 0.0f;
        size = rand_range_mp(size_min, size_max);
        colour = rand_below_mp(3) != 0 ? smoke_burst_colour : smoke_burst_alt_colour;
        switch (mp_map_id) {
        case 0x2A:
        case 0x34:
            colour = rand_below_mp(3) != 0 ? 0x273538 : 0x263438;
            break;
        case 0x29:
        case 0x2D:
        case 0x33:
        case 0x37:
            colour = rand_below_mp(3) != 0 ? 0x282720 : 0x272418;
            break;
        }
        particle = particle_spawn_sprite(moby, velocity, (rand_int_mp(0x5A, 0x96) * 5 + 2) / 6, colour, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, size_gain * 0.00040000002f, 0);
        if (particle != 0) {
            u8 b = particle_texture_table[0][rand_below_mp(3) + 0xA];
            particle[3] = 0x44;
            particle[2] = b;
        }
        i++;
    } while (i < count);
}
/* localdecomp:end func_L41_0041B350 */

/* localdecomp:start func_L41_0041B578 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) GeV4;
typedef struct { u8 pad0[0x2C]; f32 f2C; } GePart;
__asm__(".extern D_L41_0024824C, 4");
extern f32 D_L41_0024824C;
extern f32 rand_angle_mp(void);
extern void dir_from_angles(GeV4 *, f32, f32, f32);
extern GePart *debris_spawn(void *, GeV4 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* debris_chunk_spawn: spawns one debris chunk (debris_spawn) at a moby, thrown in a random
   upward direction, with a life of 100 to 125 and a random size factor between lo and hi. scale
   multiplies its speed. Does nothing with 3 or more local players. */
void debris_chunk_spawn(void *moby, f32 scale, f32 lo, f32 hi) {
    GeV4 velocity;
    GePart *chunk;
    s32 flag;
    f32 speed;
    f32 yaw;

    if (*local_player_count_ptr >= 3) {
        return;
    }
    flag = 0;
    speed = rand_range_mp(10.0f, 20.0f) * 0.020000001f * scale;
    yaw = rand_angle_mp();
    dir_from_angles(&velocity, speed, yaw, rand_range_mp(0.43633232f, 0.7853982f));
    if (rand_below_mp(3) != 0 && D_L41_0024824C < 0.8f) {
        flag = 1;
    }
    chunk = debris_spawn(moby, &velocity, rand_int_mp(100, 125), 3, flag, 0x80808080, 0, 1, 0x32, 0x78, 1.0f, 14.6f);
    if (chunk != 0) {
        chunk->f2C *= rand_range_mp(lo, hi);
    }
}
/* localdecomp:end func_L41_0041B578 */

/* localdecomp:start func_L41_0041B6F0 */
typedef int u128_41B6F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_41B6F0;

extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);

extern s32 spark_burst_count;
__asm__(".extern D_L01_001DC020, 4");
extern f32 spark_burst_speed;
__asm__(".extern D_L01_001DC024, 4");
extern f32 lock_target_max_distance;
__asm__(".extern D_L01_001DC028, 4");
extern f32 hero_anim_jump_key_rate;
__asm__(".extern D_L01_001DC02C, 4");
extern f32 spark_burst_z_min;
__asm__(".extern D_L01_001DC030, 4");
extern f32 spark_burst_z_max;
__asm__(".extern D_L01_001DC034, 4");
extern s32 spark_burst_life;
__asm__(".extern D_L01_001DC014, 4");
extern s32 D_L01_001DC018;
__asm__(".extern D_L01_001DC018, 4");
extern s32 D_L01_001DC01C;
__asm__(".extern D_L01_001DC01C, 4");

extern s32 *local_player_count_ptr;
extern s32 mp_map_id;
/* spark_burst_emit: emits sparks from a moby, as many as the tuning count `spark_burst_count` (a
   fifth with 3 or more players), each in a random direction and in the map's color pair. Maps
   0x2D and 0x37 use a paler pair and skip every other spark. */
void spark_burst_emit(void *moby) {
    V4_41B6F0 dir;
    V4_41B6F0 raw;
    s32 i;
    s32 n;
    s32 flag;
    s32 colour_a;
    s32 colour_b;

    flag = 0;
    if (mp_map_id == 0x2D || mp_map_id == 0x37) {
        colour_a = 0x7FE9D09F;
        colour_b = 0xE9D09F;
        flag = 1;
    } else {
        colour_a = 0x7F325C66;
        colour_b = 0x4C6C74;
    }
    n = spark_burst_count;
    if (*local_player_count_ptr >= 3) {
        n = n / 5;
    }
    for (i = 0; i < n; i++) {
        if (flag == 0 || (i & 1) != 0) {
            *(u128_41B6F0 *)&raw = 0;
            raw.x = rand_range_mp(lock_target_max_distance, hero_anim_jump_key_rate);
            raw.y = rand_range_mp(lock_target_max_distance, hero_anim_jump_key_rate);
            raw.z = rand_range_mp(spark_burst_z_min, spark_burst_z_max);
            *(u128_41B6F0 *)&dir = *(u128_41B6F0 *)&raw;
            vec_set_length(&dir, &dir, spark_burst_speed * 0.020000001f);
            func_L39_005C5FC8(moby, &dir, colour_a, colour_b, spark_burst_life, D_L01_001DC018, D_L01_001DC01C, 0);
        }
    }
}
/* localdecomp:end func_L41_0041B6F0 */
