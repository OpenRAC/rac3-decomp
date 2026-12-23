#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B10C8;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } Path_003B10C8;
typedef struct { s32 count; u8 pad4[0x1C]; Path_003B10C8 paths[1]; } Paths_003B10C8;
typedef struct { u8 pad0[0x30]; V4_003B10C8 pos; u8 pad40[0x40]; } Node_003B10C8;

/* localdecomp:start func_L10_003B0B50 */
#include "vu0.h"

typedef struct M_003B0B50 {
    u8 pad0[0x10];
    V4_003B10C8 pos;
    u8 state;
    u8 pad21[0x47];
    struct P_003B0B50 *pvars;
} M_003B0B50;
typedef struct Q_003B0B50 {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} Q_003B0B50;
typedef struct P_003B0B50 {
    u8 pad0[0x3B4];
    s32 chase_frames;
    s16 h3B8;
    s16 lured;
    M_003B0B50 *hero_moby;
    u8 pad3C0[0x10];
    s32 w3D0;
    s32 w3D4;
    M_003B0B50 *lure_moby;
    f32 closest_distance;
    u8 pad3E0[0x104];
    s32 path_point;
    u8 pad4E8[0x10];
    f32 target_yaw;
    u8 pad4FC[8];
    s32 path_index;
    u8 pad508[0x48];
    V4_003B10C8 goal;
} P_003B0B50;
typedef struct { s32 n; u8 pad4[0xC]; V4_003B10C8 pt[1]; } Path_003B0B50;

extern u8 D_001A4BE0[];
extern s32 D_L10_001DEE40;
__asm__(".extern D_L10_001DEE40, 16");
extern s32 D_L10_001DF2D8;
__asm__(".extern D_L10_001DF2D8, 4");
extern u8 *D_L10_001DF29C;
__asm__(".extern D_L10_001DF29C, 16");
extern Node_003B10C8 *D_L10_001DF380;
__asm__(".extern D_L10_001DF380, 16");
extern s16 *D_L10_0021BF20[];
extern Path_003B0B50 *D_L10_0021D1C0[];

extern s32 func_00382380(void *, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L10_003A7160(void *);

/* Updates the creature's goal point (pvars +0x550). In state 9 it follows the points of a path;
   otherwise it heads to a point just short of the hero's object while that exists, else keeps
   close to the hero moby, and may be redirected to a cuboid point listed for where the goal
   lies. */
void func_L10_003B0B50(M_003B0B50 *moby)
{
    P_003B0B50 *pvars = moby->pvars;
    u8 *g;
    s16 *link;

    if (pvars->w3D4 > 0)
        return;
    if (moby->state == 2) {
        if (D_L10_001DEE40 % 200 == 0)
            pvars->target_yaw = func_0038D160(pvars->hero_moby->pos.x - moby->pos.x, pvars->hero_moby->pos.y - moby->pos.y);
        pvars->goal = moby->pos;
    }
    if (moby->state == 9) {
        Path_003B0B50 *path = D_L10_0021D1C0[pvars->path_index];
        pvars->goal = ((V4_003B10C8 *)path)[pvars->path_point + 1];
        if (func_0038CF38(&pvars->goal, &moby->pos) < 1.0f) {
            if (++pvars->path_point >= path->n)
                pvars->path_point = 0;
        }
        return;
    }
    g = D_001A4BE0;
    if (*(M_003B0B50 **)(g + 0x1A50) != 0 && (*(M_003B0B50 **)(g + 0x1A50))->state != 0) {
        if (*(M_003B0B50 **)(g + 0x1A50) != pvars->lure_moby) {
            pvars->closest_distance = func_0038CF38(&(*(M_003B0B50 **)(g + 0x1A50))->pos, &moby->pos);
            pvars->chase_frames = 0;
            pvars->lure_moby = *(M_003B0B50 **)(g + 0x1A50);
        }
        if (fabs_asm(moby->pos.z - (*(M_003B0B50 **)(g + 0x1A50))->pos.z) > 10.0f) {
            func_L10_003A7160(*(M_003B0B50 **)(g + 0x1A50));
            *(M_003B0B50 **)(g + 0x1A50) = 0;
            pvars->lure_moby = 0;
            pvars->lured = 0;
        } else {
            pvars->h3B8 = 0;
            pvars->lured = 1;
            pvars->goal.x = func_0038D098(func_0038D160(moby->pos.x - (*(M_003B0B50 **)(g + 0x1A50))->pos.x,
                                                    moby->pos.y - (*(M_003B0B50 **)(g + 0x1A50))->pos.y)) * 0.5f;
            pvars->goal.y = func_0038D0B0(func_0038D160(moby->pos.x - (*(M_003B0B50 **)(g + 0x1A50))->pos.x,
                                                    moby->pos.y - (*(M_003B0B50 **)(g + 0x1A50))->pos.y)) * 0.5f;
            pvars->goal.z = 0.0f;
            vec_add_ab(&pvars->goal, &pvars->goal, &(*(M_003B0B50 **)(g + 0x1A50))->pos);
        }
    } else {
        pvars->lured = 0;
    }
    if (pvars->lured == 0 && func_L01_0040E570(&pvars->goal, &pvars->hero_moby->pos) > 4.0f) {
        V4_003B10C8 back_off;
        f32 yaw = func_0038D160(pvars->hero_moby->pos.x - moby->pos.x, pvars->hero_moby->pos.y - moby->pos.y);
        back_off.x = -func_0038D098(yaw);
        back_off.y = -func_0038D0B0(yaw);
        back_off.z = 0.0f;
        back_off.w = 1.0f;
        pvars->h3B8 = 1;
        pvars->lured = 0;
        vec_add_ba(&pvars->goal, &pvars->hero_moby->pos, &back_off);
    }
    for (link = D_L10_0021BF20[pvars->w3D0];
         (pvars->w3D0 & 0xFF) != 0xFF && pvars->w3D0 <= D_L10_001DF2D8 && link != 0
         && (link[-1] >= 0 || link == D_L10_0021BF20[pvars->w3D0]);
         link++) {
        M_003B0B50 *link_moby = (M_003B0B50 *)(D_L10_001DF29C + ((*link & 0x7FFF) << 8));
        Q_003B0B50 *link_data;
        Node_003B10C8 *cuboid;
        if (link_moby == 0)
            break;
        link_data = (Q_003B0B50 *)link_moby->pvars;
        if (func_00382380(&pvars->goal, link_data->w0, 0) == 0)
            continue;
        if (link_data->w10 > 0 && func_00382380(&moby->pos, link_data->w8, 0) == 0)
            continue;
        if (link_data->w10 < 0 && func_00382380(&moby->pos, link_data->w8, 0) != 0)
            continue;
        cuboid = (Node_003B10C8 *)((link_data->w4 << 7) + (s32)D_L10_001DF380);
        if (fabs_asm(cuboid->pos.z - moby->pos.z) < 2.5f) {
            pvars->goal = cuboid->pos;
            break;
        }
    }
}
/* localdecomp:end func_L10_003B0B50 */

/* localdecomp:start func_L10_003B0F78 */
#include "vu0.h"

extern f32 func_L01_004395E0(void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CE68(void *, void *);
extern s32 D_L10_002B97D0[];
extern f32 D_L10_001DE588;
__asm__(".extern D_L10_001DE588, 4");

/* Measures how far the point of the creature's model used by the current animation has moved
   along its facing since last frame and stores that step at pvars +0x514 (read as the distance
   to walk along a path). The height stored at +0x518 ends up as a fixed 1.23338. */
void func_L10_003B0F78(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 point_kind = 0;
    s32 anim_frame;
    vu0_v4 offset;
    vu0_v4 step;

    anim_frame = func_L01_004395E0(moby);
    if (moby[0x43] == moby[0x42]) {
        switch (moby[0x42]) {
        case 1:
        case 3:
        case 7:
        case 9:
        case 10:
        case 13:
        case 14:
            point_kind = 2;
            break;
        case 12:
            point_kind = D_L10_002B97D0[anim_frame];
            break;
        case 15:
            point_kind = (u32)(anim_frame - 5) < 17 ? 0 : 2;
            break;
        }
    }
    if (point_kind == 0) {
        *(s32 *)(pvars + 0x51C) = 0;
        return;
    }
    func_003C2F58(moby, point_kind == 1 ? 1 : 2, &offset);
    vec_sub_ab(&offset, &offset, moby + 0x10);
    offset.z += D_L10_001DE588;
    if (*(s32 *)(pvars + 0x51C) != 0) {
        vec_sub_ab(&step, &offset, pvars + 0x520);
        *(f32 *)(pvars + 0x514) = -func_0038CE68(&step, moby + 0xC0);
        *(f32 *)(pvars + 0x518) = offset.z;
        *(vu0_v4 *)(pvars + 0x520) = offset;
    } else {
        *(f32 *)(pvars + 0x518) = offset.z;
        *(vu0_v4 *)(pvars + 0x520) = offset;
        *(s32 *)(pvars + 0x51C) = 1;
    }
    *(f32 *)(pvars + 0x518) = 1.23337996f;
}
/* localdecomp:end func_L10_003B0F78 */

/* localdecomp:start func_L10_003B10C8 */
#include "vu0.h"

extern Paths_003B10C8 *D_L10_001DEF4C;
__asm__(".extern D_L10_001DEF4C, 16");
extern Node_003B10C8 *D_L10_001DF380;
__asm__(".extern D_L10_001DF380, 16");
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern int func_00382380(void *, int, int);

/* Chooses the next point to walk to on the way to target. When flag is 0 and the straight line
   is clear, target is kept and returns 1. Otherwise target is replaced with the reachable point,
   among the area's listed cuboids, nearest to it, or else with the previous point; returns 0
   when the moby is already at that previous point. */
s32 func_L10_003B10C8(u8 *moby, s32 area_index, f32 *target, void *home_ptr, void *current_ptr, s32 flag)
{
    V4_003B10C8 *last_point = home_ptr;
    s32 *current_cuboid = current_ptr;
    Path_003B10C8 *area;
    V4_003B10C8 from;
    V4_003B10C8 to;
    V4_003B10C8 dir;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 cuboid_id;
    Node_003B10C8 *node;

    if (area_index >= 0 && area_index < D_L10_001DEF4C->count) {
    area = &D_L10_001DEF4C->paths[area_index];
    from = *(V4_003B10C8 *)(moby + 0x10);
    to = *(V4_003B10C8 *)target;
    from.z += 1.0f;
    to.z += 1.0f;
    dist_sq = func_L01_0040E570(&from, &to);
    vec_sub_ab(&dir, &to, &from);
    func_0038CE20(&dir, &dir, sqrt_asm(dist_sq));
    if (flag == 0 && func_003D3CB0(&from, &to, 0, moby, 0) == 0) {
        *current_cuboid = -1;
        *last_point = *(V4_003B10C8 *)target;
        return 1;
    }
    best_dist_sq = dist_sq * 4.0f;
    best = -1;
    for (i = 0; i < area->count; i++) {
        cuboid_id = area->ids[i];
        node = &D_L10_001DF380[cuboid_id];
        if (cuboid_id == *current_cuboid)
            continue;
        if (func_00382380(&from, cuboid_id, 0) != 0) {
            *current_cuboid = area->ids[i];
            continue;
        }
        node_dist_sq = func_L01_0040E570(&to, &node->pos);
        if (best_dist_sq < node_dist_sq)
            continue;
        if (func_003D3CB0(&from, &node->pos, 0, moby, 0) != 0)
            continue;
        best_dist_sq = node_dist_sq;
        best = i;
    }
    if (best < 0) {
        if (func_L01_0040E570(moby + 0x10, last_point) > 0.040000003f)
            *(V4_003B10C8 *)target = *last_point;
        else
            return 0;
    } else {
        *(V4_003B10C8 *)target = D_L10_001DF380[area->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L10_003B10C8 */

LINKER_REMNANT("asm/levels", func_L10_003B1350);
