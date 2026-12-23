#include "common.h"

/* localdecomp:start func_L31_00345398 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_345398;
typedef struct {
    s16 class_id;
    char _p2[6];
    s32 owner_index;
    char _pC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    char _p20[0x30 - 0x20];
} E_345398;
typedef struct { E_345398 e[8]; } S_345398;
typedef struct {
    char _p0[0x68];
    S_345398 *f68;
} M_345398;

extern char *D_L31_001DF79C;
extern void func_L31_003494B0(f32 *, s32);
extern void *func_L31_003A12B0(void *, V4_345398 *, f32 *, V4_345398 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00456230(void *, s32);
extern void *func_L31_003A5958(f32 *, s32);

/* Spawns what spawner entry idx describes at pos, by class: an enemy (0x1644), a shot (0x18C5)
   with the entry's velocity and acceleration, fired on behalf of the spawner or a named moby, or
   a class 0x1A9A enemy. */
void func_L31_00345398(M_345398 *moby, s32 idx, f32 *pos) {
    void *owner;
    V4_345398 velocity;
    V4_345398 accel;
    S_345398 *entries = moby->f68;

    switch (entries->e[idx].class_id) {
    case 0x1644:
        pos[2] += entries->e[idx].f10;
        func_L31_003494B0(pos, -1);
        break;
    case 0x18C5:
        if (entries->e[idx].owner_index == -1) {
            owner = moby;
        } else {
            owner = D_L31_001DF79C + (entries->e[idx].owner_index << 8);
        }
        qzero(&velocity);
        velocity.x = entries->e[idx].f10;
        velocity.z = entries->e[idx].f14;
        qzero(&accel);
        accel.x = entries->e[idx].f18;
        accel.z = entries->e[idx].f1C;
        func_L01_00456230(func_L31_003A12B0(owner, &velocity, pos, &accel, 0x222222, 0x333366, 0x1650, 0x3080, 1, 20.0f, 0.05f, 0.5f), 1);
        break;
    case 0x1A9A:
        func_L31_003A5958(pos, -1);
        break;
    }
}
/* localdecomp:end func_L31_00345398 */
