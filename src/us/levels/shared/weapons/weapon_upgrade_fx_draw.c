#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00391F98 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;

/* localdecomp:start func_L01_00390B50 */
extern G391938B screen_state_us;
extern void func_003867F8(s32, s32, s32, s32, s32);
extern f32 quad_ease_out(f32);
extern void weapon_upgrade_fx_glows_draw(void *);
void weapon_upgrade_fx_draw_us(u8 *a0) {
    s32 n = *(s32 *)(*(u8 **)(a0 + 0x68) + 4);

    if (n >= 0x6A) {
        f32 t = quad_ease_out((f32)(n - 0x69) / 15.0f);
        s32 c = t * 128.0f;

        c = (c << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))func_003867F8)(0, screen_state_us.unk152, 0, screen_state_us.unk150, c);
    }
    weapon_upgrade_fx_glows_draw(a0);
}
/* localdecomp:end func_L01_00390B50 */
