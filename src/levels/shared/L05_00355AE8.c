#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00355AE8 */
/* Returns 1 when the moby's current animation (+0x42) or next one (+0x43) is 11, 12 or 13. */
s32 func_L05_00355AE8(u8 *moby) {
    s32 result = 0;
    u8 next_anim;
    if ((u32)(moby[66] - 11) < 3 || (next_anim = moby[67], next_anim == 12) || next_anim == 13 || next_anim == 11) result = 1;
    return result;
}
/* localdecomp:end func_L05_00355AE8 */

LINKER_REMNANT("asm/levels", func_L05_00355B28);

/* localdecomp:start func_L05_00355B30 */
/* Returns 1 when the moby is in animation 18 or 19 and neither current nor next animation is 20.
   For the Soldier Bot this probably means it is flying. */
s32 func_L05_00355B30(u8 *moby) {
    s32 result = 0;
    if ((u32)(moby[66] - 18) < 2 || moby[67] == 19 || moby[67] == 18) {
        if (moby[66] != 20) {
            result = moby[67] != 20;
        }
    }
    return result;
}
/* localdecomp:end func_L05_00355B30 */

/* localdecomp:start func_L05_00355B80 */
/* Returns 1 when the moby's current or next animation is 7, 11 or 14. */
s32 func_L05_00355B80(void *moby) {
    s32 result;
    u8 next_anim;
    u8 anim;

    anim = *(u8 *)((u8 *)moby + 0x42);
    result = 0;
    if ((anim == 0xB) || (anim == 7) || (anim == 0xE) || (next_anim = (*(u8 *)((u8 *)moby + 0x43)), (next_anim == 0xB)) || (next_anim == 7) || (next_anim == 0xE)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_00355B80 */

LINKER_REMNANT("asm/levels", func_L05_00355BD0);

/* localdecomp:start func_L05_00355BD8 */
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);

/* Returns whether the point p is in front of the moby: its offset from the moby, taken into the
   moby's own axes, has a positive x. */
s32 func_L05_00355BD8(u8 *moby, void *point) {
    vu0_v4 offset;
    vu0_v4 inverse_basis[3];
    vec_sub_ba(&offset, point, moby + 0x10);
    func_L01_0040EE50(inverse_basis, moby + 0xC0);
    func_0038D000(&offset, &offset, inverse_basis);
    return 0.0f < offset.x;
}
/* localdecomp:end func_L05_00355BD8 */

/* localdecomp:start func_L05_00355C48 */
extern void func_L05_0035AB28(f32);

/* Returns the result of func_L05_0035AB28 at height 0.5; the moby passed by the caller goes
   straight through to it. */
void func_L05_00355C48(void) {
    func_L05_0035AB28(0.5f);
}
/* localdecomp:end func_L05_00355C48 */

/* localdecomp:start func_L05_00355C70 */
extern void func_L05_0035AB28(f32);

/* Returns the result of func_L05_0035AB28 at height 2; the moby passed by the caller goes
   straight through to it. */
void func_L05_00355C70(void) {
    func_L05_0035AB28(2.0f);
}
/* localdecomp:end func_L05_00355C70 */

/* localdecomp:start func_L05_00355C98 */
typedef int u128_354CC8 __attribute__((mode(TI)));
typedef union { u128_354CC8 q; f32 f[4]; } Vec4_355C98;
extern void func_0038CF00(u128_354CC8 *, u128_354CC8 *);
extern void func_0038CF38(u128_354CC8 *, u128_354CC8 *);

/* Returns the distance between two points: in 3D when pvars +0x3DA is set or the bot is flying,
   otherwise across x and y only. */
f32 func_L05_00355C98(u8 *moby, Vec4_355C98 *from, Vec4_355C98 *to) {
    Vec4_355C98 from_copy;
    Vec4_355C98 to_copy;
    Vec4_355C98 *to_ptr = &to_copy;
    from_copy.q = from->q;
    to_copy.q = to->q;
    if (*(s16 *)(*(u8 **)(moby + 0x68) + 0x3DA) != 0 || func_L05_00355B30(moby) != 0) {
        return ((f32 (*)(void *, void *))func_0038CF00)(&from_copy, to_ptr);
    }
    return ((f32 (*)(void *, void *))func_0038CF38)(&from_copy, to_ptr);
}
/* localdecomp:end func_L05_00355C98 */

/* localdecomp:start func_L05_00355D00 */
extern s32 func_L05_00355B30(u8 *a0);
typedef struct { u8 pad[0x3DA]; s16 x3DA; } V_354CC8;
typedef struct { u8 pad[0x10]; u128_354CC8 pos; u8 pad20[0x48]; V_354CC8 *x68; } O_354CC8;
extern void func_0038CF00(u128_354CC8 *, u128_354CC8 *);
extern void func_0038CF38(u128_354CC8 *, u128_354CC8 *);
/* Returns the distance from the moby to the point: in 3D when pvars +0x3DA is set or the bot is
   flying, otherwise across x and y only. */
void func_L05_00355D00(O_354CC8 *moby, u128_354CC8 *point) {
    u128_354CC8 point_copy = *point;
    if (moby->x68->x3DA != 0 || ((s32 (*)(O_354CC8 *))func_L05_00355B30)(moby) != 0) {
        func_0038CF00(&moby->pos, &point_copy);
    } else {
        func_0038CF38(&moby->pos, &point_copy);
    }
}
/* localdecomp:end func_L05_00355D00 */

/* localdecomp:start func_L05_00355D60 */
extern void func_0038CF38(u128_354CC8 *, u128_354CC8 *);
extern void func_0038CF00(u128_354CC8 *, u128_354CC8 *);
extern s32 func_L05_00355B30(u8 *a0);
typedef struct {
    u8 pad0[0x3DA];
    s16 h3DA;
} S_354D28b;

typedef struct {
    u8 pad0[0x10];
    f32 v10[4];
    u8 pad20[0x68 - 0x20];
    S_354D28b *p68;
} S_354D28;


/* Returns the distance between two mobys: in 3D when the first one's pvars +0x3DA is set or it
   is flying, otherwise across x and y only. */
void func_L05_00355D60(S_354D28 *moby, S_354D28 *other) {
    if (moby->p68->h3DA != 0 || ((s32 (*)(S_354D28 *moby))func_L05_00355B30)(moby) != 0) {
        ((void (*)(f32 *moby, f32 *other))func_0038CF00)(moby->v10, other->v10);
    } else {
        ((void (*)(f32 *moby, f32 *other))func_0038CF38)(moby->v10, other->v10);
    }
}
/* localdecomp:end func_L05_00355D60 */
