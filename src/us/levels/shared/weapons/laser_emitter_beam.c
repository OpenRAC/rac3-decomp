#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_003AE5A8 (src/levels/shared/L19_003AE108.c). */
#include "common.h"

/* localdecomp:start func_L19_003AC958 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern void func_003886E8(void *, void *, f32);
extern s32 frame_counter_thran_us;
extern vu0_v4 coll_hit_point_thran_us;
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
__asm__(".extern D_L19_001DE5E8, 4");
extern f32 path_laser_spark_speed_scale_us;
__asm__(".extern D_L19_001DE5EC, 4");
extern f32 path_laser_spark_jitter_us;
__asm__(".extern D_L19_001DE5F0, 4");
extern f32 path_laser_spark_size_min_us;
__asm__(".extern D_L19_001DE5F8, 4");
extern s32 path_laser_spark_start_colours_us;
extern f32 path_laser_spark_size_max_us;
__asm__(".extern D_L19_001DE5F4, 16");
extern s32 D_L19_001DE5F8_003AC958[2];
__asm__(".extern D_L19_001DE5F8_003AC958, 16");
extern s32 path_laser_spark_end_colours_us;
__asm__(".extern D_L19_001DE600, 16");
extern s32 D_L19_001DE600_003AC958[2];
__asm__(".extern D_L19_001DE600_003AC958, 16");
extern u8 game_camera_thran_us[];
extern s32 hero_moby[];
extern u8 sound_slot_positions[];
extern u8 sound_slots_base_us[];
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern u8 *func_0037E0B8(s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern s32 func_00388398(void *);
extern void draw_callback2_add(void *, void *);
extern void laser_l19_beam_draw(void);

/* the hero */
static __inline__ u8 *hero_003AE5A8(void) {
    return game_camera_thran_us;
}

static __inline__ u8 *slotrec_003AE5A8(s32 i) {
    return sound_slots_base_us + (i << 7);
}

void laser_emitter_beam(void *arg) {
    u8 *o = arg;
    u8 *s = *(u8 **)(o + 0x68);
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30[3];
    s32 hit;
    s32 slot;
    u8 *rec;
    f32 dist;

    if (o[0x20] == 3 && func_0037E208(0, 0x1E) < *(u16 *)(o + 0x96)) {
        vec_sub_ba(&v10, s + 0x60, o + 0x10);
        func_00388830(&v10, &v10, path_laser_spark_speed_scale_us);
        v10.x += func_0037E250(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.y += func_0037E250(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.z += func_0037E250(-path_laser_spark_jitter_us, path_laser_spark_jitter_us);
        v10.w = func_0037E250(path_laser_spark_size_min_us, path_laser_spark_size_max_us);
        func_003886E8(&v20, &v10, 0.5f);
        v20.z -= 0.1f;
        particle_spawn_three_phase(o + 0x10, &v10, &v20,
                          func_003894A0(path_laser_spark_start_colours_us, D_L19_001DE5F8_003AC958[1], func_0037E250(0.0f, 1.0f)),
                          func_003894A0(path_laser_spark_end_colours_us, D_L19_001DE600_003AC958[1], func_0037E250(0.0f, 1.0f)),
                          10, 0x14, 6, 0x1003C);
        slot = *(s32 *)(s + 8);
        if (slot != -1) {
            rec = sound_slots_base_us + (slot << 7);
            if (*(u8 **)(rec + 0xDC) == o && rec[0xD0] != 0) {
                func_0039FB08(slot);
            }
        }
        *(s32 *)(s + 8) = -1;
        return;
    }
    hit = 0;
    dist = dist2_xy(s + 0x40, game_camera_thran_us + 0x140);
    if (dist < 256.0f) {
        damage_info_fill_unpushed(v30, o, 0x110001, 10.0f);
        *(u16 *)((u8 *)v30 + 0x1A) = *(u16 *)(o + 0xAA);
        *(u128_t *)(s + 0x50) = *(u128_t *)(s + 0x60);
        if (func_003CE740(o + 0x10, s + 0x40, 0, o, o[0x20] != 3 ? (s32)v30 : 0) != 0) {
            *(u128_t *)(s + 0x60) = *(u128_t *)&coll_hit_point_thran_us;
            if (*(s32 *)((u8 *)&coll_hit_point_thran_us - 8) == hero_moby[0] ||
                func_0037E0B8(*(s32 *)((u8 *)&coll_hit_point_thran_us - 8)) != 0) {
                hit = 1;
            }
        } else {
            *(u128_t *)(s + 0x60) = *(u128_t *)(s + 0x40);
        }
    } else {
        *(u128_t *)(s + 0x60) = *(u128_t *)(s + 0x40);
    }
    vec_sub_ba(&v10, s + 0x60, game_camera_thran_us + 0x140);
    if (*(s32 *)s != 3 && dist < 256.0f &&
        0.0f < *(f32 *)(hero_003AE5A8() + 0x160) * v10.x + *(f32 *)(hero_003AE5A8() + 0x164) * v10.y) {
        if (*(s32 *)s != 2) {
            qzero(&v20);
            particle_spawn_spark_us(s + 0x60, &v20, 0, -1.0f, 0.0f);
            if (dist < 128.0f) {
                vec_add_ab(&v30[0], s + 0x60, s + 0x50);
                func_003886E8(&v30[0], &v30[0], 0.5f);
                particle_spawn_spark_us(&v30[0], &v20, 0, -1.0f, 0.0f);
            }
        }
        if (dist < 128.0f) {
            if (frame_counter_thran_us & 1) {
                qzero(&v20);
                v20.x = func_0037E250(-0.005f, 0.005f);
                v20.y = func_0037E250(-0.005f, 0.005f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.01f;
                v30[0].w = 0.4f;
                particle_spawn_three_phase(s + 0x60, &v20, &v30[0], 0x75000000, 0x60404040, 5, 10, 10, -1);
            } else {
                qzero(&v20);
                v20.x = func_0037E250(-0.01f, 0.01f);
                v20.y = func_0037E250(-0.01f, 0.01f);
                qzero(&v30[0]);
                v20.z = 0.03f;
                v20.w = 0.1f;
                v30[0].x = v20.x * 0.5f;
                v30[0].y = v20.y * 0.5f;
                v30[0].z = 0.0f;
                v30[0].w = 0.2f;
                particle_spawn_three_phase(s + 0x60, &v20, &v30[0], 0x7F0040FF, 0x40204060, 2, 6, 4, -1);
            }
        }
    }
    if (*(s32 *)(s + 8) < 0 || *(u8 **)(slotrec_003AE5A8(*(s32 *)(s + 8)) + 0xDC) != o) {
        *(s32 *)(s + 8) = func_0039FE80(0, 0xC, o);
    }
    if (*(s32 *)(s + 8) >= 0) {
        *(u128_t *)(sound_slot_positions + (*(s32 *)(s + 8) << 7)) = *(u128_t *)(s + 0x60);
    }
    if (func_00388398(s + 0x14) != 0 && hit != 0) {
        func_0039FE80(1, 0, o);
        *(s32 *)(s + 0x14) = 0x1E;
    }
    draw_callback2_add((void *)laser_l19_beam_draw, o);
}
/* localdecomp:end func_L19_003AC958 */
