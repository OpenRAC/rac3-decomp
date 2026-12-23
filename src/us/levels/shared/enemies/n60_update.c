#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003A70A8 (src/levels/shared/L01_003A4970.c). */
#include "common.h"

/* localdecomp:start func_L01_003A5928 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
#include "vu0.h"
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
typedef struct { u8 x0; u8 x1; u8 pad2[0x6A]; f32 f6C; u8 pad70[0x80]; } N60WeaponRow;
extern N60WeaponRow weapon_table_l01_us[];
extern u8 n60_fire_rumble_us[];
extern u8 *hero_pad_us;
extern s32 game_mode_current_us;
extern s32 n60_fire_timer_us;
extern s32 n60_fire_count_us;
extern s32 n60_fire_sound_pending_us;
extern u8 D_L01_001DB030;
extern u8 D_L01_001E2A40_003A5928[];
extern u8 camera_forward_us[];
extern s32 D_L01_001DE3A0_003A5928;
__asm__(".extern D_L01_001DE3A0_003A5928, 4");
extern s32 n60_bullet_life_us;
__asm__(".extern D_L01_001DE380, 4");
extern u8 n60_muzzle_offset_first_us[8];
__asm__(".extern D_L01_001DE340, 8");
extern u8 n60_muzzle_offset_second_us[8];
__asm__(".extern D_L01_001DE350, 8");

extern void func_00388830(u8 *, Vec4 *, f32);
extern s32 func_00388398(s32 *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);

static __inline__ u8 *hero_003A70A8(void) {
    return hero_us;
}

void n60_update_us(u8 *obj) {
    extern void func_L01_004FC518_003A5928(s32, s32);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern void func_003888C8(void *, void *, void *);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour_us(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern void n60_bullet_spawn(u8 *, void *, void *, s32, s32, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void func_L01_003A6168(u8 *);
    extern void n60_muzzle_draw(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    u128_t a, b, c;
    u8 *v = *(u8 **)(obj + 0x68);
    u8 *target;
    u8 *p10;
    s32 t;
    f32 d;
    f32 ang;
    f32 w;
    f32 f13;

    if (obj[0x20] == 0) {
        obj[0x30] = 0xFF;
        n60_fire_count_us = 0;
        *(s32 *)(v + 0x58) = -1;
        obj[0x20] = 1;
    }
    if (weapon_table_l01_us[item_weapon_rows_us[0x2F]].x1 >= 2) item_flags_us[0x2F] |= 0x20;
    if (weapon_table_l01_us[item_weapon_rows_us[0x2F]].x1 >= 3) item_flags_us[0x2F] |= 2;
    t = weapon_table_l01_us[item_weapon_rows_us[0x2F]].x1;
    if (t == 2) {
        *(s16 *)(obj + 0x7C) = 3;
    } else if (t == 1) {
        *(s16 *)(obj + 0x7C) = 1;
    }
    if (*(s32 *)(hero_003A70A8() + 0x25C4) == 1) func_L01_004FC518_003A5928(0x1D, 1);
    if (obj[0x42] == obj[0x43] && (obj[0x60] & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    func_003888C8(&a, n60_muzzle_offset_first_us, obj + 0xC0);
    vec_add_ab(&a, &a, obj + 0x10);
    *(u128_t *)(v + 0x10) = a;
    func_003888C8(&b, n60_muzzle_offset_second_us, obj + 0xC0);
    vec_add_ab(&b, &b, obj + 0x10);
    *(u128_t *)(v + 0x20) = b;
    p10 = v + 0x10;
    func_00388830(v + 0x40, (Vec4 *)(obj + 0xD0), -20.0f);
    func_00388830(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 1.0f);
    if (D_L01_001DB030 != 0) {
        target = gun_target(p10, v + 0x30, 0.34906584f, 0.17453292f, 50.0f, 0.78539819f, 0.78539819f, 0);
    } else {
        target = gun_target(p10, v + 0x30, 0.052359879f, 0.10471976f, 35.0f, 0.78539819f, 0.78539819f, 0);
    }
    if (*(u8 **)(hero_003A70A8() + 0x1430) != 0) {
        *(u8 **)(hero_003A70A8() + 0xBD8) = *(u8 **)(hero_003A70A8() + 0x1430);
        target = *(u8 **)(hero_003A70A8() + 0x1430);
    }
    if (target != 0) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_00388830(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        if (*(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D && *(s32 *)(hero_003A70A8() + 0x16B0) == 0) {
            d = func_003887C8(D_L01_001E2A40_003A5928, &c) / 150.0f;
            ang = func_00389380(*(f32 *)(v + 0x5C), 0.034906585f);
            *(f32 *)(v + 0x5C) = ang;
            w = fabs_asm(0.9f - d * 0.65f);
            reticle_marker_add(0, obj, 0xFF0FFF0F, &c, 0x26, -1, 4, w, -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            *(u8 **)(hero_003A70A8() + 0xBD8) = target;
        }
    }
    if (*(s16 *)(hero_003A70A8() + 0x2874) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D &&
        (*(s32 *)(hero_003A70A8() + 0x16B0) == 0 || *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        func_00388830(v + 0x30, (Vec4 *)(obj + 0xD0), -20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) == 0)) {
        func_00388830(v + 0x30, (Vec4 *)camera_forward_us, 20.0f);
        vec_add_ba(v, v + 0x30, &a);
        reticle_marker_add(0, obj, crosshair_colour_us(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        *(u8 **)(hero_003A70A8() + 0xBD8) = target;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_00388830(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (target == 0) {
        func_00388830(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && game_mode_current_us == 0 && *(s32 *)(hero_003A70A8() + 0x1220) >= 23 &&
         (*(s32 *)(hero_pad_us + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0) ||
        ((*(s32 *)(hero_pad_us + 0x1A0) & 8) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           func_L01_00322F80 (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            n60_fire_count_us = n60_fire_count_us + 1;
            *(s32 *)(v + 0x54) = 20;
        } while (0);
        if (func_00388398(&n60_fire_timer_us) != 0) {
            if (ammo_use(-1, 1) != 0) {
                hero_fire_anim_us(-1);
                n60_fire_sound_pending_us = 1;
                *(s32 *)(v + 0x58) = rumble_start(n60_fire_rumble_us, 0);
                func_00388830((u8 *)&c, (Vec4 *)(v + 0x30), func_0037E250(60.0f, 80.0f) * 0.016666668f);
                func_0039FE80(3, 0, obj);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (D_L01_001DE3A0_003A5928 != 0) {
                    n60_bullet_spawn(obj, v + 0x20, &c, 0x10000, n60_bullet_life_us, (weapon_table_l01_us + item_weapon_rows_us[0x2F])->f6C, f13);
                    D_L01_001DE3A0_003A5928 = 0;
                } else {
                    n60_bullet_spawn(obj, v + 0x10, &c, 0x10000, n60_bullet_life_us, (weapon_table_l01_us + item_weapon_rows_us[0x2F])->f6C, f13);
                    D_L01_001DE3A0_003A5928 = 1;
                }
                n60_fire_timer_us = 14;
                draw_callback_add(n60_muzzle_draw, obj);
                func_L01_003A6168(obj);
            } else if ((*(s32 *)(hero_pad_us + 0x1A4) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 || n60_fire_sound_pending_us == 1) {
                func_0039FE80(4, 0, obj);
                n60_fire_sound_pending_us = 0;
            }
        }
    } else {
        s32 n;
        hero_fire_stop();
        n = *(s32 *)(v + 0x54);
        n60_fire_timer_us = 0;
        if (n <= 0) n60_fire_count_us = 0;
    }
    if (!((*(s32 *)(hero_pad_us + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 && ammo_get(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (*(s32 *)(v + 0x58) < 0) return;
        rumble_stop(*(s32 *)(v + 0x58), 0);
        *(s32 *)(v + 0x58) = -1;
    }
    if (*(s32 *)(v + 0x58) > 0) {
        if (rumble_step_active(*(s32 *)(v + 0x58) - 1, 0) == 0) {
            *(s32 *)(v + 0x58) = -1;
        }
    }
}
/* localdecomp:end func_L01_003A5928 */
