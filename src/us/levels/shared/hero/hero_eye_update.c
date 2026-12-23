#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00513FD8 (src/levels/shared/L01_00513FD8.c). */
#include "common.h"
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern D_001A4BE0_t hero_us;
/* localdecomp:start func_L01_00510000 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 origin[4];
    u8 pad90[0x80];
    f32 velocity[4];
    u8 pad120[0x1D0];
    f32 point[4];
    u8 pad300[0x3C];
    f32 distance;
    u8 pad340[0x14];
    f32 height;
    u8 pad358[0x1148];
    f32 direction[4];
    u8 pad14B0[0x60];
    Vec4 transformed;
    Vec4 position;
    u8 pad1530[0x10];
    Vec4_50D4D8 rotation;
    u8 pad1550[0x50];
    f32 angle;
    u8 pad15A4[0x5C];
    f32 offset;
    u8 pad1604[0xAC];
    s32 mode;
    u8 pad16B4[0x18];
    f32 scale;
    u8 pad16D0[0xC];
    s32 blocked;
    u8 pad16E0[0xEE4];
    s32 state;
    u8 pad25C8[0x4];
    s32 state_type;
    u8 pad25D0[0x14];
    u8 character;
} HeroEyeView;
extern f32 hero_look_eye_height_body2_us;
extern f32 hero_look_side_offset_body2_us;
__asm__(".extern D_L01_001DBD98, 4");
__asm__(".extern D_L01_001DBD9C, 4");
void hero_eye_update_us(void) {
    extern void hero_set_up_component(Vec4 *, Vec4 *, f32);
    extern f32 hero_up_component(f32 *);
    extern f32 func_003887C8(void *, void *);
    extern void func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_003888C8(void *, void *, void *);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    f32 scale;
    Vec4 out;
    if (((HeroEyeView *)&hero_us)->scale == 0.0f) {
        if (((HeroEyeView *)&hero_us)->character == 1) ((HeroEyeView *)&hero_us)->scale = 1.1f;
        else if (((HeroEyeView *)&hero_us)->character == 2) ((HeroEyeView *)&hero_us)->scale = hero_look_eye_height_body2_us;
        else ((HeroEyeView *)&hero_us)->scale = 1.75f;
    }
    switch (((HeroEyeView *)&hero_us)->character) {
    case 1:
        scale = 1.1f;
        if (((HeroEyeView *)&hero_us)->scale > scale) ((HeroEyeView *)&hero_us)->scale = scale;
        if (((HeroEyeView *)&hero_us)->offset != 0.0f) ((HeroEyeView *)&hero_us)->offset = -3.0f;
        break;
    case 2:
        scale = hero_look_eye_height_body2_us;
        if (((HeroEyeView *)&hero_us)->scale > scale) ((HeroEyeView *)&hero_us)->scale = scale;
        if (((HeroEyeView *)&hero_us)->offset != 0.0f) ((HeroEyeView *)&hero_us)->offset = hero_look_side_offset_body2_us;
        break;
    default:
        if (((HeroEyeView *)&hero_us)->mode == 2) {
            scale = 1.75f;
            if (((HeroEyeView *)&hero_us)->state == 4) scale = 1.0f;
        } else scale = 2.0f;
        if (((HeroEyeView *)&hero_us)->offset != 0.0f) ((HeroEyeView *)&hero_us)->offset = -6.0f;
    }
    {
    Vec4 *transformed = (Vec4 *)((u8 *)&hero_us + 0x1510);
    HeroEyeView *h = (HeroEyeView *)((u8 *)transformed - 0x1510);
    Vec4 *velocity = (Vec4 *)((u8 *)transformed - 0x1400);
    *transformed = *velocity;
    if (h->mode == 1) {
        if (h->state_type == 4 && h->state != 0x86) {
            if (h->distance < 3.0f && !h->blocked) {
                f32 d;
                hero_set_up_component(transformed, velocity, 0.0f);
                h->scale -= hero_up_component(velocity->f);
                d = func_003887C8(h->point, h->origin);
                if (d > 1.0f) d = h->distance;
                scale = 2.0f - d;
            } else ((HeroEyeView *)&hero_us)->blocked = 1;
        } else ((HeroEyeView *)&hero_us)->blocked = 0;
    }
    }
    {
    f32 *current = (f32 *)((u8 *)&hero_us + 0x16CC);
    HeroEyeView *h = (HeroEyeView *)((u8 *)current - 0x16CC);
    func_003BEC60(current, current + 1, scale, 0.00444444455f, 0.00444444455f, 0.533333361f);
    func_00388830((u8 *)current - 0x1AC, (u8 *)current - 0x22C, h->scale);
    {
        vu0_q result;
        vu0_q origin;
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3\n\tvadd.xyz %0, %0, %1"
            : "=j"(result), "=j"(origin)
            : "m"(*(Vec4 *)((u8 *)current - 0x1AC)), "m"(*(Vec4 *)h->origin));
        __asm__("sqc2 %1, %0" : "=m"(*(Vec4 *)((u8 *)current - 0x1AC)) : "j"(result));
    }
    if (h->state_type == 25 || h->state == 107) {
        if (h->position.f[2] < h->height + 0.75f) h->position.f[2] = h->height + 0.75f;
    }
    }
    {
    HeroEyeView *h = (HeroEyeView *)&hero_us;
    if (h->angle > 0.0f) {
        Vec4 zero = { 0 };
        zero.f[0] = func_00388960(h->angle);
        zero.f[2] = func_00388978(h->angle);
        out = zero;
        func_003886E8(out.f, out.f, h->angle / 1.5707963705062866f * 0.44999998807907104f);
        func_003888C8((Vec4_50D4D8 *)&out, out.f, &h->rotation);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(h->position) : "m"(h->position), "m"(out) : "vf1", "vf2");
    }
    }
}
/* localdecomp:end func_L01_00510000 */
