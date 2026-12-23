#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_items_dispense.h"

typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} ArenaObstacleGroupVars;

typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332298;

/* localdecomp:start func_L07_00332098 */
typedef struct { u8 pad[4]; u8 *rows; u8 gap[8]; } ArenaChallengeItemRounds;
typedef struct { u8 pad[0x50]; s32 ids[8]; u8 gap[0x2E]; u8 mode, index; } ArenaItemDispenseVars;
extern ArenaChallengeItemRounds arena_challenge_table_00332098[];
extern u8 *annihilation_moby_base_00332098;
extern s32 arena_item_count(void);
extern s32 arena_special_item_out(u8 *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern s32 item_machine_request_item(void *, s32);
extern s32 sound_stream_queue_idle_frames(void);
extern void sound_stream_queue_add(u8, void *, s32, s32);
/* Asks the item machines for items at the start of a round, if the round's record says so: only
   the half matching the round's parity, spread to make up eight items. A record value of 2 asks
   one machine for its alternative item if none is out, with an announcer line. */
void arena_items_dispense(u8 *controller) {
    ArenaItemDispenseVars *pvars = *(ArenaItemDispenseVars **)(controller + 0x68);
    u8 *wave = arena_challenge_table_00332098[pvars->mode].rows + pvars->index * 12;
    s32 want_special, needed, first, i, spread;
    if (!wave[0]) return;
    needed = 8 - arena_item_count();
    want_special = wave[0] == 2;
    if (want_special && arena_special_item_out(controller)) want_special = 0;
    if (!needed) return;
    first = rand_below(8);
    spread = 4;
    for (i = 0; i < 8; i++) {
        s32 index, dispense;
        u8 *machine;
        if ((pvars->index & 1) != (i & 1)) continue;
        index = first + i;
        spread += needed;
        if (index >= 8) index -= 8;
        dispense = 0;
        if (spread >= 8) { spread -= 8; dispense = 1; }
        machine = annihilation_moby_base_00332098 + (pvars->ids[index] << 8);
        if (want_special) {
            if (item_machine_request_item(machine, 1)) {
                if (sound_stream_queue_idle_frames())
                    sound_stream_queue_add(rand_int(37, 38), controller, 0, 100);
                want_special = 0;
            }
        } else if (dispense) item_machine_request_item(machine, 0);
    }
}
/* localdecomp:end func_L07_00332098 */

/* localdecomp:start func_L07_00332230 */
extern u8 *annihilation_moby_base_00332230;
extern void two_part_target_break(u8 *p, s32 a1);

/* Calls `two_part_target_break` with the given item status on each of the eight item machines. */
void arena_item_machines_set_status(u8 *controller, s32 status) {
    s32 *machine = (s32 *)(*(u8 **)(controller + 0x68) + 0x50);
    s32 i;

    for (i = 7; i >= 0; i--) {
        two_part_target_break(annihilation_moby_base_00332230 + ((*machine) << 8), status);
        machine++;
    }
}
/* localdecomp:end func_L07_00332230 */

/* localdecomp:start func_L07_00332298 */
extern s32 annihilation_last_group_id_00332298;
extern u8 *annihilation_moby_base_00332298;
extern u16 *annihilation_group_members[];
extern s32 *arena_obstacle_block_00332298(u8 *e);
extern void arena_call_moby_callback(s32 a, u8 *e);

/* Runs the reset callback of every obstacle in the three obstacle groups. */
void arena_obstacles_reset(u8 *controller) {
    Grp_00332298 *pvars = *(Grp_00332298 **)(controller + 0x68);
    u16 *member;
    u8 *moby;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (member = annihilation_group_members[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= annihilation_last_group_id_00332298 && member != 0 &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->ids[i]]);
             member++) {
            moby = annihilation_moby_base_00332298 + ((*member & 0x7FFF) << 8);
            if (moby == 0)
                break;
            arena_call_moby_callback(arena_obstacle_block_00332298(moby)[1], moby);
        }
    }
}
/* localdecomp:end func_L07_00332298 */

/* localdecomp:start func_L07_003323F8 */
typedef struct { u8 pad[4]; u8 *rows; u8 gap[8]; } ArenaChallengeObstacleRounds;
typedef struct { u8 pad[0x44]; s32 groups[3]; u8 gap[0x4E]; u8 mode, index; } ArenaObstacleRoundVars;
extern ArenaChallengeObstacleRounds arena_challenge_table_003323F8[];
extern u8 arena_obstacle_layouts;
__asm__(".extern D_L07_001DCEB8, 1");
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id_003323F8;
extern u8 *annihilation_moby_base_003323F8;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void sound_stream_queue_add(u8, void *, s32, s32);
extern u8 *arena_obstacle_block(u8 *);
/* Sets the wanted state of the three obstacle groups from the layout in the round's record. When
   a later round changes a group, the announcer may mention it (one line per round, half the
   time). */
void arena_obstacles_set_for_round(u8 *controller) {
    ArenaObstacleRoundVars *pvars = *(ArenaObstacleRoundVars **)(controller + 0x68);
    u8 *wave = arena_challenge_table_003323F8[pvars->mode].rows + pvars->index * 12;
    u8 *layout = &arena_obstacle_layouts + wave[1] * 3;
    s32 announced = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        u16 *member;
        if (pvars->index && layout[i] != 1) {
            u8 *previous_layout = &arena_obstacle_layouts + (arena_challenge_table_003323F8[pvars->mode].rows + pvars->index * 12)[-11] * 3;
            if (layout[i] != previous_layout[i] && !announced && rand_below(2)) {
            switch (i) {
                case 0:
                    if (layout[0] == 2)
                        sound_stream_queue_add(rand_int(35,36), controller, 0,100);
                    else
                        sound_stream_queue_add(rand_int(29,30), controller, 0,100);
                    break;
                case 1:
                    sound_stream_queue_add(rand_int(31,32), controller, 0,100);
                    break;
                case 2:
                    sound_stream_queue_add(rand_int(33,34), controller, 0,100);
                    break;
            }
            announced = 1;
            }
        }
        for (member = annihilation_group_members[pvars->groups[i]];
             (pvars->groups[i] & 255) != 255 && pvars->groups[i] <= annihilation_last_group_id_003323F8 && member;
             member++) {
            u8 *moby;
            u8 *block;
            if (((s16 *)member)[-1] < 0 && member != annihilation_group_members[pvars->groups[i]]) break;
            moby = annihilation_moby_base_003323F8 + ((*member & 0x7FFF) << 8);
            if (!moby) break;
            block = (u8 *)arena_obstacle_block(moby);
            block[8] = layout[i];
        }
    }
}
/* localdecomp:end func_L07_003323F8 */

/* localdecomp:start func_L07_003326D8 */
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id[];
extern u8 *annihilation_moby_base[];
extern u8 *arena_obstacle_block(u8 *);

/* Returns 1 while any obstacle has not yet reached the state its block asks for. */
s32 arena_obstacles_unsettled(u8 *controller) {
    ArenaObstacleGroupVars *pvars = *(ArenaObstacleGroupVars **)(controller + 0x68);
    u16 *member;
    u8 *moby;
    u8 *block;
    s32 i = 0;

    for (; i < 3; i++) {
        for (member = annihilation_group_members[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= *(s32 *)0x1DF458 && member != 0 &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->ids[i]]);
             member++) {
            moby = *(u8 **)0x1DF41C + ((*member & 0x7FFF) << 8);
            if (moby == 0)
                break;
            block = arena_obstacle_block(moby);
            if (moby[0x20] != block[8])
                return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003326D8 */

/* localdecomp:start func_L07_00332848 */
typedef struct {
    s32 f0;
    s32 f4;
} ArenaRouletteItemRow;

typedef struct {
    u8 pad0[0x8A];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} ArenaItemAmmoRow;

typedef struct {
    u8 pad0[0xBF];
    u8 fBF;
} ArenaAmmoSavedVars;

typedef struct {
    u8 pad0[0x68];
    ArenaAmmoSavedVars *p68;
} ArenaAmmoSavedMoby;

extern u8 item_weapon_rows[];
extern s32 item_ammo_00332848[];
extern ArenaRouletteItemRow arena_roulette_weapons_00332848[];
extern ArenaItemAmmoRow annihilation_item_table[];
extern s32 arena_saved_roulette_ammo[] __attribute__((section(".sdata")));

/* Saves the ammo of the 16 roulette weapons, fills each to its maximum and notes in pvars that
   ammo is saved. */
void arena_roulette_ammo_save(u8 *controller) {
    s32 i;

    for (i = 0; i < 16; i++) {
        s32 item = arena_roulette_weapons_00332848[i].f0;
        s32 ammo = item_ammo_00332848[item];
        u8 row_index = item_weapon_rows[item];
        ArenaItemAmmoRow *weapon_row = &annihilation_item_table[row_index];

        arena_saved_roulette_ammo[i] = ammo;
        item_ammo_00332848[item] = weapon_row->f8A;
    }
    ((ArenaAmmoSavedMoby *)controller)->p68->fBF = 1;
}
/* localdecomp:end func_L07_00332848 */

/* localdecomp:start func_L07_003328D0 */
typedef struct { s32 idx; s32 x; } ArenaRouletteRestoreRow;
extern ArenaRouletteRestoreRow arena_roulette_weapons_003328D0[];
extern s32 arena_saved_roulette_ammo[] __attribute__((section(".sdata")));
extern s32 item_ammo_003328D0[];

/* Puts back the ammo saved for the 16 roulette weapons, if any is saved. */
void arena_roulette_ammo_restore(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    s32 i;

    if (pvars[0xBF] != 0) {
        for (i = 0; i < 16; i++) {
            s32 item = arena_roulette_weapons_003328D0[i].idx;
            item_ammo_003328D0[item] = arena_saved_roulette_ammo[i];
        }
        pvars[0xBF] = 0;
    }
}
/* localdecomp:end func_L07_003328D0 */

/* localdecomp:start func_L07_00332928 */
/* Resets the roulette weapon order to 0 to 15. */
void arena_roulette_order_reset(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *slot = pvars + 0x8F;
    s32 i;
    for (i = 15; i >= 0; i--) {
        *slot-- = i;
    }
}
/* localdecomp:end func_L07_00332928 */

/* localdecomp:start func_L07_00332958 */
typedef struct {
    u8 pad0[0x80];
    u8 order[0x10];
    u8 pad90[0x20];
    u8 current;
    u8 next;
    u16 saved_ammo;
    u16 shots_left;
} ArenaRouletteVars;

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[3];
} ArenaRouletteShotsRow;

typedef struct {
    u16 h;
    u16 pad;
} ItemAmmoHalf;

extern ArenaRouletteShotsRow arena_roulette_weapons[];
extern u8 item_owned[];
extern ItemAmmoHalf item_ammo[];
extern void arena_shuffle_bytes(u8 *arg0, s32 arg1);
extern s32 rand_below(s32);

/* Advances weapon roulette: the upcoming weapon becomes the current one and the next owned
   weapon in the shuffled order is picked, reshuffling at the end. Records the current weapon's
   ammo and shot quota and returns its item. */
s32 arena_roulette_next_weapon(u8 *controller) {
    ArenaRouletteVars *pvars = *(ArenaRouletteVars **)(controller + 0x68);
    ArenaRouletteShotsRow *row;
    u8 *order;
    s32 n;
    u8 swapped;
    s32 i;

    if (pvars->next == 0xFF) {
        pvars->current = 0;
        order = pvars->order;
    } else {
        pvars->current = pvars->order[pvars->next];
        order = pvars->order;
    }

    for (;;) {
        n = pvars->next + 1;
        pvars->next = n;
        if ((u8)n >= 16) {
            pvars->next = 0;
            arena_shuffle_bytes(order, 16);
            if (pvars->order[0] == pvars->current) {
                i = rand_below(15) + 1;
                swapped = order[i];
                pvars->order[0] = swapped;
                order[i] = pvars->current;
            }
        }
        row = &arena_roulette_weapons[order[pvars->next]];
        if (item_owned[row->f0] != 0)
            break;
    }
    row = &arena_roulette_weapons[pvars->current];
    pvars->saved_ammo = item_ammo[row->f0].h;
    pvars->shots_left = row->f4;
    return row->f0;
}
/* localdecomp:end func_L07_00332958 */

/* localdecomp:start func_L07_00332A90 */
typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} Grp_00332A90;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} ArenaObstacleClass;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x3];
    ArenaObstacleClass *f24;
    u8 pad28[0x70];
    s32 f98;
} ArenaObstacleMoby;

extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id_00332A90;
extern u8 *annihilation_moby_base_00332A90;

/* Gives every active obstacle (moby state not 1) its class collision, so line tests can hit it.
   Returns 1 if there was any. */
s32 arena_obstacles_collision_on(u8 *controller) {
    Grp_00332A90 *pvars = *(Grp_00332A90 **)(controller + 0x68);
    ArenaObstacleMoby *obstacle;
    u16 *member;
    s32 i;
    s32 any = 0;

    for (i = 0; i < 3; i++) {
        for (member = annihilation_group_members[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= annihilation_last_group_id_00332A90 && member != 0 &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->ids[i]]);
             member++) {
            obstacle = (ArenaObstacleMoby *)(annihilation_moby_base_00332A90 + ((*member & 0x7FFF) << 8));
            if (obstacle == 0)
                break;
            if (obstacle->f20 != 1) {
                any = 1;
                obstacle->f98 = obstacle->f24->f10;
            }
        }
    }
    return any;
}
/* localdecomp:end func_L07_00332A90 */

/* localdecomp:start func_L07_00332BE0 */
typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332BE0;
typedef struct { u8 pad[0x98]; s32 f98; } ArenaObstacleCollisionView;

extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id_00332BE0;
extern u8 *annihilation_moby_base_00332BE0;

/* Removes the collision from every obstacle. */
void arena_obstacles_collision_off(u8 *controller) {
    Grp_00332BE0 *pvars = *(Grp_00332BE0 **)(controller + 0x68);
    u16 *member;
    ArenaObstacleCollisionView *obstacle;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (member = annihilation_group_members[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= annihilation_last_group_id_00332BE0 && member != 0 &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->ids[i]]);
             member++) {
            obstacle = (ArenaObstacleCollisionView *)(annihilation_moby_base_00332BE0 + ((*member & 0x7FFF) << 8));
            if (obstacle == 0)
                break;
            obstacle->f98 = 0;
        }
    }
}
/* localdecomp:end func_L07_00332BE0 */
