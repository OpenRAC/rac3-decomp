#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_0034B930 (src/levels/24_insomniac_museum/L24_0034A2C8.c): 17 -> 20 */
/* localdecomp:start func_L24_0034AAE0 */
extern s32 chain_arm_walker_init(void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 moby_hit_damage_us(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_select_aim_target(u8 *, s32, s32, s32, f32, f32);

/* Per-frame update of a damageable moby: returns 1 if its init helper says so, otherwise takes hit
 * damage from its health at vars+0x30, and when that reaches 0 plays animation 3 and sets state
 * 0xE. */
s32 chain_arm_walker_damage(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
    s32 r;
    s32 v;
    f32 f;

    if (obj[0x20] == 0) {
        if (chain_arm_walker_init(obj) != 0) {
            return 1;
        }
    }
    moby_colour_pulse_update_us(obj, s + 0x160);
    r = damage_queue_get(obj, 0x10000, 0);
    v = func_0038CB00(s + 0x36);
    f = moby_hit_damage_us(obj, v != 0 ? r : 0);
    obj[0xA8] = 0xFF;
    *(f32 *)(s + 0x30) = *(f32 *)(s + 0x30) - f;
    if (*(f32 *)(s + 0x30) <= 0.0f) {
        if (obj[0x43] != 3) {
            func_003C3A10(obj, 3, 0, 0x14);
        }
        moby_set_state(obj, 0xE, 3);
    }
    enemy_select_aim_target(obj, *(s32 *)(s + 0x4A0), 0, 0, 30.0f, 10.0f);
    return 0;
}
/* localdecomp:end func_L24_0034AAE0 */
