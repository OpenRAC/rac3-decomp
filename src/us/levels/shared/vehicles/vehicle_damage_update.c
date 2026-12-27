#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

extern s32 level_current_us;

/* localdecomp:start func_L18_003537C0 */
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 maxhp2;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 unk_80;
    u8 pad84[0x2FE];
    u8 unk_382;
    u8 pad383[0x7D];
    vu0_q spawn_pos;
    vu0_q spawn_rot;
} VehiclePvars;
__asm__(".extern D_001D545C, 16");
extern s32 D_001DD400_sda;
__asm__(".extern D_001DD400_sda, 4");
extern u8 D_001DD348_sda[8];
__asm__(".extern D_001DD348_sda, 8");
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void hud_health_show_us(s32);
extern s32 timer_tick_short_us(void *);
extern void vehicle_hit_feedback_us(void *);
extern void vehicle_hero_dismount_us(void *);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_dying_effects_us(void *, s32, void *);
extern void vehicle_explode_us(void *);
extern void hero_change_state_us(s32, s32);


/* Handles a moby's damage: on a hit it subtracts the hit's damage from its hp (with a 60-frame hurt
 * cooldown) and flashes it, enters state 9 at zero hp, and finishes its death in state 10 using
 * hero_death_done. */
void vehicle_damage_update_us(struct Moby *obj) {
    VehiclePvars *vars = (VehiclePvars *)*(u8 **)&obj->pvar;
    struct MobyHit *hit = damage_queue_get(obj, 1, 0);
    hud_health_show_us(0x1E);
    timer_tick_short_us(&vars->hurt);
    if (hit != 0) {
        if (vars->hurt <= 0) {
            if (obj->class_byte != 9) {
                if (obj->class_byte != 10) {
                    f32 dmg = hit->damage;
                    vars->hurt = 60;
                    vars->maxhp2 = vars->maxhp2 - dmg;
                    vehicle_hit_feedback_us(obj);
                    if (vars->maxhp2 < 0.0f) vars->maxhp2 = 0.0f;
                    if (vars->maxhp2 <= 0.0f) {
                        obj->class_byte = 9;
                        obj->state_time = 0;
                    }
                }
            }
        }
        obj->hit = 0xFF;
    }
    if (obj->class_byte == 10) {
        if (obj->state_time >= 0x79) {
            obj->collision = ((VehicleMobyDef *)*(u8 **)&obj->pclass)->collision;
            obj->mode_flags = obj->mode_flags & 0xFFBE;
            if (vars->unk_80 == 0) {
                obj->class_byte = 0;
            } else {
                vehicle_hero_dismount_us(obj);
                hero_death_done_us();
                vars->unk_382 = 1;
                obj->class_byte = 0;
            }
            moby_set_state(obj, 0, 3);
            *(vu0_q *)&obj->position = vars->spawn_pos;
            *(vu0_q *)&obj->rotation = vars->spawn_rot;
            vars->maxhp2 = (f32)vars->maxhp;
        }
    } else if (obj->class_byte == 9) {
        vehicle_dying_effects_us(obj, 6, D_001DD348_sda);
        if (obj->state_time > D_001DD400_sda) {
            obj->class_byte = 10;
            moby_set_state(obj, 0, 8);
            obj->collision = 0;
            obj->mode_flags = obj->mode_flags | 0x41;
            vehicle_explode_us(obj);
            if (level_current_us == 0x14) {
                hero_change_state_us(0x86, 1);
            }
        }
    }
}
/* localdecomp:end func_L18_003537C0 */
