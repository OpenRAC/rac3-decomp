#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/enemy_group_kill.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L07_003315B0 */
extern int *enemy_group_block(void *);
extern void moby_killed(void *, int, int);
extern s32 arena_call_moby_callback(void *, void *);
/* Kills an arena enemy with moby_killed (no hit flags, up to 3 bolt coins), then runs the
   removal callback in its group block. */
void enemy_group_kill(void *moby) {
    int *block = enemy_group_block(moby);
    moby_killed(moby, 0, 3);
    arena_call_moby_callback((void *)block[2], moby);
}
/* localdecomp:end func_L07_003315B0 */

/* localdecomp:start func_L07_00331600 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 groups[7];
    /* 0x38 */ s32 single[3];
} ArenaAliveCheckVars;
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
extern u8 *annihilation_moby_base;
/* Returns 1 while any arena enemy is still alive. A live enemy more than 40 above or below the
   controller, or about 56.5 units away across the ground, is killed as a stray. */
s32 arena_enemies_alive(struct Moby *controller) {
    extern void enemy_group_kill(void *a);
    extern f32 dist2_xy(void *, void *);
    ArenaAliveCheckVars *pvars = controller->pvar;
    s32 any_alive = 0;
    s32 i;

    for (i = 0; i < 7;) {
        s32 next = i + 1;
        if ((u32)(i - 3) >= 2) {
            u16 *p = annihilation_group_members[pvars->groups[i]];
            while ((pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= annihilation_last_group_id && p) {
                struct Moby *moby;
                if ((s16)p[-1] < 0 && p != annihilation_group_members[pvars->groups[i]]) break;
                moby = annihilation_moby_base + ((*p & 0x7FFF) << 8);
                if (moby == 0) break;
                if (moby->state != 1) {
                    any_alive = 1;
                    if (fabs_asm(controller->position.z - moby->position.z) > 40.0f ||
                        dist2_xy(&controller->position, &moby->position) > 3192.25f) {
                        enemy_group_kill(moby);
                    }
                }
                p++;
            }
        }
        i = next;
    }
    { s32 one = 1;
    s32 *lone_enemy = pvars->single;
    s32 count;
    count = 2;
    do {
        struct Moby *moby = annihilation_moby_base + (*lone_enemy << 8);
        if (moby->state != one) {
            any_alive = 1;
            if (fabs_asm(controller->position.z - moby->position.z) > 40.0f ||
                dist2_xy(&controller->position, &moby->position) > 3192.25f) {
                enemy_group_kill(moby);
            }
        }
        lone_enemy++;
    } while (--count >= 0);
    }
    return any_alive;
}
/* localdecomp:end func_L07_00331600 */

/* localdecomp:start func_L07_00331890 */
void challenge_reset_spawners(s32);
void arena_tracked_mobys_clear(s32);
void arena_enemies_remove_all();
void arena_spawners_reset(s32);
void arena_obstacles_reset(s32);

/* Resets the arena: removes its enemies, resets the spawners and obstacles and clears the two
   tracked-moby slots. */
void arena_reset(s32 controller) {
    arena_enemies_remove_all();
    arena_spawners_reset(controller);
    challenge_reset_spawners(controller);
    arena_obstacles_reset(controller);
    arena_tracked_mobys_clear(controller);
}
/* localdecomp:end func_L07_00331890 */

/* localdecomp:start func_L07_003318D8 */
extern s32 arena_tracked_mobys;

/* Clears the two tracked-moby slots at `arena_tracked_mobys` and their count in pvars. */
void arena_tracked_mobys_clear(s32 controller) {
    struct ArenaVars *pvars = ((struct Moby *)controller)->pvar;
    s32 *slot = &arena_tracked_mobys;
    s32 i;

    for (i = 1; i >= 0; i--) {
        if (*slot) {
            *slot = 0;
        }
        slot++;
    }
    pvars->unk_A9[0] = 0;
}
/* localdecomp:end func_L07_003318D8 */

/* localdecomp:start func_L07_00331908 */
extern void arena_enemy_group_remove(struct Moby *, s32);
__asm__(".extern D_L07_001DF41C, 16");

/* Removes every arena enemy: each enemy group, then the three lone enemies in moby state 2 or
   higher. */
void arena_enemies_remove_all(struct Moby *controller) {
    s32 i;
    s32 k;
    s32 *lone_enemy;
    struct Moby *moby;
    u8 *pvars;

    pvars = controller->pvar;
    for (i = 0; i < 7; i++) {
        if ((u32)(i - 3) >= 2) {
            arena_enemy_group_remove(controller, i);
        }
    }
    lone_enemy = (s32 *)(pvars + 0x38);
    for (k = 2; k >= 0; k--) {
        moby = annihilation_moby_base + (*lone_enemy++ << 8);
        if (moby->state >= 2) {
            arena_call_moby_callback((void *)enemy_group_block(moby)[2], moby);
        }
    }
}
/* localdecomp:end func_L07_00331908 */

/* localdecomp:start func_L07_003319C8 */
typedef struct {
    u8 pad0[0x1C];
    s32 ids[7];
} ArenaEnemyGroupIds;

/* localdecomp:start func_L07_003319C8 */
__asm__(".extern D_L07_001DF41C, 16");

/* Runs the removal callback of every member, in moby state 2 or higher, of the controller's
   enemy group i. */
void arena_enemy_group_remove(struct Moby *controller, s32 group) {
    ArenaEnemyGroupIds *pvars = controller->pvar;
    u16 *member;
    struct Moby *moby;

    member = annihilation_group_members[pvars->ids[group]];
    while ((pvars->ids[group] & 0xFF) != 0xFF && pvars->ids[group] <= annihilation_last_group_id && member != 0) {
        if ((s16)member[-1] < 0 && member != annihilation_group_members[pvars->ids[group]]) {
            break;
        }
        moby = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (moby == 0) {
            break;
        }
        if (moby->state >= 2) {
            arena_call_moby_callback((void *)enemy_group_block(moby)[2], moby);
        }
        member++;
    }
}
/* localdecomp:end func_L07_003319C8 */
/* localdecomp:end func_L07_003319C8 */

/* localdecomp:start func_L07_00331B10 */
extern s32 arena_spawner_block(void *);
__asm__(".extern D_L07_001DF41C, 16");

/* Runs the reset callback of all seven enemy spawners. */
void arena_spawners_reset(s32 controller) {
    struct ArenaVars *pvars = ((struct Moby *)controller)->pvar;
    s32 *spawner = pvars;
    u8 *moby;
    s32 k;

    for (k = 5; k >= 0; k--) {
        moby = annihilation_moby_base;
        moby += *spawner++ << 8;
        arena_call_moby_callback(*(void **)&((struct Moby *)arena_spawner_block(moby))->bsphere.y, moby);
    }
    moby = annihilation_moby_base;
    moby += pvars->spawners << 8;
    arena_call_moby_callback(*(void **)&((struct Moby *)arena_spawner_block(moby))->bsphere.y, moby);
}
/* localdecomp:end func_L07_00331B10 */

/* localdecomp:start func_L07_00331BB0 */
extern struct ArenaChallengeTable arena_challenge_table[];
extern void *mem_set(void *, s32, s32);
extern s32 arena_wave_type_group(s32);
extern void arena_first_spawner_pick(void *, s32 *, s32 *);
extern s32 rand_below(s32);
extern s32 arena_pick_weighted(u8 *, s32, s32, s32);

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *callback;
    /* 0x0C */ u8 got[7];
} ArenaSpawnerBlock;

/* Splits the round's enemy counts (seven types) over idle spawners, using a quarter of the
   larger total (rounded up) per spawner. Starts at the spawner nearest the camera's view and
   alternates to either side, picking types at random in proportion to what is left, then starts
   each spawner. */
void arena_wave_spawn(struct Moby *controller) {
    s32 left[2];
    u8 type_counts[7];
    s32 quotient[2];
    s32 remainder[2];
    s32 spawner, direction;
    struct ArenaVars *pvars = controller->pvar;
    s32 pass;
    u8 *wave;
    s32 empty = 1;
    s32 i, j, k, share, type, spawner_count;
    struct Moby *moby;
    ArenaSpawnerBlock *spawner_block;
    wave = (u8 *)arena_challenge_table[pvars->mode].rows + pvars->index * 12;
    mem_set(left, 0, 8);
    wave += 2;
    for (i = 0; i < 7; i++) {
        type_counts[i] = wave[i];
        left[arena_wave_type_group(i)] += wave[i];
        if (type_counts[i]) empty = 0;
    }
    if (empty) return;
    spawner_count = ((left[0] > left[1] ? left[0] : left[1]) + 3) / 4;
    if (spawner_count <= 0) return;
    for (k = 0; k < 2; k++) {
        quotient[k] = left[k] / spawner_count;
        remainder[k] = left[k] % spawner_count;
    }
    arena_first_spawner_pick(controller, &spawner, &direction);
    for (pass = 1; (left[0] > 0 || left[1] > 0) && pass < 6; pass++) {
        moby = annihilation_moby_base + (*(s32 *)((u8 *)pvars + (spawner << 2)) << 8);
        if (moby->state == 1) {
            spawner_block = (ArenaSpawnerBlock *)arena_spawner_block(moby);
            for (i = 0; i < 2; i++) {
                share = quotient[i];
                if (remainder[i] > 0) { share++; remainder[i]--; }
                for (j = 0; j < share; j++) {
                    s32 roll = rand_below(left[i]);
                    if (i == 1) {
                        type = arena_pick_weighted(type_counts, roll, 1, 6);
                    } else {
                        type = arena_pick_weighted(type_counts, roll, 6, 0);
                    }
                    if (type != -1) {
                        spawner_block->got[type]++;
                        type_counts[type]--;
                        left[i]--;
                    }
                }
            }
            arena_call_moby_callback(spawner_block->callback, moby);
        }
        spawner += pass * direction;
        if (spawner < 0) spawner += 6;
        if (spawner >= 6) spawner -= 6;
        direction = -direction;
    }
}
/* localdecomp:end func_L07_00331BB0 */

/* localdecomp:start func_L07_00331EE8 */
extern s32 level_moby_base;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 callback;
} EnemyGroupKillBlock;


/* If the round's record has a boss, flags the first of the three kinds in the seventh spawner
   and starts it. */
s32 arena_boss_spawn(struct Moby *controller) {
    s32 i;
    u8 *bosses;
    s32 challenge;
    struct ArenaVars *pvars;
    void *spawner;
    s32 block;

    pvars = controller->pvar;
    challenge = pvars->mode;
    bosses = (u8 *)(arena_challenge_table[challenge].rows) + (pvars->index * 12) + 9;
    for (i = 0; i < 3; i++) {
        if (bosses[i] != 0) {
            spawner = (u8 *)level_moby_base + (pvars->spawners << 8);
            block = arena_spawner_block(spawner);
            *((u8 *)block + i + 0x13) = 1;
            return arena_call_moby_callback((void *)((EnemyGroupKillBlock *)block)->callback, spawner);
        }
    }
    return (s32)(bosses + i);
}
/* localdecomp:end func_L07_00331EE8 */

/* localdecomp:start func_L07_00331FA0 */
extern s32 annihilation_moby_base_00331FA0;
__asm__(".extern D_L07_001DF41C_00331FA0, 16");
extern s32 arena_first_six_spawners_busy(struct Moby *);


/* Returns 1 while any of the seven spawners is busy (not in moby state 1). */
s32 arena_spawners_busy(struct Moby *controller) {
    struct ArenaVars *pvars = controller->pvar;

    if (arena_first_six_spawners_busy(controller) != 0) {
        return 1;
    }
    return ((struct Moby *)((u8 *)annihilation_moby_base_00331FA0 + (pvars->spawners << 8)))->state != 1;
}
/* localdecomp:end func_L07_00331FA0 */

/* localdecomp:start func_L07_00331FF0 */
extern u8 *annihilation_moby_base_00331FF0;
__asm__(".extern D_L07_001DF41C_00331FF0, 16");
/* Returns 1 if any of the first six spawners is not in moby state 1. */
s32 arena_first_six_spawners_busy(struct Moby *controller) {
    struct ArenaVars *spawner = controller->pvar;
    s32 i;
    for (i = 0; i < 6; i++) {
        if ((annihilation_moby_base_00331FF0 + (((s32 *)spawner)[i] << 8))[0x20] != 1) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00331FF0 */
