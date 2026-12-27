#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_reset_carrier.h"
#include "structs/shared_enemies_records.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern Fn_003B52B0 *mission_class_interface_get(void);
extern void pool_moby_reset(void *owner, struct Moby *m, struct Moby *src);
extern u8 *enemy_pool_take(s32);

/* localdecomp:start func_L01_003B7140 */
extern u8 *moby_array_003B7140[];

/* Resets the spawner's carrier moby, owned by the spawner, and runs its class setup. */
void enemy_spawner_reset_carrier(u8 *self, s32 *spawner) {
    Fn_003B52B0 *iface;
    struct Moby *carrier;

    iface = mission_class_interface_get();
    carrier = (struct Moby *)(moby_array_003B7140[0] + (spawner[27] << 8));
    pool_moby_reset(self, carrier, 0);
    (*iface)(carrier, 0);
}
/* localdecomp:end func_L01_003B7140 */

/* localdecomp:start func_L01_003B71B0 */
extern u8 *moby_array_003B71B0[];

/* Used when the spawned class is the carrier class itself: creates one, copies the template
   carrier's settings into it, sets it up and counts it. Returns 0 if the pool is empty. */
s32 enemy_spawner_spawn_carrier(u8 *self, struct EnemySpawnerSpawnRecord *spawner) {
    Fn_003B52B0 *iface;
    u8 *carrier_template;
    struct Moby *carrier;
    s32 i;
    iface = mission_class_interface_get();
    carrier_template = moby_array_003B71B0[0] + (spawner->unk_6C << 8);
    for (i = 3; i >= 0; i--) {
        ((s32 *)(&spawner->unk_70[48]))[i] = -1;
    }
    carrier = (struct Moby *)enemy_pool_take(spawner->class_id);
    if (carrier == 0) {
        return 0;
    }
    ((void (*)(u8 *, u8 *))iface[5])(carrier, carrier_template);
    pool_moby_reset(self, carrier, 0);
    (*iface)(carrier, 0);
    spawner->counter += 1;
    return 1;
}
/* localdecomp:end func_L01_003B71B0 */

/* localdecomp:start func_L01_003B7290 */
extern Fn_003B52B0 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_pick_point(struct EnemySpawnerRecord *, f32, f32, s32 *);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B52B0 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, struct Moby *o);
extern void enemy_spawner_spawn_effect(void *a, char *b, char *c);
extern void enemy_spawner_spawn_wave(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);

/* Spawns up to count Tyhrranoid saucers (class 0x18AD). The spawn point's settings can add a
   two-eyed Tyhrranoid rider (0x16E4) and a squad of one-eyed ones (0x16BD), which are linked to
   the saucer. */
void enemy_spawner_spawn_saucers(u8 *self, struct EnemySpawnerRecord *spawner, s32 count, f32 f) {
    s32 i;
    Fn_003B52B0 *saucer_iface;
    Fn_003B52B0 *rider_iface;
    f32 saucer_clearance;
    f32 rider_clearance;
    s32 group;
    s32 set_index;
    s32 rider_set_index;
    u8 *group_slots;

    saucer_iface = enemy_class_vtable_get(0x18AD);
    if (saucer_iface[1] != 0) {
        saucer_clearance = ((f32 (*)(void))saucer_iface[1])();
    } else {
        saucer_clearance = 0.0f;
    }
    rider_clearance = 0.0f;
    rider_iface = enemy_class_vtable_get(0x16E4);
    if (rider_iface != 0 && rider_iface[1] != 0) {
        rider_clearance = ((f32 (*)(void))rider_iface[1])();
    }
    group_slots = &spawner->unk_C4[44];
    group = 0xFF;
    for (i = 0; i < count; i++) {
        struct Moby *point;
        struct EnemySpawnerSpawnSaucersPointVars *point_vars;
        s32 slot;
        struct Moby *saucer;
        struct Moby *rider;
        s32 troop_group;

        point = (struct Moby *)enemy_spawner_pick_point(spawner, f, saucer_clearance, &set_index);
        if (point == 0) {
            spawner->unk_24 = 1;
            break;
        }
        point_vars = point->pvar;
        if (set_index < 0) {
            slot = spawner->rider_slot;
        } else {
            slot = *(s32 *)(group_slots + (set_index << 2));
        }
        saucer = (struct Moby *)enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x18AD, saucer_iface);
        if (saucer == 0) {
            return;
        }
        if ((spawner->unk_28 != 0 && count >= 2) || slot >= 0) {
            group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)saucer, group, slot);
        }
        rider = 0;
        if (point_vars->unk_3C != 0 && enemy_spawner_pick_point(spawner, 0.0f, rider_clearance, &rider_set_index) != 0) {
            s32 rider_slot;
            if (rider_set_index < 0) {
                rider_slot = spawner->rider_slot;
            } else {
                rider_slot = *(s32 *)(group_slots + (rider_set_index << 2));
            }
            rider = (struct Moby *)enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x16E4, rider_iface);
            if (rider != 0) {
                if ((spawner->unk_28 != 0 && count >= 2) || slot >= 0) {
                    group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)rider, group, rider_slot);
                }
                moby_update_once(self, spawner, rider);
            }
        }
        spawner->unk_78 = 2;
        troop_group = 0xFF;
        if (point_vars->unk_4C != 0) {
            troop_group = ((s32 (*)(u8 *, u8 *, f32, s32, s32, s32))enemy_spawner_spawn_wave)(self, spawner, 0.0f, 0x16BD, point_vars->unk_4C, 0);
        }
        spawner->unk_78 = 0;
        ((void (*)(u8 *, u8 *, s32))saucer_iface[6])(saucer, rider, troop_group);
        moby_update_once(self, spawner, saucer);
        ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, spawner, saucer, 0, 0);
    }
}
/* localdecomp:end func_L01_003B7290 */
