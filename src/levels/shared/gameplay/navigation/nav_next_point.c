#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ s32 *ids;
    /* 0x24 */ u8 pad24[0xC];
} NavArea;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 pad4[0x1C];
    /* 0x20 */ NavArea paths[1];
} NavAreaList;

/* localdecomp:start func_L10_003B0B50 */
#include "vu0.h"

typedef struct CreatureLinkVars {
    s32 cuboid_index;
    s32 unk_04;
    s32 cuboid_index2;
    s32 unk_0C;
    s32 unk_10;
} CreatureLinkVars;
typedef struct BaitCreaturePvars {
    u8 pad0[0x3B4];
    s32 chase_frames;
    s16 unk_3B8;
    s16 lured;
    struct Moby *body_moby;
    u8 pad3C0[0x10];
    s32 moby_group_index;
    s32 unk_3D4;
    struct Moby *lure_moby;
    f32 closest_distance;
    u8 pad3E0[0x104];
    s32 path_point;
    u8 pad4E8[0x10];
    f32 target_yaw;
    u8 pad4FC[8];
    s32 path_index;
    u8 pad508[0x48];
    vu0_v4 goal;
} BaitCreaturePvars;

extern struct Hero hero;
extern s32 level_frame_count;
__asm__(".extern D_L10_001DEE40, 16");
extern s32 moby_group_count_starport;
__asm__(".extern D_L10_001DF2D8, 4");
extern u8 *moby_array;
__asm__(".extern D_L10_001DF29C, 16");
extern Cuboid *cuboids;
__asm__(".extern D_L10_001DF380, 16");
extern s16 *moby_groups[];
extern struct LevelSplines *level_splines[];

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
void bait_creature_goal_update(struct Moby *moby)
{
    BaitCreaturePvars *pvars = *(struct BaitCreaturePvars **)&moby->pvar;
    struct Hero *g;
    s16 *link;

    if (pvars->unk_3D4 > 0)
        return;
    if (moby->state == 2) {
        if (level_frame_count % 200 == 0)
            pvars->target_yaw = fast_atan2(pvars->body_moby->position.x - moby->position.x, pvars->body_moby->position.y - moby->position.y);
        pvars->goal = moby->position;
    }
    if (moby->state == 9) {
        struct LevelSplines *path = level_splines[pvars->path_index];
        pvars->goal = ((vu0_v4 *)path)[pvars->path_point + 1];
        if (vec_distance_xy(&pvars->goal, &moby->position) < 1.0f) {
            if (++pvars->path_point >= path->count)
                pvars->path_point = 0;
        }
        return;
    }
    g = &hero;
    if (g->charge_shot_moby != 0 && (g->charge_shot_moby)->state != 0) {
        if (*(struct Moby **)&g->charge_shot_moby != pvars->lure_moby) {
            pvars->closest_distance = vec_distance_xy(&(*(struct Moby **)&g->charge_shot_moby)->position, &moby->position);
            pvars->chase_frames = 0;
            pvars->lure_moby = g->charge_shot_moby;
        }
        if (fabs_asm(moby->position.z - (*(struct Moby **)&g->charge_shot_moby)->position.z) > 10.0f) {
            moby_reenter_state(g->charge_shot_moby);
            g->charge_shot_moby = 0;
            pvars->lure_moby = 0;
            pvars->lured = 0;
        } else {
            pvars->unk_3B8 = 0;
            pvars->lured = 1;
            pvars->goal.x = fast_cos(fast_atan2(moby->position.x - (*(struct Moby **)&g->charge_shot_moby)->position.x,
                                                    moby->position.y - (*(struct Moby **)&g->charge_shot_moby)->position.y)) * 0.5f;
            pvars->goal.y = fast_sin(fast_atan2(moby->position.x - (*(struct Moby **)&g->charge_shot_moby)->position.x,
                                                    moby->position.y - (*(struct Moby **)&g->charge_shot_moby)->position.y)) * 0.5f;
            pvars->goal.z = 0.0f;
            vec_add_ab(&pvars->goal, &pvars->goal, &(*(struct Moby **)&g->charge_shot_moby)->position);
        }
    } else {
        pvars->lured = 0;
    }
    if (pvars->lured == 0 && dist2_xy(&pvars->goal, &pvars->body_moby->position) > 4.0f) {
        vu0_v4 back_off;
        f32 yaw = fast_atan2(pvars->body_moby->position.x - moby->position.x, pvars->body_moby->position.y - moby->position.y);
        back_off.x = -fast_cos(yaw);
        back_off.y = -fast_sin(yaw);
        back_off.z = 0.0f;
        back_off.w = 1.0f;
        pvars->unk_3B8 = 1;
        pvars->lured = 0;
        vec_add_ba(&pvars->goal, &pvars->body_moby->position, &back_off);
    }
    for (link = moby_groups[pvars->moby_group_index];
         (pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_count_starport && link != 0
         && (link[-1] >= 0 || link == moby_groups[pvars->moby_group_index]);
         link++) {
        struct Moby *link_moby = (struct Moby *)(moby_array + ((*link & 0x7FFF) << 8));
        CreatureLinkVars *link_data;
        Cuboid *cuboid;
        if (link_moby == 0)
            break;
        link_data = (CreatureLinkVars *)*(struct BaitCreaturePvars **)&link_moby->pvar;
        if (point_in_cuboid(&pvars->goal, link_data->cuboid_index, 0) == 0)
            continue;
        if (link_data->unk_10 > 0 && point_in_cuboid(&moby->position, link_data->cuboid_index2, 0) == 0)
            continue;
        if (link_data->unk_10 < 0 && point_in_cuboid(&moby->position, link_data->cuboid_index2, 0) != 0)
            continue;
        cuboid = (Cuboid *)((link_data->unk_04 << 7) + (s32)cuboids);
        if (fabs_asm(cuboid->position.z - moby->position.z) < 2.5f) {
            pvars->goal = cuboid->position;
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

/*
 * Measures how far the point of the creature's model used by the current animation has moved along
 * its facing since last frame and stores that step at pvars +0x514 (read as the distance to walk
 * along a path). The height stored ends up as a fixed 1.23338.
 */
void bait_creature_step_measure(struct Moby *moby)
{
    struct BaitCreatureStepMeasureVars *pvars = moby->pvar;
    s32 point_kind = 0;
    s32 anim_frame;
    vu0_v4 offset;
    vu0_v4 step;

    anim_frame = moby_anim_frame_number(moby);
    if (moby->cur_seq == moby->prev_seq) {
        switch (moby->prev_seq) {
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
        pvars->unk_51C = 0;
        return;
    }
    moby_point_position(moby, point_kind == 1 ? 1 : 2, &offset);
    vec_sub_ab(&offset, &offset, &moby->position);
    offset.z += bait_creature_model_z_offset;
    if (pvars->unk_51C != 0) {
        vec_sub_ab(&step, &offset, &pvars->offset);
        pvars->unk_514 = -vec3_dot(&step, moby->matrix);
        pvars->unk_518 = offset.z;
        pvars->offset = offset;
    } else {
        pvars->unk_518 = offset.z;
        pvars->offset = offset;
        pvars->unk_51C = 1;
    }
    pvars->unk_518 = 1.23337996f;
}
/* localdecomp:end func_L10_003B0F78 */

/* localdecomp:start func_L10_003B10C8 */
#include "vu0.h"

extern NavAreaList *nav_areas_starport;
__asm__(".extern D_L10_001DEF4C, 16");
__asm__(".extern D_L10_001DF380, 16");
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern int point_in_cuboid(void *, int, int);

/* Chooses the next point to walk to on the way to target. When flag is 0 and the straight line
   is clear, target is kept and returns 1. Otherwise target is replaced with the reachable point,
   among the area's listed cuboids, nearest to it, or else with the previous point; returns 0
   when the moby is already at that previous point. */
s32 nav_next_point(struct Moby *moby, s32 area_index, f32 *target, void *home_ptr, void *current_ptr, s32 flag)
{
    vu0_v4 *last_point = home_ptr;
    s32 *current_cuboid = current_ptr;
    NavArea *area;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 dir;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 cuboid_id;
    Cuboid *node;

    if (area_index >= 0 && area_index < nav_areas_starport->count) {
    area = &nav_areas_starport->paths[area_index];
    from = *(vu0_v4 *)&moby->position;
    to = *(vu0_v4 *)target;
    from.z += 1.0f;
    to.z += 1.0f;
    dist_sq = dist2_xy(&from, &to);
    vec_sub_ab(&dir, &to, &from);
    vec_scale(&dir, &dir, sqrt_asm(dist_sq));
    if (flag == 0 && coll_line(&from, &to, 0, moby, 0) == 0) {
        *current_cuboid = -1;
        *last_point = *(vu0_v4 *)target;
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
        node_dist_sq = dist2_xy(&to, &node->position);
        if (best_dist_sq < node_dist_sq)
            continue;
        if (coll_line(&from, &node->position, 0, moby, 0) != 0)
            continue;
        best_dist_sq = node_dist_sq;
        best = i;
    }
    if (best < 0) {
        if (dist2_xy(&moby->position, last_point) > 0.040000003f)
            *(vu0_v4 *)target = *last_point;
        else
            return 0;
    } else {
        *(vu0_v4 *)target = cuboids[area->ids[best]].position;
    }
    }
    return 1;
}
/* localdecomp:end func_L10_003B10C8 */

LINKER_REMNANT("asm/levels", func_L10_003B1350);
