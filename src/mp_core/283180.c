#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002831A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00283180);
extern void func_00282438(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* localdecomp:start func_002831A0 */
void func_002831A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    func_00282438(p, a, b, c, d, e, f, g, h);
}
/* localdecomp:end func_002831A0 */
LINKER_REMNANT("asm/mp_core/remnants", func_002831C0);

/* localdecomp:start func_00283220 */
s32 func_00283220(u8 *s, s32 *pos)
{
    s32 n;
    s16 c;
    u32 b;
    s32 r = 0;

    n = 0;
    b = s[*pos];
    if (b & 0x80) {
        c = b;
        do {
            n++;
        } while ((c << n) & 0x80);
    }
    switch (n) {
    case 0:
        r = s[*pos] & 0x7F;
        *pos += 1;
        break;
    case 2:
        r = ((s[*pos] & 0x1F) << 6) | (s[*pos + 1] & 0x3F);
        *pos += 2;
        break;
    case 3:
        r = ((s[*pos] & 0x0F) << 12) | ((s[*pos + 1] << 6) & 0x3F) | (s[*pos + 2] & 0x3F);
        *pos += 3;
        break;
    case 4:
        r = (((s[*pos] & 0x0F) << 18) | ((s[*pos + 1] << 12) & 0x3F) | ((s[*pos + 2] << 6) & 0x3F) | (s[*pos + 3] & 0x3F)) & 0x1FFFFF;
        *pos += 4;
        break;
    case 5:
        r = (((s[*pos] & 0x0F) << 24) | ((s[*pos + 1] << 18) & 0x3F) | ((s[*pos + 2] << 12) & 0x3F) | ((s[*pos + 3] << 6) & 0x3F) | (s[*pos + 4] & 0x3F)) & 0x3FFFFFF;
        *pos += 5;
        break;
    case 6:
        r = ((s[*pos] << 30) | ((s[*pos + 1] << 24) & 0x3F) | ((s[*pos + 2] << 18) & 0x3F) | ((s[*pos + 3] << 12) & 0x3F) | ((s[*pos + 4] << 6) & 0x3F) | (s[*pos + 5] & 0x3F)) & 0x7FFFFFFF;
        *pos += 6;
        break;
    case 1:
    case 7:
        r = '?';
        *pos += 1;
        break;
    }
    return (s16)r;
}
/* localdecomp:end func_00283220 */
LINKER_REMNANT("asm/mp_core/remnants", func_002833B0);
