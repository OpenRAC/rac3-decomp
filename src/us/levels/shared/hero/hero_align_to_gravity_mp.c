#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"

extern void hero_align_to_gravity_mp_us(u8 *s);

/* localdecomp:start func_L39_0062DA98 */
typedef struct {
    u8 pad0[0x20];
    f32 unk_20[16];
    f32 unk_60[16];
    GatlingVec4 position;
    u8 padB0[0x230 - 0xB0];
    GatlingVec4 ground_normal;
    u8 pad240[0x10];
    GatlingVec4 down_dir;
    u8 pad260[0x2AC - 0x260];
    f32 ground_distance;
    u8 pad2B0[0x2DE - 0x2B0];
    s16 air_frames;
    u8 pad2E0[0x33E - 0x2E0];
    s16 unk_33E;
    u8 pad340[0x1290 - 0x340];
    f32 unk_1290[16];
    u8 pad12D0[0x1310 - 0x12D0];
    s32 unk_1310;
    u8 pad1314[0x1A06 - 0x1314];
    u8 mode;
} HeroAlignUpView;

extern void vec4_transform_us(GatlingVec4 *, GatlingVec4 *, u8 *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(f32 *, f32 *, u8 *);
extern void hero_align_up_mp(void *, GatlingVec4 *, f32 *, s32, f32, f32, f32);

/* Builds a view matrix for an object from its mode and offsets (`hero_align_up_mp`), applying
 * vec4_transform and vec_rotate_by_matrix to its forward and offset vectors, adjusting them by mode
 * and flags. */
void hero_align_to_gravity_mp_us(u8 *s) {
    HeroAlignUpView *p = (HeroAlignUpView *)s;
    f32 m[16];
    GatlingVec4 pos;
    GatlingVec4 fwd;
    GatlingVec4 off;
    GatlingVec4 tmp;
    f32 a;
    f32 b;

    pos.q = 0;
    pos.f[2] = 1.0f;
    fwd.q = 0;
    fwd.f[2] = 0.8f;
    off.q = 0;
    off.f[2] = 0.8f;
    vec4_transform_us(&fwd, &fwd, (u8 *)p->unk_20);
    a = 0.0350000001f;
    pos.q = p->ground_normal.q;
    b = 0.300000012f;
    if (p->mode == 2) {
        vec_scale_us(&pos, &p->down_dir, -1.0f);
    }
    if (p->mode == 1 && (p->air_frames < 10 || p->ground_distance < 1.0f)) {
        pos.q = p->ground_normal.q;
    }
    if (p->air_frames != 0 && p->unk_33E != 0) {
        b = 0.00100000005f;
        a = b;
    }
    if (p->unk_1310 != 0) {
        vec_rotate_by_matrix_us(p->unk_1290, p->unk_1290, (u8 *)p->unk_60);
    }
    hero_align_up_mp(p, &pos, m, 0, a, b, 0.0f);
    if (p->unk_1310 != 0) {
        vec_rotate_by_matrix_us(p->unk_1290, p->unk_1290, (u8 *)m);
    }
    if (p->mode == 1 && p->air_frames != 0) {
        vec4_transform_us(&off, &off, (u8 *)m);
        __asm__ __volatile__(
            "lqc2 $vf1, %2\n"
            "lqc2 $vf2, %0\n"
            "vsub.xyz $vf2, $vf2, $vf1\n"
            "lqc2 $vf1, %3\n"
            "sqc2 $vf1, %1\n"
            "sqc2 $vf2, %0\n"
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(p->position), "=m"(tmp) : "m"(off), "m"(fwd) : "memory");
    }
}
/* localdecomp:end func_L39_0062DA98 */
