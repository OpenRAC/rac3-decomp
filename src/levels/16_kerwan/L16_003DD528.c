#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L16_003DD528 */
extern u8 D_L16_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_003C2880(void *);

/* When a hit arrives, plays the moby's sound, throws debris and four bursts of glint pieces from
   around it, and removes it. */
void func_L16_003DD528(void *moby_ptr) {
    u8 *moby = moby_ptr;
    vu0_v4 up_offset;
    vu0_v4 point;
    s32 i;

    if (func_L01_00447490(moby, -1, 0) == 0) {
        return;
    }
    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, 0xF, D_L16_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&point, moby + 0xC0, func_003824E0(-1.0f, 1.0f) * 3.0f);
        func_0038CE20(&up_offset, moby + 0xE0, func_003824E0(-1.5f, 0.5f) * 3.0f);
        vec_add_ab(&point, &point, &up_offset);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L02_00429840(moby, &point, 2.0f, 10, 1, D_L16_001D66B0, 3.0f, 2.75f, 4.25f, 0x50D0E238, 0, 0xB4);
    }
    func_003C2880(moby);
}
/* localdecomp:end func_L16_003DD528 */

/* localdecomp:start func_L16_003DD6E8 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_003DD6E8;

extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L16_003DD860(void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L16_003E8DC0(void *, void *, void *, s32, f32, f32, f32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern f32 D_L16_001DF298;
__asm__(".extern D_L16_001DF298, 4");
extern f32 D_L16_001DF29C;
__asm__(".extern D_L16_001DF29C, 4");
extern f32 D_L16_001DF2A0;
__asm__(".extern D_L16_001DF2A0, 4");
extern f32 D_L16_001DF2A4;
__asm__(".extern D_L16_001DF2A4, 4");
extern f32 D_L16_001DF2A8;
__asm__(".extern D_L16_001DF2A8, 4");
extern f32 D_L16_001DF2AC;
__asm__(".extern D_L16_001DF2AC, 4");

/* Update of a breakable object: when hit, throws debris, spawns a burst of light beams tinted
   0x8EF3F4 with a texture that depends on the level, and switches to state 1, which removes it. */
void func_L16_003DD6E8(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (func_L01_004561B8(moby) != 0) {
            *pvars = 0;
        }
        if (func_L01_00447490(moby, -1, 0) != 0) {
            s32 texture;

            func_L16_003DD860(moby, 1.3f, 1.0f);
            {
                V_003DD6E8 axis = { D_L16_001DF298, D_L16_001DF29C, D_L16_001DF2A0 };
                V_003DD6E8 offset = { D_L16_001DF2A4, D_L16_001DF2A8, D_L16_001DF2AC };

                func_0038CF68(&axis, &axis, 1.0f);
                switch (D_001D545C) {
                case 0x10:
                    texture = 0x6C;
                    break;
                case 0x401:
                    texture = 0x6E;
                    break;
                }
                func_L16_003E8DC0(moby + 0x10, &offset, &axis, texture, 5.0f, 0.0f, 35.0f, 0x8EF3F4);
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L16_003DD6E8 */

/* localdecomp:start func_L16_003DD860 */
extern void func_003A52A0(s32, s32, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L16_003E2518(void *, void *, s32, s32, s32, s32, s32, f32, f32);
extern u8 D_L16_001D66B0[8];
__asm__(".extern D_L16_001D66B0, 16");
extern s32 D_L16_001DF2B0;
__asm__(".extern D_L16_001DF2B0, 4");

/* Plays the moby's sound and throws a level-tuned number of debris pieces from random points
   around it, spread sideways and forward by the two factors. */
void func_L16_003DD860(void *moby_ptr, f32 side_spread, f32 forward_spread) {
    u8 *moby = moby_ptr;
    vu0_v4 tmp;
    vu0_v4 point;
    vu0_q qc;
    s32 i;
    func_003A52A0(0, 0, moby);
    side_spread = side_spread * 8.0f;
    forward_spread = forward_spread * 4.0f;
    for (i = 0; i < D_L16_001DF2B0; i++) {
        func_0038CE20(&point, moby + 0xD0, func_003824E0(-side_spread, side_spread));
        func_0038CE20(&tmp, moby + 0xC0, func_003824E0(-forward_spread, forward_spread));
        vec_add_ab(&point, &point, &tmp);
        func_0038CE20(&tmp, moby + 0xE0, func_003824E0(0.0f, 1.0f) * 4.0f);
        vec_add_ab(&point, &point, &tmp);
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(moby + 0x10)));
        {
            vu0_q qa, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qr));
        }
        if (func_00382468(2) == 0) {
            func_L02_00429840(moby, &point, 2.0f, 5, 1, D_L16_001D66B0, 3.0f, 2.75f, 4.25f, 0x5060D6FF, 0, 0xB4);
        }
        func_L16_003E2518(moby, &point, 0x50, 0x51, 0xA, 0, 2, 1.5f, 4.0f);
    }
}
/* localdecomp:end func_L16_003DD860 */
