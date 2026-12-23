#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005D5840 (src/levels/shared/L39_005D5840.c) */
/* localdecomp:start func_L39_005D32D0 */
#include "vu0.h"

typedef struct BlendGravityUpVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) BlendGravityUpVector;

extern s32 func_003883C8(void *);
extern void func_003C7CE0(void *);
extern s32 func_003894A0(s32, s32, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");

void particle_update_blend_gravity_mp_us(u8 *a0) {
    BlendGravityUpVector v;
    u8 *p;
    u8 *q;

    if (func_003883C8(a0 + 0xA)) {
        func_003C7CE0(a0);
        return;
    }
    p = a0 + 0x20;
    q = a0 + 0x10;
    *(s32 *)(a0 + 4) = func_003894A0(*(s32 *)(p + 0x1C), *(s32 *)(p + 0x18), (f32)*(s16 *)(a0 + 0xA) * *(f32 *)(p + 0xC));
    vec_add_ab(a0 + 0x10, a0 + 0x10, a0 + 0x20);
    vec_copy_unless_flag_mp(q, q);
    if (non_flat_gravity_mp_us == 0) {
        *(f32 *)(p + 8) -= (f32)*(s16 *)(p + 0x16) * 0.0078125f * 0.00027777778450399637f;
    } else {
        gravity_up_mp(0, q, &v);
        func_00388830(&v, &v, -((f32)*(s16 *)(p + 0x16) * 0.0078125f * 0.00027777778450399637f));
        vec_add_ab(a0 + 0x10, a0 + 0x10, &v);
    }
    a0[8] += p[0x14];
    *(f32 *)(a0 + 0xC) += *(f32 *)(p + 0x10);
}
/* localdecomp:end func_L39_005D32D0 */
