#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003B1358 (src/levels/shared/L01_003B1350.c). */
#include "common.h"

/* localdecomp:start func_L01_003AFB88 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
void galactic_ranger_shot_draw(char *);
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } GalacticRangerShotCollResult;
extern GalacticRangerShotCollResult coll_result_us;
void galactic_ranger_shot_update_us(u8 *obj) {
    extern f32 func_0037E2A8(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_00388800(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    extern void draw_callback_add(void (*)(char *), u8 *);
    extern s32 moby_is_triggered(void *);
    extern void galactic_ranger_shot_explode(s32, s32, s32);
    extern void moby_set_triggered(void *, s32);
    extern void func_003BD360(u8 *);
    extern void galactic_ranger_shot_expire(void *);
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 power = *(f32 *)(state + 0x3C);
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    *(f32 *)(state + 0x38) += 1.0f;
    if (*(f32 *)(state + 0x38) > 84.0f) power *= 1.0f - (*(f32 *)(state + 0x38) - 84.0f) / 6.0f;
    if (*(f32 *)(state + 0x38) > 2.0f) old = *(vu0_v4 *)(state + 0x10);
    else old = *(vu0_v4 *)state;
    rotation = (s32)func_0037E2A8();
    particle_spawn_ember_us(state + 0x10, zero_vector_us_l01, 4, 96, *(s32 *)(state + 0x50), rotation, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(state + 0x38) < 15.0f) {
        *(f32 *)(state + 0x34) += 0.333333343f;
        func_00388830((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
        func_00388830((f32 *)&velocity, (f32 *)(state + 0x20), 0.0666666701f);
        damage_info_fill(info, obj, 0x10000, power, &velocity);
        *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
        vec_add_ba(state + 0x10, state, state + 0x10);
        func_00388830((f32 *)&back, (f32 *)(state + 0x20), -0.333333343f);
        vec_add_ab(&back, &back, state + 0x10);
        hit = func_003CE740(state + 0x10, &old, 16, *(void **)(obj + 0xB8), info);
        if (hit) {
            GalacticRangerShotCollResult *collision = &coll_result_us;
            u8 *other = collision->hit;
            if (other != *(u8 **)(obj + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1C7F)) {
                point = &collision->pos;
                *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                if (!moby_is_triggered(obj)) {
                    galactic_ranger_shot_explode((s32)point, 20, *(s32 *)(state + 0x4C));
                    moby_set_triggered(obj, 1);
                }
                func_003BD360(obj);
                return;
            }
        }
        func_00388830((f32 *)&acceleration, (f32 *)(state + 0x20), 0.333333343f);
        vec_add_ab(state, state, &acceleration);
        draw_callback_add(galactic_ranger_shot_draw, obj);
    } else if (*(f32 *)(state + 0x38) < 90.0f) {
        if (0.333333343f < func_00388800(state, state + 0x10)) {
            *(f32 *)(state + 0x34) += 0.333333343f;
            func_00388830((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
            func_00388830((f32 *)&velocity, (f32 *)(state + 0x20), 0.0666666701f);
            damage_info_fill(info, obj, 0x10000, power, &velocity);
            *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
            vec_add_ba(state + 0x10, state, state + 0x10);
            func_00388830((f32 *)&back, (f32 *)(state + 0x20), -0.333333343f);
            vec_add_ab(&back, &back, state + 0x10);
            hit = func_003CE740(state + 0x10, &old, 16, obj, info);
            {
                u8 *other;
                if (hit) {
                    GalacticRangerShotCollResult *collision = &coll_result_us;
                    other = collision->hit;
                    if (other != *(u8 **)(obj + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1625)) {
                        point = &collision->pos;
                        *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                        if (!moby_is_triggered(obj)) {
                            galactic_ranger_shot_explode((s32)point, 20, *(s32 *)(state + 0x4C));
                            moby_set_triggered(obj, 1);
                        }
                        func_003BD360(obj);
                        return;
                    }
                }
            }
            func_00388830((f32 *)&acceleration, (f32 *)(state + 0x20), 0.833333373f);
            vec_add_ab(state, state, &acceleration);
            draw_callback_add(galactic_ranger_shot_draw, obj);
        }
    } else {
        galactic_ranger_shot_expire(state + 0x10);
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_003AFB88 */
