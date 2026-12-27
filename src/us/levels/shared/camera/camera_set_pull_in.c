#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_effects_records.h"
#include "structs/camera_types.h"
/* localdecomp:start func_L01_003E5728 */
#include "vu0.h"

extern u8 D_L01_001E2C10[];
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ u8 *unk_E0;
} CameraSetPullInData;


/* Sets the desired arm to reach the given end position and updates the pull-in (how much shorter
   than the follow distance the arm is). It does not let the arm lengthen at once after
   shortening, shortens it a little while the right stick turns into an obstacle, and keeps it at
   least 0.2 long. Returns 1, or the passed 'moved' flag on the early exits. */
s32 camera_set_pull_in_us(struct CameraSetPullCameraObj *a0, void *a1, s32 a2, s32 a3) {
    u8 *p = a0->follow;
    struct CameraSetPullInRatchet *e = D_L01_001E2C10 + a0->unk_94 * 0x460;
    struct DebrisBallStepRecord *v = p + 0x180;
    struct CameraSetPullSweep *w = p + 0x210;
    CameraSetPullInData *x = p + 0x60;
    f32 len;
    f32 d;

    len = vec_length_us(v);
    vec_sub_ab(p + 0x180, a1, p + 0xB0);
    if (w->unk_38 != 0) {
        vec_set_length_us(v, v, v->unk_2C - w->unk_30);
        return a3;
    }
    d = vec_length_us(v);
    if (e->unk_12B != 2 && __builtin_fabsf(((CameraSetPullInRatchetUnk134 *)e->unk_134)->unk_100) > 0.05f && a3 != 0) {
        w->unk_34 = 0x884;
        d -= 0.075000003f;
    }
    if (a2 == 0 && e->unk_104 != 2 && len < d) {
        vec_scale_us(v, v, len / d);
        w->unk_30 = v->unk_2C - len;
        return a3;
    }
    if (d < 0.2f) {
        if (d <= 0.0001f) {
            vec_set_length_us(v, x->unk_E0 + 0xC0, -0.2f);
        } else {
            vec_scale_us(v, v, 0.2f / d);
        }
        d = 0.2f;
    }
    w->unk_30 = v->unk_2C - d;
    return 1;
}
/* localdecomp:end func_L01_003E5728 */
