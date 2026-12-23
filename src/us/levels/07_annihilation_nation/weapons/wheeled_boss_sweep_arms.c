#include "common.h"
#include "names/us/levels/level_07.h"

/* NTSC-U counterpart of func_L07_003B3C78 (src/levels/07_annihilation_nation/L07_003AF600.c): 0.009 -> 0.0075 */
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x144];
    void *w144;
    s32 w148;
} Pool_003AF678;
typedef int Q_003AF7F8 __attribute__((mode(TI)));
#include "vu0.h"
typedef int Quad_003AFC10 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x80];
    f32 x, y;
} Hero_003AFD10;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B0660;
#include "vu0.h"
typedef struct ChargeSparkVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) ChargeSparkVector;
#include "vu0.h"
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B0F20;
#include "vu0.h"
typedef struct { void *owner; u8 pad[8]; u8 counts[7]; u8 pad13[13]; u8 *group[4]; u8 *special[4]; } EnemySpawnerVars;
#include "vu0.h"
typedef struct { u8 pad[4]; s16 damage; } SpawnerCrushDamage;
typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    u8 b20;
    u8 pad21[3];
    u8 b24;
    u8 pad25;
    u8 b26;
} BeamShotVars;
typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    s32 w1C;
    vu0_v4 v20;
} CollisionLineResult;
typedef int Quad_003B1958 __attribute__((mode(TI)));
typedef struct { u8 pad[0x25C0]; u8 *hero; } BeamShotHeroView;
typedef struct {
    vu0_v4 pos;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 b24;
} Priv_003B1C08;
typedef struct { f32 x, y, z; } BeamShotVertex;
typedef struct { f32 u, v; } BeamShotUv;
#include "vu0.h"
#include "structs/moby.h"
typedef struct {
    char _p0[0x20];
    u8 state;
} S_3B28B8;
#include "vu0.h"
extern void wheeled_boss_sweep_arms(void *);
typedef struct { u8 b[16]; } WheeledBossDamageData;
typedef struct { u8 pad[0x144]; void *obj; s32 count; } CameraClaimSlot;
#include "structs/moby.h"
#include "vu0.h"
typedef struct { vu0_q q[6]; } WheeledBossWheelPositions;

/* localdecomp:start func_L07_003B2388 */
void wheeled_boss_sweep_arms(void *self) {
    extern f32 fe_func_003C3BE8(f32, f32, f32);
    extern void wheeled_boss_pose_arm(void *, s32, f32);
    u8 *p = *(u8 **)((u8 *)self + 0x68);
    f32 v;
    f32 r;
    s32 i;
    f32 a;

    a = 1.5f;
    v = *(f32 *)(p + 0x658) + 0.00749999983f;
    *(f32 *)(p + 0x658) = v;
    if (v > a) {
        v -= a;
        *(f32 *)(p + 0x658) = v;
    }

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            a = *(f32 *)(p + 0x658);
            if (a < 1.0f) {
                v = a;
            } else {
                v = (1.5f - a) * 2.0f;
            }
        } else {
            f32 b;

            /* the group's loop notes make flow count this read of p at loop depth 2 (9 refs),
               so global alloc gives p $s0 before i, as retail; rac2 precedent for the same effect:
               src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
            do { b = *(f32 *)(p + 0x658); } while (0);
            if (b < 0.5f) {
                v = b * 2.0f;
            } else {
                v = 1.5f - b;
            }
        }
        v = fe_func_003C3BE8(-7.0f, 7.0f, v);
        if (i == 0) {
            r = v + -2.0f;
        } else {
            r = v + 2.0f;
        }
        wheeled_boss_pose_arm(self, i, r);
    }
}
/* localdecomp:end func_L07_003B2388 */
