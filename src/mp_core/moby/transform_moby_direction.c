#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_transform_moby_direction */
typedef struct { u8 pad[0x40]; } DirectionMatrix;
void func_002808E0(DirectionMatrix *, void *);
void mp_transform_direction(void *, void *, DirectionMatrix *);
/* mp_transform_moby_direction: Transform the input direction into the output vector. Use the
   supplied matrix or derive one from the moby's orientation at offset 0xC0. */
void mp_transform_moby_direction(u8 *moby, void *out, void *direction, DirectionMatrix *matrix) {
DirectionMatrix orientation; if (matrix == 0) { func_002808E0(&orientation, moby + 0xC0); mp_transform_direction(out, direction, &orientation); } else { mp_transform_direction(out, direction, matrix); }
}
/* localdecomp:end mp_transform_moby_direction */

LINKER_REMNANT("asm/mp_core/remnants", func_0029B230);

/* localdecomp:start mp_moby_direction_z */
/* mp_moby_direction_z: Return the Z component of a direction after applying the supplied
   matrix. A zero matrix argument uses the moby's orientation. */
f32 mp_moby_direction_z(s32 moby, s32 direction, s32 matrix) {
    f32 transformed[4];
    mp_transform_moby_direction(moby, transformed, direction, matrix);
    return transformed[2];
}
/* localdecomp:end mp_moby_direction_z */
