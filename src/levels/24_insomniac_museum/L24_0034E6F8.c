#include "common.h"

/* localdecomp:start func_L24_0034E6F8 */
#include "vu0.h"
__asm__(".extern D_L24_001DD420, 4");
__asm__(".extern D_L24_001DD424, 4");
__asm__(".extern D_L24_001DD428, 4");
__asm__(".extern D_L24_001DD42C, 4");
__asm__(".extern D_L24_001DD438, 4");
__asm__(".extern D_L24_001DD43C, 4");
__asm__(".extern D_L24_001DD440, 4");
__asm__(".extern D_L24_001DD444, 4");
__asm__(".extern D_L24_001DD448, 4");
__asm__(".extern D_L24_001DD450, 4");
__asm__(".extern D_L24_001DD454, 4");
__asm__(".extern D_L24_001DD458, 4");
__asm__(".extern D_L24_001DD45C, 4");
__asm__(".extern D_L24_001DD460, 4");
__asm__(".extern D_L24_001DD464, 4");
__asm__(".extern D_L24_001DD468, 4");
__asm__(".extern D_L24_001DD46C, 4");
__asm__(".extern D_L24_001DD470, 4");
__asm__(".extern D_L24_001DD4A8, 4");
__asm__(".extern D_001D52FC, 4");
extern f32 D_L24_001DD420;
extern f32 D_L24_001DD424;
extern f32 D_L24_001DD428;
extern f32 D_L24_001DD42C;
extern f32 D_L24_001DD438;
extern f32 D_L24_001DD43C;
extern f32 D_L24_001DD440;
extern f32 D_L24_001DD444;
extern f32 D_L24_001DD448;
extern f32 D_L24_001DD450;
extern f32 D_L24_001DD454;
extern f32 D_L24_001DD458;
extern f32 D_L24_001DD45C;
extern f32 D_L24_001DD460;
extern f32 D_L24_001DD464;
extern f32 D_L24_001DD468;
extern f32 D_L24_001DD46C;
extern f32 D_L24_001DD470;
extern s32 D_L24_001DD4A8;
extern u8 *D_001D52FC;
extern u8 D_L24_001E2200[];
extern vu0_v4 D_L24_001E2180;
extern void func_L01_003F2AF8(s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L22_003F21E8(s32, f32, f32, f32, f32, f32, f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_L01_0040E6B8(void *, void *, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L19_0045E1A8(void *, void *, s32, s32, s32, s32, s32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_003EB5E0(s32, s32);
extern void *func_L01_003F2A50(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

typedef union { vu0_q q; vu0_v4 v; } UQ_34E6F8;
typedef struct { f32 x0; u8 p4[4]; f32 x8; f32 xC; u8 p10[8]; u8 x18; u8 p19; s16 x1A; u8 p1C[2]; u8 x1E; u8 p1F; vu0_q x20; u8 p30[4]; s32 x34; } Cam_34E6F8;

/* Stores a + b (x, y, z) in d and also returns the sum. */
/* d = a + b (b loaded first) and the value: the result is stored to d from its VU0 register and returned */
static __inline__ vu0_q vaddto_q_34E6F8(void *dest, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(r));
    return r;
}

/* d = a - b (a loaded first) and the value */
static __inline__ vu0_q vsubto_q_34E6F8(void *dest, void *a, void *b) {
    vu0_q qa, qb, r;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(r));
    return r;
}

/* Camera of the hover vehicle. It follows the moby at pvars+0x1A0 while that is alive, looks
   toward the aimed landing point while one is shown, and otherwise keeps a chase camera behind
   the vehicle; a nonzero force resets the scripted camera. */
void func_L24_0034E6F8(u8 *moby, s32 force) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *watched = *(u8 **)(pvars + 0x1A0);
    UQ_34E6F8 position;
    UQ_34E6F8 angles;
    UQ_34E6F8 view_dir;
    vu0_v4 back_offset;
    vu0_v4 up_offset;
    UQ_34E6F8 r;
    vu0_v4 y;
    vu0_v4 camera_position;
    f32 heading;
    f32 g;
    u8 *volume;

    if (watched != 0 && watched[0x20] != 0xFE && watched[0x20] != 0xFD) {
        if (*(s32 *)(pvars + 0x158) != 0) {
            func_L01_003F2AF8(0, *(s32 *)(pvars + 0x158));
            force = 1;
            *(s32 *)(pvars + 0x158) = 0;
            *(vu0_v4 *)(pvars + 0x190) = *(vu0_v4 *)(pvars + 0x170);
        }
        qzero(&position);
        qzero(&angles);
        position.v = *(vu0_v4 *)(*(u8 **)(pvars + 0x1A0) + 0x10);
        position.v.z += D_L24_001DD470;
        angles.v.z = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140));
        angles.v.y = 1.5707964f;
        if (force != 0) {
            func_L01_003EB438(0, D_L24_001E2200, D_L24_001E2200 + 0x10, 3, 100, 0);
        }
        func_L22_003F21E8(0, D_L24_001DD450 * 1.2f, D_L24_001DD454 * 0.00040000002f, D_L24_001DD458 * 0.020000001f,
                          D_L24_001DD45C * 1.2f, D_L24_001DD460 * 0.017453292f * 0.00040000002f,
                          D_L24_001DD464 * 0.017453292f * 0.020000001f);
        func_L01_003EB350(0, &position);
        func_L01_003EB3C0(0, &angles);
        return;
    }
    if (pvars[0x1A4] != 0 && !(*(s32 *)(D_001D52FC + 0x1A4) & 0x81)) {
        if (*(s32 *)(pvars + 0x158) != 0) {
            func_L01_003F2AF8(0, *(s32 *)(pvars + 0x158));
            force = 1;
            *(s32 *)(pvars + 0x158) = 0;
            *(vu0_v4 *)(pvars + 0x190) = *(vu0_v4 *)(pvars + 0x170);
        }
        vec_sub_ab(&position, pvars + 0x170, pvars + 0x190);
        func_0038CE20((f32 *)&position, &position, D_L24_001DD46C * 1.2f);
        func_L01_0040E6B8(&position, &position, D_L24_001DD468 * 0.020000001f);
        vec_add_ba(pvars + 0x190, pvars + 0x190, &position);
        qzero(&angles);
        qzero(&position);
        qzero(&back_offset);
        qzero(&up_offset);
        func_00382760(&back_offset, -D_L24_001DD424, func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140)),
                      -*(f32 *)(pvars + 0x148) * D_L24_001DD438);
        if (back_offset.z < -D_L24_001DD43C) {
            back_offset.z = -D_L24_001DD43C;
        }
        up_offset.z = D_L24_001DD43C;
        vec_add_ab(&y, moby + 0x10, &up_offset);
        r.v = position.v = y;
        r.q = vaddto_q_34E6F8(&position, &position, &back_offset);
        func_0038CF68(&up_offset, &up_offset, D_L24_001DD444);
        vec_add_ba(&y, pvars + 0x190, &up_offset);
        r.v = view_dir.v = y;
        r.q = vsubto_q_34E6F8(&view_dir, &view_dir, &position);
        func_L19_0045E1A8(&position, moby, 1, 0x80208020, 0x7F, 5, 0xFF, 1.0f);
        angles.v.z = func_0038D160(view_dir.v.x, view_dir.v.y);
        angles.v.y = -func_0038D160(func_0038CED8(&view_dir), view_dir.v.z);
        if (force != 0) {
            func_L01_003EB438(0, D_L24_001E2200, D_L24_001E2200 + 0x10, 3, 100, 0);
        }
        func_L22_003F21E8(0, D_L24_001DD450 * 1.2f, D_L24_001DD454 * 0.00040000002f, D_L24_001DD458 * 0.020000001f,
                          D_L24_001DD45C * 1.2f, D_L24_001DD460 * 0.017453292f * 0.00040000002f,
                          D_L24_001DD464 * 0.017453292f * 0.020000001f);
        func_L01_003EB350(0, &position);
        func_L01_003EB3C0(0, &angles);
        return;
    }
    if (*(s32 *)(pvars + 0x158) == 0) {
        func_L01_003EB5E0(0, 2);
        *(s32 *)(pvars + 0x158) = func_L01_003F2A50(0, 5);
        if (*(s32 *)(pvars + 0x158) == 0) {
            return;
        }
    }
    (*(Cam_34E6F8 **)(pvars + 0x158))->x0 = D_L24_001DD428;
    (*(Cam_34E6F8 **)(pvars + 0x158))->x34 = D_L24_001DD4A8;
    (*(Cam_34E6F8 **)(pvars + 0x158))->x1E = 1;
    (*(Cam_34E6F8 **)(pvars + 0x158))->x18 = 1;
    (*(Cam_34E6F8 **)(pvars + 0x158))->x1A = 1;
    (*(Cam_34E6F8 **)(pvars + 0x158))->x8 = D_L24_001DD440;
    (*(Cam_34E6F8 **)(pvars + 0x158))->xC = D_L24_001DD42C;
    heading = func_0038DAB8(func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x140)),
                      *(f32 *)(pvars + 0x144) * (D_L24_001DD448 * 1.2f));
    position.v.x = func_0038D098(heading) * D_L24_001DD420;
    g = func_0038D0B0(heading);
    vec_copy(&camera_position, &D_L24_001E2180);
    position.v.y = g * D_L24_001DD420;
    position.v.z = 0.0f;
    angles.q = vaddto_q_34E6F8(&position, &position, moby + 0x10);
    volume = *(u8 **)(pvars + 0x158);
    vec_sub_ab(&view_dir, &position, &camera_position);
    *(UQ_34E6F8 *)(volume + 0x20) = angles = view_dir;
}
/* localdecomp:end func_L24_0034E6F8 */
