#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_00350560 (src/levels/24_insomniac_museum/L24_0034F040.c) */
#include "vu0.h"
typedef struct {
    u8 p0[0x80];
    vu0_q x80;
    vu0_q x90;
    u8 pA0[0x30];
    vu0_q xD0;
    u8 pE0[0x108 - 0xE0];
    f32 x108;
    u8 p10C[0x19E0 - 0x10C];
    s32 x19E0;
    s16 x19E4;
    u8 p19E6[0x25C0 - 0x19E6];
    u8 *x25C0;
    u8 p25C4[0x25E5 - 0x25C4];
    u8 x25E5;
} VehicleRiderHero;
extern VehicleRiderHero hero_us;
#include "vu0.h"
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_003883C8(void *);
extern u8 *hero_pad_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *hero_pad_us;

/* localdecomp:start func_L24_0034F640 */
__asm__(".extern D_L24_001DD410, 4");
__asm__(".extern D_L24_001DD4C8, 4");
__asm__(".extern D_L24_001DD428, 4");
__asm__(".extern D_L24_001DD42C, 4");
extern f32 museum_hover_scale_us;
extern f32 museum_hover_engine_power_step_us;
extern f32 museum_hover_board_distance_us;
extern s32 vehicle_camera_volume_tilt;
extern void vehicle_l24_damage_update(u8 *);
extern void vehicle_init(void *);
extern s32 annihilator_v5_update(void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void vehicle_seat_hero(u8 *);
extern s32 vehicle_health_bar_draw(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_camera_update(void *, s32);
extern void vehicle_drive(void *);
extern void vehicle_weapons_update(u8 *);
extern void vehicle_camera_end(void *);
extern void vehicle_unseat_hero(u8 *);
extern void vehicle_bob(u8 *);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);

/* Steps a moby's state machine (on its byte at +0x95): grows or shrinks a blend value in its data,
 * grabs the hero when close and the button is pressed, and in state 6 spawns blast pieces and
 * removes itself. */
void hover_l24_vehicle_update(u8 *obj) {
    u8 *s;
    u8 *b;
    u8 *t;
    s32 r;
    s32 ok;
    f32 k;

    s = *(u8 **)(obj + 0x68);
    vehicle_l24_damage_update(obj);
    switch (obj[0x95]) {
    case 0:
        vehicle_init(obj);
        break;
    case 1:
        r = annihilator_v5_update(obj);
        k = museum_hover_scale_us;
        *(f32 *)(obj + 0x2C) += (*(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * k - *(f32 *)(obj + 0x2C)) * 0.05f;
        if (*(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * k * 0.98f < *(f32 *)(obj + 0x2C) && r != 0) {
            *(f32 *)(obj + 0x2C) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * k;
            moby_set_state(obj, 0, 2);
        }
        break;
    case 2:
        *(f32 *)(s + 0x154) -= museum_hover_engine_power_step_us;
        if (*(f32 *)(s + 0x154) < 0.0f) {
            *(f32 *)(s + 0x154) = 0.0f;
        }
        annihilator_v5_update(obj);
        b = (u8 *)&hero_us;
        t = *(u8 **)(b + 0x35C);
        if (t != 0 && *(s16 *)(t + 0xAA) == 0xF51) {
            break;
        }
        if (jet_distance(obj, *(u8 **)(b + 0x25C0)) < museum_hover_board_distance_us && *(s32 *)(b + 0x25C4) != 0x31) {
            ok = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
            if ((*(s32 *)(hero_pad_us + 0x1A4) & 0x10) && ok) {
                hero_change_state_us(0x31, 0);
                hero_anim_set(vehicle_camera_volume_tilt, 0, 15.0f);
                vehicle_seat_hero(obj);
                *(u8 **)(b + 0x19E0) = obj;
                *(f32 *)(b + 0x19EC) = *(f32 *)(s + 0x30);
                *(f32 *)(b + 0x19F0) = *(s16 *)(s + 0x34);
                hud_draw_callback_set(0, (s32)vehicle_health_bar_draw, 1);
                *(s32 *)(*(u8 **)(b + 0x25C0) + 0x9C) = -1;
                moby_set_state(obj, 0, 3);
            }
        }
        break;
    case 3:
        *(f32 *)(s + 0x154) = museum_hover_engine_power_step_us;
        annihilator_v5_update(obj);
        vehicle_seat_hero(obj);
        vehicle_camera_update(obj, 1);
        moby_set_state(obj, 0, 4);
        break;
    case 4:
        *(f32 *)(s + 0x154) += museum_hover_engine_power_step_us;
        if (1.0f < *(f32 *)(s + 0x154)) {
            *(f32 *)(s + 0x154) = 1.0f;
        }
        vehicle_drive(obj);
        vehicle_seat_hero(obj);
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
            moby_set_state(obj, 0, 5);
        } else {
            vehicle_weapons_update(obj);
        }
        break;
    case 5:
        *(f32 *)(s + 0x154) -= museum_hover_engine_power_step_us;
        if (*(f32 *)(s + 0x154) < 0.0f) {
            *(f32 *)(s + 0x154) = 0.0f;
        }
        vehicle_camera_end(obj);
        vehicle_unseat_hero(obj);
        annihilator_v5_update(obj);
        moby_set_state(obj, 0, 2);
        break;
    case 6:
        vehicle_camera_end(obj);
        blast_pieces_spawn_us(obj, s + 0x100, 0, 2.0f, 4.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
        vehicle_unseat_hero(obj);
        annihilator_v5_update(obj);
        func_003BD360(obj);
        return;
    }
    func_003883C8(s + 0x166);
    func_003883C8(s + 0x168);
    func_003883C8(s + 0x16A);
    vehicle_bob(obj);
}
/* localdecomp:end func_L24_0034F640 */
