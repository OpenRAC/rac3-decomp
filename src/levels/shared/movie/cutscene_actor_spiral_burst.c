#include "common.h"

/* localdecomp:start func_L07_004249A0 */
#include "vu0.h"

typedef struct { u8 pad0[0x34]; s32 f34; u8 pad38[0x1A0 - 0x38]; u8 *f1A0[1]; } S_004249A0;

extern S_004249A0 D_L07_001E6200;
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void *func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* On one cutscene frame (given as a 60 Hz count, converted to 50 Hz) bursts particles around
   scene moby number actor and winds a spiral of them down around it. */
void func_L07_004249A0(s32 frame, s32 actor) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 centre;
    u8 *moby;
    s32 i;
    f32 radius;
    f32 degrees;
    f32 angle;

    if (D_L07_001E6200.f34 == (frame * 5 + 2) / 6) {
        moby = D_L07_001E6200.f1A0[actor];
        qzero(&centre);
        centre.z = 0.6f;
        vec_add_ab(&centre, moby + 0x10, &centre);
        radius = 0.1f;
        for (i = 0; i < 8; i++) {
            pos = centre;
            func_003C4C18(&pos, 0.6f);
            qzero(&velocity);
            velocity.z = func_003824E0(0.0f, 0.010000001f);
            func_L01_0046C470(&pos, &velocity, 0x60008060, func_003824E0(1.5f, 2.5f), 100, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
        qzero(&centre);
        centre.z = 0.90000004f;
        vec_add_ab(&centre, moby + 0x10, &centre);
        for (i = 0; i < 720; i += 10) {
            degrees = (f32)i;
            pos = centre;
            angle = degrees * 0.017453292f;
            pos.x += radius * func_0038D098(angle);
            pos.y += radius * func_0038D0B0(angle);
            pos.z -= degrees * 0.003f;
            radius += 0.015f;
            qzero(&velocity);
            velocity.z = 0.026f;
            func_L01_0046C470(&pos, &velocity, 0x50008030, func_003824E0(0.2f, 0.5f), 100, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L07_004249A0 */
