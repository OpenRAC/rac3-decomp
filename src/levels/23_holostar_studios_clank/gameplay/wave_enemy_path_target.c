#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct {
    u8 pad0[0xAA];
    s16 xAA;
} WaveEnemyMobyClass;
typedef struct {
    u8 pad0[0x64];
    void *update;
} WaveEnemyThrownPart;
typedef struct {
    u8 pad0[0x98];
    f32 x98;
    u8 pad9C[0x110 - 0x9C];
    u8 x110[0x10];
    u8 pad120[0x258 - 0x120];
    f32 x258;
    u8 pad25C[0x2A8 - 0x25C];
    s32 path_index;
    u8 x2AC[0x24];
    u8 x2D0[0x10];
} WaveEnemyWalkVars;
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A5750;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } WalkPathPoints;
typedef struct { s32 count; u8 pad4[0x1C]; WalkPathPoints paths[1]; } WalkPathTable;
typedef struct { u8 pad0[0x30]; V4_3A5750 pos; u8 pad40[0x40]; } WalkPathCuboid;

/* localdecomp:start func_L23_003A53D0 */
extern f32 wave_enemy_aggression;
__asm__(".extern D_L23_001DE0A0, 4");
extern f32 wave_enemy_height_jitter;
__asm__(".extern D_L23_001DE088, 4");
extern s32 frame_counter;
extern f32 rand_range(f32, f32);
extern s32 wave_enemy_path_target(u8 *, s32, f32 *, void *, void *, s32);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void vec_to_moby_space(void *, void *, void *, void *);
extern f32 fast_atan2(f32, f32);


/* Walks the enemy towards target, taking a detour over path points when the direct line is
   blocked, turns it towards heading and tilts its body with its motion. */
void wave_enemy_walk(u8 *moby, f32 *target, f32 heading, f32 walk_speed)
{
    WaveEnemyWalkVars *vars = *(WaveEnemyWalkVars **)(moby + 0x68);
    f32 local_motion[4];

    vars->x98 = walk_speed * wave_enemy_aggression;
    target[2] = vars->x258 + rand_range(-wave_enemy_height_jitter, wave_enemy_height_jitter);
    if (moby[0x95] == 0) {
        target[2] += 3.0f;
    }
    if (moby[0x95] == 1) {
        target[2] += 2.5f;
    }
    if (moby[0x20] == 3) {
        target[2] += 2.0f;
    }
    if (vars->x258 - *(f32 *)(moby + 0x18) > wave_enemy_height_jitter) {
        target[0] = *(f32 *)(moby + 0x10);
        target[1] = *(f32 *)(moby + 0x14);
    }
    if ((frame_counter & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
        wave_enemy_path_target(moby, vars->path_index, target, vars->x2D0, vars->x2AC, 0);
    }
    walker_step_facing_point(moby, target);
    walker_turn_towards(moby, heading);
    if (moby[0x31] != 0) {
        vec_to_moby_space(moby, local_motion, vars->x110, 0);
        *(f32 *)(moby + 0xF0) = fast_atan2(vars->x98, local_motion[1]) / -2.5f;
        *(f32 *)(moby + 0xF4) = fast_atan2(vars->x98, local_motion[0]) / 2.5f;
    }
}
/* localdecomp:end func_L23_003A53D0 */

/* localdecomp:start func_L23_003A5590 */
extern float wave_enemy_scale;
__asm__(".extern D_L23_001DE028, 4");
extern f32 wave_enemy_part_speed_min;
__asm__(".extern D_L23_001DE05C, 4");
extern f32 wave_enemy_part_speed_max;
__asm__(".extern D_L23_001DE060, 4");
extern void moby_class_bangles(void *, u16 *, s32 *);
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range(f32, f32);
extern WaveEnemyThrownPart *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void drop_piece_update(void);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Kills the enemy: throws off its detachable parts, plays a sound, spawns an explosion and
   returns it to state 7 to await respawning. */
void wave_enemy_die(u8 *moby)
{
    f32 velocity[4];
    u16 parts;
    s32 parts_left;
    WaveEnemyThrownPart *piece;

    moby_class_bangles(moby, &parts, &parts_left);
    while (parts_left > 0) {
        parts_left--;
        vec_random_direction_length(velocity, wave_enemy_part_speed_min, wave_enemy_part_speed_max);
        velocity[2] = rand_range(-wave_enemy_part_speed_min, wave_enemy_part_speed_min);
        piece = func_L01_003F79D8(moby, 1, ((WaveEnemyMobyClass *)moby)->xAA, parts_left, moby + 0x10, moby + 0xF0, velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
        piece->update = drop_piece_update;
    }
    moby_play_sound(1, 0, moby);
    explosion_spawn(moby + 0x10, 0, 10, 10, 0, 10, 40, 2, wave_enemy_scale * 3.0f, 0.0f, 0.0f, 2.0f,
                      1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_set_state(moby, 7, 4);
}
/* localdecomp:end func_L23_003A5590 */

/* localdecomp:start func_L23_003A5750 */
#include "vu0.h"
extern WalkPathTable *area_table;
__asm__(".extern D_L23_001DED4C, 16");
extern WalkPathCuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");
extern f32 wave_enemy_path_reached_distance;
__asm__(".extern D_L23_001DE08C, 4");
extern f32 dist2_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern int point_in_cuboid(void *, int, int);

/* Finds where to walk to reach *out: keeps it if the line is clear, otherwise replaces it with
   the visible point of path idx nearest to it, or with the last clear target. Returns 0 only
   when no point is found and that target is already reached. */
s32 wave_enemy_path_target(u8 *moby, s32 path_index, f32 *target, void *last_clear, void *current_node, s32 force_path)
{
    V4_3A5750 *saved_target = last_clear;
    s32 *node_id = current_node;
    WalkPathPoints *path;
    V4_3A5750 pos;
    V4_3A5750 tgt;
    V4_3A5750 dir;
    f32 distance;
    f32 node_distance;
    f32 best_distance;
    s32 best;
    s32 i;
    s32 id;
    WalkPathCuboid *node;

    if (path_index >= 0 && path_index < area_table->count) {
    path = &area_table->paths[path_index];
    pos = *(V4_3A5750 *)(moby + 0x10);
    tgt = *(V4_3A5750 *)target;
    distance = dist2_xy(&pos, &tgt);
    vec_sub_ab(&dir, &tgt, &pos);
    vec_scale(&dir, &dir, sqrt_asm(distance));
    if (force_path == 0 && coll_line(&pos, &tgt, 2, moby, 0) == 0) {
        *node_id = -1;
        *saved_target = *(V4_3A5750 *)target;
        return 1;
    }
    best_distance = distance * 10.0f;
    best = -1;
    for (i = 0; i < path->count; i++) {
        id = path->ids[i];
        node = &cuboid_array_holostar[id];
        if (id == *node_id)
            continue;
        if (point_in_cuboid(&pos, id, 0) != 0) {
            *node_id = path->ids[i];
            continue;
        }
        node_distance = dist2_xy(&tgt, &node->pos);
        if (best_distance < node_distance)
            continue;
        if (coll_line(&pos, &node->pos, 0, moby, 0) != 0)
            continue;
        best_distance = node_distance;
        best = i;
    }
    if (best < 0) {
        if (dist2_xy(target, saved_target) > wave_enemy_path_reached_distance)
            *(V4_3A5750 *)target = *saved_target;
        else
            return 0;
    } else {
        *(V4_3A5750 *)target = cuboid_array_holostar[path->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003A5750 */
