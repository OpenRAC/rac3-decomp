#include "common.h"

/* localdecomp:start func_L03_003DA010 */
extern void func_L03_003DA058(s32 a0);
typedef struct { s32 w0; s32 w4; f32 f8; s32 wC; void *w10; } P_3D7F00;
typedef struct { u8 p0[0x3F0]; P_3D7F00 p; u8 pad[0x460 - 0x3F0 - 0x14]; } E_3D7F00;
extern E_3D7F00 D_L03_001E24C0[];

/* Resets the player's camera look-up data and stores func_L03_003DA058 as its callback. */
void func_L03_003DA010(s32 player) {
    E_3D7F00 *camera = &D_L03_001E24C0[player];
    P_3D7F00 *look = &camera->p;
    look->w4 = 0;
    camera->p.w0 = 0;
    look->f8 = 10000.0f;
    look->wC = 0;
    look->w10 = ((void (*)(void))func_L03_003DA058);
}
/* localdecomp:end func_L03_003DA010 */

/* localdecomp:start func_L03_003DA058 */
extern E_3D7F00 D_L03_001E24C0[];
typedef struct {
    u8 pad0[1020];
    f32 f1020;
    u8 pad1[96];
} Ent1120;
extern void func_L01_003E8C70(f32 a, f32 b, s32 a0, s32 a1);
extern void func_L03_003DA0E0(void);
extern void func_L03_003E0F30(s32 a0, void (*cb)(void));
/* While the player's look-up weight is non-zero, raises the follow camera's look height by 0.35
   times the weight and queues func_L03_003DA0E0 to decay it. */
void func_L03_003DA058(s32 player) {
    f32 weight;
    weight = (((Ent1120 *)&D_L03_001E24C0) + player)->f1020;
    if (weight != 0.0f) {
        func_L01_003E8C70(weight * 0.35f + 0.0f, 0.005f, player, 1);
        func_L03_003E0F30(player, func_L03_003DA0E0);
    }
}
/* localdecomp:end func_L03_003DA058 */

/* localdecomp:start func_L03_003DA0E0 */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_L03_001DF0B4, 4");
extern f32 D_L03_001DF0B4;

void func_L03_003DA0E0_probe(s32 i) __asm__("func_L03_003DA0E0");
/* Clears the camera's look-up target for the next frame. If no target was set, reduces the
   look-up weight toward zero. */
void func_L03_003DA0E0_probe(s32 player) {
    E_3D7F00 *camera = &D_L03_001E24C0[player];
    P_3D7F00 *look = &camera->p;
    look->f8 = 10000.0f;
    if (look->w4 == 0) {
        *(f32 *)&look->wC -= D_L03_001DF0B4;
        if (*(f32 *)&look->wC < 0.0f) {
            *(f32 *)&look->wC = 0.0f;
        }
    } else {
        look->w4 = 0;
    }
    look->w0 = 0;
}
/* localdecomp:end func_L03_003DA0E0 */

/* localdecomp:start func_L03_003DA148 */
extern E_3D7F00 D_L03_001E24C0_003DA148[];
#include "vu0.h"

__asm__(".extern D_L03_001DF0B4_003DA148, 4");
extern f32 D_L03_001DF0B4_003DA148;

typedef struct { u8 pad0[0x30]; vu0_v4 v30; u8 pad40[0x86 - 0x40]; s16 h86; } M_3DA148_003DA148;
typedef struct { u8 pad0[0x104]; f32 f104; } Q_3DA148_003DA148;
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);

/* Offers a moby as something for the player's camera to look up at. If it is within 22 units,
   above the camera point, nearer than this frame's other targets and inside both view cones, it
   is recorded and the look-up weight ramps up towards 1. */
void func_L03_003DA148(s32 player, s32 target) {
    E_3D7F00 *camera = &D_L03_001E24C0_003DA148[player];
    M_3DA148_003DA148 *m = *(M_3DA148_003DA148 **)((u8 *)camera + 0x50);
    P_3D7F00 *look;
    vu0_v4 to_target;
    f32 distance;
    f32 angle;

    if (m->h86 != 0) {
        return;
    }
    if (0.05f < fabs_asm((*(Q_3DA148_003DA148 **)((u8 *)camera + 0x284))->f104)) {
        return;
    }
    vec_sub_ab(&to_target, (void *)(target + 0x10), (u8 *)camera + 0x190);
    look = &camera->p;
    distance = func_0038CEA8(&to_target);
    if (distance < 22.0f && 0.0f < distance && distance < look->f8 && 0.0f < to_target.z) {
        angle = 1.5707964f - func_0038D0C8(func_0038CE68(m, &to_target) / distance);
        if (angle < 1.1170107f) {
            vec_sub_ba(&to_target, (void *)(target + 0x10), &m->v30);
            distance = func_0038CEA8(&to_target);
            if (distance == 0.0f) {
                distance = 0.0001f;
            }
            angle = 1.5707964f - func_0038D0C8(func_0038CE68(m, &to_target) / distance);
            if (angle < 0.62831855f) {
                look->f8 = distance;
                look->w4 = target;
                camera->p.w0 = (s32)m;
                *(f32 *)&look->wC += D_L03_001DF0B4_003DA148;
                if (1.0f < *(f32 *)&look->wC) {
                    *(f32 *)&look->wC = 1.0f;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003DA148 */
