#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/enemy_group_kill.h"

typedef struct ArenaChallengeBossView {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} ArenaChallengeBossView;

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
typedef struct { u8 pad[0x1C]; s32 groups[7]; s32 single[3]; } ArenaAliveCheckVars;
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
extern u8 *annihilation_moby_base;
/* Returns 1 while any arena enemy is still alive. A live enemy more than 40 above or below the
   controller, or about 56.5 units away across the ground, is killed as a stray. */
s32 arena_enemies_alive(u8 *controller) {
    extern void enemy_group_kill(void *a);
    extern f32 dist2_xy(void *, void *);
    ArenaAliveCheckVars *pvars = *(ArenaAliveCheckVars **)(controller + 0x68);
    s32 any_alive = 0;
    s32 i;

    for (i = 0; i < 7;) {
        s32 next = i + 1;
        if ((u32)(i - 3) >= 2) {
            u16 *p = annihilation_group_members[pvars->groups[i]];
            while ((pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= annihilation_last_group_id && p) {
                u8 *moby;
                if ((s16)p[-1] < 0 && p != annihilation_group_members[pvars->groups[i]]) break;
                moby = annihilation_moby_base + ((*p & 0x7FFF) << 8);
                if (moby == 0) break;
                if (moby[0x20] != 1) {
                    any_alive = 1;
                    if (fabs_asm(*(f32 *)(controller + 0x18) - *(f32 *)(moby + 0x18)) > 40.0f ||
                        dist2_xy(controller + 0x10, moby + 0x10) > 3192.25f) {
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
        u8 *moby = annihilation_moby_base + (*lone_enemy << 8);
        if (moby[0x20] != one) {
            any_alive = 1;
            if (fabs_asm(*(f32 *)(controller + 0x18) - *(f32 *)(moby + 0x18)) > 40.0f ||
                dist2_xy(controller + 0x10, moby + 0x10) > 3192.25f) {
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
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);
    s32 *slot = &arena_tracked_mobys;
    s32 i;

    for (i = 1; i >= 0; i--) {
        if (*slot) {
            *slot = 0;
        }
        slot++;
    }
    pvars[0xA9] = 0;
}
/* localdecomp:end func_L07_003318D8 */

/* localdecomp:start func_L07_00331908 */
extern void arena_enemy_group_remove(void *, s32);
extern int *enemy_group_block(void *);
extern s32 arena_call_moby_callback(void *, void *);
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

/* Removes every arena enemy: each enemy group, then the three lone enemies in moby state 2 or
   higher. */
void arena_enemies_remove_all(u8 *controller) {
    s32 i;
    s32 k;
    s32 *lone_enemy;
    u8 *moby;
    u8 *pvars;

    pvars = *(u8 **)(controller + 0x68);
    for (i = 0; i < 7; i++) {
        if ((u32)(i - 3) >= 2) {
            arena_enemy_group_remove(controller, i);
        }
    }
    lone_enemy = (s32 *)(pvars + 0x38);
    for (k = 2; k >= 0; k--) {
        moby = annihilation_moby_base + (*lone_enemy++ << 8);
        if (moby[0x20] >= 2) {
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
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern int *enemy_group_block(void *);
extern s32 arena_call_moby_callback(void *, void *);

/* Runs the removal callback of every member, in moby state 2 or higher, of the controller's
   enemy group i. */
void arena_enemy_group_remove(void *controller, s32 group) {
    ArenaEnemyGroupIds *pvars = *(ArenaEnemyGroupIds **)((u8 *)controller + 0x68);
    u16 *member;
    u8 *moby;

    member = annihilation_group_members[pvars->ids[group]];
    while ((pvars->ids[group] & 0xFF) != 0xFF && pvars->ids[group] <= annihilation_last_group_id && member != 0) {
        if ((s16)member[-1] < 0 && member != annihilation_group_members[pvars->ids[group]]) {
            break;
        }
        moby = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (moby == 0) {
            break;
        }
        if (moby[0x20] >= 2) {
            arena_call_moby_callback((void *)enemy_group_block(moby)[2], moby);
        }
        member++;
    }
}
/* localdecomp:end func_L07_003319C8 */
/* localdecomp:end func_L07_003319C8 */

/* localdecomp:start func_L07_00331B10 */
extern s32 arena_spawner_block(void *);
extern s32 arena_call_moby_callback(void *, void *);
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

/* Runs the reset callback of all seven enemy spawners. */
void arena_spawners_reset(s32 controller) {
    s32 *pvars = *(s32 **)(controller + 0x68);
    s32 *spawner = pvars;
    u8 *moby;
    s32 k;

    for (k = 5; k >= 0; k--) {
        moby = annihilation_moby_base;
        moby += *spawner++ << 8;
        arena_call_moby_callback(*(void **)(arena_spawner_block(moby) + 4), moby);
    }
    moby = annihilation_moby_base;
    moby += pvars[6] << 8;
    arena_call_moby_callback(*(void **)(arena_spawner_block(moby) + 4), moby);
}
/* localdecomp:end func_L07_00331B10 */

/* localdecomp:start func_L07_00331BB0 */
extern ArenaChallengeBossView arena_challenge_table[];
extern u8 *annihilation_moby_base;
extern void *func_0011A264(void *, s32, s32);
extern s32 arena_wave_type_group(s32);
extern void arena_first_spawner_pick(void *, s32 *, s32 *);
extern s32 arena_spawner_block(void *);
extern s32 rand_below(s32);
extern s32 arena_pick_weighted(u8 *, s32, s32, s32);
extern s32 arena_call_moby_callback(void *, void *);

typedef struct { s32 f0; s32 f4; void *f8; u8 got[7]; } ArenaSpawnerBlock;

/* Splits the round's enemy counts (seven types) over idle spawners, using a quarter of the
   larger total (rounded up) per spawner. Starts at the spawner nearest the camera's view and
   alternates to either side, picking types at random in proportion to what is left, then starts
   each spawner. */
void arena_wave_spawn(void *controller) {
    s32 left[2];
    u8 type_counts[7];
    s32 quotient[2];
    s32 remainder[2];
    s32 spawner, direction;
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);
    s32 pass;
    u8 *wave;
    s32 empty = 1;
    s32 i, j, k, share, type, spawner_count;
    u8 *moby;
    ArenaSpawnerBlock *spawner_block;
    wave = (u8 *)arena_challenge_table[pvars[0x9E]].f4 + pvars[0x9F] * 12;
    func_0011A264(left, 0, 8);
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
        moby = annihilation_moby_base + (*(s32 *)(pvars + (spawner << 2)) << 8);
        if (moby[0x20] == 1) {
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
            arena_call_moby_callback(spawner_block->f8, moby);
        }
        spawner += pass * direction;
        if (spawner < 0) spawner += 6;
        if (spawner >= 6) spawner -= 6;
        direction = -direction;
    }
}
/* localdecomp:end func_L07_00331BB0 */

/* localdecomp:start func_L07_00331EE8 */
extern ArenaChallengeBossView arena_challenge_table[];
extern s32 level_moby_base;
extern s32 arena_spawner_block(void *);
extern s32 arena_call_moby_callback(void *, void *);

/* If the round's record has a boss, flags the first of the three kinds in the seventh spawner
   and starts it. */
s32 arena_boss_spawn(void *controller) {
    s32 i;
    u8 *bosses;
    s32 challenge;
    void *pvars;
    void *spawner;
    s32 block;

    pvars = *(void **)((u8 *)controller + 0x68);
    challenge = *(u8 *)((u8 *)pvars + 0x9E);
    bosses = (u8 *)(arena_challenge_table[challenge].f4) + (*(u8 *)((u8 *)pvars + 0x9F) * 12) + 9;
    for (i = 0; i < 3; i++) {
        if (bosses[i] != 0) {
            spawner = (u8 *)level_moby_base + (*(s32 *)((u8 *)pvars + 0x18) << 8);
            block = arena_spawner_block(spawner);
            *((u8 *)block + i + 0x13) = 1;
            return arena_call_moby_callback((void *)*(s32 *)((u8 *)block + 8), spawner);
        }
    }
    return (s32)(bosses + i);
}
/* localdecomp:end func_L07_00331EE8 */

/* localdecomp:start func_L07_00331FA0 */
extern s32 annihilation_moby_base_00331FA0;
__asm__(".extern D_L07_001DF41C_00331FA0, 16");
extern s32 arena_first_six_spawners_busy(u8 *);

/* Returns 1 while any of the seven spawners is busy (not in moby state 1). */
s32 arena_spawners_busy(void *controller) {
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);

    if (arena_first_six_spawners_busy(controller) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)annihilation_moby_base_00331FA0 + (*(s32 *)(pvars + 0x18) << 8) + 0x20) != 1;
}
/* localdecomp:end func_L07_00331FA0 */

/* localdecomp:start func_L07_00331FF0 */
extern u8 *annihilation_moby_base_00331FF0;
__asm__(".extern D_L07_001DF41C_00331FF0, 16");
/* Returns 1 if any of the first six spawners is not in moby state 1. */
s32 arena_first_six_spawners_busy(u8 *controller) {
    s32 *spawner = *(s32 **)(controller + 0x68);
    s32 i;
    for (i = 0; i < 6; i++) {
        if ((annihilation_moby_base_00331FF0 + (spawner[i] << 8))[0x20] != 1) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00331FF0 */
