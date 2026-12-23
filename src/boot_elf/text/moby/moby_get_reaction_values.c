#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_get_reaction_values.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_get_reaction_values();
/* --- end of declarations from other files --- */

/* US draft of `moby_get_reaction_values` (rac3-uya-decomp func_003C6530, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */

/* PAL retail runs at 50 Hz, so the frame scale is 1/50 (0x3CA3D70B) and the angular
   scale is 1/50*1/50 (0x39D1B718); the US 60 Hz constants (1/60, 1/3600) are wrong here. */

/* localdecomp:start func_003C6680 */
typedef struct { u8 pad[0x48]; void *a[1]; } ReactionModelUs;
/* Reads the knockback parameters of sequence arg1, converted to per-tick units. Leaves the
   outputs unchanged if the sequence has none, and the start key unchanged if the record's is 0. */
void moby_get_reaction_values(void *moby, s32 seq, f32 *speed, f32 *up_speed, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *start_key) {
    u8 key;
    void *params;
    ReactionModelUs *s;

    s = *(ReactionModelUs **)((u8 *)moby + 0x24);
    params = (*(void **)((u8 *)s->a[seq] + 0x14));
    if (params != 0) {
        *speed = (*(f32 *)((u8 *)params + 8)) * 0.020000001f;
        *up_speed = (*(f32 *)((u8 *)params + 0xC)) * 0.020000001f;
        *arg4 = (*(f32 *)((u8 *)params + 0x10)) * 0.00040000001f;
        *arg5 = (*(f32 *)((u8 *)params + 0x14)) * 0.00040000001f;
        *arg_sp0 = (*(f32 *)((u8 *)params + 4)) * 0.00040000001f;
        *arg6 = (*(f32 *)((u8 *)params + 0x18));
        *arg7 = (*(f32 *)((u8 *)params + 0x1C));
        key = (*(u8 *)((u8 *)params + 1));
        if (key != 0) {
            *start_key = key;
        }
    }
}
/* localdecomp:end func_003C6680 */
