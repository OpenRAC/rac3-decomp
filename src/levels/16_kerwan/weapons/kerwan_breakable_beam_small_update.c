#include "common.h"

/* localdecomp:start func_L16_003DDA20 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_003DDA20;

extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L16_003DD860(void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L16_003E8DC0(void *, void *, void *, s32, f32, f32, f32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern f32 D_L16_001DF2B4;
__asm__(".extern D_L16_001DF2B4, 4");
extern f32 D_L16_001DF2B8;
__asm__(".extern D_L16_001DF2B8, 4");
extern f32 D_L16_001DF2BC;
__asm__(".extern D_L16_001DF2BC, 4");
extern f32 D_L16_001DF2C0;
__asm__(".extern D_L16_001DF2C0, 4");
extern f32 D_L16_001DF2C4;
__asm__(".extern D_L16_001DF2C4, 4");
extern f32 D_L16_001DF2C8;
__asm__(".extern D_L16_001DF2C8, 4");

/* A smaller variant of the breakable beam object: when hit, throws debris, spawns the beam burst
   with shorter beams and then removes itself through state 1. */
void func_L16_003DDA20(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (func_L01_004561B8(moby) != 0) {
            *pvars = 0;
        }
        if (func_L01_00447490(moby, -1, 0) != 0) {
            s32 texture;

            func_L16_003DD860(moby, 1.0f, 1.0f);
            {
                V_003DDA20 axis = { D_L16_001DF2B4, D_L16_001DF2B8, D_L16_001DF2BC };
                V_003DDA20 offset = { D_L16_001DF2C0, D_L16_001DF2C4, D_L16_001DF2C8 };

                func_0038CF68(&axis, &axis, 1.0f);
                switch (D_001D545C) {
                case 0x10:
                    texture = 0x6C;
                    break;
                case 0x401:
                    texture = 0x6E;
                    break;
                }
                func_L16_003E8DC0(moby + 0x10, &offset, &axis, texture, 3.0f, 0.0f, 26.0f, 0x8EF3F4);
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L16_003DDA20 */
