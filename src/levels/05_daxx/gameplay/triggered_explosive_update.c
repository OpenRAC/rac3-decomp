#include "common.h"

/* localdecomp:start func_L05_00355098 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} V_00355098;

extern u8 *D_001DFB9C_sda;
__asm__(".extern D_001DFB9C_sda, 4");
extern s32 D_L05_001DF6C0;
extern u8 D_L05_001D9AE0[] __attribute__((section(".sdata")));
extern u8 D_001A4C60[];

extern s32 func_L01_00456250(void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00456230(void *, s32);
extern void func_003C2880(void *);
extern f32 func_0038CF38(void *, void *);

/* Update of an explosive moby. Once triggered it throws debris and blast pieces, plays its
   sound, triggers the moby at pvars+0x70 and removes itself. Until then, if pvars+0x74 is
   non-zero, it checks every eighth frame whether the hero is within that horizontal distance and
   if so writes pvars+0x78 to its byte +0xBC. */
void func_L05_00355098(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_00355098 velocity __attribute__((aligned(16)));
    s32 linked_id;

    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x6C) |= 1;
        moby[0x20] = 1;
    }
    if (func_L01_00456250(moby) != 0) {
        qzero(&velocity);
        velocity.z = 0.120000005f;
        func_L01_00451FE0(moby, 0x3F, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_0044AF78(moby, D_L05_001D9AE0, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 0x10, -1, 1, 1, -1, 0, 0x01010001);
        func_003A52A0(0, 0, moby);
        linked_id = *(s32 *)(pvars + 0x70);
        if (linked_id != -1) {
            func_L01_00456230(D_001DFB9C_sda + (linked_id << 8), 1);
        }
        func_003C2880(moby);
    } else if (*(f32 *)(pvars + 0x74) != 0.0f) {
        if (moby[0xBC] == 0 && (D_L05_001DF6C0 & 7) == (((s32)moby >> 8) & 7)) {
            if (func_0038CF38(D_001A4C60, moby + 0x10) < *(f32 *)(pvars + 0x74)) {
                moby[0xBC] = pvars[0x78];
            }
        }
    }
}
/* localdecomp:end func_L05_00355098 */
