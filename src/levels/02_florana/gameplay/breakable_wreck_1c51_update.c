#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_003AD978 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_L02_001E1160[];
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_remove(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris and glinting pieces,
   leaves a moby of class 0x1C51 in its place and removes itself. */
void breakable_wreck_1c51_update(u8 *self) {
    vu0_v4 velocity, point, offset;
    u8 *leftover;

    if (damage_queue_get(self, -1, 0) == 0) return;
    moby_play_sound(0, 0, self);
    vec_set_length(&velocity, D_L02_001E1160, 0.018000001f);
    func_L01_00451FE0(self, 7, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      -1.0f, -1.0f, 1.0f, 1.0f);
    leftover = moby_spawn_at_moby(self, 0x1C51, 0);
    if (leftover != 0) *(s32 *)(leftover + 0x98) = *(s32 *)(*(u8 **)(leftover + 0x24) + 0x10);
    *(u128_t *)&point = 0;
    point.z = 1.0f;
    vec_scale(&offset, &point, *(f32 *)(leftover + 0x2C) * 19.5f);
    vec_add_ab(&point, &offset, self + 0x10);
    glint_pieces_spawn(self, &point, 1.0f, 7, 1, &velocity, 3.0f, 0.75f, *(f32 *)(leftover + 0x2C) * 4.5f, 0x30008720, 0, 0xB4);
    moby_remove(self);
}
/* localdecomp:end func_L02_003AD978 */
