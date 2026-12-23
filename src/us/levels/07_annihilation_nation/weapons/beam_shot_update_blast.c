#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003B0178 */
extern u8 hero_us[];
extern s32 sphere_hit_mobys_l07_us[];
extern s32 ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_triggered(u8 *entity, s32 enabled);

/* Per-frame step of a growing damage field: while active, damages things in range with
 * ball_damage_pushed and flags the hero when hit, advances its phase and size, and returns 1 when
 * it has finished or is inactive, else 0. */
s32 beam_shot_update_blast(u8 *self) {
    u8 *st;
    f32 t;
    s32 n;
    s32 i;

    st = *(u8 **)(self + 0x68);
    if (st[0x24] != 0) {
        t = *(f32 *)(st + 0x1C);
        if (t < 1.6f) {
            if (t < 1.0f) {
                t = t * 0.7f;
            } else {
                t = 0.7f;
            }
            n = ball_damage_pushed(*(s32 *)(self + 0xB8), t, (s32)st, 1, (f32)st[0x26], 1.0f, 0, 1, 0);
            for (i = 0; i < n; i++) {
                s32 e = sphere_hit_mobys_l07_us[i];
                u8 *hero = hero_us;
                if (e == *(s32 *)(hero + 0x25C0)) {
                    moby_set_triggered(*(u8 **)(self + 0xB8), 1);
                }
            }
        }
        *(f32 *)(st + 0x20) = *(f32 *)(st + 0x20) + 0.08f;
        if (*(f32 *)(st + 0x20) > 1.0f) {
            *(f32 *)(st + 0x20) = *(f32 *)(st + 0x20) - 1.0f;
        }
        if (!(*(f32 *)(st + 0x1C) < 1.0f)) {
            *(f32 *)(st + 0x1C) = *(f32 *)(st + 0x1C) + 0.03f;
            if (*(f32 *)(st + 0x1C) >= 2.0f) {
                *(f32 *)(st + 0x1C) = 2.0f;
                return 1;
            }
        } else {
            *(f32 *)(st + 0x1C) = *(f32 *)(st + 0x1C) + 0.05f;
            if (*(f32 *)(st + 0x1C) >= 1.0f) {
                *(f32 *)(st + 0x1C) = 1.0f;
            }
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L07_003B0178 */
