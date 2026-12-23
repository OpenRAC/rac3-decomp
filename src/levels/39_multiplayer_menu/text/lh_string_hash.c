#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */
typedef struct LhashRetrieveView {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} LhashRetrieveView;
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* localdecomp:start func_L39_004BD280 */
/* ee29 near miss (needs @ee29 without -fopt-stack): only diff is $s0/$s1 swap (retail h in $s0, s in $s1; move s1,a0 before move s0,zero); tried h=0 after check, local copy of s (gives h in s0 but s copied late), for/while forms, char types */
extern long func_001306F8(long, long);

/* lh_string_hash: Mix each byte of text with its position. Return the folded hash or zero for
 * null or empty text. */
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
