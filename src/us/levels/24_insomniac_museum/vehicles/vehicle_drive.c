#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"
extern vu0_q D_L24_001E21A0_0034E2D8;

/* localdecomp:start func_L24_0034E2D8 */
#include "vu0.h"
extern void vec_scale_us(f32 *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void func_L01_0040C1F8(void *, void *, f32);
extern s32 vehicle_hover_physics_us(struct Moby *);
extern void vehicle_camera_update_us(void *, s32);
extern u8 *hero_pad_us;
__asm__(".extern D_L24_001DD430, 4");
__asm__(".extern D_L24_001DD434, 4");
__asm__(".extern D_L24_001DD438_0034E2D8, 4");
__asm__(".extern D_L24_001DD43C_0034E2D8, 4");
__asm__(".extern D_L24_001DD440_0034E2D8, 4");
__asm__(".extern D_L24_001DD444_0034E2D8, 4");
__asm__(".extern D_L24_001DD448_0034E2D8, 4");
__asm__(".extern D_L24_001DD44C, 4");
__asm__(".extern D_L24_001DD450_0034E2D8, 4");
__asm__(".extern D_L24_001DD454_0034E2D8, 4");
__asm__(".extern D_L24_001DD458_0034E2D8, 4");
__asm__(".extern D_L24_001DD45C_0034E2D8, 4");
__asm__(".extern D_L24_001DD4FC_0034E2D8, 4");
__asm__(".extern D_L24_001DD500_0034E2D8, 4");
extern f32 museum_hover_max_speed_us;
extern f32 museum_hover_side_accel_us;
extern f32 D_L24_001DD438_0034E2D8;
extern f32 D_L24_001DD43C_0034E2D8;
extern f32 D_L24_001DD440_0034E2D8;
extern f32 D_L24_001DD444_0034E2D8;
extern f32 D_L24_001DD448_0034E2D8;
extern f32 museum_hover_turn_max_speed_us;
extern f32 D_L24_001DD450_0034E2D8;
extern f32 D_L24_001DD454_0034E2D8;
extern f32 D_L24_001DD458_0034E2D8;
extern f32 D_L24_001DD45C_0034E2D8;
extern f32 D_L24_001DD4FC_0034E2D8;
extern f32 D_L24_001DD500_0034E2D8;


/* Stores a + b (x, y, z) in both d1 and d2. */
static __inline__ void vadd2_34F1B8(void *d1, void *d2, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d1) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d2) : "j"(qr));
}

/* Drives the vehicle from the pad: the sticks give thrust, turn rate and camera pitch (ignored
   while the camera watches another moby), then it moves with friction and hover physics and
   updates the camera. Returns whether it is grounded. */
s32 vehicle_drive_us(struct Moby *o) {
    struct Moby *obj = o;
    struct Vehicle3Vars *s = obj->pvar;
    f32 v[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 z;
    f32 yaw;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 turn;
    u8 *m;
    struct Pad *h;
    s32 r;

    s->rate = s->rate * D_L24_001DD450_0034E2D8;
    s->yaw_speed = s->yaw_speed * D_L24_001DD454_0034E2D8;
    z = s->dest.z * D_L24_001DD45C_0034E2D8;
    c = 0.0f;
    vec_scale_us(&s->dest.x, &s->dest.x, D_L24_001DD458_0034E2D8);
    s->dest.z = z;
    a = 0.0f;
    b = 0.0f;
    d = 0.0f;
    m = s->watched;
    if (m == 0 || m[0x20] == 0xFE || m[0x20] == 0xFD) {
        s->watched = 0;
        h = (struct Pad *)hero_pad_us;
        d = -h->analog[3];
        c = -h->analog[2];
        b = -(h->analog[1] - 0.25f);
        a = h->analog[0];
        c *= museum_hover_side_accel_us * 0.00027777778f;
        d *= D_L24_001DD438_0034E2D8 * 0.00027777778f;
        a *= D_L24_001DD448_0034E2D8 * DEG_TO_RAD(1.0f) * 0.00027777778f;
    }
    yaw = fast_atan2_us(s->dest.x, s->dest.y);
    s->yaw_speed = angle_add_us(s->yaw_speed, a);
    turn = 0.0f;
    if (b < 0.0f) {
        turn = D_L24_001DD4FC_0034E2D8 * DEG_TO_RAD(1.0f) * b;
    } else if (0.0f < b) {
        turn = D_L24_001DD500_0034E2D8 * DEG_TO_RAD(1.0f) * b;
    }
    angle_approach(&s->angle_x, s->rate2, 0, turn, D_L24_001DD43C_0034E2D8 * DEG_TO_RAD(1.0f) * 0.00027777778f, D_L24_001DD43C_0034E2D8 * DEG_TO_RAD(1.0f) * 0.00027777778f, D_L24_001DD444_0034E2D8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    {
        f32 lim = museum_hover_turn_max_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        if (lim < s->yaw_speed) {
            s->yaw_speed = lim;
        } else if (s->yaw_speed < -lim) {
            s->yaw_speed = -lim;
        }
    }
    moby_yaw_turn_towards(obj, &s->rate, yaw, D_L24_001DD43C_0034E2D8 * DEG_TO_RAD(1.0f) * 0.00027777778f, D_L24_001DD440_0034E2D8, D_L24_001DD444_0034E2D8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    s->yaw = angle_add_us(s->yaw, s->yaw_speed);
    s->yaw = angle_sub_us(s->yaw, s->rate);
    v[0] = d;
    v[1] = c;
    v[2] = 0.0f;
    vec_rotate_by_matrix_us(v, v, &D_L24_001E21A0_0034E2D8);
    v[2] = 0.0f;
    vadd2_34F1B8(&s->dest.x, t, &s->dest.x, v);
    func_L01_0040C1F8(&s->dest.x, &s->dest.x, museum_hover_max_speed_us * NTSC_FRAME_TIME);
    vadd2_34F1B8(&obj->position, t, &obj->position, &s->dest.x);
    r = vehicle_hover_physics_us(obj);
    vehicle_camera_update_us(obj, 0);
    return r;
}
/* localdecomp:end func_L24_0034E2D8 */
