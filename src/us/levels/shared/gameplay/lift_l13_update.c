#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003B2D80 (src/levels/shared/L13_003B2D80.c) */
/* localdecomp:start func_L13_003B0F10 */
#include "vu0.h"

typedef int u128_003B2D80 __attribute__((mode(TI)));
typedef union { f32 f[0xA80]; u8 b[0x2A00]; } LiftHeroView;
extern LiftHeroView hero_us;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern f32 lift_l13_hero_check_radius_us;
__asm__(".extern D_L13_001DE890, 4");
extern f32 lift_l13_hero_stop_offset_us;
__asm__(".extern D_L13_001DE88C, 4");
extern f32 lift_l13_acceleration_us;
__asm__(".extern D_L13_001DE894, 4");
extern f32 lift_l13_max_speed_us;
__asm__(".extern D_L13_001DE898, 4");
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern f32 func_003BE7F0(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 dist2_xy(void *, void *);
extern s32 func_00388398(void *);
extern f32 func_003BEC60(f32 *, f32, void *, f32, f32, f32);
extern void func_003BF838(void *, void *, void *, void *);

void lift_l13_update(u8 *o) {
    u8 *s;
    vu0_v4 pos0;
    vu0_v4 delta;
    s32 idx;
    s32 idy;
    u8 *e;
    f32 d;
    f32 t;
    f32 lim;
    f32 zt;
    f32 f20;
    f32 ma;
    f32 mb;
    u8 *hp;

    s = *(u8 **)(o + 0x68);
    if (level_chunk_is_current_at(o + 0x10) == 0) {
        return;
    }
    if (o[0x20] != 0 && *(s32 *)(s + 0xA0) != 0) {
        if (moby_is_triggered(o) == 0) {
            return;
        }
    }
    *(u128_003B2D80 *)&pos0 = *(u128_003B2D80 *)(o + 0x10);
    switch (o[0x20]) {
    case 0:
        *(s32 *)(s + 0x7C) = -1;
        *(s32 *)(s + 0x70) = 1;
        *(s32 *)(s + 0x78) = 0;
        *(f32 *)(s + 0x74) = *(f32 *)(s + 0x74) * *(f32 *)(s + 0x74);
        *(u128_003B2D80 *)(s + 0x80) = *(u128_003B2D80 *)(o + 0x10);
        *(u128_003B2D80 *)(s + 0x90) = *(u128_003B2D80 *)(o + 0x10);
        *(f32 *)(s + 0x98) = func_003BE7F0(s + 0x90, 2, o, -0.5f);
        moby_set_state(o, 2, -1);
        break;
    case 2:
        if (moby_state_entered(o)) {
            *(u128_003B2D80 *)(o + 0x10) = *(u128_003B2D80 *)(s + 0x80);
            idx = *(s32 *)(s + 0x7C);
            if (idx != -1) {
                e = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(e + 0xDC) == o && e[0xD0] != 0) {
                    func_0039FB08(idx);
                }
            }
            *(s32 *)(s + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(s + 0x98) - hero_us.f[0x88 / 4]) < fabs_asm(*(f32 *)(s + 0x88) - hero_us.f[0x88 / 4])) {
            moby_set_state(o, 3, -1);
        } else {
            d = dist2_xy(o + 0x10, (u8 *)&hero_us + 0x80);
            if (d < *(f32 *)(s + 0x74)) {
                func_00388398(s + 0xA8);
                if (*(s32 *)(s + 0x70) != 0 && *(s32 *)(s + 0xA8) == 0) {
                    moby_set_state(o, 3, -1);
                }
            } else {
                *(s32 *)(s + 0x70) = 1;
                *(s32 *)(s + 0xA8) = *(s32 *)(s + 0xA4);
            }
        }
        break;
    case 4:
        if (moby_state_entered(o)) {
            *(u128_003B2D80 *)(o + 0x10) = *(u128_003B2D80 *)(s + 0x90);
            idx = *(s32 *)(s + 0x7C);
            if (idx != -1) {
                e = sound_slots_base_us + (idx << 7);
                if (*(u8 **)(e + 0xDC) == o && e[0xD0] != 0) {
                    func_0039FB08(idx);
                }
            }
            *(s32 *)(s + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(s + 0x88) - hero_us.f[0x88 / 4]) < fabs_asm(*(f32 *)(s + 0x98) - hero_us.f[0x88 / 4])) {
            moby_set_state(o, 1, -1);
        } else {
            d = dist2_xy(o + 0x10, (u8 *)&hero_us + 0x80);
            if (d < *(f32 *)(s + 0x74)) {
                func_00388398(s + 0xA8);
                if (*(s32 *)(s + 0x70) != 0 && *(s32 *)(s + 0xA8) == 0) {
                    moby_set_state(o, 1, -1);
                }
            } else {
                *(s32 *)(s + 0x70) = 1;
                *(s32 *)(s + 0xA8) = *(s32 *)(s + 0xA4);
            }
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            idy = *(s32 *)(s + 0x7C);
            if (idy == -1 || (e = sound_slots_base_us + (idy << 7), *(u8 **)(e + 0xDC) != o) || e[0xD0] == 0) {
                *(s32 *)(s + 0x7C) = func_0039FE80(0, 4, o);
            }
            *(s32 *)(s + 0x70) = 0;
        }
        f20 = *(f32 *)(s + 0x98);
        hp = hero_position_us;
        d = dist2_xy(hp, o + 0x10);
        mb = *(f32 *)(o + 0x2C);
        ma = lift_l13_hero_check_radius_us;
        lim = ma * mb / *(f32 *)(*(u8 **)(o + 0x24) + 0x24) + 1.0f;
        if (d < lim * lim) {
            if (*(f32 *)(hp + 8) < *(f32 *)(o + 0x18) - 0.1f) {
                zt = *(f32 *)(hp + 8) + lift_l13_hero_stop_offset_us;
                if (*(f32 *)(s + 0x88) < zt) {
                    f20 = *(f32 *)(s + 0x88);
                } else {
                    f20 = zt;
                }
            }
        }
        func_003BEC60((f32 *)(o + 0x18), f20, s + 0x78, lift_l13_acceleration_us, lift_l13_acceleration_us, lift_l13_max_speed_us);
        if (fabs_asm(*(f32 *)(o + 0x18) - *(f32 *)(s + 0x98)) < 0.001f) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 1:
        if (moby_state_entered(o)) {
            idy = *(s32 *)(s + 0x7C);
            if (idy == -1 || (e = sound_slots_base_us + (idy << 7), *(u8 **)(e + 0xDC) != o) || e[0xD0] == 0) {
                *(s32 *)(s + 0x7C) = func_0039FE80(0, 4, o);
            }
            *(s32 *)(s + 0x70) = 0;
        }
        func_003BEC60((f32 *)(o + 0x18), *(f32 *)(s + 0x88), s + 0x78, lift_l13_acceleration_us, lift_l13_acceleration_us, lift_l13_max_speed_us);
        if (fabs_asm(*(f32 *)(o + 0x18) - *(f32 *)(s + 0x88)) < 0.001f) {
            moby_set_state(o, 2, -1);
        }
        break;
    }
    if (*(u16 *)(o + 0x96) < 0xFFFF) {
        *(u16 *)(o + 0x96) = *(u16 *)(o + 0x96) + 1;
    }
    vec_sub_ba(&delta, o + 0x10, &pos0);
    func_003BF838(s + 0x30, &delta, o + 0xF0, o + 0xF0);
}
/* localdecomp:end func_L13_003B0F10 */
