#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003DA2A8 (src/levels/09_tyhrranosis/L09_003D9E60.c) */
extern void destructible_take_damage(u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);

/* localdecomp:start func_L09_003D87A0 */
extern f32 hero_position_us[];
extern void moby_colour_pulse_update_us(void *, void *);
extern s32 func_003883C8(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void func_003BF4F8(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
void destructible_take_damage(u8 *a0) {
    u8 *q;
    u8 *hit;
    u8 *o;
    if (a0[0x20] == 0) {
        return;
    }
    q = *(u8 **)(a0 + 0x68);
    moby_colour_pulse_update_us(a0, q + 0x70);
    if (func_003883C8(q + 0x8C) != 0 && *(f32 *)(a0 + 0x18) - hero_position_us[2] < 10.0f) {
        hit = (u8 *)damage_queue_get(a0, 0x30000, 0);
        if (hit != 0 && (o = *(u8 **)(hit + 0x20)) != 0 && *(s16 *)(o + 0xAA) != 0xABC && *(s16 *)(o + 0xAA) != 0x1A17) {
            f32 dmg = *(f32 *)(hit + 0x2C);
            *(s16 *)(q + 0x8C) = 10;
            q[0x77] = 0xFF;
            *(s16 *)(q + 0x8A) -= (s32)dmg;
            func_003BF4F8(a0, q + 0x70);
            *(f32 *)(q + 0x98) = 0.2617994f;
            if (*(s16 *)(q + 0x8A) <= 0) {
                moby_set_state(a0, 2, -1);
            } else {
                func_0039FE80(1, 0, a0);
            }
        }
    }
    a0[0xA8] = 0xFF;
    *(f32 *)(q + 0x30) = (f32)*(s16 *)(q + 0x8A);
}
/* localdecomp:end func_L09_003D87A0 */
