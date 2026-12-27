#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
/* localdecomp:start func_L01_00335418 */
#include "vu0.h"
extern char *shape_group_table;
extern s32 *map_path_table[];
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 rand_int(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 *unk_3C;
} OrderPickWanderPointOff;

/* Picks a new wander point in data +0x4A0: a random spot 2 to 10 units from the average of the
   points of the area's first path (area orders +0x70), or that center if the spot is outside the
   area. Returns 1 without an area, else 0. */
s32 order_pick_wander_point(struct Moby *controller, struct OrderVars *vars, u8 *actor, struct OrderActorData *actor_data, s32 orders_moby, struct OrderOrders *orders) {
    vu0_v4 center;
    s32 *path;
    s32 i;
    u8 *unused_v;
    f32 angle;
    f32 radius;
    if (orders->zone_70 == -1) {
        return 1;
    }
    {
        s32 off = orders->zone_70 * 0x30;
        path = map_path_table[*((OrderPickWanderPointOff *)(shape_group_table + off))->unk_3C];
    }
    qzero(&center);
    for (i = 0; i < *path; i++) {
        vec_add_ba(&center, &center, &((vu0_v4 *)path)[i + 1]);
    }
    vec_scale(&center, &center, 1.0f / (f32)*path);
    angle = rand_angle();
    radius = rand_range(2.0f, 10.0f);
    qzero(&actor_data->unk_4A0);
    actor_data->unk_4A0.x = fast_cos(angle) * radius;
    actor_data->unk_4A0.y = fast_sin(angle) * radius;
    vec_add_ba(&actor_data->unk_4A0, &actor_data->unk_4A0, &center);
    if (point_in_shape_group(&actor_data->unk_4A0, orders->zone_70) == 0) {
        actor_data->unk_4A0 = center;
    }
    if (vars->timer_68 == 0) {
        vars->timer_68 = rand_int(300, 0x212);
    }
    controller->class_byte = 0;
    vars->unk_5E = 0;
    return 0;
}
/* localdecomp:end func_L01_00335418 */
