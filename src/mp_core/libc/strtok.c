#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern long func_001221D0(s32, s32, s32);
/* --- end of declarations from other files --- */

extern u8 *mp_libc_context;
extern char *func_00121ED0(char *, const char *, char **);

/* localdecomp:start func_00121EB0 */
/* strtok: Split text in place at delimiters. Pass null to resume from the runtime's saved
 * position. Return the next token or null. */
char *func_00121EB0(char *text, const char *delimiters) {
    return func_00121ED0(text, delimiters, (char **)(mp_libc_context + 0x5C));
}
/* localdecomp:end func_00121EB0 */

/* localdecomp:start func_00121ED0 */
/* strtok_r: Skip leading delimiters in text and terminate the next token in place. Store the
 * continuation in resume and return the token or null when exhausted. */
char *func_00121ED0(char *text, const char *delimiters, char **resume) {
    const char *candidate;
    int character, delimiter;
    char *token;

    if (text == 0 && (text = *resume) == 0) {
        return 0;
    }

again:
    character = *text++;
    for (candidate = delimiters; (delimiter = *candidate++) != 0; ) {
        if (character == delimiter)
            goto again;
    }
    if (character == 0) {
        *resume = 0;
        return 0;
    }
    token = text - 1;
    for (;;) {
        character = *text++;
        candidate = delimiters;
        do {
            if ((delimiter = *candidate++) == character) {
                if (character == 0)
                    text = 0;
                else
                    text[-1] = 0;
                *resume = text;
                return token;
            }
        } while (delimiter != 0);
    }
}
/* localdecomp:end func_00121ED0 */

extern const u8 mp_character_classes[]; /* _ctype_ */

/* localdecomp:start strtol_r */
/* strtol_r: Parse a signed long from text using base or prefix detection for zero. Return the
 * value and optionally set end. Saturate on overflow and write error 34 to errorSlot. */
long strtol_r(s32 *errorSlot, const char *text, char **end, s32 base) {
    const char *cursor = text;
    unsigned long magnitude;
    s32 character;
    unsigned long cutoff;
    s32 negative = 0, scanState, lastDigitLimit;

    do {
        character = *cursor++;
    } while ((mp_character_classes + 1)[character] & 8);
    if (character == '-') {
        negative = 1;
        character = *cursor++;
    } else if (character == '+')
        character = *cursor++;
    if ((base == 0 || base == 16) && character == '0' && (*cursor == 'x' || *cursor == 'X')) {
        character = cursor[1];
        cursor += 2;
        base = 16;
    }
    if (base == 0)
        base = character == '0' ? 8 : 10;
    cutoff = negative ? -(unsigned long)(-0x7fffffffffffffffL - 1) : 0x7fffffffffffffffL;
    lastDigitLimit = cutoff % (unsigned long)base;
    cutoff /= (unsigned long)base;
    for (magnitude = 0, scanState = 0;; character = *cursor++) {
        if ((mp_character_classes + 1)[character] & 4)
            character -= '0';
        else if ((mp_character_classes + 1)[character] & 3)
            character -= ((mp_character_classes + 1)[character] & 1) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (character < base) {
            if (scanState < 0 || magnitude > cutoff || (magnitude == cutoff && character > lastDigitLimit))
                scanState = -1;
            else {
                scanState = 1;
                magnitude *= base;
                magnitude += character;
            }
        } else
            break;
    }
    if (scanState < 0) {
        magnitude = negative ? (-0x7fffffffffffffffL - 1) : 0x7fffffffffffffffL;
        *errorSlot = 34;
    } else if (negative)
        magnitude = -magnitude;
    if (end != 0)
        *end = (char *)(scanState ? cursor - 1 : text);
    return magnitude;
}
/* localdecomp:end strtol_r */

/* localdecomp:start func_001221D0 */
extern void *mp_libc_context_001221D0[];
extern long strtol_r(s32 *, const char *, char **, s32);

/* strtol: Return the signed long parsed from text in base, optionally storing the first
 * unused position at end. Use the current error context. */
long func_001221D0(s32 text, s32 end, s32 base)
{
    return strtol_r(mp_libc_context_001221D0[0], text, end, base);
}
/* localdecomp:end func_001221D0 */
TEXT_FILL(1);
