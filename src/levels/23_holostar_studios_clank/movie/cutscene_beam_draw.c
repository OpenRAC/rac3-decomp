#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L23_00406D00 */
extern f32 rand_range(f32, f32);
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                              f32 f0, f32 f1, f32 f2);
extern u128_t cutscene_beam_point_second_holostar;
extern u128_t cutscene_beam_point_first_holostar;

/* Draws a beam of random width between the two points at `cutscene_beam_point_second_holostar` and `cutscene_beam_point_first_holostar`. */
void cutscene_beam_draw(void) {
    f32 width;

    width = rand_range(0.01f, 0.03f);
    fx_beam(&cutscene_beam_point_second_holostar, &cutscene_beam_point_first_holostar, 0x15, 1, 0x80403080, 0x80403080, 0x80403080, 0x80403080,
                      width, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_00406D00 */
