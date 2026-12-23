#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
/* localdecomp:start func_L07_003A6C90 */
typedef int TI_003A6C90 __attribute__((mode(TI)));
/* Arms an idle fire hazard at a position with its delay, burn and period times in frames, its
   controller and trigger key, lays out its 3x3 grid of points and creates their sprites. Returns
   0 if it is already in use. */
s32 fire_hazard_activate(u8 *moby, void *position, s16 arg_80, s16 delay, s16 burn, s16 period, s32 controller, s32 key) {
    extern void particle_free(void *);
    extern u8 *particle_spawn_on_moby(void *, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
    f32 centre[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(moby + 0x68);
    void **sprites;
    u8 *grid;
    s32 i;
    s32 j;
    s32 three;
    s32 one;
    void *sprite;
    if (*(s32 *)(vars + 0x70) != -1) return 0;
    moby[0x30] = 0x40;
    *(s16 *)(moby + 0x32) = 0x40;
    moby[0x31] = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(TI_003A6C90 *)(vars + 0x90) = *(TI_003A6C90 *)(moby + 0x10);
    *(TI_003A6C90 *)(moby + 0x10) = *(TI_003A6C90 *)position;
    *(s32 *)(vars + 0x80) = arg_80;
    *(s16 *)(vars + 0x7C) = period - (delay + burn);
    *(s32 *)(vars + 0x74) = controller;
    *(s32 *)(vars + 0x6C) |= 1;
    *(s32 *)(vars + 0x70) = key;
    *(s16 *)(vars + 0x78) = delay;
    *(s16 *)(vars + 0x7A) = burn;
    *(TI_003A6C90 *)centre = *(TI_003A6C90 *)(moby + 0x10);
    centre[2] += 0.5f;
    j = 0;
    sprites = (void **)(vars + 0x130);
    three = 3;
    one = 1;
    grid = vars + 0xA0;
    for (; j < 9; j++) {
        *(TI_003A6C90 *)point = *(TI_003A6C90 *)centre;
        point[0] += (one - j / three) * 1.1f;
        point[1] += (one - j % three) * 1.1f;
        *(TI_003A6C90 *)grid = *(TI_003A6C90 *)point;
        grid += 16;
    }
    for (i = 0; i < 9; i++) {
        if (sprites[i]) particle_free(sprites[i]);
        sprite = particle_spawn_on_moby(vars + 0xA0 + i * 16, 0, 0x18204080, -1, 1, -1, 0, -1, 0.0f, 0.5f, 1.0f, 0, 0);
        sprites[i] = sprite;
        if (sprite) *(f32 *)((u8 *)sprite + 0x18) -= 0.75f;
    }
    return 1;
}
/* localdecomp:end func_L07_003A6C90 */
