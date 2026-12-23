#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_004FDD98 (src/levels/shared/L04_004FDD98.c) */
/* localdecomp:start func_L04_004F9C78 */
typedef struct { f32 a; f32 b; } F2_004FDD98;
extern void hero_stick_move(s32, f32);
extern u8 hero_us[];
extern s32 level_current_us;
extern F2_004FDD98 D_L04_001DBCD4_004F9C78;
__asm__(".extern D_L04_001DBCD4_004F9C78, 16");

void hero_stick_move_tilt_scaled_us(void) {
    u8 *h;
    hero_stick_move(0, 1.0f);
    h = hero_us;
    if (*(f32 *)(h + 0x1B0) > 0.0f) {
        *(f32 *)(h + 0x1B0) = D_L04_001DBCD4_004F9C78.b * 0.01666666754f * *(f32 *)(h + 0x2838);
    }
    if (level_current_us == 0x15 && h[0x1479] != 0) {
        *(f32 *)(h + 0x1B0) *= 0.85f;
    }
}
/* localdecomp:end func_L04_004F9C78 */
