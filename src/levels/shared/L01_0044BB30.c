#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044BB30 */
typedef struct {
    s32 v[6];
} T6_0044BB30;
typedef struct {
    u8 pad0[0x20];
    f32 r;
    f32 g;
    f32 b;
} L_0044BB30;
extern T6_0044BB30 D_L01_001D7BF8;
extern T6_0044BB30 D_L01_001D7C10;
extern L_0044BB30 D_L01_002E9CE0;
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00464690(u8 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
extern void func_L01_002F9578(u8 *, u8 *, vu0_v4 *, s32, s32, s32, s32, s32, f32);
extern s8 func_003A52A0(s32, s32, s32);
extern void func_L01_003006C0(u8 *, u8 *, s32, s32);

/* Spawns a small explosion at pos: three fireballs, and with a moby two domes and its sound; a
   non-zero light_radius also spawns a light (13 if negative). */
void func_L01_0044BB30(u8 *moby, u8 *pos, s32 sound, f32 scale, f32 light_radius) {
    vu0_v4 velocity;
    T6_0044BB30 start_colours;
    T6_0044BB30 end_colours;
    s32 i;
    f32 size;
    f32 speed;
    s32 *pa;
    s32 *pb;
    s32 x;

    qzero(&velocity);
    for (i = 0; i < 3; i++) {
        speed = func_003824E0(8.0f, 10.0f) * 0.0200000014f;
        size = scale * 400000.0f;
        start_colours = D_L01_001D7BF8;
        end_colours = D_L01_001D7C10;
        pa = &start_colours.v[func_00382468(6)];
        pb = &end_colours.v[func_00382468(6)];
        x = func_00382498(12, 17);
        func_L01_00464690(pos, &velocity, *pa, *pb, size, x, func_00382498(21, 25), 0, 0, speed * scale);
    }
    if (moby != 0) {
        func_L01_002F9578(moby, pos, &velocity, 17, 0x7F, 0x40, 0, 0x30, scale * 4.0f);
        func_L01_002F9578(moby, pos, &velocity, 24, 0x60, 0x20, 0, 0x20, scale * 3.0f);
        if (moby[0x20] != 0xFE) {
            if (moby[0x20] != 0xFD) {
                if (sound != -1) {
                    func_003A52A0(sound, 0, (s32)moby);
                }
            }
        }
    }
    if (light_radius != 0.0f) {
        if (0.0f < light_radius) {
            D_L01_002E9CE0.g = light_radius;
            D_L01_002E9CE0.b = light_radius;
            D_L01_002E9CE0.r = light_radius;
        } else {
            D_L01_002E9CE0.g = 13.0f;
            D_L01_002E9CE0.b = 13.0f;
            D_L01_002E9CE0.r = 13.0f;
        }
        func_L01_003006C0((u8 *)&D_L01_002E9CE0, pos, 0, 0);
    }
}
/* localdecomp:end func_L01_0044BB30 */

LINKER_REMNANT("asm/levels", func_L01_0044BDF0);
