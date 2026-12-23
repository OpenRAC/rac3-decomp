#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/movie/koros_cutscene_spark_add.h"
#include "vu0.h"

/* localdecomp:start func_L14_0040E918 */
extern vu0_v4 camera_position;
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback: draws a glow billboard halfway between the camera and a point above the given
   moby. */
void koros_cutscene_glow_draw(u8 *moby) {
    vu0_v4 offset;
    vu0_v4 position;
    vu0_v4 camera;
    vu0_v4 moby_pos;
    *(vu0_q *)&offset = 0;
    offset.y = 2.0f;
    offset.z = 6.0f;
    if (moby != 0) {
        camera = camera_position;
        moby_pos = *(vu0_v4 *)(moby + 0x10);
        math_lerp_vec4(&position, &camera, &moby_pos, 0.5f);
        vec_add_ab(&position, &position, &offset);
        fx_billboard(&position, 0xB, 0x30406080, 1, 15.0f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L14_0040E918 */

/* localdecomp:start func_L14_0040E9D0 */
extern int koros_spark_records[];

/* Returns the index of the first free spark record of 40 (life at or below zero), or -1 if all
   are busy. */
int koros_spark_find_free(void)
{
    int i;
    int *sparks = koros_spark_records;
    int *life = sparks + 4;
    for (i = 0; i < 0x28; i++) {
        if (*life <= 0)
            return i;
        life += 8;
    }
    return -1;
}
/* localdecomp:end func_L14_0040E9D0 */

/* localdecomp:start func_L14_0040EA08 */
extern s32 cutscene_scene_frame[];
extern u8 koros_streak_records[];
/* On scene frame 1, clears the 40 spark records and the 14 debris streak records. */
void koros_cutscene_sparks_reset(void) {
    s32 i;
    u8 *record;
    u8 *streaks;
    if (cutscene_scene_frame[0] == 1) {
        record = (u8 *)koros_spark_records;
        for (i = 39; i >= 0; i--) {
            qzero(record);
            *(s32 *)(record + 0x10) = 0;
            record += 0x20;
        }
        streaks = koros_streak_records;
        for (i = 0; i < 14; i++) {
            record = streaks + i * 0x30;
            qzero(record);
            qzero(record + 0x10);
            *(s32 *)(record + 0x24) = 0;
        }
    }
}
/* localdecomp:end func_L14_0040EA08 */

/* localdecomp:start func_L14_0040EA78 */
typedef struct {
    u8 pad[0x34];
    s32 f34;
} KorosSceneFrameView;
extern KorosSceneFrameView cutscene_playback_koros;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern vu0_v4 camera_rotation;
__asm__(".extern D_L14_001D6BC0, 4");
__asm__(".extern D_L14_001D6BC4, 4");
__asm__(".extern D_L14_001D6BC8, 4");
__asm__(".extern D_L14_001D6BD0, 4");
__asm__(".extern D_L14_001D6C18, 4");
extern s32 koros_spark_ring_texture;
extern s32 koros_spark_ring_intensity;
extern s32 koros_spark_life_max;
extern f32 koros_spark_growth_rate;
extern s32 koros_streak_colour;
extern void mat4_from_mat3(void *, void *);
extern void matrix4_scale(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Draw callback of the cutscene effect: draws each live spark as a growing, fading ring and ages
   it, and until scene frame 0x466 draws the widening streaks. */
void koros_cutscene_sparks_draw(void) {
    vu0_v4 matrix[4];
    vu0_v4 start;
    vu0_v4 b;
    u8 *spark;
    u8 *streak;
    u8 *end;
    s32 i;
    s32 alpha;
    f32 life_left;
    spark = (u8 *)koros_spark_records;
    for (i = 39; i >= 0; i--) {
        if (*(s32 *)(spark + 0x10) >= 0) {
            mat4_from_mat3(matrix, &camera_rotation);
            matrix[3] = zero_vector;
            matrix4_scale(matrix, matrix, *(f32 *)(spark + 0xC));
            alpha = koros_spark_ring_intensity;
            life_left = (f32)*(s32 *)(spark + 0x10) / (f32)koros_spark_life_max;
            matrix[3] = *(vu0_v4 *)spark;
            fx_ring_fan(matrix, koros_spark_ring_texture, ((s32)(life_left * 0.6f * (f32)alpha) << 24) | (alpha << 16) | (alpha << 8) | alpha, 10, 1, 0.0f);
            *(f32 *)(spark + 0xC) += life_left * koros_spark_growth_rate;
            *(s32 *)(spark + 0x10) -= 1;
        }
        spark += 0x20;
    }
    if (cutscene_playback_koros.f34 < 0x466) {
        for (i = 0; i < 14; i++) {
            streak = koros_streak_records + i * 0x30;
            if (*(s32 *)(streak + 0x24) >= 0) {
                start = *(vu0_v4 *)streak;
                b = *(vu0_v4 *)(streak + 0x10);
                fx_beam(&start, &b, 0x16, 1, koros_streak_colour, koros_streak_colour, 0, 0, *(f32 *)(streak + 0x20), 2.0f, 0.0f);
                *(f32 *)(streak + 0x20) += 0.008f;
            }
        }
    }
}
/* localdecomp:end func_L14_0040EA78 */

/* localdecomp:start func_L14_0040EC48 */
typedef struct {
    u8 pad[0x184];
    u8 *p184;
} KorosParticleListsView;
extern KorosParticleListsView koros_particle_texture_lists;
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, u32, u32, s32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range_signed(f32, f32);
/* Spawns a burst of 15 to 20 spinning sprites scattered round a point, each drifting outward,
   about half with an extra small spark. */
void koros_spark_burst_spawn(void *position) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    s32 count;
    s32 n;
    s32 life;
    s32 life2;
    s32 spin;
    s32 c;
    f32 speed;
    f32 size;
    f32 radius;
    f32 yaw;
    u8 *particle;
    vu0_v4 *pp;
    f32 end_size;
    center = *(vu0_v4 *)position;
    pp = &center;
    count = rand_int(15, 20);
    speed = rand_range(0.0f, 0.035f);
    for (n = 0; n < count; n++) {
        life = (rand_int(100, 150) * 5 + 2) / 6;
        size = rand_range(1.0f, 2.0f);
        end_size = size + size;
        point = *pp;
        radius = rand_range(0.6f, 3.0f);
        yaw = rand_range(-3.1415927f, 3.1415927f);
        vec_add_dir_from_angles(&point, &point, radius, yaw, rand_range(-3.1415927f, 3.1415927f));
        vec_sub_ab(&velocity, &point, pp);
        vec_set_length(&velocity, &velocity, speed);
        spin = rand_int(-1, 1);
        particle = particle_spawn_spinning_sprite(&point, &velocity, life, spin, 0x7F407FFF, 0x001020FF, 0, size * 210000.0f, end_size * 210000.0f, 0.0f);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = koros_particle_texture_lists.p184[3];
            if (rand_below(2) == 0) {
                particle[3] = 0x44;
            }
        }
        if (rand_below(2) == 0) {
            vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.3f));
            c = (s32)rand_range_signed(2.0f, 5.0f);
            life2 = (rand_int(40, 65) * 5 + 2) / 6;
            particle = particle_spawn_sprite(&point, &velocity, life2, 0x7F407FFF, c, 0x7F, 0x7F, rand_range(0.5f, 1.0f) * 210000.0f, 0.0f, 0.0f, 1);
            if (particle != 0) {
                particle[9] = 0xF2;
                if (rand_below(2) == 0) {
                    particle[3] = 0x44;
                }
            }
        }
    }
}
/* localdecomp:end func_L14_0040EC48 */

/* localdecomp:start func_L14_0040EF88 */
/* PAL port of the NTSC-U match src/us/levels/func_L14_0040C0A8.c */
#include "vu0.h"

/* NTSC-U counterpart of `koros_cutscene_spark_add` (src/levels/14_koros/L14_0040E918.c): queues one spark at a random
 * point on a cone around the centre, into the `koros_spark_records_0040C0A8` record list */

extern s32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern f32 D_001D6BBC_sda;
__asm__(".extern D_001D6BBC_sda, 4");
extern f32 D_001D6BB8_sda;
__asm__(".extern D_001D6BB8_sda, 4");
extern s32 D_001D6C00_sda;
__asm__(".extern D_001D6C00_sda, 4");
extern f32 D_001D6C08_sda;
__asm__(".extern D_001D6C08_sda, 4");
extern f32 D_001D6C10_sda;
__asm__(".extern D_001D6C10_sda, 4");
extern f32 D_001D6C14_sda;
__asm__(".extern D_001D6C14_sda, 4");
extern f32 koros_spark_growth_rate_sda;
__asm__(".extern D_001D6BD0_sda, 4");
extern s32 D_001D6BCC_sda;
__asm__(".extern D_001D6BCC_sda, 4");
extern s32 koros_spark_life_max_sda;
__asm__(".extern D_001D6BC8_sda, 4");

extern s32 cutscene_scene_frame_0040C0A8[];
extern u8 camera_rotation_0040C0A8[];
extern u8 zero_vector_0040C0A8;
extern u8 koros_spark_records_0040C0A8[];

extern void mat4_from_mat3(void *, void *);
extern void matrix4_scale(void *, void *, f32);
extern s32 koros_spark_find_free(void);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_jitter(void *, f32);
extern s32 rand_int(s32, s32);
extern void koros_spark_burst_spawn(void *);

/* Adds one spark at a point on a cone round a fixed center, its angle advancing each frame after
   the start frame, then spawns a particle burst there. */
void koros_cutscene_spark_add(f32 yaw_deg, f32 tilt_deg, void *moby, s32 start_frame, s32 spin_forward) {
    u8 center[16] __attribute__((aligned(16)));
    u8 origin[16] __attribute__((aligned(16)));
    f32 offset[4];
    u8 point[16] __attribute__((aligned(16)));
    f32 matrix[16];
    u8 burst_pos[16] __attribute__((aligned(16)));
    s32 age;
    s32 idx;
    f32 yaw;
    f32 tilt;
    f32 s;
    f32 c;
    u8 *spark;

    age = cutscene_scene_frame_0040C0A8[0] - (start_frame * 5 + 2) / 6;
    *(vu0_q *)center = *(vu0_q *)&D_001D6BE0_sda;
    yaw = yaw_deg * 0.017453292f;
    vec_add_ab(center, &D_001D6BE0_sda, &D_001D6BF0_sda);
    tilt = tilt_deg * 0.017453292f;
    mat4_from_mat3(matrix, camera_rotation_0040C0A8);
    *(vu0_q *)(matrix + 12) = *(vu0_q *)&zero_vector_0040C0A8;
    matrix4_scale(matrix, matrix, D_001D6BBC_sda);
    if (age < D_001D6C00_sda) {
        idx = koros_spark_find_free();
        if (idx != -1) {
            *(vu0_q *)origin = *(vu0_q *)center;
            if (spin_forward != 0) {
                s = (f32)age;
                yaw = angle_add(yaw, s * D_001D6C08_sda * 0.017453292f);
                s = s * D_001D6C10_sda;
                tilt = angle_add(tilt, s * 0.017453292f);
            } else {
                s = (f32)age;
                yaw = angle_sub(yaw, s * D_001D6C08_sda * 0.017453292f);
                s = s * D_001D6C10_sda;
                tilt = angle_sub(tilt, s * 0.017453292f);
            }
            c = fast_sin(tilt);
            offset[0] = D_001D6BB8_sda * c * fast_cos(yaw);
            offset[1] = D_001D6BB8_sda * c * fast_sin(yaw);
            offset[2] = D_001D6BB8_sda * fast_cos(tilt);
            vec_jitter(offset, D_001D6C14_sda);
            vec_add_ab(point, origin, offset);
            spark = koros_spark_records_0040C0A8 + (idx << 5);
            *(vu0_q *)spark = *(vu0_q *)point;
            *(f32 *)(spark + 0xC) = koros_spark_growth_rate_sda;
            *(s32 *)(spark + 0x10) = rand_int(D_001D6BCC_sda, koros_spark_life_max_sda);
            *(vu0_q *)burst_pos = *(vu0_q *)spark;
            koros_spark_burst_spawn(burst_pos);
        }
    }
}
/* localdecomp:end func_L14_0040EF88 */

/* localdecomp:start func_L14_0040F1B8 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern u8 koros_streak_records[];
extern s32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern f32 D_001D6C1C_sda;
__asm__(".extern D_001D6C1C_sda, 4");
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *func_L01_003F79D8_0040F1B8(void *, s32, s32, s32, void *, void *, void *, f32, f32, s32, s32, s32, s32);
/* Breaks piece `piece` off the moby: records a streak from a fixed center towards the camera,
   then throws the piece as a spinning drop. Does nothing if that streak is in use. */
void koros_cutscene_piece_break_off(u8 *moby, u32 piece) {
    u8 *streak;
    u8 *streak_end;
    u8 *drop;
    vu0_v4 center;
    vu0_v4 velocity;
    f32 scale;
    if (piece < 15) {
        streak = koros_streak_records + piece * 0x30;
        if (*(s32 *)(streak + 0x24) > 0) {
            return;
        }
        *(vu0_q *)&center = *(vu0_q *)&D_001D6BE0_sda;
        vec_add_ab(&center, &D_001D6BE0_sda, &D_001D6BF0_sda);
        streak_end = koros_streak_records + 0x10 + piece * 0x30;
        *(vu0_v4 *)streak = center;
        vec_sub_ab(streak_end, &camera_position, &center);
        vec_jitter(streak_end, 40.0f);
        vec_set_length(streak_end, streak_end, rand_range(40.0f, 60.0f));
        vec_add_ba(streak_end, streak_end, &center);
        *(f32 *)(streak + 0x20) = rand_range(0.05f, 0.3f);
        *(s32 *)(streak + 0x24) = 200;
        qzero(&velocity);
        drop = func_L01_003F79D8_0040F1B8(moby, 2, *(s16 *)(moby + 0xAA), piece, moby + 0x10, moby + 0xF0, &velocity,
                              rand_range(-D_001D6C1C_sda, D_001D6C1C_sda), 0.0f, 0xFF, 0xB4, 0, 0x80);
        if (drop != 0) {
            scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
            *(f32 *)(drop + 0x2C) = *(f32 *)(*(u8 **)(drop + 0x24) + 0x24) * scale + rand_range(0.0f, 0.1f);
        }
    }
}
/* localdecomp:end func_L14_0040F1B8 */
