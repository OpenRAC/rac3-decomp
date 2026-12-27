#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "pvars/koros.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L14_00354030 */
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
/* Blows the moby up: an explosion at its position, its pieces thrown with 0.7 times the velocity
   at pvar +0x1D0, and a sound of class 0x165C. */
void koros_moby_blow_up(struct Moby *moby) {
    vu0_v4 velocity;
    struct KorosMobyBlowUpVars *vars = moby->pvar;
    explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    vec_scale(&velocity, &vars->unk_1D0, 0.7f);
    moby_break_apart(moby, 0x3FF, &velocity, 1, 0x28, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    class_sound_play(4, 0, moby, 0x165C);
}
/* localdecomp:end func_L14_00354030 */
