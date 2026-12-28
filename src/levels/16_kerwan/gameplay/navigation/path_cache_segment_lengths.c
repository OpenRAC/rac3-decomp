#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L16_003457F8 */
typedef struct PathVehicleMobyClass {
    u8 pad0[0x10];
    s32 unk_10;
    u8 pad14[0x30];
    u16 unk_44;
} PathVehicleMobyClass;

typedef struct M_003457F8 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    PathVehicleMobyClass *unk_24;
    u8 pad28[8];
    union {
        long d;
        struct {
            u8 b30;
            u8 b31;
            u16 h32;
            u16 h34;
        } s;
    } unk_30;
    long unk_38;
    u8 pad40[0x28];
    void *pvars;
    u8 pad6C[0x2C];
    s32 unk_98;
    u8 pad9C[0x54];
    vu0_v4 rot;
} M_003457F8;

typedef struct T_003457F8 {
    u8 pad0[0x30];
    u8 unk_30[0x40];
    M_003457F8 *unk_70;
    u8 pad74[4];
    s32 path_index;
} T_003457F8;

struct PathVehicleMoby;
extern u8 *path_table[];
__asm__(".extern D_L16_0021ED00, 16");
void path_vehicle_init(struct Moby *);
void path_vehicle_move(void *, s32);
void moby_update_bounds(void *);
void moby_record_motion(void *, void *, void *, void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);

/* Update of a vehicle that follows a path: mirrors its visibility onto its companion moby, sets
   it up, and while running moves it and applies the change in position and angles to what it
   carries. */
void path_vehicle_update(M_003457F8 *moby) {
    T_003457F8 *pvars = moby->pvars;
    vu0_v4 old_pos;
    vu0_v4 old_rot;
    vu0_v4 delta;
    vu0_v4 *new_rot;

    if (pvars->unk_70 != 0) {
        if ((moby->unk_30.d & 0x104100000000LL) == 0x4100000000LL && moby->unk_98 == 0) {
            pvars->unk_70->unk_30.s.h34 |= 0x41;
            pvars->unk_70->unk_30.s.h34 &= 0xEFFF;
            pvars->unk_70->unk_98 = 0;
            moby_sounds_stop(pvars->unk_70, 1);
        } else {
            pvars->unk_70->unk_30.s.h34 &= 0xFFBE;
            pvars->unk_70->unk_30.s.h34 |= pvars->unk_70->unk_24->unk_44 & 0x1000;
            pvars->unk_70->unk_98 = pvars->unk_70->unk_24->unk_10;
        }
    }
    switch (moby->state) {
    case 0:
        if (pvars->path_index == -1) {
            moby_remove(moby);
        } else {
            path_vehicle_init((struct PathVehicleMoby *)moby);
        }
        break;
    case 1:
        old_pos = moby->pos;
        old_rot = moby->rot;
        new_rot = &moby->rot;
        path_vehicle_move(moby, (s32)path_table[pvars->path_index]);
        vec_sub_ba(&delta, &moby->pos, &old_pos);
        moby_record_motion(pvars->unk_30, &delta, &old_rot, new_rot);
        if (pvars->unk_70 != 0) {
            pvars->unk_70->pos = moby->pos;
            pvars->unk_70->rot = moby->rot;
            moby_update_bounds(pvars->unk_70);
        }
        break;
    }
}
/* localdecomp:end func_L16_003457F8 */

/* localdecomp:start func_L16_003459A0 */
typedef struct PathVehicleMoby {
    u8 pad0[0x10];
    vu0_q start_pos;
    u8 pad20[0xC];
    f32 scale;
    u8 update_dist;
    u8 in_view;
    u16 draw_dist;
    u8 pad34[4];
    long light;
    u8 pad40[0x28];
    struct PathVehicleVarsLocal *pvars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0x44];
    vu0_q rotation;
} PathVehicleMoby;

typedef struct PathVehicleVarsLocal {
    u8 pad0[0x30];
    u8 unk_30[0x3C];
    s32 unk_6C;
    PathVehicleMoby *companion;
    u8 pad74[4];
    s32 path_index;
    u8 pad7C[4];
    f32 target_speed;
    s32 unk_84;
    s32 unk_88;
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
void path_vehicle_init(struct Moby *moby) {
    PathVehicleVars *pvars;
    moby->update_dist = 0xFF;
    pvars = moby->pvar;
    pvars->unk_6C |= 3;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x80;
    pvars->unk_88 = 0;
    pvars->target_speed = path_vehicle_min_speed;
    pvars->unk_84 = 0;
    pvars->start_pos = *(vu0_q *)&moby->position;
    pvars->start_rot = *(vu0_q *)&moby->rotation;
    if (moby->oclass == 0x1BB1) {
        moby->scale *= path_vehicle_scale;
        pvars->companion = moby_spawn(0x1BB3, 0);
        if (pvars->companion != 0) {
            pvars->companion->draw_dist = moby->draw_dist;
            pvars->companion->in_view = moby->in_view;
            pvars->companion->update_dist = 0;
            pvars->companion->light = moby->light;
            pvars->companion->scale *= path_vehicle_scale;
            pvars->companion->start_pos = *(vu0_q *)&moby->position;
            pvars->companion->rotation = *(vu0_q *)&moby->rotation;
            moby_update_bounds(pvars->companion);
        }
    }
    moby_record_motion(pvars->unk_30, &zero_vector, &moby->rotation, &moby->rotation);
    path_cache_segment_lengths(pvars->path_index);
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L16_003459A0 */

/* localdecomp:start func_L16_00345AD0 */

extern f32 vec_distance(void *, void *);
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
    vu0_q from;
    vu0_q to;

    if (path_index != path_cached_index) {
        path = path_table[path_index];
        if (*(s32 *)path < 0x101) {
            for (i = 0; i < *(s32 *)path; i++) {
                from = ((vu0_q *)path)[i + 1];
                j = (i + 1) % *(s32 *)path;
                to = ((vu0_q *)path)[j + 1];
                path_segment_lengths[i] = vec_distance(&from, &to);
            }
            path_cached_index = path_index;
        }
    }
}
/* localdecomp:end func_L16_00345AD0 */

/* localdecomp:start func_L16_00345BB0 */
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
extern f32 fast_atan2(f32, f32);
extern void vec_scale(void *, void *, f32);
f32 path_advance(s32, f32, f32, f32);
f32 path_retreat(s32, f32, f32, f32);
void path_point_offset(s32, void *, f32, f32);

/* Advances the vehicle along its path and places it between points ahead and behind. A follower
   keeps a gap behind its leader; a leader speeds up on straights and slows in turns. */
void path_vehicle_move(void *moby, s32 path) {
    struct Moby *vehicle = moby;
    struct PathVehicleVars *pvars;
    struct Moby *leader;
    struct PathVehicleVars *leader_pvars;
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

    pvars = vehicle->pvar;
    if (pvars->unk_74 >= 0) {
        leader = moby_array + (pvars->unk_74 << 8);
        gap = pvars->gap;
        leader_pvars = leader->pvar;
        turn_sine = fast_sin(angle_between(vehicle->rotation.z, leader->rotation.z));
        pvars->position = path_retreat(path, leader_pvars->position,
            gap + (turn_sine * (path_vehicle_turn_gap_per_offset * pvars->side_offset + path_vehicle_turn_gap) + path_vehicle_gap_bias), pvars->side_offset);
    } else {
        approach_float(&pvars->distance, pvars->target, path_vehicle_acceleration);
        speed = pvars->distance;
        if (path_vehicle_max_speed < speed) {
            pvars->distance = path_vehicle_max_speed;
        } else if (speed < path_vehicle_min_speed) {
            pvars->distance = path_vehicle_min_speed;
        }
        pvars->position = path_advance(path, pvars->position, pvars->distance, pvars->side_offset);
    }
    front_pos = path_advance(path, pvars->position, path_vehicle_probe_distance, pvars->side_offset);
    path_point_offset(path, &front, front_pos, pvars->side_offset);
    back_pos = path_retreat(path, pvars->position, path_vehicle_probe_distance, pvars->side_offset);
    path_point_offset(path, &back, back_pos, pvars->side_offset);
    vec_add_ab(&middle, &front, &back);
    vec_scale(&middle, &middle, 0.5f);
    pvars->distance = vec_distance(&vehicle->position, &middle);
    vehicle->position = middle;
    old_yaw = vehicle->rotation.z;
    vehicle->rotation.z = fast_atan2(front.x - back.x, front.y - back.y);
    straightness = 1.0f - fabs_asm(old_yaw - vehicle->rotation.z) / DEG_TO_RAD(90.0f);
    clamped = (((straightness < 0.0f) ? 0.0f : straightness) > 1.0f) ? 1.0f : ((straightness < 0.0f) ? 0.0f : straightness);
    pvars->target = path_vehicle_min_speed + (path_vehicle_max_speed - path_vehicle_min_speed) * clamped;
}
/* localdecomp:end func_L16_00345BB0 */

/* localdecomp:start func_L16_00345DE8 */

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
    cur = ((vu0_v4 *)path)[index % point_count + 1];
    prev = ((vu0_v4 *)path)[(index + point_count - 1) % point_count + 1];
    next = ((vu0_v4 *)path)[(index + 1) % point_count + 1];
    vec_sub_ba(&tangent, &next, &prev);
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    vec3_cross((float *)&offset, (float *)&up, (float *)&tangent);
    vec_set_length(side_offset, (float *)&offset, (float *)&offset);
    vec_add_ab(out, &cur, &offset);
}
/* localdecomp:end func_L16_00346010 */

/* localdecomp:start func_L16_00346100 */
__asm__(".extern D_L16_001E015C, 16");
__asm__(".extern D_L16_0021ED00, 16");

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} PathVehicleSetRunningVarsUnk70;

__asm__(".extern D_L16_001D66B0, 16");
void path_vehicle_set_running(struct Moby *, s32);
void path_vehicle_move(void *, s32);
void moby_update_bounds(void *);
void moby_set_state(void *, s32, s32);
void moby_record_motion(void *, void *, void *, void *);

/* Starts or resets a path vehicle and, first, the leader it follows: non-zero places it on its
   path and runs it; zero returns it and its companion to the start. */
void path_vehicle_set_running(struct Moby *moby, s32 start) {
    struct PathVehicleSetRunningVars *pvars;
    s32 leader_index;
    u8 *rotation;

    pvars = moby->pvar;
    leader_index = pvars->leader_index;
    if (leader_index >= 0) {
        path_vehicle_set_running(moby_array + (leader_index << 8), start);
    }
    if (start != 0) {
        path_vehicle_move(moby, path_table[pvars->path_index]);
        moby_set_state(moby, 1, -1);
    } else {
        moby->position = pvars->position;
        moby->rotation = pvars->rotation;
        moby_update_bounds(moby);
        if (pvars->unk_70 != 0) {
            ((PathVehicleSetRunningVarsUnk70 *)pvars->unk_70)->unk_10 = *(vu0_q *)&moby->position;
            ((PathVehicleSetRunningVarsUnk70 *)pvars->unk_70)->unk_F0 = *(vu0_q *)&moby->rotation;
            moby_update_bounds(pvars->unk_70);
        }
        moby_set_state(moby, 2, -1);
    }
    rotation = &moby->rotation;
    moby_record_motion(pvars->unk_30, &zero_vector, rotation, rotation);
}
/* localdecomp:end func_L16_00346100 */
