#include "common.h"

/* localdecomp:start func_L03_0039AFF0 */
typedef struct {
    u8 pad0[8];
    f32 openness;
} M_0039AFF0;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x68 - 0x21];
    M_0039AFF0 *pvars;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
} O_0039AFF0;

extern void func_L03_0039B248(void *);
extern s32 func_L03_0039B280(void *);
extern void func_L01_004AA760(s32, void *);
extern void func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003C3BE8(f32, f32, f32);

/* Updates a hinged part that swings open to 50 degrees while its trigger area is occupied and
   shut again when it is left, with sounds. pvars +8 is how far open it is, 0 to 1. */
void func_L03_0039AFF0(O_0039AFF0 *moby) {
    M_0039AFF0 *pvars;

    func_L03_0039B248(moby);
    pvars = moby->pvars;
    switch (moby->state) {
    case 1:
        pvars->openness += 0.012f;
        if (1.0f <= pvars->openness) {
            func_L01_004AA760(0, moby);
            pvars->openness = 1.0f;
            func_L01_004450F0(moby, 2, -1);
        }
        moby->xF4 = func_003C3BE8(0.0f, 0.87266463f, pvars->openness);
        if (func_L03_0039B280(moby) == 0) {
            func_L01_004AA760(0, moby);
            func_L01_004AAC98(1, 4, moby, 0x1910);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_L03_0039B280(moby) == 0) {
            func_L01_004AA760(0, moby);
            func_L01_004AAC98(1, 4, moby, 0x1910);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        pvars->openness -= 0.012f;
        if (pvars->openness <= 0.0f) {
            func_L01_004AA760(1, moby);
            pvars->openness = 0.0f;
            func_L01_004450F0(moby, 4, -1);
        }
        moby->xF4 = func_003C3BE8(0.0f, 0.87266463f, pvars->openness);
        if (func_L03_0039B280(moby) != 0) {
            func_L01_004AA760(1, moby);
            func_L01_004AAC98(0, 4, moby, 0x1910);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L03_0039B280(moby) != 0) {
            func_L01_004AAC98(0, 4, moby, 0x1910);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 5:
        pvars->openness -= 0.012f;
        if (pvars->openness <= 0.0f) {
            pvars->openness = 0.0f;
            func_L01_004450F0(moby, 6, -1);
        }
        moby->xF4 = func_003C3BE8(0.0f, 0.87266463f, pvars->openness);
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L03_0039AFF0 */
