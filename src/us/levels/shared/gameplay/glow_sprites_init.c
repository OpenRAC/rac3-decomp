#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DEB40 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003DCF00 */
void glow_sprites_init(u8 *obj) {
    extern s32 func_0037E1D8(s32);
    u8 *v = *(u8 **)(obj + 0x68);
    s32 i;
    for (i = 0; i < 4; i++) ((f32 *)v)[i] = func_0037E1D8(255);
    *(f32 *)(v + 0x10) = -1.0f;
    *(f32 *)(v + 0x14) = -2.25f;
    *(f32 *)(v + 0x18) = 1.25f;
    *(f32 *)(v + 0x1c) = 2.5f;
    {
        s32 j;
        for (j = 3; j >= 0; j--) {
            ((s32 *)(v + 0x20))[j] = j * 64 + 63;
        }
    }
    *(f32 *)(v + 0x3c) = *(f32 *)(v + 0x30) = 2.5f;
    *(f32 *)(v + 0x38) = *(f32 *)(v + 0x34) = 3.0f;
}
/* localdecomp:end func_L01_003DCF00 */
