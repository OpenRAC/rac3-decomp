#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_00323C48 (src/levels/shared/L03_00323C48.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L03_00323750 */
typedef struct {
    u8 pad0[0x35C];
    u8 *p35C;
    u8 pad360[0xE];
    s16 h36E;
} TeleporterHeroView;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 pad30[4];
    f32 f34;
    s32 w38;
    s32 w3C;
    s32 w40;
    s32 w44;
    s32 w48;
} TeleporterPvars;

extern TeleporterHeroView hero_us;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 *hero_pad_us;
extern s32 message_slot0_owner_us __attribute__((section(".data")));
extern u8 *moby_array_us;
extern u8 look_ready_us __attribute__((section(".data")));
extern u8 code_entry_accepted_us __attribute__((section(".data")));
extern f32 teleporter_ease_accel_us;
__asm__(".extern D_L03_001DCAA8, 4");
extern f32 teleporter_ease_decel_us;
__asm__(".extern D_L03_001DCAAC, 4");
extern f32 D_L03_001DCAB0_00323750;
__asm__(".extern D_L03_001DCAB0_00323750, 4");
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void teleporter_l03_show_prompt(u8 *);
extern s32 func_0039FE80(s32, s32, void *);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 hero_move_to_status(void);
extern s32 func_00388398(void *);
extern void hero_state_stop_or_run_us(void);
extern void func_0038E5B8(s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern void func_L03_00323C98();

void teleporter_update(u8 *o) {
    TeleporterPvars *st = *(TeleporterPvars **)(o + 0x68);
    u8 *t;
    u8 *q;
    vu0_v4 v;
    s32 r;

    if (st->w38 == 0) {
        if (hero_us.p35C != o) {
            return;
        }
        if (hero_us.h36E != 0) {
            return;
        }
        message_slot_show(0, 0xC, 0x14D6, 1, 0, 0, 0);
        return;
    }
    switch (o[0x20]) {
    case 0:
        o[0x20] = 1;
        break;
    case 1:
        if (st->w8 < 0 || (progress_flags_us[st->w8 + (level_current_us << 4)] & 0x80)) {
            if (st->w0 == -1 && st->w40 == 0 && st->w3C == 0 && st->w44 == 0) {
                return;
            }
            if (hero_us.p35C != o) {
                return;
            }
            if (hero_us.h36E != 0) {
                return;
            }
            teleporter_l03_show_prompt(o);
            if ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) == 0) {
                return;
            }
            if (message_slot0_owner_us != 0xC) {
                return;
            }
            func_0039FE80(0, 0, o);
            o[0x20] = 2;
            st->f28 = 0.0f;
            st->f2C = 0.0f;
            hero_move_to(o + 0x10, 0, *(f32 *)(o + 0xF8));
            st->w48 = 180;
            ball_damage_pushed((s32)o, 1.5f, (s32)(o + 0x10), 0x10000, 20.0f, 1.0f, 0, 1, 0);
        }
        break;
    case 2:
        r = hero_move_to_status();
        if (r == 2) {
            st->f34 = 1.95f;
            o[0x20] = 3;
        } else if (r == 0) {
            o[0x20] = 4;
        } else if (func_00388398(&st->w48) != 0) {
            hero_state_stop_or_run_us();
            o[0x20] = 1;
        }
        break;
    case 3:
        if (st->f34 == 0.0f) {
            if (st->w3C == 0 && st->w40 == 0) {
                s32 idx = st->w0;
                t = moby_array_us + (idx << 8);
                if (st->w4 != -1 && (progress_flags_us[st->wC + (level_current_us << 4)] & 0x80)) {
                    t = moby_array_us + (st->w4 << 8);
                }
                q = *(u8 **)(t + 0x68);
                v = *(vu0_v4 *)(t + 0x10);
                v.z = v.z + 0.2f;
                hero_teleport(&v, t + 0xF0, 0, 1);
                look_ready_us = 1;
                t[0x20] = 4;
                *(s32 *)(q + 0x34) = 0;
                *(s32 *)(q + 0x28) = 0;
                *(s32 *)(q + 0x2C) = 0;
                *(f32 *)(q + 0x20) = 1.0f;
                *(f32 *)(q + 0x24) = 1.0f;
                func_0039FE80(1, 0, t);
                o[0x20] = 1;
                st->f20 = 0.0f;
                st->f24 = 0.0f;
                st->f28 = 0.0f;
                st->f2C = 0.0f;
                st->f34 = 1.95f;
            } else {
                if (st->w40 != 0) {
                    code_entry_accepted_us = 0;
                    func_0038E5B8(0x10, 1);
                } else {
                    code_entry_accepted_us = 0;
                    func_0038E5B8(0x18, 1);
                }
            }
        } else {
            draw_callback2_add(func_L03_00323C98, o);
            func_003BEBF8(&st->f34, 0.0f, 0.0666666701f);
        }
        break;
    case 4:
        if (st->f34 < 1.95f) {
            draw_callback2_add(func_L03_00323C98, o);
            func_003BEBF8(&st->f34, 1.95f, 0.0666666701f);
        } else if (st->f24 > 0.0f) {
            func_003BEC60(&st->f24, &st->f28, 0.0f, teleporter_ease_accel_us * 0.000277777785f, teleporter_ease_decel_us * 0.000277777785f, D_L03_001DCAB0_00323750 * 0.0166666675f);
        } else if (st->f20 > 0.0f) {
            func_003BEC60(&st->f20, &st->f2C, 0.0f, teleporter_ease_accel_us * 0.000277777785f, teleporter_ease_decel_us * 0.000277777785f, D_L03_001DCAB0_00323750 * 0.0166666675f);
        } else {
            o[0x20] = 1;
        }
        break;
    }
}
/* localdecomp:end func_L03_00323750 */
