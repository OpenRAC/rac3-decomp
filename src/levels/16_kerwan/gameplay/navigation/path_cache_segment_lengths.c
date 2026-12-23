#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L16_003457F8 */
typedef struct PathVehicleMobyClass {
    u8 pad0[0x10];
    s32 i10;
    u8 pad14[0x30];
    u16 h44;
} PathVehicleMobyClass;

typedef struct M_003457F8 {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 b20;
    u8 pad21[3];
    PathVehicleMobyClass *p24;
    u8 pad28[8];
    union {
        long d;
        struct {
            u8 b30;
            u8 b31;
            u16 h32;
            u16 h34;
        } s;
    } u30;
    long d38;
    u8 pad40[0x28];
    void *p68;
    u8 pad6C[0x2C];
    s32 i98;
    u8 pad9C[0x54];
    vu0_v4 vF0;
} M_003457F8;

typedef struct T_003457F8 {
    u8 pad0[0x30];
    u8 v30[0x40];
    M_003457F8 *p70;
    u8 pad74[4];
    s32 i78;
} T_003457F8;

struct PathVehicleMoby;
extern u8 *path_table[];
__asm__(".extern D_L16_0021ED00, 16");
void path_vehicle_init(struct PathVehicleMoby *);
void path_vehicle_move(void *, s32);
void moby_update_bounds(void *);
void moby_record_motion(void *, void *, void *, void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);

/* Update of a vehicle that follows a path: mirrors its visibility onto its companion moby, sets
   it up, and while running moves it and applies the change in position and angles to what it
   carries. */
void path_vehicle_update(M_003457F8 *moby) {
    T_003457F8 *pvars = moby->p68;
    vu0_v4 old_pos;
    vu0_v4 old_rot;
    vu0_v4 delta;
    vu0_v4 *new_rot;

    if (pvars->p70 != 0) {
        if ((moby->u30.d & 0x104100000000LL) == 0x4100000000LL && moby->i98 == 0) {
            pvars->p70->u30.s.h34 |= 0x41;
            pvars->p70->u30.s.h34 &= 0xEFFF;
            pvars->p70->i98 = 0;
            moby_sounds_stop(pvars->p70, 1);
        } else {
            pvars->p70->u30.s.h34 &= 0xFFBE;
            pvars->p70->u30.s.h34 |= pvars->p70->p24->h44 & 0x1000;
            pvars->p70->i98 = pvars->p70->p24->i10;
        }
    }
    switch (moby->b20) {
    case 0:
        if (pvars->i78 == -1) {
            moby_remove(moby);
        } else {
            path_vehicle_init((struct PathVehicleMoby *)moby);
        }
        break;
    case 1:
        old_pos = moby->v10;
        old_rot = moby->vF0;
        new_rot = &moby->vF0;
        path_vehicle_move(moby, (s32)path_table[pvars->i78]);
        vec_sub_ba(&delta, &moby->v10, &old_pos);
        moby_record_motion(pvars->v30, &delta, &old_rot, new_rot);
        if (pvars->p70 != 0) {
            pvars->p70->v10 = moby->v10;
            pvars->p70->vF0 = moby->vF0;
            moby_update_bounds(pvars->p70);
        }
        break;
    }
}
/* localdecomp:end func_L16_003457F8 */

/* localdecomp:start func_L16_003459A0 */
typedef struct PathVehicleMoby {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0xC];
    f32 f2C;
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[4];
    long d38;
    u8 pad40[0x28];
    struct PathVehicleVars *p68;
    u8 pad6C[0x3E];
    s16 hAA;
    u8 padAC[0x44];
    vu0_q qF0;
} PathVehicleMoby;

typedef struct PathVehicleVars {
    u8 pad0[0x30];
    u8 v30[0x3C];
    s32 i6C;
    PathVehicleMoby *companion;
    u8 pad74[4];
    s32 path_index;
    u8 pad7C[4];
    f32 target_speed;
    s32 i84;
    s32 i88;
    u8 pad8C[4];
    vu0_q start_pos;
    vu0_q start_rot;
} PathVehicleVars;

extern f32 path_vehicle_min_speed;
__asm__(".extern D_L16_001DD184, 4");
extern f32 path_vehicle_scale;
__asm__(".extern D_L16_001DD1A0, 4");
extern u8 zero_vector;
extern PathVehicleMoby *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void moby_record_motion(void *, void *, void *, void *);
void path_cache_segment_lengths(s32);
void moby_set_state(void *, s32, s32);

/* Initializes the path vehicle: sets its starting speed, saves its start position and angles,
   spawns the class 0x1BB3 companion for class 0x1BB1, measures its path and enters state 2. */
void path_vehicle_init(PathVehicleMoby *moby) {
    PathVehicleVars *pvars;
    moby->b30 = 0xFF;
    pvars = moby->p68;
    pvars->i6C |= 3;
    moby->b30 = 0xFF;
    moby->h32 = 0x80;
    pvars->i88 = 0;
    pvars->target_speed = path_vehicle_min_speed;
    pvars->i84 = 0;
    pvars->start_pos = moby->q10;
    pvars->start_rot = moby->qF0;
    if (moby->hAA == 0x1BB1) {
        moby->f2C *= path_vehicle_scale;
        pvars->companion = moby_spawn(0x1BB3, 0);
        if (pvars->companion != 0) {
            pvars->companion->h32 = moby->h32;
            pvars->companion->b31 = moby->b31;
            pvars->companion->b30 = 0;
            pvars->companion->d38 = moby->d38;
            pvars->companion->f2C *= path_vehicle_scale;
            pvars->companion->q10 = moby->q10;
            pvars->companion->qF0 = moby->qF0;
            moby_update_bounds(pvars->companion);
        }
    }
    moby_record_motion(pvars->v30, &zero_vector, &moby->qF0, &moby->qF0);
    path_cache_segment_lengths(pvars->path_index);
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L16_003459A0 */

/* localdecomp:start func_L16_00345AD0 */
typedef int u128_t __attribute__((mode(TI)));

extern f32 vec_distance(void *, void *);
extern u8 *path_table[];
__asm__(".extern D_L16_0021ED00, 16");
extern f32 path_segment_lengths[];
__asm__(".extern D_L16_00278200, 16");
extern s32 path_cached_index;
__asm__(".extern D_L16_001DD1A4, 4");

/* Caches the length of each segment of a looped path (at most 256 points) unless that path is
   already cached. */
void path_cache_segment_lengths(s32 path_index) {
    u8 *path;
    s32 i;
    s32 j;
    u128_t from;
    u128_t to;

    if (path_index != path_cached_index) {
        path = path_table[path_index];
        if (*(s32 *)path < 0x101) {
            for (i = 0; i < *(s32 *)path; i++) {
                from = *(u128_t *)(path + i * 16 + 0x10);
                j = (i + 1) % *(s32 *)path;
                to = *(u128_t *)(path + j * 16 + 0x10);
                path_segment_lengths[i] = vec_distance(&from, &to);
            }
            path_cached_index = path_index;
        }
    }
}
/* localdecomp:end func_L16_00345AD0 */

/* localdecomp:start func_L16_00345BB0 */
extern f32 path_vehicle_min_speed;
__asm__(".extern D_L16_001DD184, 4");
extern u8 *moby_array;
__asm__(".extern D_L16_001E015C, 16");
extern f32 path_vehicle_max_speed;
__asm__(".extern D_L16_001DD188, 4");
extern f32 path_vehicle_acceleration;
__asm__(".extern D_L16_001DD18C, 4");
extern f32 path_vehicle_probe_distance;
__asm__(".extern D_L16_001DD190, 4");
extern f32 path_vehicle_turn_gap_per_offset;
__asm__(".extern D_L16_001DD194, 4");
extern f32 path_vehicle_turn_gap;
__asm__(".extern D_L16_001DD198, 4");
extern f32 path_vehicle_gap_bias;
__asm__(".extern D_L16_001DD19C, 4");
extern f32 angle_between(f32, f32);
extern f32 fast_sin(f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void vec_scale(void *, void *, f32);
f32 path_advance(s32, f32, f32, f32);
f32 path_retreat(s32, f32, f32, f32);
void path_point_offset(s32, void *, f32, f32);

/* Advances the vehicle along its path and places it between points ahead and behind. A follower
   keeps a gap behind its leader; a leader speeds up on straights and slows in turns. */
void path_vehicle_move(void *moby, s32 path) {
    u8 *vehicle = moby;
    u8 *pvars;
    u8 *leader;
    u8 *leader_pvars;
    vu0_v4 front;
    vu0_v4 back;
    vu0_v4 middle;
    f32 old_yaw;
    f32 turn_sine;
    f32 speed;
    f32 clamped;
    f32 straightness;
    f32 gap;
    f32 front_pos;
    f32 back_pos;

    pvars = *(u8 **)(vehicle + 0x68);
    if (*(s32 *)(pvars + 0x74) >= 0) {
        leader = moby_array + (*(s32 *)(pvars + 0x74) << 8);
        gap = *(f32 *)(pvars + 0x7C);
        leader_pvars = *(u8 **)(leader + 0x68);
        turn_sine = fast_sin(angle_between(*(f32 *)(vehicle + 0xF8), *(f32 *)(leader + 0xF8)));
        *(f32 *)(pvars + 0x88) = path_retreat(path, *(f32 *)(leader_pvars + 0x88),
            gap + (turn_sine * (path_vehicle_turn_gap_per_offset * *(f32 *)(pvars + 0x8C) + path_vehicle_turn_gap) + path_vehicle_gap_bias), *(f32 *)(pvars + 0x8C));
    } else {
        approach_float((f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x80), path_vehicle_acceleration);
        speed = *(f32 *)(pvars + 0x84);
        if (path_vehicle_max_speed < speed) {
            *(f32 *)(pvars + 0x84) = path_vehicle_max_speed;
        } else if (speed < path_vehicle_min_speed) {
            *(f32 *)(pvars + 0x84) = path_vehicle_min_speed;
        }
        *(f32 *)(pvars + 0x88) = path_advance(path, *(f32 *)(pvars + 0x88), *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x8C));
    }
    front_pos = path_advance(path, *(f32 *)(pvars + 0x88), path_vehicle_probe_distance, *(f32 *)(pvars + 0x8C));
    path_point_offset(path, &front, front_pos, *(f32 *)(pvars + 0x8C));
    back_pos = path_retreat(path, *(f32 *)(pvars + 0x88), path_vehicle_probe_distance, *(f32 *)(pvars + 0x8C));
    path_point_offset(path, &back, back_pos, *(f32 *)(pvars + 0x8C));
    vec_add_ab(&middle, &front, &back);
    vec_scale(&middle, &middle, 0.5f);
    *(f32 *)(pvars + 0x84) = vec_distance(vehicle + 0x10, &middle);
    *(u128_t *)(vehicle + 0x10) = *(u128_t *)&middle;
    old_yaw = *(f32 *)(vehicle + 0xF8);
    *(f32 *)(vehicle + 0xF8) = fast_atan2(front.x - back.x, front.y - back.y);
    straightness = 1.0f - fabs_asm(old_yaw - *(f32 *)(vehicle + 0xF8)) / 1.5707964f;
    clamped = (((straightness < 0.0f) ? 0.0f : straightness) > 1.0f) ? 1.0f : ((straightness < 0.0f) ? 0.0f : straightness);
    *(f32 *)(pvars + 0x80) = path_vehicle_min_speed + (path_vehicle_max_speed - path_vehicle_min_speed) * clamped;
}
/* localdecomp:end func_L16_00345BB0 */

/* localdecomp:start func_L16_00345DE8 */
extern f32 path_segment_lengths[];

/* Moves a path parameter (segment index plus fraction) forward by a distance, using the cached
   segment lengths. Returns the new parameter. */
f32 path_advance(s32 path, f32 position, f32 distance, f32 unused) {
    s32 point_count;
    s32 index;
    f32 fraction_left;
    f32 length;
    s32 next;
    f32 step;

    if (0.0f < distance) {
        point_count = *(s32 *)path;
        do {
            index = (s32)position;
            fraction_left = 1.0f - (position - cvtsw_asm(cvtws_asm(position)));
            length = path_segment_lengths[index];
            next = (index + 1) % point_count;
            step = distance / length;

            if (fraction_left < step) {
                distance = distance - fraction_left * length;
                position = (f32)next;
            } else {
                position = position + step;
                distance = 0.0f;
            }
        } while (0.0f < distance);
    }
    return position;
}
/* localdecomp:end func_L16_00345DE8 */

/* localdecomp:start func_L16_00345E98 */
/* Moves a path parameter back by a distance, using the cached segment lengths, and returns the
   new parameter. */
f32 path_retreat(s32 path, f32 position, f32 distance, f32 unused) {
    f32 fraction = position - cvtsw_asm(cvtws_asm(position));
    s32 index = (s32)position;

    while (distance > 0.0f) {
        f32 length = path_segment_lengths[index];
        f32 step = distance / length;
        if (fraction < step) {
            distance -= fraction * length;
            index--;
            if (index < 0) {
                index = *(s32 *)path - 1;
            }
            fraction = 1.0f;
            position = (f32)index;
        } else {
            position = (f32)index + (fraction - step);
            distance = 0.0f;
        }
    }
    return position;
}
/* localdecomp:end func_L16_00345E98 */

/* localdecomp:start func_L16_00345F50 */
/* Writes the point at a path parameter, offset sideways by a distance, interpolating between the
   two neighbouring offset points. */
void path_point_offset(s32 path_addr, void *out, f32 position, f32 side_offset) {
    extern void path_node_offset(void *, s32, void *, f32);
    extern void vec_scale(void *, void *, f32);
    s32 *path = (s32 *)path_addr;
    struct {
        vu0_v4 a;
        vu0_v4 b;
        vu0_v4 c;
    } l;
    s32 i = (s32)position;

    path_node_offset(path, (i + 1) % path[0], &l.a, side_offset);
    path_node_offset(path, i, &l.b, side_offset);
    vec_sub_ba(&l.c, &l.a, &l.b);
    vec_scale(&l.c, &l.c, position - cvtsw_asm(cvtws_asm(position)));
    vec_add_ab(out, &l.b, &l.c);
}
/* localdecomp:end func_L16_00345F50 */

/* localdecomp:start func_L16_00346010 */

extern void vec3_cross(float *, float *, float *);
extern void vec_set_length(float, float *, float *);

/* Writes path point `index` moved sideways, level with the ground and at right angles to the
   line between its neighbors. */
void path_node_offset(void *path, s32 index, void *out, f32 side_offset) {
    s32 point_count;
    vu0_v4 cur, prev, next, tangent, up, offset;

    point_count = *(s32 *)path;
    cur = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * (index % point_count));
    prev = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * ((index + point_count - 1) % point_count));
    next = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * ((index + 1) % point_count));
    vec_sub_ba(&tangent, &next, &prev);
    *(u128_t *)&up = 0;
    up.z = 1.0f;
    vec3_cross((float *)&offset, (float *)&up, (float *)&tangent);
    vec_set_length(side_offset, (float *)&offset, (float *)&offset);
    vec_add_ab(out, &cur, &offset);
}
/* localdecomp:end func_L16_00346010 */

/* localdecomp:start func_L16_00346100 */
extern u8 *moby_array;
__asm__(".extern D_L16_001E015C, 16");
__asm__(".extern D_L16_0021ED00, 16");
extern u8 zero_vector;
__asm__(".extern D_L16_001D66B0, 16");
void path_vehicle_set_running(u8 *, s32);
void path_vehicle_move(void *, s32);
void moby_update_bounds(void *);
void moby_set_state(void *, s32, s32);
void moby_record_motion(void *, void *, void *, void *);

/* Starts or resets a path vehicle and, first, the leader it follows: non-zero places it on its
   path and runs it; zero returns it and its companion to the start. */
void path_vehicle_set_running(u8 *moby, s32 start) {
    u8 *pvars;
    s32 leader_index;
    u8 *rotation;

    pvars = *(u8 **)(moby + 0x68);
    leader_index = *(s32 *)(pvars + 0x74);
    if (leader_index >= 0) {
        path_vehicle_set_running(moby_array + (leader_index << 8), start);
    }
    if (start != 0) {
        path_vehicle_move(moby, path_table[*(s32 *)(pvars + 0x78)]);
        moby_set_state(moby, 1, -1);
    } else {
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x90);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(pvars + 0xA0);
        moby_update_bounds(moby);
        if (*(u8 **)(pvars + 0x70) != 0) {
            *(u128_t *)(*(u8 **)(pvars + 0x70) + 0x10) = *(u128_t *)(moby + 0x10);
            *(u128_t *)(*(u8 **)(pvars + 0x70) + 0xF0) = *(u128_t *)(moby + 0xF0);
            moby_update_bounds(*(u8 **)(pvars + 0x70));
        }
        moby_set_state(moby, 2, -1);
    }
    rotation = moby + 0xF0;
    moby_record_motion(pvars + 0x30, &zero_vector, rotation, rotation);
}
/* localdecomp:end func_L16_00346100 */
