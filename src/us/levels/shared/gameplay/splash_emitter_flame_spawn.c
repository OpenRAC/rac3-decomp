#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern s32 rand_int_us(s32, s32);
extern s32 splash_emitter_debris_spawn_us(struct Moby *, SplashEmitterVars *);

/* localdecomp:start func_L02_00352288 */
__asm__(".extern D_L02_001DCFD0_00352288, 4");
__asm__(".extern D_L02_001DCFD4, 4");
__asm__(".extern D_L02_001DCFD8, 4");
__asm__(".extern D_L02_001DCFDC, 4");
extern s32 D_L02_001DCFD0_00352288;
extern s32 splash_emitter_debris_life_max_us;
extern f32 splash_emitter_debris_speed_min_us;
extern f32 splash_emitter_debris_speed_max_us;
extern s32 splash_emitter_random_point(struct Moby *, SplashEmitterVars *, void *, f32);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);

/* Throws one piece of debris upward from a random spawn point, with random speed and direction.
   Returns 0 if no point qualified and 1 otherwise. */
s32 splash_emitter_debris_spawn_us(struct Moby *a0, SplashEmitterVars *a1) {
    f32 v[4];
    f32 w[4];
    s32 r;
    f32 f21;
    f32 f20;
    void *o;

    r = splash_emitter_random_point(a0, a1, v, 0.8f);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    f21 = rand_range_us(DEG_TO_RAD(45.0f), DEG_TO_RAD(90.0f));
    f20 = rand_angle_us();
    dir_from_angles_us(w, rand_range_us(splash_emitter_debris_speed_min_us, splash_emitter_debris_speed_max_us) * NTSC_FRAME_TIME, f20, f21);
    v[2] = v[2] + 0.1f;
    o = debris_piece_spawn_us(v, w, rand_int_us(D_L02_001DCFD0_00352288, splash_emitter_debris_life_max_us), 2, 0, 0);
    if (o != 0) {
        moby_set_colour(o, 0x7F, 0x40, 0x20);
    }
    return 1;
}
/* localdecomp:end func_L02_00352288 */
