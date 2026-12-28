#include "common.h"

/* Reads one UTF-8 character of TEXT at *POS and moves *POS behind it. The code is cut to 16 bits. A byte that
   cannot start a character gives '?'. BUG: a four-byte character's first byte keeps a bit too much, and a
   six-byte character loses its top bits. */
s16 charset_utf8_next(u8 *text, s32 *pos) {
    s32 ones = 0;
    s32 code = 0;
    u8 first = text[*pos];

    while ((first << ones) & 0x80) {
        ones++;
    }
    switch (ones) {
    case 0:
        code = text[*pos] & 0x7F;
        *pos += 1;
        break;
    case 2:
        code = (text[*pos] & 0x1F) << 6 | (text[*pos + 1] & 0x3F);
        *pos += 2;
        break;
    case 3:
        code = (text[*pos] & 0xF) << 12 | (text[*pos + 1] & 0x3F) << 6 | (text[*pos + 2] & 0x3F);
        *pos += 3;
        break;
    case 4:
        code = ((text[*pos] & 0xF) << 18 | (text[*pos + 1] & 0x3F) << 12 | (text[*pos + 2] & 0x3F) << 6 |
                (text[*pos + 3] & 0x3F)) & 0x1FFFFF;
        *pos += 4;
        break;
    case 5:
        code = ((text[*pos] & 0xF) << 24 | (text[*pos + 1] & 0x3F) << 18 | (text[*pos + 2] & 0x3F) << 12 |
                (text[*pos + 3] & 0x3F) << 6 | (text[*pos + 4] & 0x3F)) & 0x3FFFFFF;
        *pos += 5;
        break;
    case 6:
        code = (text[*pos] << 30 | (text[*pos + 1] & 0x3F) << 24 | (text[*pos + 2] & 0x3F) << 18 |
                (text[*pos + 3] & 0x3F) << 12 | (text[*pos + 4] & 0x3F) << 6 | (text[*pos + 5] & 0x3F)) & 0x7FFFFFFF;
        *pos += 6;
        break;
    case 1:
    case 7:
        code = '?';
        *pos += 1;
        break;
    }
    return code;
}
