#include "common.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L31_003A06D0 (src/levels/shared/L31_003A06D0.c): func_003BE4F0 gets 5, not 4; NTSC-U addresses */
/* localdecomp:start func_L31_0039EF10 */
#include "vu0.h"
extern f32 vidcomic_l31_shot_radius_us; __asm__(".extern D_L31_001DE780, 4");
extern f32 vidcomic_l31_shot_burst_end_radius_us; __asm__(".extern D_L31_001DE784, 4");
extern f32 vidcomic_l31_shot_fan_spawn_step_us; __asm__(".extern D_L31_001DE78C, 4");
extern f32 vidcomic_l31_shot_pitch_offset_neg_x_us; __asm__(".extern D_L31_001DE794, 4");
extern f32 vidcomic_l31_shot_pitch_offset_pos_x_us; __asm__(".extern D_L31_001DE798, 4");
extern s32 D_L31_001DE720_0039EF10; __asm__(".extern D_L31_001DE720_0039EF10, 4");
extern s32 D_L31_001DE724_0039EF10; __asm__(".extern D_L31_001DE724_0039EF10, 4");
extern u8 coll_result_vidcomic_l31_us[];
extern u8 sound_slots_base_us[];
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00389410(f32);
extern s32 moby_state_entered(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_00388398(void *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_shot_particles(u8 *);
extern void vidcomic_shot_init(u8 *);
extern void vidcomic_shot_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_shot_light(u8 *);
extern s32 vidcomic_l31_shot_spawn(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);

void vidcomic_l31_shot_update(u8 *m) {
    u8 *s = *(u8 **)(m + 0x68);
    vu0_v4 v10;
    f32 a = vidcomic_l31_shot_radius_us;
    f32 b;
    if (*(s32 *)(s + 0x3C) == 0) {
        a *= *(f32 *)(s + 0x60);
    }
    b = vidcomic_l31_shot_burst_end_radius_us;
    if (*(s32 *)(s + 0x3C) == 0) {
        b *= *(f32 *)(s + 0x60);
    }
    switch (m[0x20]) {
    case 0:
        vidcomic_shot_init(m);
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        s32 k;
        u8 *e;
        if (moby_is_triggered(m)) {
            moby_set_state(m, 2, -1);
        }
        vidcomic_shot_particles(m);
        *(f32 *)(m + 0xF0) = func_00389410(0.0f);
        *(f32 *)(m + 0xF8) = -1.5707964f;
        moby_set_colour(m, 0xFF, 0xFF, 0xFF);
        k = *(s32 *)(s + 0x34);
        if (k == -1 || *(u8 **)((e = sound_slots_base_us + (k << 7)) + 0xDC) != m || e[0xD0] == 0) {
            *(s32 *)(s + 0x34) = func_0039FE80(1, 4, m);
        }
        break;
    }
    case 2: {
        s32 k;
        u8 *e;
        if (moby_state_entered(m) && m[0x43] != 1) {
            func_003BE4F0(m, 1, 0, 5);
        }
        *(u16 *)(m + 0x96) += 1;
        *(f32 *)(s + 0x10) += *(f32 *)(s + 0x20);
        *(f32 *)(s + 0x18) += *(f32 *)(s + 0x24);
        vec_add_ba(&v10, m + 0x10, s + 0x10);
        if (coll_sphere_push(&v10, a, 0x12, m) != 0 || func_00388398(s + 0x28) != 0) {
            u8 *g = coll_result_vidcomic_l31_us;
            if (*(s32 *)(g + 0x18) != 0) {
                *(s32 *)(s + 0x40) = *(s32 *)(g + 0x18);
            }
            *(vu0_q *)(m + 0x10) = *(vu0_q *)(g + 0x20);
            moby_set_state(m, 3, -1);
        } else {
            *(vu0_q *)(m + 0x10) = *(vu0_q *)&v10;
        }
        if (*(s32 *)(s + 0x3C) != 0) {
            ball_damage_pushed(m, m + 0x10, 1, 0, 1, 0, a, *(f32 *)(s + 0x2C), 1.0f);
        }
        vidcomic_shot_particles(m);
        if (*(f32 *)(s + 0x18) == 0.0f) {
            break;
        }
        if (*(f32 *)(s + 0x10) == 0.0f) {
            *(f32 *)(m + 0xF0) = 0.0f;
        } else {
            *(f32 *)(m + 0xF0) = func_00388A28(*(f32 *)(s + 0x10), *(f32 *)(s + 0x18));
            *(f32 *)(m + 0xF0) = func_00389380(*(f32 *)(m + 0xF0),
                                               *(f32 *)(s + 0x10) < 0.0f ? vidcomic_l31_shot_pitch_offset_neg_x_us : vidcomic_l31_shot_pitch_offset_pos_x_us);
        }
        *(f32 *)(m + 0xF8) = -1.5707964f;
        moby_set_colour(m, 0xFF, 0xFF, 0xFF);
        k = *(s32 *)(s + 0x34);
        if (k == -1 || *(u8 **)((e = sound_slots_base_us + (k << 7)) + 0xDC) != m || e[0xD0] == 0) {
            *(s32 *)(s + 0x34) = func_0039FE80(1, 4, m);
        }
        break;
    }
    case 3: {
        vu0_v4 v20, v30, v40;
        u8 *t = 0;
        u8 *o = *(u8 **)(s + 0x40);
        s32 i;
        f32 f;
        if (o != 0 && (*(u16 *)(o + 0x34) & 0x20)) {
            t = *(u8 **)(*(u8 **)(o + 0x68) + 8);
        }
        if (moby_state_entered(m)) {
            if (*(s32 *)(s + 0x3C) != 0) {
                func_0039FE80(0, 0, m);
            }
            *(s32 *)(m + 0x98) = 0;
            *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            *(s32 *)(s + 0x28) = D_L31_001DE724_0039EF10;
            if (*(s32 *)(s + 0x3C) != 0) {
                for (i = 0; i < D_L31_001DE720_0039EF10; i++) {
                    vu0_v4 *pv = &v20;
                    vu0_v4 *up = &v40;
                    *(vu0_q *)&v40 = 0;
                    v40.y = 1.0f;
                    v40.w = 1.0f;
                    func_00388830(pv, s + 0x10, *(f32 *)(s + 0x38));
                    f = func_003BEB48(2.0420351f, 4.2411504f, (f32)i / (f32)D_L31_001DE720_0039EF10);
                    func_00389158(pv, pv, up, f);
                    if (t != 0) {
                        vec_add_ab(pv, pv, t + 0x10);
                    }
                    func_003886E8(&v10, pv, vidcomic_l31_shot_fan_spawn_step_us);
                    vec_add_ba(&v10, m + 0x10, &v10);
                    qzero(&v30);
                    v30.x = *(f32 *)(s + 0x20);
                    v30.z = *(f32 *)(s + 0x24);
                    moby_set_triggered((void *)vidcomic_l31_shot_spawn(*(void **)(s + 0x30), pv, &v10, &v30,
                                                        *(s32 *)(s + 0x44), *(s32 *)(s + 0x48),
                                                        *(s32 *)(s + 0x4C), *(s32 *)(s + 0x50), 0,
                                                        1.0f, *(f32 *)(s + 0x38), *(f32 *)(s + 0x60)), 1);
                }
            }
        }
        if (t != 0) {
            vec_add_ab(m + 0x10, m + 0x10, t + 0x10);
            if (*(f32 *)(t + 0x18) < 0.0f) {
                *(f32 *)(m + 0x18) -= *(f32 *)(t + 0x18);
            }
        }
        f = (f32)(D_L31_001DE724_0039EF10 - *(s32 *)(s + 0x28)) / (f32)D_L31_001DE724_0039EF10;
        vidcomic_shot_particles(m);
        if (*(s32 *)(s + 0x3C) != 0) {
            f = func_003BEB48(a, b, 1.0f - f);
            ball_damage_pushed(m, m + 0x10, 1, 0, 1, 0, f, 20.0f, 1.0f);
        }
        if (func_00388398(s + 0x28)) {
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 4:
        vidcomic_shot_remove(m);
        return;
    }
    if (*(s32 *)(s + 0x3C) > 0) {
        vidcomic_shot_light(m);
    }
}
/* localdecomp:end func_L31_0039EF10 */
