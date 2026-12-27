#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"

/*
 * NTSC-U version of `vehicle_l24_damage_update` in
 * src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10.
 */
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
void vehicle_l24_damage_update_us(struct Moby *obj) {
    struct VehicleL24Vars *s = obj->pvar;
    struct VehicleL24DamageHit *r;
    struct Moby *t;
    s32 h;

    if (obj->in_view != 0) {
        if (vec_distance_squared(D_L24_001E2200_0034F4D0, &obj->position) < 1024.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x1E;
        }
    }
    if (obj->behavior != 0) {
        obj->position.z = s->last_z;
        r = damage_queue_get(obj, 1, 0);
        if (r != 0 && r->attacker != 0) {
            t = r->attacker;
            h = t->oclass;
            if (h != 0x15D4 && h != 0) {
                if (t != s->damage.attacker || s->damage.hit_delay == 0) {
                    s->pulse.to[0] = 0xD2;
                    s->pulse.to[1] = 0xD2;
                    s->pulse.to[2] = 0xD2;
                    func_003C4A40(obj, &s->pulse);
                    s->damage.health = s->damage.health - r->unk_2C;
                    vehicle_health_shown_us[0] = s->damage.health;
                    if (s->damage.health <= 0.0f) {
                        obj->behavior = 6;
                    }
                    s->damage.attacker = r->attacker;
                    s->damage.hit_delay = 10;
                }
            }
        }
        obj->hit = 0xFF;
    } else {
        s->last_z = obj->position.z;
    }
    moby_colour_pulse_update_us(obj, &s->pulse);
}
/* localdecomp:end func_L24_0034F4D0 */
