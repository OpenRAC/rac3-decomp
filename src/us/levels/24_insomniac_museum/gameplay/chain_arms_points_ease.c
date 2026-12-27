#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

extern s32 D_L24_001DF0C0_0034B3B8;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L24_0034B3B8 */
__asm__(".extern D_L24_001DD3D8, 4");
extern f32 chain_arm_ease_min_length_us __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD3E4, 4");
extern f32 chain_arm_ease_rate_us __attribute__((section(".sdata")));
extern void math_lerp_vec4_us(void *, void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ vu0_q unk_90;
} ChainArmsPointsEaseData;


/* Moves the arm points toward their target points, faster the shorter the arm; below the
   threshold length they snap to the targets. Does nothing in the first five frames of the level.
   */
void chain_arms_points_ease_us(struct Moby *obj) {
    struct ChainVars *s = obj->pvar;
    u8 *p;
    s32 n;
    f32 a[4];
    f32 b[4];

    if (D_L24_001DF0C0_0034B3B8 >= 5) {
        p = s;
        p += 0x250;
        n = 3;
        do {
            if (s->unk_584 >= chain_arm_ease_min_length_us) {
                *(vu0_q *)a = ((ChainArmsPointsEaseData *)p)->unk_90;
                *(vu0_q *)b = *(vu0_q *)p;
                math_lerp_vec4_us(p, a, b, chain_arm_ease_rate_us / s->unk_584 * 0.0166666675359f);
            } else {
                *(vu0_q *)p = ((ChainArmsPointsEaseData *)p)->unk_90;
            }
            p += 0x10;
            n--;
        } while (n >= 0);
        p = s;
        p += 0x380;
        n = 3;
        do {
            if (s->unk_584 >= chain_arm_ease_min_length_us) {
                *(vu0_q *)a = ((ChainArmsPointsEaseData *)p)->unk_90;
                *(vu0_q *)b = *(vu0_q *)p;
                math_lerp_vec4_us(p, a, b, chain_arm_ease_rate_us / s->unk_584 * 0.0166666675359f);
            } else {
                *(vu0_q *)p = ((ChainArmsPointsEaseData *)p)->unk_90;
            }
            p += 0x10;
            n--;
        } while (n >= 0);
    }
}
/* localdecomp:end func_L24_0034B3B8 */
