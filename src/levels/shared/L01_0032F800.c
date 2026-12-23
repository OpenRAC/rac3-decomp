#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_0032F800 */
typedef int s128_0032F800 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x48];
    s32 w48;
} S_32F800m;
typedef struct {
    u8 pad0[0x68];
    S_32F800m *p68;
} S_32F800;
extern u8 *func_L01_004C80D0(s32 a0);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C47E8(void *, void *);
extern void func_003C2F58(void *, s32, void *);

/* Rotates the upgraded turret's barrel joint so that it points along the given direction. */
void func_L01_0032F800(S_32F800 *moby, s128_0032F800 *direction) {
    struct { s128_0032F800 a, b, c, d, e, f, g; } L;
    u8 *joint_layer;

    joint_layer = func_L01_004C80D0(moby->p68->w48);
    L.a = L.d = *direction;
    L.e = 0;
    ((f32 *)&L.e)[2] = 1.0f;
    func_0038CE90(&L.b, &L.a, &L.e);
    func_0038CF68(&L.b, &L.b, 1.0f);
    func_0038CE90(&L.c, &L.b, &L.a);
    func_003C47E8(joint_layer + 0x10, &L.a);
    func_003C2F58(moby, 0, &L.f);
    func_0038D000(&L.d, direction, (u8 *)moby + 0xC0);
    vec_add_ab(&L.g, &L.d, &L.f);
}
/* localdecomp:end func_L01_0032F800 */

/* localdecomp:start func_L01_0032F8E8 */
typedef int s128_0032F8E8 __attribute__((mode(TI)));

extern s32 D_001A71A0[];
extern s32 D_L01_001DCEC8;
__asm__(".extern D_L01_001DCEC8, 4");
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern s32 func_L01_004C80F8(s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_004C85C8(u8 *, s32, f32, f32, f32);
extern void func_003C7C38(void *);

/* Spawns the upgraded turret at a position with a starting velocity, oriented like the hero and
   holding 13 missiles. Returns the moby, or 0 if no moby or joint layer was free. */
u8 *func_L01_0032F8E8(u8 *owner, s128_0032F8E8 *pos, s128_0032F8E8 *velocity) {
    f32 gravity_up[4];
    f32 barrel_axis[4];
    f32 tilt_quat[4];
    f32 tilt_axis[4];
    f32 tilt_matrix[12];
    f32 half_angle;
    s32 idle_frames;
    u8 *vars;
    u8 *position;
    u8 *moby = func_003C24B0(0x1367, 0xC0);
    if (moby != 0) {
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        position = moby + 0x10;
        vars = *(u8 **)(moby + 0x68);
        *(s128_0032F8E8 *)(moby + 0x10) = *pos;
        *(s128_0032F8E8 *)vars = *velocity;
        func_0038D308(moby + 0xC0, D_001A71A0[0] + 0xF0);
        func_L01_004C7D98(position, gravity_up);
        func_0038CF68(barrel_axis, moby + 0xE0, 1.0f);
        func_0038CE90(tilt_axis, barrel_axis, gravity_up);
        half_angle = func_0038CE68(barrel_axis, gravity_up) * 0.5f;
        func_0038CE20(tilt_quat, tilt_axis, func_0038D0B0(half_angle));
        tilt_quat[3] = func_0038D098(half_angle);
        func_0038D810(tilt_quat, tilt_matrix);
        func_0038D5F0(moby + 0xC0, tilt_matrix, moby + 0xC0);
        idle_frames = (D_L01_001DCEC8 * 5 + 2) / 6;
        *(s32 *)(vars + 0x60) = 0xD;
        *(s16 *)(vars + 0x4C) = 1;
        *(u8 **)(vars + 0x68) = owner;
        qzero(vars + 0x10);
        *(s32 *)(vars + 0x64) = 0;
        *(f32 *)(vars + 0x10) = 1.0f;
        *(s32 *)(vars + 0x50) = 0;
        *(s128_0032F8E8 *)(vars + 0x30) = *(s128_0032F8E8 *)(vars + 0x10);
        *(s32 *)(vars + 0x44) = 0;
        *(s16 *)(vars + 0x92) = 0;
        *(s128_0032F8E8 *)(vars + 0x20) = *(s128_0032F8E8 *)(vars + 0x10);
        *(f32 *)(vars + 0x58) = 0.031415928f;
        *(s32 *)(vars + 0x40) = idle_frames;
        *(s32 *)(vars + 0x48) = func_L01_004C80F8((s32)moby, 0);
        if (*(s32 *)(vars + 0x48) == -1) {
            func_003C2880(moby);
            return 0;
        }
        *(s8 *)(vars + 0x4F) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
        *(s8 *)(vars + 0x4E) = -1;
        *(s32 *)(vars + 0x70) = 0;
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0032F8E8 */

/* localdecomp:start func_L01_0032FB18 */
extern s32 D_L01_00278990[];

/* Clears the list of deployed upgraded turrets and sets it to keep at most 5 of them active. */
void func_L01_0032FB18(void)
{
    int i;
    D_L01_00278990[138] = 5;
    D_L01_00278990[137] = 0;
    D_L01_00278990[136] = 0;
    for (i = 0; i < 64; ++i) {
        D_L01_00278990[i] = 0;
        D_L01_00278990[i + 64] = 0;
    }
    for (i = 7; i >= 0; --i)
        D_L01_00278990[i + 128] = 0;
}
/* localdecomp:end func_L01_0032FB18 */
