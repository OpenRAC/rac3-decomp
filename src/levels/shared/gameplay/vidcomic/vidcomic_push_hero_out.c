#include "common.h"

/* localdecomp:start func_L31_003473F0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003473F0;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    u8 pad84[4];
    f32 z;
    u8 pad8C[0xF0 - 0x8C];
    f32 vx;
    u8 padF4[0xC];
    f32 f100;
    u8 pad104[0x25C0 - 0x104];
    u8 *coll;
} Hero_003473F0;

extern Hero_003473F0 D_001A4BE0;
extern f32 D_L31_001E91A0_003473F0 __attribute__((section(".data")));
extern s32 D_L31_001DF340_003473F0;
extern f32 D_L31_001DCFDC_003473F0;
__asm__(".extern D_L31_001DCFDC_003473F0, 4");
extern f32 D_L31_001DCFE0_003473F0;
__asm__(".extern D_L31_001DCFE0_003473F0, 4");
extern f32 D_L31_001DCFE4_003473F0;
__asm__(".extern D_L31_001DCFE4_003473F0, 4");
extern s32 D_L31_001DCFE8_003473F0;
__asm__(".extern D_L31_001DCFE8_003473F0, 4");
extern f32 D_L31_001DCFF0_003473F0;
__asm__(".extern D_L31_001DCFF0_003473F0, 4");
extern f32 func_L30_0034CE78_003473F0(u8 *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Keeps the hero from overlapping an upright body at pos (height a, half-width tapering from b):
   pushes him along x, stopping at walls, at most once per frame. */
void func_L31_003473F0(V4_003473F0 *pos, f32 height, f32 base_width) {
    V4_003473F0 ray_from;
    V4_003473F0 ray_to;
    f32 hero_z;
    f32 overlap_z;
    f32 radius;
    f32 push;

    radius = func_L30_0034CE78_003473F0(D_001A4BE0.coll);
    hero_z = D_001A4BE0.z;
    if (hero_z + radius < pos->z) {
        return;
    }
    if (pos->z + height < hero_z) {
        return;
    }
    overlap_z = (hero_z < pos->z) ? pos->z : hero_z;
    radius = func_003C4088(base_width, 0.0f, (overlap_z - pos->z) / height);
    if (radius + D_L31_001DCFDC_003473F0 < fabs_asm(pos->x - D_001A4BE0.x)) {
        return;
    }
    if ((0.0f < D_001A4BE0.vx && D_001A4BE0.x < pos->x) ||
        (D_001A4BE0.vx < 0.0f && pos->x < D_001A4BE0.x)) {
        D_001A4BE0.f100 -= D_001A4BE0.vx;
    }
    ray_from = *pos;
    ray_from.z += D_L31_001DCFE0_003473F0;
    ray_to = ray_from;
    if (D_001A4BE0.x < pos->x) {
        push = (0.0f < (pos->x - radius - D_L31_001DCFDC_003473F0 - D_001A4BE0.x)) ? 0.0f : (pos->x - radius - D_L31_001DCFDC_003473F0 - D_001A4BE0.x);
        ray_to.x -= radius + (D_L31_001DCFDC_003473F0 + D_L31_001DCFDC_003473F0);
        if (func_003D3CB0(&ray_from, &ray_to, 2, D_001A4BE0.coll, 0)) {
            push = ((D_L31_001E91A0_003473F0 - D_001A4BE0.x + D_L31_001DCFDC_003473F0) < push) ? push : (D_L31_001E91A0_003473F0 - D_001A4BE0.x + D_L31_001DCFDC_003473F0);
        }
        ray_from.z += D_L31_001DCFE4_003473F0 - D_L31_001DCFE0_003473F0;
        ray_to.z = ray_from.z;
        if (func_003D3CB0(&ray_from, &ray_to, 2, D_001A4BE0.coll, 0)) {
            push = ((D_L31_001E91A0_003473F0 - D_001A4BE0.x + D_L31_001DCFDC_003473F0) < push) ? push : (D_L31_001E91A0_003473F0 - D_001A4BE0.x + D_L31_001DCFDC_003473F0);
        }
        push = (push < 0.0f) ? push : 0.0f;
    } else {
        push = ((pos->x + radius + D_L31_001DCFDC_003473F0 - D_001A4BE0.x) < 0.0f) ? 0.0f : (pos->x + radius + D_L31_001DCFDC_003473F0 - D_001A4BE0.x);
        ray_to.x += radius + (D_L31_001DCFDC_003473F0 + D_L31_001DCFDC_003473F0);
        if (func_003D3CB0(&ray_from, &ray_to, 2, D_001A4BE0.coll, 0)) {
            push = (push < (D_L31_001E91A0_003473F0 - D_001A4BE0.x - D_L31_001DCFDC_003473F0)) ? push : (D_L31_001E91A0_003473F0 - D_001A4BE0.x - D_L31_001DCFDC_003473F0);
        }
        ray_from.z += D_L31_001DCFE4_003473F0 - D_L31_001DCFE0_003473F0;
        ray_to.z = ray_from.z;
        if (func_003D3CB0(&ray_from, &ray_to, 2, D_001A4BE0.coll, 0)) {
            push = (push < (D_L31_001E91A0_003473F0 - D_001A4BE0.x - D_L31_001DCFDC_003473F0)) ? push : (D_L31_001E91A0_003473F0 - D_001A4BE0.x - D_L31_001DCFDC_003473F0);
        }
        push = (0.0f < push) ? push : 0.0f;
    }
    if (D_L31_001DF340_003473F0 != D_L31_001DCFE8_003473F0) {
        D_L31_001DCFE8_003473F0 = D_L31_001DF340_003473F0;
        D_001A4BE0.x += push / (D_L31_001DCFF0_003473F0 * 50.0f);
    }
}
/* localdecomp:end func_L31_003473F0 */
