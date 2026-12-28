#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/vehicles_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L24_0034D870 */
#include "vu0.h"
__asm__(".extern D_L24_001DD460_0034D870, 4");
__asm__(".extern D_L24_001DD464_0034D870, 4");
__asm__(".extern D_L24_001DD468_0034D870, 4");
__asm__(".extern D_L24_001DD46C_0034D870, 4");
__asm__(".extern D_L24_001DD478_0034D870, 4");
__asm__(".extern D_L24_001DD47C_0034D870, 4");
__asm__(".extern D_L24_001DD480_0034D870, 4");
__asm__(".extern D_L24_001DD484_0034D870, 4");
__asm__(".extern D_L24_001DD488_0034D870, 4");
__asm__(".extern D_L24_001DD490, 4");
__asm__(".extern D_L24_001DD494, 4");
__asm__(".extern D_L24_001DD498_0034D870, 4");
__asm__(".extern D_L24_001DD49C_0034D870, 4");
__asm__(".extern D_L24_001DD4A0_0034D870, 4");
__asm__(".extern D_L24_001DD4A4_0034D870, 4");
__asm__(".extern D_L24_001DD4A8_0034D870, 4");
__asm__(".extern D_L24_001DD4AC, 4");
__asm__(".extern D_L24_001DD4B0_0034D870, 4");
__asm__(".extern D_L24_001DD4E8_0034D870, 4");
__asm__(".extern D_001D52FC, 4");
extern f32 D_L24_001DD460_0034D870;
extern f32 D_L24_001DD464_0034D870;
extern f32 D_L24_001DD468_0034D870;
extern f32 D_L24_001DD46C_0034D870;
extern f32 D_L24_001DD478_0034D870;
extern f32 D_L24_001DD47C_0034D870;
extern f32 D_L24_001DD480_0034D870;
extern f32 D_L24_001DD484_0034D870;
extern f32 D_L24_001DD488_0034D870;
extern f32 D_L24_001DD490;
extern f32 D_L24_001DD494;
extern f32 D_L24_001DD498_0034D870;
extern f32 D_L24_001DD49C_0034D870;
extern f32 D_L24_001DD4A0_0034D870;
extern f32 D_L24_001DD4A4_0034D870;
extern f32 D_L24_001DD4A8_0034D870;
extern f32 vehicle_camera_aim_follow_gain_us;
extern f32 D_L24_001DD4B0_0034D870;
extern s32 D_L24_001DD4E8_0034D870;
extern struct Pad *hero_pad_us;
extern u8 D_L24_001E2200_0034D870[];
extern vu0_v4 D_L24_001E2180_0034D870;
extern void camera_volume_remove(s32, s32);
extern f32 angle_add_us(f32, f32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_tuning(s32, f32, f32, f32, f32, f32, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void vec_scale_us(f32 *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_icon(void *, void *, s32, s32, s32, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void camera_end_current(s32, s32);
extern s32 camera_volume_add_us(s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);


/* d = a + b (b loaded first) and the value: the result is stored to d from its VU0 register and returned */
static __inline__ vu0_q vaddto_q_34E6F8(void *d, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(r));
    return r;
}

/* d = a - b (a loaded first) and the value */
static __inline__ vu0_q vsubto_q_34E6F8(void *d, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(r));
    return r;
}

/* Camera of the hover vehicle. It follows the moby at pvars+0x1A0 while that is alive, looks
   toward the aimed landing point while one is shown, and otherwise keeps a chase camera behind
   the vehicle; a nonzero force resets the scripted camera. */
void vehicle_camera_update_us(struct Moby *obj, s32 force) {
    struct VehicleCameraVars *s = obj->pvar;
    u8 *t = s->watched;
    VehicleCameraVector a;
    VehicleCameraVector b;
    VehicleCameraVector c;
    vu0_v4 d;
    vu0_v4 e;
    VehicleCameraVector r;
    vu0_v4 y;
    vu0_v4 k;
    f32 f;
    f32 g;
    VehicleCameraUpdateVolume *cam;

    if (t != 0 && t[0x20] != 0xFE && t[0x20] != 0xFD) {
        if (s->volume != 0) {
            camera_volume_remove(0, s->volume);
            force = 1;
            s->volume = 0;
            s->unk_190 = s->unk_170;
        }
        qzero(&a);
        qzero(&b);
        a.v = ((VehicleCameraVarsWatched *)s->watched)->unk_10;
        a.v.z += D_L24_001DD4B0_0034D870;
        b.v.z = angle_add_us(obj->rotation.z, s->angle);
        b.v.y = 1.5707964f;
        if (force != 0) {
            camera_scripted_set(0, D_L24_001E2200_0034D870, D_L24_001E2200_0034D870 + 0x10, 3, 120, 0);
        }
        camera_scripted_set_tuning(0, D_L24_001DD490, D_L24_001DD494 * 0.00027777778f, D_L24_001DD498_0034D870 * NTSC_FRAME_TIME,
                          D_L24_001DD49C_0034D870, D_L24_001DD4A0_0034D870 * DEG_TO_RAD(1.0f) * 0.00027777778f,
                          D_L24_001DD4A4_0034D870 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        camera_scripted_set_position(0, &a);
        camera_scripted_set_angles(0, &b);
        return;
    }
    if (s->unk_1A4 != 0 && !(hero_pad_us->pressed & 0x81)) {
        if (s->volume != 0) {
            camera_volume_remove(0, s->volume);
            force = 1;
            s->volume = 0;
            s->unk_190 = s->unk_170;
        }
        vec_sub_ab(&a, &s->unk_170, &s->unk_190);
        vec_scale_us((f32 *)&a, &a, vehicle_camera_aim_follow_gain_us);
        clamp_vector_length(&a, &a, D_L24_001DD4A8_0034D870 * NTSC_FRAME_TIME);
        vec_add_ba(&s->unk_190, &s->unk_190, &a);
        qzero(&b);
        qzero(&a);
        qzero(&d);
        qzero(&e);
        dir_from_angles_us(&d, -D_L24_001DD464_0034D870, angle_add_us(obj->rotation.z, s->angle),
                      -s->unk_148 * D_L24_001DD478_0034D870);
        if (d.z < -D_L24_001DD47C_0034D870) {
            d.z = -D_L24_001DD47C_0034D870;
        }
        e.z = D_L24_001DD47C_0034D870;
        vec_add_ab(&y, &obj->position, &e);
        r.v = a.v = y;
        r.q = vaddto_q_34E6F8(&a, &a, &d);
        vec_set_length_us(&e, &e, D_L24_001DD484_0034D870);
        vec_add_ba(&y, &s->unk_190, &e);
        r.v = c.v = y;
        r.q = vsubto_q_34E6F8(&c, &c, &a);
        particle_spawn_icon(&a, obj, 1, 0x80208020, 0x7F, 5, 0xFF, 1.0f);
        b.v.z = fast_atan2_us(c.v.x, c.v.y);
        b.v.y = -fast_atan2_us(vec_length_xy_us(&c), c.v.z);
        if (force != 0) {
            camera_scripted_set(0, D_L24_001E2200_0034D870, D_L24_001E2200_0034D870 + 0x10, 3, 120, 0);
        }
        camera_scripted_set_tuning(0, D_L24_001DD490, D_L24_001DD494 * 0.00027777778f, D_L24_001DD498_0034D870 * NTSC_FRAME_TIME,
                          D_L24_001DD49C_0034D870, D_L24_001DD4A0_0034D870 * DEG_TO_RAD(1.0f) * 0.00027777778f,
                          D_L24_001DD4A4_0034D870 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        camera_scripted_set_position(0, &a);
        camera_scripted_set_angles(0, &b);
        return;
    }
    if (s->volume == 0) {
        camera_end_current(0, 2);
        s->volume = camera_volume_add_us(0, 5);
        if (s->volume == 0) {
            return;
        }
    }
    ((VehicleCameraVolume *)s->volume)->unk_00 = D_L24_001DD468_0034D870;
    ((VehicleCameraVolume *)s->volume)->unk_34 = D_L24_001DD4E8_0034D870;
    ((VehicleCameraVolume *)s->volume)->unk_1E = 1;
    ((VehicleCameraVolume *)s->volume)->unk_18 = 1;
    ((VehicleCameraVolume *)s->volume)->unk_1A = 1;
    ((VehicleCameraVolume *)s->volume)->unk_08 = D_L24_001DD480_0034D870;
    ((VehicleCameraVolume *)s->volume)->unk_0C = D_L24_001DD46C_0034D870;
    f = angle_add_us(angle_add_us(obj->rotation.z, s->angle),
                      s->unk_144 * (D_L24_001DD488_0034D870));
    a.v.x = fast_cos_us(f) * D_L24_001DD460_0034D870;
    g = fast_sin_us(f);
    vec_copy(&k, &D_L24_001E2180_0034D870);
    a.v.y = g * D_L24_001DD460_0034D870;
    a.v.z = 0.0f;
    b.q = vaddto_q_34E6F8(&a, &a, &obj->position);
    cam = (u8 *)s->volume;
    vec_sub_ab(&c, &a, &k);
    *(VehicleCameraVector *)&cam->unk_20 = b = c;
}
/* localdecomp:end func_L24_0034D870 */
