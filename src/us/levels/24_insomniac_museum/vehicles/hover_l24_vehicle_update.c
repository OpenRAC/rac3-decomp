#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 hero_change_state_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 timer_tick_short_us(void *);
extern struct Pad *hero_pad_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L24_0034F640 */
__asm__(".extern D_L24_001DD410, 4");
__asm__(".extern D_L24_001DD4C8, 4");
__asm__(".extern D_L24_001DD428, 4");
__asm__(".extern D_L24_001DD42C, 4");
extern f32 museum_hover_scale_us;
extern f32 museum_hover_engine_power_step_us;
extern f32 museum_hover_board_distance_us;
extern s32 vehicle_camera_volume_tilt;
extern void vehicle_l24_damage_update_us(struct Moby *);
extern void vehicle_init(void *);
extern s32 annihilator_v5_update(void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void vehicle_seat_hero(struct Moby *);
extern s32 vehicle_health_bar_draw(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_camera_update_us(void *, s32);
extern void vehicle_drive_us(void *);
extern void vehicle_weapons_update(struct Moby *);
extern void vehicle_camera_end(void *);
extern void vehicle_unseat_hero_us(struct Moby *);
extern void vehicle_bob_us(struct Moby *);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/*
 * Steps a moby's state machine (on its byte): grows or shrinks a blend value in its data, grabs
 * the hero when close and the button is pressed, and in state 6 spawns blast pieces and removes
 * itself.
 */
void hover_l24_vehicle_update_us(struct Moby *obj) {
    struct VehicleL24Vars *s;
    struct Hero *b;
    struct Moby *t;
    s32 r;
    s32 ok;
    f32 k;

    s = obj->pvar;
    vehicle_l24_damage_update_us(obj);
    switch (obj->behavior) {
    case 0:
        vehicle_init(obj);
        break;
    case 1:
        r = annihilator_v5_update(obj);
        k = museum_hover_scale_us;
        obj->scale += (obj->pclass->scale * k - obj->scale) * 0.05f;
        if (obj->pclass->scale * k * 0.98f < obj->scale && r != 0) {
            obj->scale = obj->pclass->scale * k;
            moby_set_state(obj, 0, 2);
        }
        break;
    case 2:
        s->unk_154 -= museum_hover_engine_power_step_us;
        if (s->unk_154 < 0.0f) {
            s->unk_154 = 0.0f;
        }
        annihilator_v5_update(obj);
        b = &hero_us;
        t = b->ground_moby;
        if (t != 0 && t->oclass == 0xF51) {
            break;
        }
        if (jet_distance(obj, b->body_moby) < museum_hover_board_distance_us && b->state != 0x31) {
            ok = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
            if ((hero_pad_us->pressed & 0x10) && ok) {
                hero_change_state_us(0x31, 0);
                hero_anim_set(vehicle_camera_volume_tilt, 0, 15.0f);
                vehicle_seat_hero(obj);
                b->vehicle_moby = obj;
                b->health2 = s->damage.health;
                b->max_health = s->damage.max_health;
                hud_draw_callback_set(0, vehicle_health_bar_draw, 1);
                b->body_moby->ray_coll = -1;
                moby_set_state(obj, 0, 3);
            }
        }
        break;
    case 3:
        s->unk_154 = museum_hover_engine_power_step_us;
        annihilator_v5_update(obj);
        vehicle_seat_hero(obj);
        vehicle_camera_update_us(obj, 1);
        moby_set_state(obj, 0, 4);
        break;
    case 4:
        s->unk_154 += museum_hover_engine_power_step_us;
        if (1.0f < s->unk_154) {
            s->unk_154 = 1.0f;
        }
        vehicle_drive_us(obj);
        vehicle_seat_hero(obj);
        if (hero_pad_us->pressed & 0x10) {
            moby_set_state(obj, 0, 5);
        } else {
            vehicle_weapons_update(obj);
        }
        break;
    case 5:
        s->unk_154 -= museum_hover_engine_power_step_us;
        if (s->unk_154 < 0.0f) {
            s->unk_154 = 0.0f;
        }
        vehicle_camera_end(obj);
        vehicle_unseat_hero_us(obj);
        annihilator_v5_update(obj);
        moby_set_state(obj, 0, 2);
        break;
    case 6:
        vehicle_camera_end(obj);
        blast_pieces_spawn_us(obj, &s->direction, 0, 2.0f, 4.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
        vehicle_unseat_hero_us(obj);
        annihilator_v5_update(obj);
        moby_remove_us(obj);
        return;
    }
    timer_tick_short_us(&s->timer_166);
    timer_tick_short_us(&s->timer_168);
    timer_tick_short_us(&s->timer_16A);
    vehicle_bob_us(obj);
}
/* localdecomp:end func_L24_0034F640 */
