#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005490D0 (src/levels/shared/L39_00548E60.c) */
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L39_005487B8 */
#include "vu0.h"

extern f32 rocket_ember_cone_angle_us;
__asm__(".extern D_L39_0024B0F0, 4");
extern f32 rocket_ember_spawn_jitter_us;
__asm__(".extern D_L39_0024B0F4, 4");
extern s32 rocket_ember_alpha_us;
__asm__(".extern D_L39_0024B0F8, 4");
extern s32 rocket_ember_colour_us;
__asm__(".extern D_L39_0024B0FC, 4");
extern s32 rocket_ember_life_us;
__asm__(".extern D_L39_0024B100, 4");
extern f32 rocket_ember_drag_us;
__asm__(".extern D_L39_0024B104, 4");
extern f32 rocket_ember_min_speed_us;
__asm__(".extern D_L39_0024B108, 4");
extern f32 rocket_ember_max_speed_us;
__asm__(".extern D_L39_0024B10C, 4");
extern f32 rocket_ember_min_size_us;
__asm__(".extern D_L39_0024B110, 4");
extern f32 rocket_ember_max_size_us;
__asm__(".extern D_L39_0024B114, 4");
extern f32 rocket_ember_size_step_us;
__asm__(".extern D_L39_0024B118, 4");

extern void func_003888C8(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern u8 *func_L01_00462B40(void *, void *);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns two sets of 20 fire-streak and ember particles around a direction taken from the moby's
 * linked object, rotated step by step by random angles and scaled by tuned constants. */
void rocket_launcher_fire_fx_mp(u8 *a0) {
    vu0_v4 q;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *s;
    u8 *p;
    s32 i;
    f32 ang;
    s32 life;
    s32 spin;
    f32 f;
    vu0_v4 *c;
    s32 col;

    s = *(u8 **)(*(u8 **)(a0 + 0x68) + 0x40);
    if (s == 0) {
        return;
    }
    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    col = 0x307F7F7F;
    func_003888C8(&v20, &v20, a0 + 0xC0);
    ang = 0.0f;
    vec_add_ab(&v30, a0 + 0x10, &v20);
    a0[0xBC] = 6;
    func_00389158(&v20, s + 0x380, s + 0x390, 0.34906584f);
    v10 = v20;
    for (i = 19; i >= 0; i--) {
        ang = func_00389380(ang, rand_range_mp_us(0.0f, 0.62831855f));
        func_003886E8(&v40, &v10, rand_range_mp_us(0.10000001f, 0.3f));
        p = func_L01_00462B40(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(p + 0x30);
            func_003886E8(&v40, &v10, 0.75f);
            vec_add_ab(p + 0x10, &v30, &v40);
            *(vu0_v4 *)(p + 0x20) = v30;
            c->w = 2.0f;
            *(f32 *)(p + 0x1C) = 0.05f;
            *(f32 *)(p + 0x2C) = 0.5f;
            *(s32 *)(p + 0x4) = col;
            *(s32 *)(p + 0xC) = col;
        }
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, s + 0x380, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
    func_00389158(&v20, s + 0x380, s + 0x390, rocket_ember_cone_angle_us * 0.017453292f);
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (*(s32 *)(s + 0x2D0) != 0) {
        func_003886E8(&v60, s + 0x140, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        ang = func_00389380(ang, rand_range_mp_us(0.0f, 0.62831855f));
        func_003886E8(&v40, &v10, rand_range_mp_us(rocket_ember_min_speed_us * 0.0166666675f, rocket_ember_max_speed_us * 0.0166666675f));
        vec_add_ab(&v40, &v40, &v60);
        life = rocket_ember_life_us;
        spin = rand_range_signed_mp_us(1.0f, 2.0f);
        v50.x = v30.x + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        v50.y = v30.y + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        v50.z = v30.z + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        f = rand_range_mp_us(rocket_ember_min_size_us, rocket_ember_max_size_us);
        vec_sub_ab(&v50, &v50, &v40);
        particle_spawn_ember_us(&v50, &v40, life, rocket_ember_alpha_us, rocket_ember_colour_us, spin,
                          f * 210000.0f, rocket_ember_size_step_us, rocket_ember_drag_us, 0.0f, 0.0f);
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, s + 0x380, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L39_005487B8 */
