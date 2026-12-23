#include "common.h"

/* localdecomp:start func_L16_003E5488 */
/* from func_L05_003DC0B0 (src/levels/05_daxx/L05_003DBE18.c), the same code with level 16's values */
#include "vu0.h"
typedef int u128_t_3E5488 __attribute__((mode(TI)));
extern f32 D_L16_001DF47C;
__asm__(".extern D_L16_001DF47C, 4");
extern f32 D_L16_001DF480;
__asm__(".extern D_L16_001DF480, 4");
extern u8 D_L16_001D66B0[8];
__asm__(".extern D_L16_001D66B0, 16");
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and
   an explosion, drops bolts and removes it. */
void func_L16_003E5488(u8 *moby) {
    vu0_v4 spray_dir;
    vu0_v4 spray_gravity;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, D_L16_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00452460(moby, 0x1CB1, 0);
        *(u128_t_3E5488 *)&spray_gravity = 0;
        spray_gravity.z = D_L16_001DF47C;
        spray_dir = spray_gravity;
        func_0038CE20(&spray_dir, &spray_dir, 5.6500368f);
        *(u128_t_3E5488 *)&spray_gravity = 0;
        spray_gravity.z = -0.14000001f;
        func_L02_003E2E38(moby, &spray_dir, 0.1f, &spray_gravity, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        func_0038CE20(&spray_dir, &spray_dir, *(f32 *)(moby + 0x2C));
        func_0038D000(&spray_dir, &spray_dir, moby + 0xC0);
        vec_add_ab(&spray_dir, &spray_dir, moby + 0x10);
        func_L01_003303B8(&spray_dir, 0, 0, 0, 0, 2, 5, 0, D_L16_001DF480 * 5.6500368f * 0.17439000f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L16_003E5488 */
