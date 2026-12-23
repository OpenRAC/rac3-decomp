#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BE800 */
__asm__(".extern D_001D8D28_003BE800, 4");
__asm__(".extern D_001D8D40_003BE800, 4");
typedef struct {
    s32 mode;
    u8 b4;
    s32 x8;
    s32 xC;
    f32 e0[4] __attribute__((aligned(16)));
    f32 f0[4];
    u8 b30;
} G_003BE800;

extern G_003BE800 D_001DA2D0_003BE800g __attribute__((section(".sdata")));
extern s32 D_001D8D28_003BE800;
extern s32 D_001D8D40_003BE800;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 D_002FCDC4[];
extern void func_003BBDC0(s32, s32);
extern void func_003BC7C0();
extern void func_003BE068(s32, s32 *, s32);
extern s32 func_003BE0F0();
extern void func_003BE1D8();
extern void func_003BE6C0();
extern void func_003BE8E0();
extern void func_003BE948();
/* Init callback of a travel scene screen, with two variants selected by the argument. Loads four
   scenes' sounds, puts the last three in the random list, starts one of them, sets up the scene
   mobys and registers the update for exhaust particles. Returns 1. */
s32 func_003BE800(s32 variant) {
    D_001DA2D0_003BE800g.mode = variant;
    D_001DA2D0_003BE800g.b4 = 0;
    D_001DA2D0_003BE800g.x8 = 0;
    D_001DA2D0_003BE800g.xC = 0;
    D_001DA2D0_003BE800g.b30 = 0;
    func_003BBDC0(0, 0);
    switch (D_001DA2D0_003BE800g.mode) {
    case 0:
        func_003BC7C0(4, &D_001D8D28_003BE800);
        func_003BE068(3, (s32 *)D_001D8D2C_003BE800, D_001D8D28_003BE800);
        break;
    case 1:
        func_003BC7C0(4, &D_001D8D40_003BE800);
        func_003BE068(3, (s32 *)D_001D8D44_003BE800, D_001D8D40_003BE800);
        break;
    }
    func_003BE1D8(func_003BE0F0());
    func_003BE6C0(func_003BE8E0);
    D_002FCDC4[0] = (s32)func_003BE948;
    return 1;
}
/* localdecomp:end func_003BE800 */
