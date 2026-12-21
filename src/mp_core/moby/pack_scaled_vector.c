#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* A file of its own: 0029AFD0 needs Ps2EeAs, which pads read-only data to 16 bytes, while the
   jump table of 0029AEA8 (29ADF0.c, GNU as) ends at 0x00278D78, where other data follows. */
LINKER_REMNANT("asm/mp_core/remnants", func_0029AFC8);
/* localdecomp:start mp_pack_scaled_vector */
#include "vu0.h"
extern s32 func_00280470(f32 *);

/* mp_pack_scaled_vector: Write a vector and its scale as a single packed word. Choose the scale
   from the largest absolute component, then bias the three signed components by 127. */
void mp_pack_scaled_vector(f32 *vector, s32 *packed)
{
    f32 components[4];
    f32 absX, absY, absZ, largest, inverseScale;
    s32 scale;

    absX = fabs_asm(vector[0]);
    absY = fabs_asm(vector[1]);
    absZ = fabs_asm(vector[2]);
    largest = (absY < absX) ? absX : absY;
    largest = (absZ < largest) ? largest : absZ;
    /* The scale byte represents steps of 0.0001. Keep it nonzero for the reciprocal. */
    scale = (s32)(largest * 10000.0f / 63.0f);
    if (scale >= 256)
        scale = 255;
    if (scale <= 0)
        scale = 1;
    components[3] = (f32)scale;
    inverseScale = 1.0f / (components[3] * 0.0001f);
    components[0] = vector[0] * inverseScale + 127.0f;
    components[1] = vector[1] * inverseScale + 127.0f;
    components[2] = vector[2] * inverseScale + 127.0f;
    *packed = func_00280470(components);
}
/* localdecomp:end mp_pack_scaled_vector */
LINKER_REMNANT("asm/mp_core/remnants", func_0029B0D8);
