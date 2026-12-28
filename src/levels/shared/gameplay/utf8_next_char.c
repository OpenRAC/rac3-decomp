#include "common.h"
#include "version.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00595248 */
/* One middle byte of a UTF-8 character, moved to its place. */
#ifdef VERSION_ASIA
#define UTF8_MIDDLE(byte, shift) (((byte) & 0x3F) << (shift))
#else
#define UTF8_MIDDLE(byte, shift) (((byte) << (shift)) & 0x3F)
#endif

/* Decodes the UTF-8 character at str[*pos], advances *pos past it and returns it as 16 bits. A
   stray continuation byte or an impossible lead byte gives '?'. */
s32 utf8_next_char(u8 *str, s32 *pos)
{
    s32 lead_ones;
    s16 lead;
    u32 first;
    s32 code = 0;

    lead_ones = 0;
    first = str[*pos];
    if (first & 0x80) {
        lead = first;
        do {
            lead_ones++;
        } while ((lead << lead_ones) & 0x80);
    }
    switch (lead_ones) {
    case 0:
        code = str[*pos] & 0x7F;
        *pos += 1;
        break;
    case 2:
        code = ((str[*pos] & 0x1F) << 6) | (str[*pos + 1] & 0x3F);
        *pos += 2;
        break;
    /* BUG: from three bytes up, the middle bytes are shifted before the mask, so they add nothing and the character is
       wrong. The Asian versions mask first. */
    case 3:
        code = ((str[*pos] & 0x0F) << 12) | UTF8_MIDDLE(str[*pos + 1], 6) | (str[*pos + 2] & 0x3F);
        *pos += 3;
        break;
    case 4:
        code = (((str[*pos] & 0x0F) << 18) | UTF8_MIDDLE(str[*pos + 1], 12) | UTF8_MIDDLE(str[*pos + 2], 6) | (str[*pos + 3] & 0x3F)) & 0x1FFFFF;
        *pos += 4;
        break;
    case 5:
        code = (((str[*pos] & 0x0F) << 24) | UTF8_MIDDLE(str[*pos + 1], 18) | UTF8_MIDDLE(str[*pos + 2], 12) | UTF8_MIDDLE(str[*pos + 3], 6) | (str[*pos + 4] & 0x3F)) & 0x3FFFFFF;
        *pos += 5;
        break;
    case 6:
        code = ((str[*pos] << 30) | UTF8_MIDDLE(str[*pos + 1], 24) | UTF8_MIDDLE(str[*pos + 2], 18) | UTF8_MIDDLE(str[*pos + 3], 12) | UTF8_MIDDLE(str[*pos + 4], 6) | (str[*pos + 5] & 0x3F)) & 0x7FFFFFFF;
        *pos += 6;
        break;
    case 1:
    case 7:
        code = '?';
        *pos += 1;
        break;
    }
    return (s16)code;
}
/* localdecomp:end func_L39_00595248 */
