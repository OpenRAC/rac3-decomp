#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003DB5C0 (src/levels/05_daxx/L05_003DB1C0.c). */
#include "common.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_0037E208(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);


/* localdecomp:start func_L05_003D91B0 */
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_0037E2F0(void *, f32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);

void scatter_jet_emitter_spray_us(u8 *moby) {
    vu0_v4 offset, axis, random, scaled;
    s32 *state = *(s32 **)(moby + 0x68);
    s32 i = 0;
    f32 angle = func_0037E2A8();
    f32 radius = func_0037E250(0.0f, 0.5f);
    qzero(&offset);
    offset.x = func_00388960(angle) * radius;
    offset.z = func_00388978(angle) * radius;
    *(vu0_q *)&axis = 0;
    axis.x = 1.0f;
    do {
        func_0037E2F0(&random, 0.0166666675f, 0.0333333351f);
        func_003886E8(&scaled, &axis, 0.0833333358f);
        vec_add_ab(&random, &scaled, &random);
        moby_particle_spray_us(moby, &offset, 0.0f, &random, func_0037E208(3, 6), 0.0f, i & 1, 0, 1.5f, 15.0f, 1.0f);
        i++;
    } while (i < 2);
    state[0] = (func_0037E208(90, 180));
}
/* localdecomp:end func_L05_003D91B0 */
