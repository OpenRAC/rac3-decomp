#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* A file of its own: 0029AFD0 needs Ps2EeAs, which pads read-only data to 16 bytes, while the
   jump table of 0029AEA8 (29ADF0.c, GNU as) ends at 0x00278D78, where other data follows. */
LINKER_REMNANT("asm/mp_core/remnants", func_0029AFC8);
/* localdecomp:start func_0029AFD0 */
#include "vu0.h"
extern s32 func_00280470(f32 *);

void func_0029AFD0(f32 *v, s32 *out)
{
    f32 buf[4];
    f32 ax, ay, az, m, inv;
    s32 s;

    ax = fabs_asm(v[0]);
    ay = fabs_asm(v[1]);
    az = fabs_asm(v[2]);
    m = (ay < ax) ? ax : ay;
    m = (az < m) ? m : az;
    s = (s32)(m * 10000.0f / 63.0f);
    if (s >= 256)
        s = 255;
    if (s <= 0)
        s = 1;
    buf[3] = (f32)s;
    inv = 1.0f / (buf[3] * 0.0001f);
    buf[0] = v[0] * inv + 127.0f;
    buf[1] = v[1] * inv + 127.0f;
    buf[2] = v[2] * inv + 127.0f;
    *out = func_00280470(buf);
}
/* localdecomp:end func_0029AFD0 */
LINKER_REMNANT("asm/mp_core/remnants", func_0029B0D8);
