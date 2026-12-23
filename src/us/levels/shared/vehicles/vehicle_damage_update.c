#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_003543C8 (src/levels/shared/L18_00350FB0.c) */
extern s32 level_current_us;

/* localdecomp:start func_L18_003537C0 */
typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_001DD400_sda;
__asm__(".extern D_001DD400_sda, 4");
extern u8 D_001DD348_sda[8];
__asm__(".extern D_001DD348_sda, 8");
extern u8 *damage_queue_get(void *, s32, s32);
extern void func_003DF7C0(s32);
extern s32 func_003883C8(void *);
extern void vehicle_hit_feedback(void *);
extern void vehicle_hero_dismount_us(void *);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_dying_effects(void *, s32, void *);
extern void vehicle_explode_us(void *);
extern void hero_change_state_us(s32, s32);

/* Handles a moby's damage: on a hit it subtracts the hit's damage from its hp (with a 60-frame hurt
 * cooldown) and flashes it, enters state 9 at zero hp, and finishes its death in state 10 using
 * hero_death_done. */
void vehicle_damage_update(VehicleMoby *obj) {
    VehiclePvars *vars = (VehiclePvars *)obj->vars;
    u8 *hit = damage_queue_get(obj, 1, 0);
    func_003DF7C0(0x1E);
    func_003883C8(&vars->hurt);
    if (hit != 0) {
        if (vars->hurt <= 0) {
            if (obj->state != 9) {
                if (obj->state != 10) {
                    f32 dmg = *(f32 *)(hit + 0x2C);
                    vars->hurt = 60;
                    vars->hp = vars->hp - dmg;
                    vehicle_hit_feedback(obj);
                    if (vars->hp < 0.0f) vars->hp = 0.0f;
                    if (vars->hp <= 0.0f) {
                        obj->state = 9;
                        obj->timer = 0;
                    }
                }
            }
        }
        obj->alpha = 0xFF;
    }
    if (obj->state == 10) {
        if (obj->timer >= 0x79) {
            obj->w98 = *(s32 *)(obj->def + 0x10);
            obj->flags = obj->flags & 0xFFBE;
            if (vars->w80 == 0) {
                obj->state = 0;
            } else {
                vehicle_hero_dismount_us(obj);
                hero_death_done_us();
                vars->b382 = 1;
                obj->state = 0;
            }
            moby_set_state(obj, 0, 3);
            obj->pos = vars->q400;
            obj->pos2 = vars->q410;
            vars->hp = (f32)vars->maxhp;
        }
    } else if (obj->state == 9) {
        vehicle_dying_effects(obj, 6, D_001DD348_sda);
        if (obj->timer > D_001DD400_sda) {
            obj->state = 10;
            moby_set_state(obj, 0, 8);
            obj->w98 = 0;
            obj->flags = obj->flags | 0x41;
            vehicle_explode_us(obj);
            if (level_current_us == 0x14) {
                hero_change_state_us(0x86, 1);
            }
        }
    }
}
/* localdecomp:end func_L18_003537C0 */
