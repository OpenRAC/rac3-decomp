#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_003503F0 (src/levels/24_insomniac_museum/L24_0034F040.c): 8 -> 10 */
/* localdecomp:start func_L24_0034F4D0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update_us(void *, void *);
extern void func_003C4A40(void *, void *);
extern u8 D_L24_001E2200_0034F4D0[];
extern f32 vehicle_health_shown_us[];

/* Updates a moby: starts its active sequence when the hero is within 32 units, and while alive
 * takes a hit's damage from its hp (setting a damage flash and a cooldown, state 6 at zero), then
 * calls `moby_colour_pulse_update_us`. */
void vehicle_l24_damage_update(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
    u8 *r;
    u8 *t;
    s32 h;

    if (obj[0x31] != 0) {
        if (vec_distance_squared(D_L24_001E2200_0034F4D0, obj + 0x10) < 1024.0f) {
            moby_ground_probe(obj);
            obj[0x6F] = 0x1E;
        }
    }
    if (obj[0x95] != 0) {
        *(f32 *)(obj + 0x18) = *(f32 *)(s + 0x150);
        r = (u8 *)damage_queue_get(obj, 1, 0);
        if (r != 0 && *(u8 **)(r + 0x20) != 0) {
            t = *(u8 **)(r + 0x20);
            h = *(s16 *)(t + 0xAA);
            if (h != 0x15D4 && h != 0) {
                if (t != *(u8 **)(s + 0x48) || *(s16 *)(s + 0x36) == 0) {
                    s[0x77] = 0xD2;
                    s[0x78] = 0xD2;
                    s[0x79] = 0xD2;
                    func_003C4A40(obj, s + 0x70);
                    *(f32 *)(s + 0x30) = *(f32 *)(s + 0x30) - *(f32 *)(r + 0x2C);
                    vehicle_health_shown_us[0] = *(f32 *)(s + 0x30);
                    if (*(f32 *)(s + 0x30) <= 0.0f) {
                        obj[0x95] = 6;
                    }
                    *(u8 **)(s + 0x48) = *(u8 **)(r + 0x20);
                    *(s16 *)(s + 0x36) = 10;
                }
            }
        }
        obj[0xA8] = 0xFF;
    } else {
        *(f32 *)(s + 0x150) = *(f32 *)(obj + 0x18);
    }
    moby_colour_pulse_update_us(obj, s + 0x70);
}
/* localdecomp:end func_L24_0034F4D0 */
