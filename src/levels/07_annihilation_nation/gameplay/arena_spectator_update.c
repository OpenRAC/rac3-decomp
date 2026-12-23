#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_00327350 */
extern float D_L07_001DCA08;
__asm__(".extern D_L07_001DCA08, 4");
extern float D_L07_001DCA0C;
__asm__(".extern D_L07_001DCA0C, 4");
extern float D_L07_001DCA10;
__asm__(".extern D_L07_001DCA10, 4");
extern s32 D_L07_001DCA14;
__asm__(".extern D_L07_001DCA14, 4");
extern float D_L07_001DCA18;
__asm__(".extern D_L07_001DCA18, 4");
extern s32 D_L07_001DEF40;
__asm__(".extern D_L07_001DEF40, 16");
extern s32 func_L01_004561B8(u8 *);
extern s32 func_00382468(s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern float func_0038D160(float, float);
extern float func_0038DBA0(float, float);
extern float func_0038DAB8(float, float);

/* Update of what is probably an arena spectator. It switches between three states, driven by
   level values compared with 2.5 (each with a 1 in 60 chance per frame), and picks an idle
   animation for each. In state 3 it plays animation 4 while a beam rotating about the point
   (500, 600) passes over it, like a stadium wave. */
void func_L07_00327350(u8 *moby) {
    float centre[4];
    float wave_angle, heading, unused_y;
    s32 sequence;
    u8 current_sequence;
    float threshold = 2.5f;

    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            current_sequence = moby[0x43];
            if (current_sequence != func_00382468(2)) {
                sequence = func_00382468(2);
                func_003C3A10(moby, sequence, 0, 8);
            }
        }
        if (D_L07_001DCA10 < threshold && func_00382468(60) == 0) {
            func_L01_004450F0(moby, 2, -1);
        } else if (threshold < D_L07_001DCA08 && func_00382468(60) == 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            current_sequence = moby[0x43];
            if (current_sequence != func_00382468(2) + 2) {
                sequence = func_00382468(2);
                func_003C3A10(moby, sequence + 2, 0, 8);
            }
        } else if (threshold < D_L07_001DCA0C && func_00382468(60) == 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 3:
        centre[3] = 1.0f;
        centre[0] = 500.0f;
        centre[1] = 600.0f;
        centre[2] = 500.0f;
        wave_angle = ((float)(D_L07_001DEF40 % D_L07_001DCA14) * -6.2831855f) / (float)D_L07_001DCA14 + 3.1415927f;
        heading = func_0038D160(*(float *)(moby + 0x10) - centre[0], *(float *)(moby + 0x14) - centre[1]);
        if (func_0038DBA0(heading, wave_angle) < D_L07_001DCA18
            || func_0038DBA0(heading, func_0038DAB8(wave_angle, 3.1415927f)) < D_L07_001DCA18) {
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
        } else if (moby[0x60] & 2) {
            current_sequence = moby[0x43];
            if (current_sequence != func_00382468(2)) {
                sequence = func_00382468(2);
                func_003C3A10(moby, sequence, 0, 8);
            }
        }
        if (D_L07_001DCA0C < threshold && func_00382468(60) == 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_00327350 */
