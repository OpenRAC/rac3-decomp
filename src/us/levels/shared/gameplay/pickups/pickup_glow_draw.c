#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005611A0 (src/levels/shared/L39_005611A0.c): 0.0942478 -> 0.0785398; 76 -> 91 */
/* localdecomp:start func_L39_005606F0 */
#include "vu0.h"
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern f32 weapon_pickup_radius_us;
__asm__(".extern D_L39_0024B51C, 4");
extern void func_00388830(void *, void *, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 func_00389380(f32, f32);
extern void func_003BF2F8(f32 *q, void *axis, f32 angle);
extern void func_00389118(void *out, void *a, void *b);
extern void func_003BF360(void *, void *);
extern void pickup_glow_draw(u8 *);
extern u8 *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 weapon_pickup_player_can_collect(u8 *, u8 *, s32);
extern s32 pickup_offers_new_weapon(u8 *, u8 *);

/* Updates a rotating, moving moby through states 0-3: nudges its position, turns it toward its
 * target direction by 0.0785 rad per frame, and tests nearby mobies, entering state 2 when
 * `weapon_pickup_player_can_collect` or `pickup_offers_new_weapon` reports a hit. */
void weapon_pickup_respawner_update_us(u8 *m) {
    vu0_v4 t;
    s32 i;
    u8 *o;

    switch (m[0x20]) {
    case 0:
        func_00388830(&t, m + 0xE0, 0.75f);
        vec_add_ab(m + 0x10, m + 0x10, &t);
        moby_make_guber(m, -1, 1);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            *(u16 *)(m + 0x34) &= ~0x41;
        }
        if (*(f32 *)(m + 0xF0) == 0.0f && *(f32 *)(m + 0xF4) == 0.0f) {
            *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 0.0785398185f);
        } else {
            func_003BF2F8((f32 *)&t, m + 0xE0, 0.0785398185f);
            func_00389118(m + 0xC0, m + 0xC0, &t);
            func_00389118(m + 0xD0, m + 0xD0, &t);
            func_003BF360(m + 0xC0, m + 0xF0);
        }
        if (m[0x31] != 0) {
            pickup_glow_draw(m);
        }
        for (i = 0; i < *mp_local_player_count_us; i++) {
            o = hero_local_get(i);
            if (o == 0) continue;
            if (vec_distance_squared(o + 0xA0, m + 0x10) < weapon_pickup_radius_us) {
                if (weapon_pickup_player_can_collect(o, m, 1) != 0) {
                    *(u16 *)(m + 0x34) |= 0x41;
                    moby_set_state(m, 2, -1);
                    break;
                }
                if (pickup_offers_new_weapon(o, m) != 0) {
                    moby_set_state(m, 2, -1);
                    break;
                }
            }
        }
        break;
    case 2:
        *(u16 *)(m + 0x96) += 1;
        if (m[0x31] != 0) {
            pickup_glow_draw(m);
            if (*(f32 *)(m + 0xF0) == 0.0f && *(f32 *)(m + 0xF4) == 0.0f) {
                *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 0.0785398185f);
            } else {
                func_003BF2F8((f32 *)&t, m + 0xE0, 0.0785398185f);
                func_00389118(m + 0xC0, m + 0xC0, &t);
                func_00389118(m + 0xD0, m + 0xD0, &t);
                func_003BF360(m + 0xC0, m + 0xF0);
            }
        }
        if (*(u16 *)(m + 0x96) >= 0x5B) {
            *(u16 *)(m + 0x34) &= ~0x41;
            moby_set_state(m, 1, -1);
        }
        break;
    case 3:
        if (m[0x31] != 0) {
            pickup_glow_draw(m);
        }
        break;
    }
}
/* localdecomp:end func_L39_005606F0 */
