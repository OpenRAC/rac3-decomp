#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B10C8;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } NavArea;
typedef struct { s32 count; u8 pad4[0x1C]; NavArea paths[1]; } NavAreaList;
typedef struct { u8 pad0[0x30]; V4_003B10C8 pos; u8 pad40[0x40]; } NavCuboid;

/* localdecomp:start func_L10_003B0B50 */
#include "vu0.h"

typedef struct BaitCreatureMoby {
    u8 pad0[0x10];
    V4_003B10C8 pos;
    u8 state;
    u8 pad21[0x47];
    struct BaitCreaturePvars *pvars;
} BaitCreatureMoby;
typedef struct CreatureLinkVars {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} CreatureLinkVars;
typedef struct BaitCreaturePvars {
    u8 pad0[0x3B4];
    s32 chase_frames;
    s16 h3B8;
    s16 lured;
    BaitCreatureMoby *body_moby;
    u8 pad3C0[0x10];
    s32 w3D0;
    s32 w3D4;
    BaitCreatureMoby *lure_moby;
    f32 closest_distance;
    u8 pad3E0[0x104];
    s32 path_point;
    u8 pad4E8[0x10];
    f32 target_yaw;
    u8 pad4FC[8];
    s32 path_index;
    u8 pad508[0x48];
    V4_003B10C8 goal;
} BaitCreaturePvars;
typedef struct { s32 n; u8 pad4[0xC]; V4_003B10C8 pt[1]; } BaitCreaturePath;

extern u8 hero[];
extern s32 level_frame_count;
__asm__(".extern D_L10_001DEE40, 16");
extern s32 moby_group_count_starport;
__asm__(".extern D_L10_001DF2D8, 4");
extern u8 *moby_array;
__asm__(".extern D_L10_001DF29C, 16");
extern NavCuboid *cuboids;
__asm__(".extern D_L10_001DF380, 16");
extern s16 *moby_groups[];
extern BaitCreaturePath *level_splines[];

extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void moby_reenter_state(void *);

/* Updates the creature's goal point (pvars +0x550). In state 9 it follows the points of a path;
   otherwise it heads to a point just short of the hero's object while that exists, else keeps
   close to the hero moby, and may be redirected to a cuboid point listed for where the goal
   lies. */
void bait_creature_goal_update(BaitCreatureMoby *moby)
{
    BaitCreaturePvars *pvars = moby->pvars;
    u8 *g;
    s16 *link;

    if (pvars->w3D4 > 0)
        return;
    if (moby->state == 2) {
        if (level_frame_count % 200 == 0)
            pvars->target_yaw = fast_atan2(pvars->body_moby->pos.x - moby->pos.x, pvars->body_moby->pos.y - moby->pos.y);
        pvars->goal = moby->pos;
    }
    if (moby->state == 9) {
        BaitCreaturePath *path = level_splines[pvars->path_index];
        pvars->goal = ((V4_003B10C8 *)path)[pvars->path_point + 1];
        if (vec_distance_xy(&pvars->goal, &moby->pos) < 1.0f) {
            if (++pvars->path_point >= path->n)
                pvars->path_point = 0;
        }
        return;
    }
    g = hero;
    if (*(BaitCreatureMoby **)(g + 0x1A50) != 0 && (*(BaitCreatureMoby **)(g + 0x1A50))->state != 0) {
        if (*(BaitCreatureMoby **)(g + 0x1A50) != pvars->lure_moby) {
            pvars->closest_distance = vec_distance_xy(&(*(BaitCreatureMoby **)(g + 0x1A50))->pos, &moby->pos);
            pvars->chase_frames = 0;
            pvars->lure_moby = *(BaitCreatureMoby **)(g + 0x1A50);
        }
        if (fabs_asm(moby->pos.z - (*(BaitCreatureMoby **)(g + 0x1A50))->pos.z) > 10.0f) {
            moby_reenter_state(*(BaitCreatureMoby **)(g + 0x1A50));
            *(BaitCreatureMoby **)(g + 0x1A50) = 0;
            pvars->lure_moby = 0;
            pvars->lured = 0;
        } else {
            pvars->h3B8 = 0;
            pvars->lured = 1;
            pvars->goal.x = fast_cos(fast_atan2(moby->pos.x - (*(BaitCreatureMoby **)(g + 0x1A50))->pos.x,
                                                    moby->pos.y - (*(BaitCreatureMoby **)(g + 0x1A50))->pos.y)) * 0.5f;
            pvars->goal.y = fast_sin(fast_atan2(moby->pos.x - (*(BaitCreatureMoby **)(g + 0x1A50))->pos.x,
                                                    moby->pos.y - (*(BaitCreatureMoby **)(g + 0x1A50))->pos.y)) * 0.5f;
            pvars->goal.z = 0.0f;
            vec_add_ab(&pvars->goal, &pvars->goal, &(*(BaitCreatureMoby **)(g + 0x1A50))->pos);
        }
    } else {
        pvars->lured = 0;
    }
    if (pvars->lured == 0 && dist2_xy(&pvars->goal, &pvars->body_moby->pos) > 4.0f) {
        V4_003B10C8 back_off;
        f32 yaw = fast_atan2(pvars->body_moby->pos.x - moby->pos.x, pvars->body_moby->pos.y - moby->pos.y);
        back_off.x = -fast_cos(yaw);
        back_off.y = -fast_sin(yaw);
        back_off.z = 0.0f;
        back_off.w = 1.0f;
        pvars->h3B8 = 1;
        pvars->lured = 0;
        vec_add_ba(&pvars->goal, &pvars->body_moby->pos, &back_off);
    }
    for (link = moby_groups[pvars->w3D0];
         (pvars->w3D0 & 0xFF) != 0xFF && pvars->w3D0 <= moby_group_count_starport && link != 0
         && (link[-1] >= 0 || link == moby_groups[pvars->w3D0]);
         link++) {
        BaitCreatureMoby *link_moby = (BaitCreatureMoby *)(moby_array + ((*link & 0x7FFF) << 8));
        CreatureLinkVars *link_data;
        NavCuboid *cuboid;
        if (link_moby == 0)
            break;
        link_data = (CreatureLinkVars *)link_moby->pvars;
        if (point_in_cuboid(&pvars->goal, link_data->w0, 0) == 0)
            continue;
        if (link_data->w10 > 0 && point_in_cuboid(&moby->pos, link_data->w8, 0) == 0)
            continue;
        if (link_data->w10 < 0 && point_in_cuboid(&moby->pos, link_data->w8, 0) != 0)
            continue;
        cuboid = (NavCuboid *)((link_data->w4 << 7) + (s32)cuboids);
        if (fabs_asm(cuboid->pos.z - moby->pos.z) < 2.5f) {
            pvars->goal = cuboid->pos;
            break;
        }
    }
}
/* localdecomp:end func_L10_003B0B50 */

/* localdecomp:start func_L10_003B0F78 */
#include "vu0.h"

extern f32 moby_anim_frame_number(void *);
extern void moby_point_position(void *, s32, void *);
extern f32 vec3_dot(void *, void *);
extern s32 bait_creature_anim12_step_points[];
extern f32 bait_creature_model_z_offset;
__asm__(".extern D_L10_001DE588, 4");

/* Measures how far the point of the creature's model used by the current animation has moved
   along its facing since last frame and stores that step at pvars +0x514 (read as the distance
   to walk along a path). The height stored at +0x518 ends up as a fixed 1.23338. */
void bait_creature_step_measure(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 point_kind = 0;
    s32 anim_frame;
    vu0_v4 offset;
    vu0_v4 step;

    anim_frame = moby_anim_frame_number(moby);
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
            point_kind = bait_creature_anim12_step_points[anim_frame];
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
    moby_point_position(moby, point_kind == 1 ? 1 : 2, &offset);
    vec_sub_ab(&offset, &offset, moby + 0x10);
    offset.z += bait_creature_model_z_offset;
    if (*(s32 *)(pvars + 0x51C) != 0) {
        vec_sub_ab(&step, &offset, pvars + 0x520);
        *(f32 *)(pvars + 0x514) = -vec3_dot(&step, moby + 0xC0);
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

extern NavAreaList *nav_areas_starport;
__asm__(".extern D_L10_001DEF4C, 16");
extern NavCuboid *cuboids;
__asm__(".extern D_L10_001DF380, 16");
extern f32 dist2_xy(void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern int point_in_cuboid(void *, int, int);

/* Chooses the next point to walk to on the way to target. When flag is 0 and the straight line
   is clear, target is kept and returns 1. Otherwise target is replaced with the reachable point,
   among the area's listed cuboids, nearest to it, or else with the previous point; returns 0
   when the moby is already at that previous point. */
s32 nav_next_point(u8 *moby, s32 area_index, f32 *target, void *home_ptr, void *current_ptr, s32 flag)
{
    V4_003B10C8 *last_point = home_ptr;
    s32 *current_cuboid = current_ptr;
    NavArea *area;
    V4_003B10C8 from;
    V4_003B10C8 to;
    V4_003B10C8 dir;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 cuboid_id;
    NavCuboid *node;

    if (area_index >= 0 && area_index < nav_areas_starport->count) {
    area = &nav_areas_starport->paths[area_index];
    from = *(V4_003B10C8 *)(moby + 0x10);
    to = *(V4_003B10C8 *)target;
    from.z += 1.0f;
    to.z += 1.0f;
    dist_sq = dist2_xy(&from, &to);
    vec_sub_ab(&dir, &to, &from);
    vec_scale(&dir, &dir, sqrt_asm(dist_sq));
    if (flag == 0 && coll_line(&from, &to, 0, moby, 0) == 0) {
        *current_cuboid = -1;
        *last_point = *(V4_003B10C8 *)target;
        return 1;
    }
    best_dist_sq = dist_sq * 4.0f;
    best = -1;
    for (i = 0; i < area->count; i++) {
        cuboid_id = area->ids[i];
        node = &cuboids[cuboid_id];
        if (cuboid_id == *current_cuboid)
            continue;
        if (point_in_cuboid(&from, cuboid_id, 0) != 0) {
            *current_cuboid = area->ids[i];
            continue;
        }
        node_dist_sq = dist2_xy(&to, &node->pos);
        if (best_dist_sq < node_dist_sq)
            continue;
        if (coll_line(&from, &node->pos, 0, moby, 0) != 0)
            continue;
        best_dist_sq = node_dist_sq;
        best = i;
    }
    if (best < 0) {
        if (dist2_xy(moby + 0x10, last_point) > 0.040000003f)
            *(V4_003B10C8 *)target = *last_point;
        else
            return 0;
    } else {
        *(V4_003B10C8 *)target = cuboids[area->ids[best]].pos;
    }
    }
    return 1;
}
/* localdecomp:end func_L10_003B10C8 */

LINKER_REMNANT("asm/levels", func_L10_003B1350);
