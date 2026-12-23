#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004FDD98 */
typedef struct { f32 a; f32 b; } F2_004FDD98;
extern void hero_stick_move(s32, f32);
extern u8 hero[];
extern s32 level_current;
extern F2_004FDD98 D_L04_001DBC94_004FDD98;
__asm__(".extern D_L04_001DBC94_004FDD98, 16");

/* Applies stick movement and, when the resulting speed is positive, replaces it with a tuned
   speed scaled by the value at hero +0x2838 (probably stick tilt). Slower by 15% on level 21 in
   one condition. */
void hero_stick_move_tilt_scaled(void) {
    u8 *hero_data;
    hero_stick_move(0, 1.0f);
    hero_data = hero;
    if (*(f32 *)(hero_data + 0x1B0) > 0.0f) {
        *(f32 *)(hero_data + 0x1B0) = D_L04_001DBC94_004FDD98.b * 0.020000001f * *(f32 *)(hero_data + 0x2838);
    }
    if (level_current == 0x15 && hero_data[0x1479] != 0) {
        *(f32 *)(hero_data + 0x1B0) *= 0.85f;
    }
}
/* localdecomp:end func_L04_004FDD98 */
