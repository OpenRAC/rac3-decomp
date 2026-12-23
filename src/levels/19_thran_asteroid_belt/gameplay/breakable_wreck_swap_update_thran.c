#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003CDB98 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CDB98;
typedef int u128_t_3CDB98 __attribute__((mode(TI)));
extern void moby_class_bangles(u8 *, u16 *, s32 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 enemy_take_hit_from_pvars(u8 *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern void moby_remove(u8 *);

/* Update of a breakable enemy or object with health in pvars+0x30. When the health runs out it
   throws its bangles as debris, spawns a class 0x1DF4 moby with the same transform in its place
   and removes itself. */
void breakable_wreck_swap_update_thran(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *wreck;
    V4_3CDB98 axis;
    V4_3CDB98 *axis_ptr;

    if (moby[0x20] == 0) {
        u16 bangle_mask;
        s32 bangle_count;
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask;
        if (*(f32 *)(pvars + 0x30) <= 0.0f) *(f32 *)(pvars + 0x30) = 30.0f;
        if (*(s16 *)(pvars + 0x34) <= 0) *(f32 *)(pvars + 0x30) = 30.0f;
        moby_set_state(moby, 1, -1);
    }
    if (enemy_take_hit_from_pvars(moby, 0, 0, 0) != 0) {
        *(u16 *)(pvars + 0x36) = *(u16 *)(pvars + 0x150);
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        axis_ptr = &axis;
        *axis_ptr = *(V4_3CDB98 *)(moby + 0xE0);
        vec_set_length(axis_ptr, axis_ptr, 0.040000003f);
        func_L01_00451FE0(moby, *(u16 *)(moby + 0x7C), axis_ptr, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                          3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        wreck = moby_spawn(0x1DF4, 0x80);
        *(u128_t_3CDB98 *)(wreck + 0x10) = *(u128_t_3CDB98 *)(moby + 0x10);
        *(u128_t_3CDB98 *)(wreck + 0xF0) = *(u128_t_3CDB98 *)(moby + 0xF0);
        *(u128_t_3CDB98 *)(wreck + 0xC0) = *(u128_t_3CDB98 *)(moby + 0xC0);
        *(u128_t_3CDB98 *)(wreck + 0xD0) = *(u128_t_3CDB98 *)(moby + 0xD0);
        *(u128_t_3CDB98 *)(wreck + 0xE0) = *(u128_t_3CDB98 *)(moby + 0xE0);
        wreck[0x30] = moby[0x30];
        *(u16 *)(wreck + 0x32) = *(u16 *)(moby + 0x32);
        *(u16 *)(wreck + 0x34) &= 0xFFFE;
        wreck[0x31] = 1;
        *(s32 *)(wreck + 0x98) = *(s32 *)(*(u8 **)(wreck + 0x24) + 0x10);
        moby_update_bounds(wreck);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_003CDB98 */
