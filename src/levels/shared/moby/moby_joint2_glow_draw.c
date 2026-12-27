#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_00424168 */
typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} M4_00424168;

extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *dst, void *src, f32 s);
extern void fx_billboard(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);

/* Draw callback: draws a camera-facing glow quad just off the moby's joint 2. */
void moby_joint2_glow_draw(struct Moby *moby) {
    vu0_v4 position;
    M4_00424168 joint;
    moby_joint_matrix(moby, 2, &joint);
    vec_set_length(&position, &joint, 0.01f);
    vec_add_ab(&position, &position, &joint.r[3]);
    fx_billboard(&position, 11, 0x15103080, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L01_00424168 */
