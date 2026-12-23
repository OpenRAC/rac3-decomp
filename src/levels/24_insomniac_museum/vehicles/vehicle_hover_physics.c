#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0034ED28 */
#include "vu0.h"
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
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
typedef struct {
    u8 p0[0x18];
    s32 x18;
    s32 x1C;
    u8 p20[8];
    f32 x28;
    u8 p2C[4];
    vu0_v4 x30;
} MuseumCollisionResult;
extern MuseumCollisionResult collision_result;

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
s32 vehicle_hover_physics(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 position[4] __attribute__((aligned(16)));
    f32 horizontal_push[4] __attribute__((aligned(16)));
    f32 moved[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 floor_z;
    f32 hover_height;
    f32 probe_height;
    f32 probe_radius;
    s32 grounded = 0;

    *(vu0_q *)position = vadd1_ab_34ED28(moby + 0x10, moby + 0x10, pvars + 0x100);
    hover_height = museum_hover_height_engine_off;
    hover_height = hover_height + (museum_hover_height_engine_on - hover_height) * *(f32 *)(pvars + 0x154);
    floor_z = raycast_down_height_front(moby + 0x10, 0, moby, 3.0f) + hover_height;
    vec_scale(pvars + 0x100, pvars + 0x100, *(f32 *)(pvars + 0x154));
    if (*(f32 *)(moby + 0x18) <= floor_z) {
        if (*(f32 *)(pvars + 0x108) < 0.0f) {
            *(f32 *)(pvars + 0x108) = 0.0f;
        }
        grounded = 1;
        *(f32 *)(pvars + 0x108) = *(f32 *)(pvars + 0x108) + (floor_z - *(f32 *)(moby + 0x18)) * (museum_hover_floor_spring * 1.2f);
        *(f32 *)(moby + 0x18) = floor_z;
    }
    probe_height = museum_hover_wall_probe_height;
    probe_radius = museum_hover_wall_probe_radius;
    *(f32 *)(pvars + 0x108) = *(f32 *)(pvars + 0x108) - museum_hover_gravity * 0.00040000002f;
    *(vu0_q *)position = *(vu0_q *)(moby + 0x10);
    position[2] = position[2] + probe_height;
    if (coll_sphere_push(position, 0, moby, probe_radius) != 0) {
        if (*(f32 *)(moby + 0x18) < collision_result.x28) {
            if (collision_result.x18 != 0 && collision_result.x1C < 0 && collision_result.x30.z > position[2]) {
                collision_result.x30.z = position[2];
            }
            collision_result.x30.z = collision_result.x30.z - museum_hover_wall_probe_height;
            vec_sub_ab(offset, &collision_result.x30, moby + 0x10);
            *(vu0_q *)moved = *(vu0_q *)offset;
            *(vu0_q *)horizontal_push = *(vu0_q *)offset;
            clamp_vector_length(horizontal_push, horizontal_push, (museum_hover_max_speed + museum_hover_max_speed) * 0.020000001f);
            horizontal_push[2] = 0.0f;
            *(vu0_q *)moved = vadd1_ba_34ED28(pvars + 0x100, pvars + 0x100, horizontal_push);
            *(vu0_q *)moved = vadd1_ab_34ED28(moby + 0x10, moby + 0x10, horizontal_push);
            if (*(f32 *)(moby + 0x18) <= floor_z) {
                *(f32 *)(moby + 0x18) = floor_z;
                grounded = 1;
            }
        }
    }
    quat_from_axis_rotation(pvars + 0x90, 2, *(f32 *)(pvars + 0x140));
    quat_from_axis_rotation(pvars + 0xD0, 1, *(f32 *)(pvars + 0x148));
    if (*(f32 *)(moby + 0x10) < 10.0f) *(f32 *)(moby + 0x10) = 10.0f;
    if (1013.0f < *(f32 *)(moby + 0x10)) *(f32 *)(moby + 0x10) = 1013.0f;
    if (*(f32 *)(moby + 0x14) < 10.0f) *(f32 *)(moby + 0x14) = 10.0f;
    if (1013.0f < *(f32 *)(moby + 0x14)) *(f32 *)(moby + 0x14) = 1013.0f;
    if (*(f32 *)(moby + 0x18) < 10.0f) *(f32 *)(moby + 0x18) = 10.0f;
    if (1013.0f < *(f32 *)(moby + 0x18)) *(f32 *)(moby + 0x18) = 1013.0f;
    return grounded;
}
/* localdecomp:end func_L24_0034ED28 */
