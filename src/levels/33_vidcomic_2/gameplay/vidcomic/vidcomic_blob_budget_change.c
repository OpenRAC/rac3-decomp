#include "common.h"
#include "vu0.h"

extern u8 *D_L33_001DFC00;
extern s32 func_L33_00352760(s32, s32, s32);
extern f32 func_L33_003527C0(void *);
extern void func_L33_00352908(void *);
s32 func_L33_003534E0(u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* localdecomp:start func_L33_00352760 */
extern s32 D_001DDD64;
extern s32 D_001DDD60;

/* Adds or takes away a splitting blob's weight (1 small to 3 large, from its class) in the
   running total. Returns 0 without changing it when adding would pass the limit (unless forced)
   or removing would go below zero. */
s32 func_L33_00352760(s32 add, s32 weight, s32 force) {
    /* The argument arrives as a class id. */
    weight -= 0x175E;
    if (add) {
        if (D_001DDD60 < D_001DDD64 + weight && !force) {
            return 0;
        }
        D_001DDD64 += weight;
    } else {
        if (D_001DDD64 - weight < 0) {
            return 0;
        }
        D_001DDD64 -= weight;
    }
    return 1;
}
/* localdecomp:end func_L33_00352760 */

/* localdecomp:start func_L33_003527C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003527C0;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 D_L33_001DDB18[3] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB18, 8");
extern f32 D_L33_001DDB00 __attribute__((section(".sdata")));
extern u8 D_L33_001E9600[];

/* Returns the x a blob should head for: its target x, or a point just short of another blob that
   is in the way. */
f32 func_L33_003527C0(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_003527C0 from;
    V_003527C0 to;
    f32 half_width;
    f32 back;
    f32 x;
    f32 other_half_width;
    u8 *collision;
    u8 *hit_moby;
    s16 hit_class;

    from = *(V_003527C0 *)(moby + 0x10);
    half_width = D_L33_001DDB18[0x1761 - *(s16 *)(moby + 0xAA)];
    x = from.x;
    if (*(f32 *)(pvars + 0x80) < *(f32 *)(moby + 0x10)) {
        back = -half_width;
        x += back;
    } else {
        x += half_width;
    }
    from.x = x;
    from.z += D_L33_001DDB00;
    to = from;
    to.x = *(f32 *)(pvars + 0x80);
    if (func_003D3CB0(&from, &to, 1, moby, 0)) {
        collision = D_L33_001E9600;
        hit_moby = *(u8 **)(collision + 0x18);
        if (hit_moby != 0) {
            if ((u32)(*(u16 *)(hit_moby + 0xAA) - 0x175F) < 3) {
                hit_class = *(s16 *)(hit_moby + 0xAA);
                other_half_width = D_L33_001DDB18[0x1761 - hit_class];
                if (*(f32 *)(collision + 0x20) < *(f32 *)(moby + 0x10)) {
                    return *(f32 *)(hit_moby + 0x10) + other_half_width + half_width;
                } else {
                    return *(f32 *)(hit_moby + 0x10) - other_half_width - half_width;
                }
            }
        }
    }
    return *(f32 *)(pvars + 0x80);
}
/* localdecomp:end func_L33_003527C0 */

/* localdecomp:start func_L33_00352908 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352908;
extern s32 func_L33_003534E0(u8 *p);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L33_001DDB3C;
__asm__(".extern D_L33_001DDB3C, 4");

/* Picks a blob's next wander target: a fixed distance ahead when it has no patrol cuboid, else a
   random x between it and the cuboid's edge in the direction it faces. */
void func_L33_00352908(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 bounds[4];
    f32 edge;
    f32 target_x;
    f32 from_x;
    f32 to_x;
    f32 fraction;

    *(V_00352908 *)(pvars + 0x80) = *(V_00352908 *)(moby + 0x10);
    if (*(s32 *)(pvars + 0xA4) == -1) {
        edge = *(f32 *)(pvars + 0x80);
        if (func_L33_003534E0(moby)) {
            target_x = edge - D_L33_001DDB3C;
        } else {
            target_x = edge + D_L33_001DDB3C;
        }
    } else {
        func_L30_0034CCD0(*(s32 *)(pvars + 0xA4) * 0x80 + D_L33_001DFC00, &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
        if (func_L33_003534E0(moby)) {
            edge = bounds[0];
            fraction = func_003824E0(0.2f, 0.4f);
            to_x = *(f32 *)(moby + 0x10);
            from_x = edge;
        } else {
            edge = bounds[1];
            fraction = func_003824E0(0.6f, 0.8f);
            from_x = *(f32 *)(moby + 0x10);
            to_x = edge;
        }
        target_x = func_003C4088(from_x, to_x, fraction);
    }
    *(f32 *)(pvars + 0x80) = target_x;
}
/* localdecomp:end func_L33_00352908 */
