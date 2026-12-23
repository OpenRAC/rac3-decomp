#include "common.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} S_4574A0;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L01_0045B538.c, which this file was cut from */
extern void func_L01_0045B8F0(u8 *, u8 *);
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* localdecomp:start func_L01_0045B8D8 */
extern u128_t D_L01_001E0240[] __attribute__((section(".sdata")));

/* Saves the moby's position so that walker_restore_position can undo this frame's step. */
void func_L01_0045B8D8(u8 *moby, u8 *walker) {
    D_L01_001E0240[0] = *(u128_t *)(moby + 0x10);
}
/* localdecomp:end func_L01_0045B8D8 */

/* localdecomp:start func_L01_0045B8F0 */
extern u128_t D_L01_001E0240[] __attribute__((section(".sdata")));

/* Puts the moby back at the position saved by walker_save_position. */
void func_L01_0045B8F0(u8 *moby, u8 *walker) {
    *(u128_t *)(moby + 0x10) = D_L01_001E0240[0];
}
/* localdecomp:end func_L01_0045B8F0 */

/* localdecomp:start func_L01_0045B908 */
extern int func_L01_0044C638(u8 *a, int b, u8 *c, u8 *d, u8 *e, u8 *f);

/* Carries the moby along with the moving moby it stands on, if any, and flags the walker when it
   was carried. */
void func_L01_0045B908(u8 *moby, u8 *walker)
{
    int ground_moby = *(int *)(walker + 136);
    if (ground_moby != 0) {
        if (func_L01_0044C638(moby, ground_moby, moby + 16, moby + 240, moby + 16, moby + 240) != 0) {
            *(int *)(walker + 148) |= 0x40;
        }
    }
}
/* localdecomp:end func_L01_0045B908 */

/* localdecomp:start func_L01_0045B958 */
typedef struct { u8 pad[0x1C]; S_4574A0 *target; } Link_45B958;
/* from rac4-decomp's func_00142220 */
/* Returns the moby's walker block, the pointer at pvar +0x1C. */
S_4574A0 *func_L01_0045B958(M_4574A0 *moby) {
    return (*(Link_45B958 **)((u8 *)moby + 0x68))->target;
}
/* localdecomp:end func_L01_0045B958 */

/* localdecomp:start func_L01_0045B968 */
#include "vu0.h"

typedef struct { u8 pad0[0x18]; u8 *object; s32 m1C; vu0_v4 position; u8 pad30[8]; f32 f38; } Hit_0045B968;
extern Hit_0045B968 D_L01_001EAA00_0045B968;
extern vu0_v4 D_L01_001EAA30_0045B968;
extern void func_0038CF68(f32 *, f32 *, f32);
extern s32 func_L01_003FB640_0045B968(f32 *, s32, u8 *, f32);

#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* One collision pass for a walker: tests a sphere above the moby (offset along its forward axis
   if set), and if it touches something records the contact and pushes the moby out. Returns
   whether it did. */
s32 func_L01_0045B968(u8 *moby, u8 *walker) {
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 forward;

    if (S32(walker, 0x38) & 0x400) {
        func_0038CF68(&offset.x, (f32 *)(moby + 0xE0), F32(walker, 4) + F32(walker, 0));
    } else {
        qzero(&offset);
        offset.z = F32(walker, 4) + F32(walker, 0);
    }
    if (F32(walker, 0xEC) != 0.0f) {
        func_0038CF68(&forward.x, (f32 *)(moby + 0xC0), F32(walker, 0xEC));
        vec_add_ab(&offset, &offset, &forward);
    }
    vec_add_ba(&center, moby + 0x10, &offset);
    if (func_L01_003FB640_0045B968(&center.x, (S32(walker, 0x38) & 2) ? 6 : 4, moby, F32(walker, 0))) {
        Hit_0045B968 *hit = &D_L01_001EAA00_0045B968;
        *(u8 **)(walker + 0x84) = hit->object;
        *(vu0_v4 *)(walker + 0x60) = hit->position;
        if (hit->object != 0 && hit->m1C < 0 && hit->f38 > center.z) {
            hit->f38 = center.z;
        }
        center = D_L01_001EAA30_0045B968;
        vec_sub_ab(moby + 0x10, &center, &offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045B968 */

/* localdecomp:start func_L01_0045BAC0 */
#include "vu0.h"
extern s32 func_L01_00476F10(s32, f32, u8 *, f32 *);
extern void func_0038CF68(f32 *, f32 *, f32);
/* Keeps a walker off the edges of its boundary shape: when pushed, records the push as the
   contact, sets status 0x10 and returns 1. */
s32 func_L01_0045BAC0(u8 *moby, u8 *walker) {
    vu0_v4 old_position;
    if (*(s32 *)(walker + 60) == -1) {
        return 0;
    }
    if (*(s32 *)(walker + 156) & 1) {
        return 0;
    }
    old_position = *(vu0_v4 *)(moby + 16);
    if (func_L01_00476F10(*(s32 *)(walker + 60), *(f32 *)walker, (u8 *)&old_position, (f32 *)(moby + 16)) == 0) {
        return 0;
    }
    vec_sub_ba(walker + 96, &old_position, moby + 16);
    func_0038CF68((f32 *)(walker + 96), (f32 *)(walker + 96), *(f32 *)walker);
    *(s32 *)(walker + 148) |= 16;
    return 1;
}
/* localdecomp:end func_L01_0045BAC0 */
