#include "common.h"
typedef struct {
    u8 pad0[0xAA];
    s16 xAA;
} Moby_3A5590;
typedef struct {
    u8 pad0[0x64];
    void *update;
} Spawn_3A5590;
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
} S_3A53D0;
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A5750;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } Path_3A5750;
typedef struct { s32 count; u8 pad4[0x1C]; Path_3A5750 paths[1]; } Paths_3A5750;
typedef struct { u8 pad0[0x30]; V4_3A5750 pos; u8 pad40[0x40]; } Node_3A5750;

/* localdecomp:start func_L23_003A53D0 */
extern f32 D_L23_001DE0A0;
__asm__(".extern D_L23_001DE0A0, 4");
extern f32 D_L23_001DE088;
__asm__(".extern D_L23_001DE088, 4");
extern s32 D_L23_001DEC40;
extern f32 func_003824E0(f32, f32);
extern s32 func_L23_003A5750(u8 *, s32, f32 *, void *, void *, s32);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_003C5060(void *, void *, void *, void *);
extern f32 func_0038D160(f32, f32);


/* Walks the enemy towards target, taking a detour over path points when the direct line is
   blocked, turns it towards heading and tilts its body with its motion. */
void func_L23_003A53D0(u8 *moby, f32 *target, f32 heading, f32 walk_speed)
{
    S_3A53D0 *vars = *(S_3A53D0 **)(moby + 0x68);
    f32 local_motion[4];

    vars->x98 = walk_speed * D_L23_001DE0A0;
    target[2] = vars->x258 + func_003824E0(-D_L23_001DE088, D_L23_001DE088);
    if (moby[0x95] == 0) {
        target[2] += 3.0f;
    }
    if (moby[0x95] == 1) {
        target[2] += 2.5f;
    }
    if (moby[0x20] == 3) {
        target[2] += 2.0f;
    }
    if (vars->x258 - *(f32 *)(moby + 0x18) > D_L23_001DE088) {
        target[0] = *(f32 *)(moby + 0x10);
        target[1] = *(f32 *)(moby + 0x14);
    }
    if ((D_L23_001DEC40 & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
        func_L23_003A5750(moby, vars->path_index, target, vars->x2D0, vars->x2AC, 0);
    }
    func_L01_0045A748(moby, target);
    func_L01_0045BD10(moby, heading);
    if (moby[0x31] != 0) {
        func_003C5060(moby, local_motion, vars->x110, 0);
        *(f32 *)(moby + 0xF0) = func_0038D160(vars->x98, local_motion[1]) / -2.5f;
        *(f32 *)(moby + 0xF4) = func_0038D160(vars->x98, local_motion[0]) / 2.5f;
    }
}
/* localdecomp:end func_L23_003A53D0 */

/* localdecomp:start func_L23_003A5590 */
extern float D_L23_001DE028;
__asm__(".extern D_L23_001DE028, 4");
extern f32 D_L23_001DE05C;
__asm__(".extern D_L23_001DE05C, 4");
extern f32 D_L23_001DE060;
__asm__(".extern D_L23_001DE060, 4");
extern void func_L01_00439880(void *, u16 *, s32 *);
extern void func_L01_00443B88(f32 *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern Spawn_3A5590 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_002FFF00(void);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Kills the enemy: throws off its detachable parts, plays a sound, spawns an explosion and
   returns it to state 7 to await respawning. */
void func_L23_003A5590(u8 *moby)
{
    f32 velocity[4];
    u16 parts;
    s32 parts_left;
    Spawn_3A5590 *piece;

    func_L01_00439880(moby, &parts, &parts_left);
    while (parts_left > 0) {
        parts_left--;
        func_L01_00443B88(velocity, D_L23_001DE05C, D_L23_001DE060);
        velocity[2] = func_003824E0(-D_L23_001DE05C, D_L23_001DE05C);
        piece = func_L01_003F79D8(moby, 1, ((Moby_3A5590 *)moby)->xAA, parts_left, moby + 0x10, moby + 0xF0, velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
        piece->update = func_L01_002FFF00;
    }
    func_003A52A0(1, 0, moby);
    func_L01_003303B8(moby + 0x10, 0, 10, 10, 0, 10, 40, 2, D_L23_001DE028 * 3.0f, 0.0f, 0.0f, 2.0f,
                      1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_L01_004450F0(moby, 7, 4);
}
/* localdecomp:end func_L23_003A5590 */

/* localdecomp:start func_L23_003A5750 */
#include "vu0.h"
extern Paths_3A5750 *D_L23_001DED4C;
__asm__(".extern D_L23_001DED4C, 16");
extern Node_3A5750 *D_L23_001DF240;
__asm__(".extern D_L23_001DF240, 16");
extern f32 D_L23_001DE08C;
__asm__(".extern D_L23_001DE08C, 4");
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern int func_00382380(void *, int, int);

/* Finds where to walk to reach *out: keeps it if the line is clear, otherwise replaces it with
   the visible point of path idx nearest to it, or with the last clear target. Returns 0 only
   when no point is found and that target is already reached. */
s32 func_L23_003A5750(u8 *moby, s32 path_index, f32 *target, void *last_clear, void *current_node, s32 force_path)
{
    V4_3A5750 *saved_target = last_clear;
    s32 *node_id = current_node;
    Path_3A5750 *path;
    V4_3A5750 pos;
    V4_3A5750 tgt;
    V4_3A5750 dir;
    f32 distance;
    f32 node_distance;
    f32 best_distance;
    s32 best;
    s32 i;
    s32 id;
    Node_3A5750 *node;

    if (path_index >= 0 && path_index < D_L23_001DED4C->count) {
    path = &D_L23_001DED4C->paths[path_index];
    pos = *(V4_3A5750 *)(moby + 0x10);
    tgt = *(V4_3A5750 *)target;
    distance = func_L01_0040E570(&pos, &tgt);
    vec_sub_ab(&dir, &tgt, &pos);
    func_0038CE20(&dir, &dir, sqrt_asm(distance));
    if (force_path == 0 && func_003D3CB0(&pos, &tgt, 2, moby, 0) == 0) {
        *node_id = -1;
        *saved_target = *(V4_3A5750 *)target;
        return 1;
    }
    best_distance = distance * 10.0f;
    best = -1;
    for (i = 0; i < path->count; i++) {
        id = path->ids[i];
        node = &D_L23_001DF240[id];
        if (id == *node_id)
            continue;
        if (func_00382380(&pos, id, 0) != 0) {
            *node_id = path->ids[i];
            continue;
        }
        node_distance = func_L01_0040E570(&tgt, &node->pos);
        if (best_distance < node_distance)
            continue;
        if (func_003D3CB0(&pos, &node->pos, 0, moby, 0) != 0)
            continue;
        best_distance = node_distance;
        best = i;
    }
    if (best < 0) {
        if (func_L01_0040E570(target, saved_target) > D_L23_001DE08C)
            *(V4_3A5750 *)target = *saved_target;
        else
            return 0;
    } else {
        *(V4_3A5750 *)target = D_L23_001DF240[path->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L23_003A5750 */
