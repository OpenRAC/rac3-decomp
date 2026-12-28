#include "common.h"

/*
 * The character set of the online programs' text. The code table lists the Unicode code of every
 * character of the font from code 0x21 on; captions that come as UCS-2 are converted with it.
 */

typedef struct {
    /* 0x00 */ u32 metrics;
} CharsetGlyph;

extern u8 charset_file[]; /* a byte order mark, then the codes */
extern u8 charset_loaded;
__asm__(".extern charset_loaded, 1");
extern u8 charset_swapped; /* the codes are big-endian */
__asm__(".extern charset_swapped, 1");
extern u16 *charset_codes;
__asm__(".extern charset_codes, 4");
extern s32 charset_glyph_count;
__asm__(".extern charset_glyph_count, 4");
extern s32 charset_ascii_count;
__asm__(".extern charset_ascii_count, 4");
extern s32 charset_first_code;
__asm__(".extern charset_first_code, 4");
extern s32 charset_code_base;
__asm__(".extern charset_code_base, 4");
extern s32 *charset_glyphs;
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 1");
extern u8 font_color_codes_active;
__asm__(".extern font_color_codes_active, 1");

/* Returns the number of glyphs of the font in use, -1 without a font. The word before the glyphs has it. */
s32 charset_glyph_count_get(void) {
    s32 count = -1;

    if (charset_glyphs != 0) {
        count = charset_glyphs[-1];
    }
    return count;
}

/* Turns the text's colour codes on or off. They stay off while they are locked. */
void font_color_codes_set(s32 on) {
    if (font_color_codes_locked != 0) {
        font_color_codes_active = 0;
    } else {
        font_color_codes_active = on;
    }
}

/* Reads the byte order mark of the code table. BUG: the second byte of the mark is written, not compared, so one
   matching byte is enough. */
void charset_open(void) {
    if (charset_file[0] == 0xFF && (charset_file[1] = 0xFE)) {
        charset_loaded = 1;
        charset_swapped = 0;
    } else if (charset_file[1] == 0xFF && (charset_file[0] = 0xFE)) {
        charset_loaded = 1;
        charset_swapped = 1;
    }
    charset_codes = (u16 *)&charset_file[2];
    charset_glyph_count = charset_glyph_count_get();
}

/* Returns the Unicode code of the font's character INDEX. ASCII characters have their own code. */
s16 charset_code_at(s32 index) {
    s32 code;
    u16 entry;
    if (index >= 0x80 && charset_loaded != 0) {
        entry = charset_codes[index - 0x21];
        code = (s16)entry;
        index = code;
        if (charset_swapped != 0) {
            index = ((code & 0xFF) << 8) | ((code >> 8) & 0xFF);
        }
    }
    return index;
}

/* Returns the text code (one byte, or two for the font's other characters) of the Unicode character CODE, a space
   when the font does not have it. The codes 0x00, 0x25 ('%') and 0x5C ('\') are not used as a second byte. */
s32 charset_from_ucs2(s16 code) {
    s32 found = -1;
    s32 i;
    s32 end;
    s32 next;
    s16 here;

    if (charset_loaded == 0) {
        return code & 0xFF;
    }
    next = charset_first_code;
    end = charset_glyph_count < charset_ascii_count ? charset_glyph_count : charset_ascii_count;
    for (i = 0; i < end && found < 0; i++) {
        if (i == code - 0x20) {
            found = code;
        }
    }
    for (i = end; found < 0 && i < charset_glyph_count; i++) {
        here = charset_code_at(i);
        if ((u16)here >= 0x80) {
            switch (next & 0xFF) {
            case 0:
            case 0x25:
            case 0x5C:
                next++;
                break;
            }
            if (here == code) {
                found = next + charset_code_base;
            }
            next++;
        }
    }
    return found > -1 ? found : ' ';
}

/* Converts the big-endian UCS-2 text SRC to the font's text codes. */
void ucs2_to_charset(u8 *src, u8 *dst) {
    s32 n = 0;
    s32 code;

    charset_open();
    while (src[0] | src[1]) {
        code = charset_from_ucs2((s16)(src[0] << 8 | src[1]));
        if (code & 0x8000) {
            dst[n++] = (s16)code >> 8;
        }
        dst[n++] = code;
        src += 2;
    }
    dst[n] = 0;
}
