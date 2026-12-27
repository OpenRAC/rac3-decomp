#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `vehicle_explode` in src/levels/shared/vehicles/vehicle_is_ridden.c. Constants
 * changed from PAL to NTSC-U: 0.1 -> 0.0833333.
 */
#include "vu0.h"
#include "structs/moby.h"
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 func_L01_0032FE90_00353648(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L18_00353648 */
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);

/* from the NTSC-U draft of `vehicle_explode_us` */
void vehicle_explode_us(void *moby) {
    struct Moby *a0 = moby;
    vu0_v4 v;
    u8 *s = a0->pvar;
    func_L01_0032FE90_00353648(&a0->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    vec_set_length_us(&v, s + 0x290, 0.0833333358f);
    moby_break_apart(a0, 0x3FF, &v, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    moby_play_sound_us(0, 0, a0);
    vehicle_release(moby, 1);
}
/* localdecomp:end func_L18_00353648 */
