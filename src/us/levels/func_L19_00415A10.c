#include "common.h"

/* NTSC-U counterpart of func_L19_00418E68. */
/* localdecomp:start func_L19_00415A10 */
typedef struct { u8 pad0[0x20]; void *f20; u8 pad24[0xC]; s32 f30; } SceneOptions;
typedef struct { u8 pad0[0x30]; s32 f30; s32 frame; } SceneState;
extern SceneOptions D_L19_002E92E0;
extern SceneState D_L19_001E6440;
extern u8 D_L19_002E9330[];
extern s32 D_001D545C;
__asm__(".extern D_L19_001D6B84, 4");
extern f32 D_L19_001D6B84;
__asm__(".extern D_L19_001D6AE5, 1");
extern u8 D_L19_001D6AE5;
__asm__(".extern D_L19_001D6AF0, 4");
extern s32 D_L19_001D6AF0;
__asm__(".extern D_L19_001D6BC8, 4");
extern s32 D_L19_001D6BC8[6] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001D6BE0, 4");
extern s32 D_L19_001D6BE0[6] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001D6BB0, 4");
extern s32 D_L19_001D6BB0;
extern void func_L01_004203A8(void *, s32 *, s32, s32, void *, s32, s32);

void func_L19_00415A10(void) {
    SceneOptions *t = &D_L19_002E92E0;
    void *p = 0;
    s32 a2 = 0;
    s32 a3 = 0;
    s32 i;
    s32 frame;
    s32 *starts;
    s32 *ends;

    D_L19_001D6B84 = 1.0f;
    t->f20 = &D_L19_001D6AF0;
    D_L19_001D6AE5 = 0;
    t->f30 = 1;
    if (D_001D545C == 0x13 && D_L19_001E6440.f30 == 1) {
        t->f30 = 0;
        a3 = 1;
        D_L19_001D6B84 = -1.0f;
        starts = D_L19_001D6BC8;
        ends = D_L19_001D6BE0;
        frame = D_L19_001E6440.frame;
        for (i = 0; i < 6 && D_L19_001D6AE5 == 0; i++) {
            if (frame >= starts[i]) {
                if (frame <= ends[i]) {
                    D_L19_001D6AE5 = 1;
                }
            }
        }
        a2 = (s32)&D_L19_001D6BB0;
        p = D_L19_002E9330;
    }
    if (p != 0) {
        func_L01_004203A8(p, 0, a2, a3, 0, 1, 0);
    }
}
/* localdecomp:end func_L19_00415A10 */
