#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034DE58 */
#include "vu0.h"
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
__asm__(".extern D_L24_001DD414_0034DE58, 4");
__asm__(".extern D_L24_001DD418_0034DE58, 4");
__asm__(".extern D_L24_001DD41C_0034DE58, 4");
__asm__(".extern D_L24_001DD420_0034DE58, 4");
__asm__(".extern D_L24_001DD424_0034DE58, 4");
__asm__(".extern D_L24_001DD430, 4");
__asm__(".extern D_L24_001DD4F8_0034DE58, 4");
extern f32 D_L24_001DD414_0034DE58;
extern f32 D_L24_001DD418_0034DE58;
extern f32 D_L24_001DD41C_0034DE58;
extern f32 D_L24_001DD420_0034DE58;
extern f32 D_L24_001DD424_0034DE58;
extern f32 museum_hover_max_speed_us;
extern f32 D_L24_001DD4F8_0034DE58;
typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20[8];
    f32 unk_28;
    u8 unk_2C[4];
    vu0_v4 unk_30;
} MuseumCollisionResult;
extern MuseumCollisionResult D_L24_001E8F40_0034DE58;

/* Stores a + b (x, y, z) in d1 and returns the sum, loading a first. */
static __inline__ vu0_q vadd1_ab_34ED28(void *d1, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d1) : "j"(qr));
    return qr;
}

/* Stores a + b (x, y, z) in d1 and returns the sum, loading b first. */
static __inline__ vu0_q vadd1_ba_34ED28(void *d1, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d1) : "j"(qr));
    return qr;
}

/* Hover physics of the vehicle: moves it by its velocity, pushes it back up when it sinks below
   hover height, applies gravity and wall collisions, ticks the suspension quaternions and clamps
   it inside the level. Returns 1 when it touched the hover floor. */
s32 vehicle_hover_physics_us(struct Moby *obj) {
    struct Vehicle3Vars *s = obj->pvar;
    f32 v[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 e[4] __attribute__((aligned(16)));
    f32 h;
    f32 k;
    f32 z;
    f32 w;
    s32 r = 0;

    *(vu0_q *)v = vadd1_ab_34ED28(&obj->position, &obj->position, &s->dest);
    k = D_L24_001DD414_0034DE58;
    k = k + (D_L24_001DD418_0034DE58 - k) * s->scale;
    h = raycast_down_height_us(&obj->position, 0, obj, 3.0f) + k;
    vec_scale_us(&s->dest, &s->dest, s->scale);
    if (obj->position.z <= h) {
        if (s->dest.z < 0.0f) {
            s->dest.z = 0.0f;
        }
        r = 1;
        s->dest.z = s->dest.z + (h - obj->position.z) * D_L24_001DD4F8_0034DE58;
        obj->position.z = h;
    }
    z = D_L24_001DD424_0034DE58;
    w = D_L24_001DD420_0034DE58;
    s->dest.z = s->dest.z - D_L24_001DD41C_0034DE58 * 0.00027777778f;
    *(vu0_q *)v = *(vu0_q *)&obj->position;
    v[2] = v[2] + z;
    if (coll_sphere_push(v, 0, obj, w) != 0) {
        if (obj->position.z < D_L24_001E8F40_0034DE58.unk_28) {
            if (D_L24_001E8F40_0034DE58.unk_18 != 0 && D_L24_001E8F40_0034DE58.unk_1C < 0 && D_L24_001E8F40_0034DE58.unk_30.z > v[2]) {
                D_L24_001E8F40_0034DE58.unk_30.z = v[2];
            }
            D_L24_001E8F40_0034DE58.unk_30.z = D_L24_001E8F40_0034DE58.unk_30.z - D_L24_001DD424_0034DE58;
            vec_sub_ab(e, &D_L24_001E8F40_0034DE58.unk_30, &obj->position);
            *(vu0_q *)t = *(vu0_q *)e;
            *(vu0_q *)d = *(vu0_q *)e;
            clamp_vector_length(d, d, (museum_hover_max_speed_us + museum_hover_max_speed_us) * 0.016666668f);
            d[2] = 0.0f;
            *(vu0_q *)t = vadd1_ba_34ED28(&s->dest, &s->dest, d);
            *(vu0_q *)t = vadd1_ab_34ED28(&obj->position, &obj->position, d);
            if (obj->position.z <= h) {
                obj->position.z = h;
                r = 1;
            }
        }
    }
    quat_from_axis_rotation_us(s->unk_90, 2, s->yaw);
    quat_from_axis_rotation_us(s->unk_D0, 1, s->angle_x);
    if (obj->position.x < 10.0f) obj->position.x = 10.0f;
    if (1013.0f < obj->position.x) obj->position.x = 1013.0f;
    if (obj->position.y < 10.0f) obj->position.y = 10.0f;
    if (1013.0f < obj->position.y) obj->position.y = 1013.0f;
    if (obj->position.z < 10.0f) obj->position.z = 10.0f;
    if (1013.0f < obj->position.z) obj->position.z = 1013.0f;
    return r;
}
/* localdecomp:end func_L24_0034DE58 */
