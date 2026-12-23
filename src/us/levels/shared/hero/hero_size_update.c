#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L04_004F9180 */
extern u8 hero_us[];
extern f32 func_00388800(void *a0, void *a1);
extern void func_003BEBF8(f32 *a0, f32 a1, f32 a2);
extern void game_spring(f32 *a0, f32 *a1, f32 a2, f32 a3, f32 a4, f32 a5);

/* Sets the hero's three spring targets at offsets 0x278-0x284 from the hero's state (0x25E4,
 * 0x25C4, 0x25CC), copies them to the current values when a0 is non-zero, then goes on to move them
 * (probably camera or follow springs). */
void hero_size_update(s32 a0) {
    switch (hero_us[0x25E4]) {
    case 0:
        *(f32 *)(hero_us + 0x278) = 0.8f;
        *(f32 *)(hero_us + 0x27C) = 0.7f;
        *(f32 *)(hero_us + 0x280) = 0.45f;
        break;
    case 1:
        *(f32 *)(hero_us + 0x278) = 0.55f;
        *(f32 *)(hero_us + 0x27C) = 0.45f;
        *(f32 *)(hero_us + 0x280) = 0.25f;
        break;
    case 3:
        *(f32 *)(hero_us + 0x278) = 0.8f;
        *(f32 *)(hero_us + 0x27C) = 0.6f;
        *(f32 *)(hero_us + 0x280) = 0.45f;
        break;
    }
    {
        u8 *g = hero_us;
        if (*(s32 *)(g + 0x25CC) == 4) {
            if (*(s16 *)(g + 0x47C) < *(s32 *)(g + 0x1B8) && !g[0x46E]) {
                *(f32 *)(g + 0x27C) = *(f32 *)(g + 0x488);
            }
        } else if (*(s32 *)(g + 0x25C4) == 6) {
            *(f32 *)(g + 0x27C) = 0.5f;
        } else if (*(s32 *)(g + 0x25C4) == 4) {
            *(f32 *)(g + 0x278) = 0.350000023841858f;
        } else if (*(s32 *)(g + 0x25CC) == 0x11 || *(s32 *)(g + 0x25CC) == 0x12) {
            *(f32 *)(g + 0x278) = 0.0f;
            *(f32 *)(g + 0x27C) = 0.0f;
        } else if (*(s32 *)(g + 0x25C4) == 0x81) {
            *(f32 *)(g + 0x280) = 0.8f;
        } else if (*(s32 *)(g + 0x25C4) == 0x50) {
            *(f32 *)(g + 0x280) = 0.5f;
        }
    }
    if (a0 != 0) {
        u8 *g = hero_us;
        *(f32 *)(g + 0x270) = *(f32 *)(g + 0x278);
        *(f32 *)(g + 0x274) = *(f32 *)(g + 0x27C);
        *(f32 *)(g + 0x284) = *(f32 *)(g + 0x280);
    }
    if (!hero_us[0x2A7] || *(s32 *)(hero_us + 0x25D4) == 0x12 ||
        *(s32 *)(hero_us + 0x25E0) == 0x12 ||
        (!hero_us[0x25E4] && *(f32 *)(hero_us + 0x274) < 0.53f) ||
        *(s32 *)(hero_us + 0x25CC) == 0x11 || hero_us[0x1476] ||
        func_00388800(hero_us + 0x260, hero_us + 0x80) > *(f32 *)(hero_us + 0x284) * 0.5f) {
        f32 *p = (f32 *)(hero_us + 0x270);
        u8 *g = hero_us;
        func_003BEBF8(p, *(f32 *)(g + 0x278), 0.02f);
        func_003BEBF8(p + 1, *(f32 *)(g + 0x27C), 0.02f);
        game_spring(p + 5, p + 6, *(f32 *)(g + 0x280), 0.02f, 0.3f, 0.0666666701f);
    }
}
/* localdecomp:end func_L04_004F9180 */
