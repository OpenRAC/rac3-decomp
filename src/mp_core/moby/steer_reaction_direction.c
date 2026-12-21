#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0029C020);
/* localdecomp:start mp_steer_reaction_direction */
#include "vu0.h"
/* Port of frontbin's func_003C6368. */
typedef int Q_0029C028 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) SearchVector;
typedef struct { u8 p0[0x10]; SearchVector position; } SearchOrigin;
typedef struct { u8 p0[0x46]; u8 modelType; } SearchModel;
typedef struct { u8 p0[0x10]; f32 x; f32 y; u8 p18[0xC]; SearchModel *model; } SearchHit;
extern SearchHit *mp_nearby_mobys[];
extern s32 func_0029ECD0(void *, s32, void *, s32, f32);
extern s32 mp_is_type_nine_moby(u8 *);
extern f32 func_00280A20(f32, f32);
extern f32 func_002804C8(f32, f32);
extern f32 func_00280320(f32 *);
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);
extern void func_002803B0(void *, void *, f32);
/* mp_steer_reaction_direction: Search ahead of the moby using the given radius and angle limit.
   Copy the direction to the output and turn it toward the median qualifying heading. The last
   argument is unused. Return 1 for any search hits, even if none qualify, or 0 for no hits. */
s32 mp_steer_reaction_direction(void *source, f32 *out, f32 *direction, f32 radius, f32 angleLimit, f32 unused) {
    SearchOrigin *moby = (SearchOrigin *)source;
    f32 offset[4] __attribute__((aligned(16)));
    f32 center[4] __attribute__((aligned(16)));
    f32 headings[16];
    f32 headingOrLength, angle;
    s32 hitCount, hitIndex, headingCount;
    *(Q_0029C028 *)out = *(Q_0029C028 *)direction;
    *(Q_0029C028 *)offset = *(Q_0029C028 *)direction;
    offset[2] = 0.0f;
    func_002803B0(offset, offset, radius);
    vec_add_ba(center, &moby->position, offset);
    headingOrLength = func_002804C8(offset[0], offset[1]);
    hitCount = func_0029ECD0(center, 0, moby, 0, radius);
    if (hitCount != 0) {
        headingCount = 0;
        for (hitIndex = 0; hitIndex < hitCount && hitIndex < 16; hitIndex++) {
            /* Only model types 9 and 0x16 contribute headings. */
            if (mp_is_type_nine_moby((u8 *)mp_nearby_mobys[hitIndex]) != 0 || (mp_nearby_mobys[hitIndex]->model != 0 && mp_nearby_mobys[hitIndex]->model->modelType == 0x16)) {
                angle = func_002804C8(mp_nearby_mobys[hitIndex]->x - moby->position.x, mp_nearby_mobys[hitIndex]->y - moby->position.y);
                if (func_00280A20(headingOrLength, angle) < angleLimit) {
                    headings[headingCount++] = angle;
                }
            }
        }
        if (headingCount != 0) {
            s32 pass, index;
            for (pass = 0; pass < headingCount - 1; pass++) {
                s32 sortedCount = pass + 1;
                for (index = 0; index < headingCount - sortedCount; index++) {
                    if (headings[index + 1] < headings[index]) {
                        f32 swap = headings[index];
                        headings[index] = headings[index + 1];
                        headings[index + 1] = swap;
                    }
                }
            }
            /* For an even number of headings, take the upper middle value. */
            angle = headings[headingCount >> 1];
            headingOrLength = func_00280320(out);
            out[0] = func_00280498(angle) * headingOrLength;
            out[1] = func_002804B0(angle) * headingOrLength;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end mp_steer_reaction_direction */
LINKER_REMNANT("asm/mp_core/remnants", func_0029C288);
