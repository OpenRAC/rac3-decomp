#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L24_0034ED28 */
#include "vu0.h"
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
__asm__(".extern D_L24_001DD3D4, 4");
__asm__(".extern D_L24_001DD3D8, 4");
__asm__(".extern D_L24_001DD3DC, 4");
__asm__(".extern D_L24_001DD3E0, 4");
__asm__(".extern D_L24_001DD3E4, 4");
__asm__(".extern D_L24_001DD3F0, 4");
__asm__(".extern D_L24_001DD4B8, 4");
extern f32 museum_hover_height_engine_off;
extern f32 museum_hover_height_engine_on;
extern f32 museum_hover_gravity;
extern f32 museum_hover_wall_probe_radius;
extern f32 museum_hover_wall_probe_height;
extern f32 museum_hover_max_speed;
extern f32 museum_hover_floor_spring;
extern struct CollisionResult collision_result;

/* Stores a + b (x, y, z) in d1 and returns the sum, loading a first. */
static __inline__ vu0_q vadd1_ab_34ED28(void *dest, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qr));
    return qr;
}

/* Stores a + b (x, y, z) in d1 and returns the sum, loading b first. */
static __inline__ vu0_q vadd1_ba_34ED28(void *dest, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qr));
    return qr;
}

/* Hover physics of the vehicle: moves it by its velocity, pushes it back up when it sinks below
   hover height, applies gravity and wall collisions, ticks the suspension quaternions and clamps
   it inside the level. Returns 1 when it touched the hover floor. */
s32 vehicle_hover_physics(struct Moby *moby) {
    struct Vehicle3Vars *pvars = moby->pvar;
    f32 position[4] __attribute__((aligned(16)));
    f32 horizontal_push[4] __attribute__((aligned(16)));
    f32 moved[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 floor_z;
    f32 hover_height;
    f32 probe_height;
    f32 probe_radius;
    s32 grounded = 0;

    *(vu0_q *)position = vadd1_ab_34ED28(&moby->position, &moby->position, &pvars->dest);
    hover_height = museum_hover_height_engine_off;
    hover_height = hover_height + (museum_hover_height_engine_on - hover_height) * pvars->scale;
    floor_z = raycast_down_height_front(&moby->position, 0, moby, 3.0f) + hover_height;
    vec_scale(&pvars->dest, &pvars->dest, pvars->scale);
    if (moby->position.z <= floor_z) {
        if (pvars->dest.z < 0.0f) {
            pvars->dest.z = 0.0f;
        }
        grounded = 1;
        pvars->dest.z = pvars->dest.z + (floor_z - moby->position.z) * (museum_hover_floor_spring * 1.2f);
        moby->position.z = floor_z;
    }
    probe_height = museum_hover_wall_probe_height;
    probe_radius = museum_hover_wall_probe_radius;
    pvars->dest.z = pvars->dest.z - museum_hover_gravity * 0.00040000002f;
    *(vu0_q *)position = *(vu0_q *)&moby->position;
    position[2] = position[2] + probe_height;
    if (coll_sphere_push(position, 0, moby, probe_radius) != 0) {
        if (moby->position.z < collision_result.pos.z) {
            if (collision_result.hit != 0 && collision_result.count < 0 && collision_result.unk_30.z > position[2]) {
                collision_result.unk_30.z = position[2];
            }
            collision_result.unk_30.z = collision_result.unk_30.z - museum_hover_wall_probe_height;
            vec_sub_ab(offset, &collision_result.unk_30, &moby->position);
            *(vu0_q *)moved = *(vu0_q *)offset;
            *(vu0_q *)horizontal_push = *(vu0_q *)offset;
            clamp_vector_length(horizontal_push, horizontal_push, (museum_hover_max_speed + museum_hover_max_speed) * 0.020000001f);
            horizontal_push[2] = 0.0f;
            *(vu0_q *)moved = vadd1_ba_34ED28(&pvars->dest, &pvars->dest, horizontal_push);
            *(vu0_q *)moved = vadd1_ab_34ED28(&moby->position, &moby->position, horizontal_push);
            if (moby->position.z <= floor_z) {
                moby->position.z = floor_z;
                grounded = 1;
            }
        }
    }
    quat_from_axis_rotation(pvars->unk_90, 2, pvars->yaw);
    quat_from_axis_rotation(pvars->unk_D0, 1, pvars->angle_x);
    if (moby->position.x < 10.0f) moby->position.x = 10.0f;
    if (1013.0f < moby->position.x) moby->position.x = 1013.0f;
    if (moby->position.y < 10.0f) moby->position.y = 10.0f;
    if (1013.0f < moby->position.y) moby->position.y = 1013.0f;
    if (moby->position.z < 10.0f) moby->position.z = 10.0f;
    if (1013.0f < moby->position.z) moby->position.z = 1013.0f;
    return grounded;
}
/* localdecomp:end func_L24_0034ED28 */
