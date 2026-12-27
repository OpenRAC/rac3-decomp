#include "common.h"
#include "names/levels/level_39.h"
#include "structs/dnas_types.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */

/* localdecomp:start func_L39_004BD280 */
extern long func_001306F8(long, long);

/*
 * Mix each byte of text with its position. Return the folded hash or zero for null or empty text.
 */
unsigned long lh_string_hash(s8 *text)
{
    unsigned long hash = 0;
    long position;
    unsigned long value;
    s32 rotation;

    if (text == 0 || *text == 0) {
        return 0;
    }
    position = 0x100;
    do {
        value = position | *text++;
        rotation = (s32)((value >> 2) ^ value) & 0xF;
        position += 0x100;
        hash = (hash << rotation) | (hash >> (32 - rotation));
        hash = hash & 0xFFFFFFFF;
        hash = hash ^ func_001306F8(value, value);
    } while (*text != 0);
    return (hash >> 16) ^ hash;
}
/* localdecomp:end func_L39_004BD280 */
