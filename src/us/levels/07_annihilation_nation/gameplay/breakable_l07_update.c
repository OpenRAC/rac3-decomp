#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U timing counterpart of func_L07_003D8B18. */
/* localdecomp:start func_L07_003D6ED0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_003D8B18;
extern f32 breakable_l07_debris_up_speed_us;
extern f32 D_L07_001DE938;
extern s32 breakable_l07_burst_duration_us;
extern s32 breakable_l07_burst_interval_us;
extern s32 annihilation_frame_counter_us;
typedef struct { u8 pad[0x20]; f32 scale; s32 pad24, timer, state; } BreakableCameraShake;
extern BreakableCameraShake annihilation_camera_us;
__asm__(".extern D_L07_001DE934, 4");
__asm__(".extern D_L07_001DE938, 4");
__asm__(".extern D_L07_001DE93C, 4");
__asm__(".extern D_L07_001DE940, 4");
void breakable_l07_update(u8 *obj) {
    extern u8 *damage_queue_get(void *, s32, s32);
    extern void moby_explosions_l07_spawn(void *, s32, s32, f32, f32, f32, f32, s32);
    extern void func_0039FE80(s32, s32, void *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32,
                                 f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void func_L01_0044EBF8(void *, s32, f32);
    extern void moby_set_state(s32, s32, s32);
    extern s32 func_00388398(void *);
    extern void func_003BD360(void *);
    u8 *state = *(u8 **)(obj + 0x68);
    u8 *actor;
    f32 ratio, zero, size;
    s32 life;
    switch (obj[0x20]) {
    case 0:
        actor = damage_queue_get(obj, -1, 1);
        if (actor == 0) break;
        *(f32 *)(state + 8) += *(f32 *)(actor + 0x2C);
        if (*(f32 *)(state + 8) > *(f32 *)(state + 0xC)) {
            f32 radius = 4.0f;
            f32 speed = 1.5f;
            *(f32 *)(state + 4) -= *(f32 *)(state + 0xC);
            *(s32 *)(state + 8) = 0;
            zero = *(f32 *)(state + 8);
            ratio = *(f32 *)(obj + 0x2C) / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24);
            moby_explosions_l07_spawn(obj, 5, 255, zero, radius, speed, ratio, 1);
            moby_explosions_l07_spawn(obj, 5, 255, zero, radius, speed, ratio, 1);
        }
        if (*(f32 *)(state + 4) <= 0.0f) {
            func_0039FE80(0, 0, obj);
            {
                Vec_003D8B18 v = {0};
                v.z = 1.0f;
                func_003886E8(&v, &v, breakable_l07_debris_up_speed_us * 0.016666668f);
                size = func_0037E250(20.0f, 40.0f);
                life = func_0037E208(70, 100);
                func_L01_0044ED60(obj, 127, &v, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                                  D_L07_001DE938, size, life, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            }
            func_L01_0044EBF8(obj, 1, 0.0f);
            {
                BreakableCameraShake *g = &annihilation_camera_us;
                g->state = 0;
                g->timer = 30;
                g->scale = 1.0f;
            }
            obj[0x31] = 0;
            {
                s32 count = breakable_l07_burst_duration_us;
                *(u16 *)(obj + 0x34) |= 1;
                *(s32 *)state = count;
            }
            moby_set_state((s32)obj, 1, -1);
        }
        break;
    case 1:
        if (annihilation_frame_counter_us % breakable_l07_burst_interval_us == 0) {
            ratio = *(f32 *)(obj + 0x2C) / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24);
            moby_explosions_l07_spawn(obj, 5, 255, 0.0f, 4.0f, 1.5f, ratio, 2);
        }
        if (func_00388398(state)) moby_set_state((s32)obj, 2, -1);
        break;
    case 2:
        func_003BD360(obj);
        return;
    }
    obj[0xA8] = 255;
}
/* localdecomp:end func_L07_003D6ED0 */
