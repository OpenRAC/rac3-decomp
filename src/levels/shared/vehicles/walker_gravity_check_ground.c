#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0045C950 */
extern void walker_gravity_probe_ground(struct Moby *, struct WalkerRecord *);
extern u8 level_gravity_point[];
extern f32 vec_distance(void *, void *);
extern f32 vec_angle_from_up(struct Moby *, u8 *, s32);
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern void walker_restore_position(struct Moby *, struct WalkerRecord *);
extern void vec_moby_space_z(struct Moby *, u8 *, s32);
extern void moby_add_local_offset(struct Moby *, f32 *, f32, f32, f32);
extern s32 walker_below_zone_height(struct Moby *, struct WalkerRecord *);
extern void damage_queue_add_unpushed(struct Moby *, s32, s32, u8 *, f32);

static __inline__ f32 d_01(u8 *p) {
    return vec_distance(p, level_gravity_point);
}

/* Ground checks for a gravity walker, with height measured as distance from `level_gravity_point`
   (probably the planet's center): undoes bad steps, updates grounded and airborne counts and
   status flags, and snaps to the ground when snap is set. */
void walker_gravity_check_ground(struct Moby *moby, struct WalkerRecord *walker, u8 *goal, s32 snap) {
    s32 blocked = 0;
    f32 height;
    f32 goal_distance;
    struct HitReaction *zone;
    u8 *position;

    walker_gravity_probe_ground(moby, walker);
    height = d_01(&moby->position);
    if (height < walker->ground_z - walker->unk_08) {
        blocked = 1;
        walker->unk_94 |= 2;
    }
    if ((((u8)walker->flags ^ 1) & 1) && walker->counter2 < 5) {
        if (walker->ground_z + walker->unk_0C < height) {
            blocked = 1;
            walker->unk_94 |= 1;
        }
    }
    if (walker->counter != 0) {
        if (vec_angle_from_up(moby, &walker->normal, 0) > walker->unk_10) {
            blocked = 1;
            walker->unk_94 |= 4;
        }
    }
    if (walker->unk_D8 != -1 && walker->counter != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && zone->checks_ground != 0 && zone->lethal_materials != 0 &&
            ((zone->lethal_materials >> walker->unk_D8) & 1)) {
            blocked = 1;
            walker->unk_94 |= 0x200;
        }
    }
    position = &moby->position;
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_gravity_probe_ground(moby, walker);
        height = vec_distance(position, level_gravity_point);
    }
    if (height <= walker->ground_z + 0.005f) {
        vec_moby_space_z(moby, &walker->height, 0);
        if (snap != 0) {
            moby_add_local_offset(moby, (f32 *)position, 0.0f, 0.0f, walker->ground_z - height);
        }
        walker->counter += 1;
        walker->counter2 = 0;
    } else if (walker->ground_z + walker->unk_0C <= height) {
        walker->counter = 0;
        walker->counter2 += 1;
    }
    goal_distance = vec_distance(position, goal);
    walker->goal_distance = goal_distance;
    if (goal_distance <= walker->stop_distance) {
        walker->unk_94 |= 0x80;
    }
    if (walker->flags & 0x200) {
        if (walker_below_zone_height(moby, walker)) {
            damage_queue_add_unpushed(moby, 0, 0x10000, position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045C950 */

/* localdecomp:start func_L01_0045CC18 */
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_0045CC18;
extern f32 moby_relative_yaw(s32, void *, s32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Turns the moby about its up axis towards a direction at the walker's turn rate, and returns
   how much of the turn is left over. */
f32 walker_gravity_turn(struct Moby *moby, struct WalkerRecord2 *walker, f32 *direction, s32 frame) {
    V_0045CC18 vector;
    V_0045CC18 rotation[3];
    f32 turned;
    f32 turn;

    vector = *(V_0045CC18 *)direction;
    turn = moby_relative_yaw((s32)moby, &vector, frame);
    turned = 0.0f;
    angle_approach(&turned, &walker->rate, 0, turn, walker->accel, walker->top, 3.1415927f);
    qzero(&vector);
    vector.v[2] = walker->rate;
    mat3_from_euler_vu0(rotation, &vector);
    matrix_multiply(moby->matrix, moby->matrix, rotation);
    return fabs_asm(turn) - fabs_asm(walker->rate);
}
/* localdecomp:end func_L01_0045CC18 */
