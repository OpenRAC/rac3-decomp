#include "common.h"

/* localdecomp:start func_L32_003554C0 */
typedef struct {
    u8 pad0[0x78];
    long f78;
    u8 pad80[0x8];
    long f88;
} S_003554C0;

extern u8 D_001A4BE0[];
extern S_003554C0 D_L32_00284700;
__asm__(".extern D_L32_001DD6A0, 4");
__asm__(".extern D_L32_001DD6A8, 4");
extern f32 D_L32_001DD6A0;
extern s32 D_L32_001DD6A8;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L24_00358F70(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_L30_0034C460(void *, s32, s32, s32, s32);
extern void func_L30_0034C428(void *);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws a textured band along the top and the bottom edge of the vid-comic view, just in front
   of the hero's plane; their height grows with the value at pvars +0xD0. */
void func_L32_003554C0(u8 *moby) {
    f32 left, right, bottom, top;
    f32 height;
    u8 *hero;
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_L30_0034CDC0(&left, &right, &bottom, &top, 1.0f);
    height = *(f32 *)(pvars + 0xD0) * D_L32_001DD6A0 * (top - bottom);
    func_L24_00358F70((f32 *)&D_L32_00284700, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_L30_0034C460(&D_L32_00284700, 0x80808080, -1, -1, -1);
    func_L30_0034C428(&D_L32_00284700);
    D_L32_00284700.f78 = func_00389598(D_L32_001DD6A8);
    D_L32_00284700.f88 = (0x8000L << 24) | 0x8A;
    hero = D_001A4BE0;
    func_L24_00358F70((f32 *)&D_L32_00284700, 0, left, right, top, top - height, *(f32 *)(hero + 0x84) - 3.0f);
    func_003D2DA0(&D_L32_00284700, 0, 0);
    func_L24_00358F70((f32 *)&D_L32_00284700, 0, left, right, bottom + height, bottom, *(f32 *)(hero + 0x84) - 3.0f);
    func_003D2DA0(&D_L32_00284700, 0, 0);
}
/* localdecomp:end func_L32_003554C0 */
