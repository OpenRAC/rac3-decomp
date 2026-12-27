#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `machine_gun_enemy_pre_update` in
 * src/levels/shared/weapons/machine_gun_enemy_update.c; cf. `amoeboid_small_take_hit_us`.
 * `enemy_find_target` takes its floats at parameters 3, 4 and 13 (float-position sweep).
 */

/* localdecomp:start func_L05_003C3F88 */
extern Snd80 sound_slots_base_us[];
extern s32 level_current_us;

extern s32 machine_gun_enemy_init_us(void);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void machine_gun_enemy_die(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void machine_gun_enemy_alert_group(void *);
extern void moby_bangles_break_by_health_us(void *, void *, void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, f32);

/* Per-frame enemy update: re-acquires its sound slot, handles death, damage via probably
 * enemy_take_hit and a flinch timer, then registers with enemy_roster_add and sets its animation
 * with enemy_find_target; returns 1 when it dies. */
s32 machine_gun_enemy_pre_update_us(struct Moby *o) {
    struct MachineGunEnemyVars *t;
    s32 id;
    Snd80 *e;

    t = o->pvar;
    if (o->state == 0) {
        if (machine_gun_enemy_init_us() != 0) {
            return 1;
        }
    }
    id = t->sound_slot;
    if (id == -1 || (e = &sound_slots_base_us[id], *(u8 **)&e->b[0xDC] != o) || e->b[0xD0] == 0) {
        t->sound_slot = moby_play_sound_us(3, 4, o);
    }
    if (t->damage.life_state == 2) {
        machine_gun_enemy_die(o);
        return 1;
    }
    if (o->class_byte != 0) {
        o->class_byte = o->class_byte - 1;
    }
    if (o->state == 4 && level_current_us == 0xB) {
        if (enemy_take_hit_us(o, &t->reaction, 0, 0, 1) != 0) {
            if (o->class_byte == 0) {
                moby_play_sound_us(4, 0, o);
                o->class_byte = 0x1E;
            }
            t->unk_42A = 1;
            machine_gun_enemy_alert_group(o);
        }
    } else {
        if (enemy_take_hit_us(o, &t->reaction, 0, 0, 0) != 0) {
            if (o->class_byte == 0) {
                moby_play_sound_us(4, 0, o);
                o->class_byte = 0x1E;
            }
            t->unk_42A = 1;
            machine_gun_enemy_alert_group(o);
        }
    }
    moby_bangles_break_by_health_us(o, t->unk_240, &t->damage);
    enemy_infection_update_us(o, &t->damage, 0);
    if (t->damage.swallowed != 0) {
        machine_gun_enemy_die(o);
        return 1;
    }
    if (t->damage.infected != 0) {
        enemy_roster_add(o, 5);
        if (o->behavior == 0) {
            enemy_find_target(o, t->zone_2E0, t->position_2E4, 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(o, t->zone_2E8, t->position_2EC, 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        }
    } else {
        enemy_roster_add(o, 3);
        if (t->unk_42A != 0) {
            enemy_find_target(o, -1, 256.0f, 256.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else if (o->behavior == 0) {
            enemy_find_target(o, t->zone_2E0, t->position_2E4, 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else {
            enemy_find_target(o, t->zone_2E8, t->position_2EC, 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003C3F88 */
