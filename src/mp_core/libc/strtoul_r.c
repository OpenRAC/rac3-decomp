#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const u8 mp_character_classes[]; /* _ctype_ */

/* localdecomp:start strtoul_r */
/* strtoul_r: Read an unsigned long from text in base, detecting prefixes for base zero. Store
 * the first unused position if end is supplied. Return the value or the unsigned maximum with
 * error 34 in errorSlot on overflow. */
unsigned long strtoul_r(s32 *errorSlot, const char *text, char **end, s32 base) {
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
    cutoff = (unsigned long)-1 / (unsigned long)base;
    lastDigitLimit = (unsigned long)-1 % (unsigned long)base;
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
        magnitude = (unsigned long)-1;
        *errorSlot = 34;
    } else if (negative)
        magnitude = -magnitude;
    if (end != 0)
        *end = (char *)(scanState ? cursor - 1 : text);
    return magnitude;
}
/* localdecomp:end strtoul_r */

extern void *mp_libc_context[];
extern unsigned long strtoul_r(s32 *, const char *, char **, s32);

/* localdecomp:start func_00122430 */
/* strtoul: Parse text in base with the current context. Return the unsigned long and
 * optionally store the first unused position in end. */
unsigned long func_00122430(const char *text, char **end, s32 base) {
    return strtoul_r(mp_libc_context[0], text, end, base);
}
/* localdecomp:end func_00122430 */
TEXT_FILL(1);
