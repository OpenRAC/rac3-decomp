#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_003107A8);

/* localdecomp:start func_L01_003107C8 */
typedef int u128_3107C8 __attribute__((mode(TI)));
typedef union { u128_3107C8 q; f32 f[4]; } Vec4_3107C8;
typedef struct {
    u8 pad0[0x10];
    Vec4_3107C8 pos;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    u8 *pvars;
} O_3107C8;
extern void func_L01_00310DB8(f32, f32, f32, Vec4_3107C8 *, u8 *, s32, s32);
extern void func_L01_00310A88(Vec4_3107C8 *, f32, s32, s32, f32, f32, s32, s32);
extern void func_L01_00310C38(Vec4_3107C8 *, f32, s32, s32, f32, s32, s32, u8 *);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
/* Draw callback of the item 0x11 projectile. In flight it draws the trail ribbon and a glow
   facing the camera; after impact it draws the fading ribbon and, unless it hit a moby, two
   glows lying flat on the surface. */
void func_L01_003107C8(O_3107C8 *moby) {
    u8 *pvars = moby->pvars;
    Vec4_3107C8 head;
    switch (moby->state) {
    case 1: {
        f32 glow_size;
        s32 glow_alpha;
        head = moby->pos;
        func_L01_00310DB8(0.0f, 0.85f, 0.25f, &head, pvars + 0x10, 0x103080, 4);
        glow_size = moby->scale * 95.0f;
        glow_alpha = func_00382498(0x5F, 0x6F) >> 2;
        func_L01_00310A88(&moby->pos, glow_size, 0x103080, glow_alpha, func_00382538(), -1.0f, 0xB, 2);
        break;
    }
    case 2: {
        s32 t = *(s32 *)(pvars + 0x6C) - 1;
        *(s32 *)(pvars + 0x6C) = t;
        if (t <= 0) {
            *(s32 *)(pvars + 0x6C) = 0;
        }
        head = moby->pos;
        func_L01_00310DB8(0.0f, 0.85f, 0.25f, &head, pvars + 0x10, 0x103080, 4);
        if (*(s32 *)(pvars + 0x7C) == 0) {
            func_L01_00310C38(&moby->pos, moby->scale * 45.0f, 0x103080, *(s32 *)(pvars + 0x6C), 0.0f, 0xB, 2, pvars + 0x50);
            func_L01_00310C38(&moby->pos, moby->scale * 45.0f * 0.75f, 0x3F3F3F, *(s32 *)(pvars + 0x6C), 0.0f, 0xB, 2, pvars + 0x50);
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_003107C8 */
