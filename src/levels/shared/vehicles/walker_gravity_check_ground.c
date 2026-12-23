#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0045C950 */
extern void walker_gravity_probe_ground(u8 *, u8 *);
extern u8 level_gravity_point[];
extern f32 vec_distance(void *, void *);
extern f32 vec_angle_from_up(u8 *, u8 *, s32);
extern u8 *moby_reaction_vars(u8 *);
extern void walker_restore_position(u8 *, u8 *);
extern void vec_moby_space_z(u8 *, u8 *, s32);
extern void moby_add_local_offset(u8 *, f32 *, f32, f32, f32);
extern s32 walker_below_zone_height(u8 *, u8 *);
extern void damage_queue_add_unpushed(u8 *, s32, s32, u8 *, f32);

static __inline__ f32 d_01(u8 *p) {
    return vec_distance(p, level_gravity_point);
}

/* Ground checks for a gravity walker, with height measured as distance from `level_gravity_point`
   (probably the planet's center): undoes bad steps, updates grounded and airborne counts and
   status flags, and snaps to the ground when snap is set. */
void walker_gravity_check_ground(u8 *moby, u8 *walker, u8 *goal, s32 snap) {
    s32 blocked = 0;
    f32 height;
    f32 goal_distance;
    u8 *zone;
    u8 *position;

    walker_gravity_probe_ground(moby, walker);
    height = d_01(moby + 16);
    if (height < *(f32 *)(walker + 144) - *(f32 *)(walker + 8)) {
        blocked = 1;
        *(s32 *)(walker + 148) |= 2;
    }
    if (((*(u8 *)(walker + 56) ^ 1) & 1) && *(s16 *)(walker + 194) < 5) {
        if (*(f32 *)(walker + 144) + *(f32 *)(walker + 12) < height) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 1;
        }
    }
    if (*(s16 *)(walker + 192) != 0) {
        if (vec_angle_from_up(moby, walker + 80, 0) > *(f32 *)(walker + 16)) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 4;
        }
    }
    if (*(s32 *)(walker + 216) != -1 && *(s16 *)(walker + 192) != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && *(u8 *)(zone + 73) != 0 && *(u16 *)(zone + 74) != 0 &&
            ((*(u16 *)(zone + 74) >> *(s32 *)(walker + 216)) & 1)) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 0x200;
        }
    }
    position = moby + 16;
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_gravity_probe_ground(moby, walker);
        height = vec_distance(position, level_gravity_point);
    }
    if (height <= *(f32 *)(walker + 144) + 0.005f) {
        vec_moby_space_z(moby, walker + 160, 0);
        if (snap != 0) {
            moby_add_local_offset(moby, (f32 *)position, 0.0f, 0.0f, *(f32 *)(walker + 144) - height);
        }
        *(u16 *)(walker + 192) += 1;
        *(u16 *)(walker + 194) = 0;
    } else if (*(f32 *)(walker + 144) + *(f32 *)(walker + 12) <= height) {
        *(u16 *)(walker + 192) = 0;
        *(u16 *)(walker + 194) += 1;
    }
    goal_distance = vec_distance(position, goal);
    *(f32 *)(walker + 204) = goal_distance;
    if (goal_distance <= *(f32 *)(walker + 52)) {
        *(s32 *)(walker + 148) |= 0x80;
    }
    if (*(s32 *)(walker + 56) & 0x200) {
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
f32 walker_gravity_turn(u8 *moby, u8 *walker, f32 *direction, s32 frame) {
    V_0045CC18 vector;
    V_0045CC18 rotation[3];
    f32 turned;
    f32 turn;

    vector = *(V_0045CC18 *)direction;
    turn = moby_relative_yaw((s32)moby, &vector, frame);
    turned = 0.0f;
    angle_approach(&turned, walker + 0xB4, 0, turn, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), 3.1415927f);
    qzero(&vector);
    vector.v[2] = *(f32 *)(walker + 0xB4);
    mat3_from_euler_vu0(rotation, &vector);
    matrix_multiply(moby + 0xC0, moby + 0xC0, rotation);
    return fabs_asm(turn) - fabs_asm(*(f32 *)(walker + 0xB4));
}
/* localdecomp:end func_L01_0045CC18 */
