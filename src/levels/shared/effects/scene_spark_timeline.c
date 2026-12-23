#include "common.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* declared by functions of L10_00407268.c, which this file was cut from */
extern u8 D_L10_001EE410[];

/* localdecomp:start func_L10_004079E0 */
/* PAL port of the NTSC-U match src/us/levels/func_L10_00404678.c */

extern S_Game D_L10_001E5F00;

extern u8 D_L10_001EE410[];
extern void *func_L10_00406780(s32);
extern void func_L10_00407668(s32);
extern void func_L10_004077E0(void *);
extern void func_L10_00407750(void *, void *);
extern s32 func_00382468(s32);
extern void func_L01_00404808(void *, void *);
extern void func_L10_004076F8(void);

/* Runs the scripted spark and lightning effect on a scene moby according to the scene's frame
   counter. timing[0] is the moby's class, timing[1] to [6] are frame numbers in 60 Hz units, and
   timing[7] to [9] are one-in-n chances for the random bursts. */
void func_L10_004079E0(s32 *timing) {
    void *moby;
    s32 i;

    moby = func_L10_00406780(timing[0]);
    if (moby == 0) {
        return;
    }
    if (D_L10_001E5F00.frame == (timing[1] * 5 + 2) / 6) {
        func_L10_00407668(moby);
    }
    if (D_L10_001E5F00.frame >= (timing[5] * 5 + 2) / 6 && D_L10_001E5F00.frame <= (timing[1] * 5 + 2) / 6) {
        func_L10_004077E0(moby);
    } else if (D_L10_001E5F00.frame >= (timing[3] * 5 + 2) / 6 && D_L10_001E5F00.frame <= (timing[6] * 5 + 2) / 6) {
        if (func_00382468(timing[7]) == 0) {
            func_L10_004077E0(moby);
        }
    } else if (D_L10_001E5F00.frame >= (timing[1] * 5 + 2) / 6 && D_L10_001E5F00.frame <= (timing[4] * 5 + 2) / 6) {
        if (func_00382468(timing[8]) == 0) {
            func_L10_004077E0(moby);
            for (i = 0; i < 3; i++) {
                func_L10_00407750(moby, &((S_Rec *)D_L10_001EE410)[i]);
                func_L01_00404808(func_L10_004076F8, 0);
            }
        }
    }
    if ((D_L10_001E5F00.frame >= (timing[1] * 5 + 2) / 6 && D_L10_001E5F00.frame <= (timing[2] * 5 + 2) / 6) || (D_L10_001E5F00.frame >= (timing[3] * 5 + 2) / 6 && D_L10_001E5F00.frame <= (timing[4] * 5 + 2) / 6)) {
        if (func_00382468(timing[9]) == 0) {
            for (i = 0; i < 3; i++) {
                func_L10_00407750(moby, &((S_Rec *)D_L10_001EE410)[i]);
                func_L01_00404808(func_L10_004076F8, 0);
            }
        }
    }
}
/* localdecomp:end func_L10_004079E0 */
