#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_get_reaction_values.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_get_reaction_values();
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x48]; void *a[1]; } S_3C0D70;
/* localdecomp:start func_003C62C8 */
/* US draft of `moby_get_reaction_values` (rac3-uya-decomp func_003C6530, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */

/* PAL retail runs at 50 Hz, so the frame scale is 1/50 (0x3CA3D70B) and the angular
   scale is 1/50*1/50 (0x39D1B718); the US 60 Hz constants (1/60, 1/3600) are wrong here. */

typedef struct { u8 pad[0x48]; void *a[1]; } ReactionAnimClass;
/* Reads the reaction values of one animation sequence of a moby, scaled to per-frame units,
   without random variation. Writes nothing if the sequence has no reaction data, and leaves the
   keyframe alone if it is 0. */
void moby_get_reaction_values(void *moby, s32 sequence, f32 *speed_out, f32 *up_speed_out, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *keyframe_out) {
    u8 keyframe;
    void *info;
    ReactionAnimClass *moby_class;

    moby_class = *(ReactionAnimClass **)((u8 *)moby + 0x24);
    info = (*(void **)((u8 *)moby_class->a[sequence] + 0x14));
    if (info != 0) {
        *speed_out = (*(f32 *)((u8 *)info + 8)) * 0.020000001f;
        *up_speed_out = (*(f32 *)((u8 *)info + 0xC)) * 0.020000001f;
        *arg4 = (*(f32 *)((u8 *)info + 0x10)) * 0.00040000001f;
        *arg5 = (*(f32 *)((u8 *)info + 0x14)) * 0.00040000001f;
        *arg_sp0 = (*(f32 *)((u8 *)info + 4)) * 0.00040000001f;
        *arg6 = (*(f32 *)((u8 *)info + 0x18));
        *arg7 = (*(f32 *)((u8 *)info + 0x1C));
        keyframe = (*(u8 *)((u8 *)info + 1));
        if (keyframe != 0) {
            *keyframe_out = keyframe;
        }
    }
}
/* localdecomp:end func_003C62C8 */
