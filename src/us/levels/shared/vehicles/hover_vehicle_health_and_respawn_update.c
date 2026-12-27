#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L09_003C5F38 */
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 D_001DE8D0_sda[8];
__asm__(".extern D_001DE8D0_sda, 8");
extern struct Hero hero_us;
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void hud_health_show_us(s32);
extern void timer_tick_short_us(void *);
extern void hover_vehicle_hit_shake_us(void *);
extern void hover_vehicle_hand_over(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void hover_vehicle_wreck_effects(void *, s32, void *);
extern void hover_vehicle_dismount_hero_us(void *);
extern void rumble_start_id(s32, s32);
extern void hover_vehicle_explode(void *);


/* Updates a damageable moby: shows the health HUD, applies a hit's damage to its health with a
 * 60-frame cooldown, sets the death state when health hits 0, and respawns it after a delay in
 * state 10. */
void hover_vehicle_damage_update_us(struct Moby *obj) {
    struct HoverVehicleVars *vars = obj->pvar;
    struct MobyHit *hit = damage_queue_get(obj, 1, 0);
    vu0_q v;
    hud_health_show_us(30);
    timer_tick_short_us(&vars->damage.hit_delay);
    if (hit != 0) {
        if (vars->damage.hit_delay <= 0) {
            if (obj->class_byte != 9 && obj->class_byte != 11 && obj->class_byte != 10) {
                vars->damage.health -= hit->damage;
                hover_vehicle_hit_shake_us(obj);
                vars->damage.hit_delay = 60;
                if (vars->damage.health < 0.0f) vars->damage.health = 0.0f;
                if (vars->damage.health <= 0.0f) {
                    obj->class_byte = 9;
                    obj->state_time = 0;
                }
            }
        }
        obj->hit = 255;
    }
    if (obj->class_byte == 10) {
        if (obj->state_time >= 201) {
            s32 idx;
            struct Moby *q;
            if (vars->unk_7D4) hover_vehicle_hand_over(obj, 1);
            obj->collision = obj->pclass->collision;
            obj->mode_flags &= 0xFFBE;
            obj->class_byte = 0;
            moby_set_state(obj, 1, -1);
            *(vu0_q *)&obj->position = ((HoverVehicleVarsMotion *)vars->motion)->unk_E0;
            *(vu0_q *)&obj->rotation = ((HoverVehicleVarsMotion *)vars->motion)->unk_F0;
            vars->damage.health = (f32)vars->damage.max_health;
            idx = vars->gunner_index;
            if (idx != -1) {
                q = moby_array_base_tyhrranosis_us + (idx << 8);
                q->mode_flags &= 0xFFBE;
                q->mode_flags |= q->pclass->mode_flags & 0x1000;
                q->collision = q->pclass->collision;
            }
        }
    } else if (obj->class_byte == 9) {
        hover_vehicle_wreck_effects(obj, 6, D_001DE8D0_sda);
        if (obj->state_time >= 91) {
            struct Hero *hero;
            obj->class_byte = 10;
            moby_set_state(obj, 4, -1);
            obj->collision = 0;
            obj->mode_flags |= 0x41;
            hero = &hero_us;
            if (hero->vehicle_moby == obj) {
                qzero(&v);
                hover_vehicle_dismount_hero_us(obj);
                hero->health = 0;
                vars->unk_7D4 = 1;
                rumble_start_id(0x1C, 0);
            } else {
                vars->unk_7D4 = 0;
            }
            hover_vehicle_explode(obj);
        }
    }
}
/* localdecomp:end func_L09_003C5F38 */
