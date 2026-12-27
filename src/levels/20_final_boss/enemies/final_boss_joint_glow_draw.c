#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L20_00442CF8 */
typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ u8 pad[0x20];
    /* 0x30 */ vu0_v4 b;
    /* 0x40 */ vu0_v4 position;
} Loc42;

extern void moby_joint_matrix(void *a, s32 b, void *c);
extern void vec_set_length(void *a, void *b, f32 c);
extern f32 rand_range(f32 a, f32 b);
extern void fx_billboard(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);
extern void vec_jitter(void *p, f32 x);
extern u8 D_001E2E20[];
__asm__(".extern D_001E2E20, 16");

/* Draws two flickering billboard glows just off joint 0 of the moby, offset by a fixed
   direction. */
void final_boss_joint_glow_draw(struct Moby *moby) {
    Loc42 joint;
    f32 size;
    f32 scale_step = 0.08f;
    f32 zero = 0.0f;

    moby_joint_matrix(moby, 0, &joint.a);
    vec_set_length(&joint.position, D_001E2E20, -2.0f);
    vec_add_ab(&joint.position, &joint.position, &joint.b);
    size = rand_range(1.7f, 1.9f);
    fx_billboard(&joint.position, 0xB, 0x80404080, 1, size, scale_step, zero);
    vec_jitter(&joint.position, 0.3f);
    size = rand_range(0.9f, 1.0f);
    fx_billboard(&joint.position, 0xB, 0x80001080, 1, size, scale_step, zero);
}
/* localdecomp:end func_L20_00442CF8 */
