#include "common.h"

/* localdecomp:start func_L13_00336530 */
#include "vu0.h"

typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 spin;          /* 0x10 */
    vu0_v4 center_offset; /* 0x20 */
    s32 timer;            /* 0x30 */
    s32 flags;            /* 0x34 */
    f32 gravity;          /* 0x38 */
} V_00336530;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 state;       /* 0x20 */
    u8 pad21[2];
    u8 alpha;       /* 0x23 */
    u8 pad24[0x10];
    u16 flags;      /* 0x34 */
    u8 pad36[0x32];
    V_00336530 *vars; /* 0x68 */
    u8 pad6C[0x54];
    struct { vu0_v4 r[4]; } mtx; /* 0xC0 */
} M_00336530;

extern u8 D_L13_001D66B0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L13_001E8EC0;
extern s32 func_0038CAD0(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern s32 func_L01_003FB640(void *, f32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_0040E790(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D830(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_003C2880(void *);
extern void func_L13_0042C630(void *, void *, f32, f32, s32);
extern void func_L01_0044AF78(void *, void *, void *, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/* Update of a tumbling debris piece: it falls and spins about its center, bouncing off the
   world, until it blows up (state 2) or times out and fades (states 1 and 3). */
void func_L13_00336530(M_00336530 *moby) {
    V_00336530 *pvars = moby->vars;
    vu0_v4 center;
    vu0_v4 spin_matrix[3];
    vu0_v4 new_center;
    vu0_v4 shift;
    vu0_v4 next_center;
    vu0_v4 axis_matrix[4];
    vu0_v4 push;
    vu0_v4 spin_axis;
    f32 radius;
    f32 speed;
    f32 normal_speed;

    switch (moby->state) {
    case 0:
        func_003C2880(moby);
        return;
    case 1:
        if (func_0038CAD0(&pvars->timer)) {
            moby->state = 3;
            pvars->timer = 8;
            moby->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        func_0038D000(&center, &pvars->center_offset, &moby->mtx);
        vec_add_ab(&center, &center, &moby->pos);
        if (pvars->flags & 2) {
            func_L13_0042C630(moby, &center, 0.3f, 10.0f, -1);
        } else {
            func_L01_0044AF78(moby, D_L13_001D66B0, &center, 0.0f, 0.0f, 5, 3, 5, -1, 1.0f, 0.5f, 9.0f, 0.333f, 0.0f, 0, 0, -1, 0, 0x1010001);
        }
        func_003C2880(moby);
        return;
    case 3:
        if (func_0038CAD0(&pvars->timer)) {
            func_003C2880(moby);
            return;
        }
        moby->alpha = (s32)(((f32)pvars->timer / 8.666667f) * 128.0f);
        break;
    }

    func_0038D308(spin_matrix, &pvars->spin);
    func_0038D000(&center, &pvars->center_offset, &moby->mtx);
    func_0038D5F0(&moby->mtx, spin_matrix, &moby->mtx);
    func_0038D000(&new_center, &pvars->center_offset, &moby->mtx);
    vec_sub_ba(&shift, &new_center, &center);
    vec_sub_ab(&moby->pos, &moby->pos, &shift);
    vec_add_ba(&moby->pos, &moby->pos, &pvars->velocity);
    radius = pvars->center_offset.w;
    pvars->velocity.z = pvars->velocity.z - pvars->gravity;
    func_0038D000(&next_center, &pvars->center_offset, &moby->mtx);
    vec_add_ab(&next_center, &next_center, &moby->pos);
    if (func_L01_003FB640(&next_center, radius, 0, moby)) {
        func_0038CF68(&D_L13_001E8EC0, &D_L13_001E8EC0, 1.0f);
        speed = func_0038CEA8(pvars);
        normal_speed = func_0038CE68(pvars, &D_L13_001E8EC0);
        if (normal_speed < 0.0f) {
            func_L01_0040E790(pvars, pvars, &D_L13_001E8EC0);
            func_0038CF68(&push, &D_L13_001E8EC0, normal_speed * 0.5f);
            vec_add_ba(pvars, pvars, &push);
            func_0038CF68(pvars, pvars, speed);
            func_0038CE90(&spin_axis, &D_L13_001E8EC0, pvars);
            func_0038CF68(&spin_axis, &spin_axis, 1.0f);
            func_003C4840(&spin_axis, &spin_axis, func_0038CEA8(&pvars->spin));
            func_0038D830(&spin_axis, axis_matrix);
            func_003C48A8(axis_matrix, &pvars->spin);
        }
    }
}
/* localdecomp:end func_L13_00336530 */
