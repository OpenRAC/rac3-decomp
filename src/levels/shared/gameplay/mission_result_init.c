#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mission_result_init.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 timer_tick(u8 *);
extern void mission_result_show(struct Moby *m, s32 value);

/* localdecomp:start func_L01_003B5498 */
/* Sets up the mission result controller: sets its byte to 255 and enters the idle state 1. */
void mission_result_init(struct Moby *self) {
    self->update_dist = 255;
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
}
/* localdecomp:end func_L01_003B5498 */

/* localdecomp:start func_L01_003B54C0 */


/* Starts the mission result sequence: stores whether the mission succeeded, enters state 2 and
   clears the moby's mode bit 1. */
void mission_result_show(struct Moby *self, s32 succeeded) {
    ((s32 *)self->pvar)[3] = succeeded;
    ((void (*)(struct Moby *, s32, s32))moby_set_state)(self, 2, -1);
    self->mode_flags &= ~2;
}
/* localdecomp:end func_L01_003B54C0 */

/* localdecomp:start func_L01_003B5500 */
/* Teleports the hero to the position and angles of the given cuboid, resetting the camera. The
   first two arguments are unused. */
void mission_result_teleport_hero(s32 a0, s32 a1, s32 cuboid) {
    u8 *cuboid_data = level_cuboids_l01[0] + (cuboid << 7);
    hero_teleport(cuboid_data + 48, cuboid_data + 112, 0, 1);
}
/* localdecomp:end func_L01_003B5500 */

/* localdecomp:start func_L01_003B5538 */
extern s32 mission_result_interface;
/* Class interface lookup: for kind 6 returns the table `mission_result_interface` and stores its size, 4;
   returns 0 for other kinds. */
s32 *mission_result_get_interface(s32 a0, s32 kind, s32 *size_out) {
    if (kind == 6) {
        *size_out = 4;
        return &mission_result_interface;
    }
    return 0;
}
/* localdecomp:end func_L01_003B5538 */

/* localdecomp:start func_L01_003B5558 */
extern void enemy_spawner_init(struct Moby *a0, struct EnemySpawner2Vars *a1);
extern s32 enemy_spawner_wave_size(struct Moby *a0, struct EnemySpawner2Vars *a1);
extern void enemy_spawner_spawn(struct Moby *a0, struct EnemySpawner2Vars *s, s32 a2, f32 t);
extern Fn_003B52B0 *mission_class_interface_get(void);
extern u8 *moby_array[];

/* Update of the enemy spawner. While active it waits for its respawn timer and spawns the next
   wave; state 3 waits for the remaining enemies to die, and state 4 waits for the carrier to be
   ready again. */
void enemy_spawner_update(struct Moby *self) {
    struct EnemySpawner2Vars *spawner = self->pvar;
    Fn_003B52B0 *iface;
    s32 count;
    if (self->state == 0) {
        enemy_spawner_init(self, spawner);
    }
    switch (self->state) {
    case 1:
        self->mode_flags |= 2;
        break;
    case 2:
        if (spawner->timer != 0) {
            if (timer_tick(&spawner->timer) != 0) {
                count = enemy_spawner_wave_size(self, spawner);
                if (count != 0) {
                    enemy_spawner_spawn(self, spawner, count, spawner->first_set_share);
                }
            }
        } else {
            if (enemy_spawner_wave_size(self, spawner) != 0) {
                spawner->timer = spawner->timer2;
            }
        }
        break;
    case 3:
        if (spawner->unk_C4 == spawner->unk_C0) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 4:
        if (timer_tick(&spawner->timer) != 0) {
            iface = mission_class_interface_get();
            if (((s32 (*)(u8 *))iface[2])(moby_array[0] + (spawner->unk_6C << 8)) != 0) {
                moby_set_state(self, self->class_byte, -1);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_003B5558 */
