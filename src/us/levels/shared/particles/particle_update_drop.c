/* NTSC-U counterpart of func_L01_004670C8 (src/levels/shared/L01_00465878.c). */
#include "common.h"
#include "vu0.h"
extern s32 D_L01_001D673C;
extern s32 func_003883C8(u8 *);
extern void func_003C7CE0(u8 *);
#include "vu0.h"
extern void func_L01_004C6EC8(void *, void *);
extern void func_003C7CE0(u8 *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_466F50;
typedef struct {
    Vec_466F50 velocity;
    f32 red_fade;
    f32 green_fade;
    f32 blue_fade;
    f32 alpha;
} Spark_466F50;
extern u32 func_L01_00445B88(f32 r, f32 g, f32 b, f32 a);


/* localdecomp:start func_L01_00463AB0 */
#include "vu0.h"
extern u8 *D_001A71A0[];
extern u8 D_L01_001EAAA0[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
void func_L01_00463AB0(u8 *self) {
    extern void func_L01_004C6EC8(void *, void *);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_003886E8(void *, void *, f32);
    extern s32 func_003883C8(u8 *);
    extern void func_003C7CE0(u8 *);
    extern u32 func_L01_00445B88(f32, f32, f32, f32);
    vu0_v4 next, normal;
    Spark_466F50 *spark;
    f32 r, g, b;
    s32 negative;
    if (self == 0) return;
    spark = (Spark_466F50 *)(self + 0x20);
    r = spark->red_fade; g = spark->green_fade; b = spark->blue_fade;
    negative = 0;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r; negative = 1; g = -g; b = -b;
    }
    func_L01_004C6EC8(self + 0x10, self + 0x10);
    *(f32 *)(self + 0x18) -= spark->velocity.w;
    spark->alpha += 0.0f;
    *(f32 *)(self + 0xC) += -100.0f;
    vec_add_ab(&next, self + 0x10, &spark->velocity);
    if (spark->velocity.x != 0.0f || spark->velocity.y != 0.0f || spark->velocity.z != 0.0f) {
        if (func_003CE740(self + 0x10, &next, 6, D_001A71A0[0], 0)) {
            *(vu0_q *)(self + 0x10) = *(vu0_q *)D_L01_001EAAA0;
            qzero(&spark->velocity);
            *(f32 *)(self + 0xC) = *(f32 *)(self + 0xC) + *(f32 *)(self + 0xC);
        } else {
            *(Vec_466F50 *)(self + 0x10) = *(Vec_466F50 *)&next;
            if (D_L01_001D673C) {
                func_003BFC18(self + 0x10, &normal, 0);
                if (spark->velocity.w != 0.0f) {
                    func_003886E8(&normal, &normal, -spark->velocity.w);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                } else {
                    func_003886E8(&normal, &normal, 0.00630000001f);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                }
            } else {
                if (spark->velocity.w != 0.0f) spark->velocity.z = spark->velocity.z + spark->velocity.w;
                else spark->velocity.z = spark->velocity.z + -0.00630000001f;
            }
        }
    }
    if (spark->alpha <= 0.0f || func_003883C8(self + 0xA) || *(f32 *)(self + 0xC) < 0.0f || next.x < 0.01f || next.y < 0.01f || next.z < 0.01f) {
        func_003C7CE0(self);
        return;
    }
    if (!negative) {
        r += -0.00999999978f;
        if (r < 0.0f) r = 0.0f;
        g += -0.0300099999f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.00999999978f;
        if (g < 0.0f) g = 0.0f;
        r += -0.0300099999f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.0500000007f;
    if (b < 0.0f) b = 0.0f;
    spark->alpha += 0.0f;
    if (spark->alpha < 0.0f) spark->alpha = 0.0f;
    *(u32 *)(self + 4) = func_L01_00445B88(r, g, b, spark->alpha);
    if (negative > 0) {
        spark->red_fade = -r; spark->green_fade = -g; spark->blue_fade = -b;
    } else {
        spark->red_fade = r; spark->green_fade = g; spark->blue_fade = b;
    }
    self[8]--;
}
/* localdecomp:end func_L01_00463AB0 */
