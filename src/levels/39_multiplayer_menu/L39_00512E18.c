#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void func_L39_005128E8(s32 *);

/* localdecomp:start func_L39_00512E18 */
typedef struct { s32 unk0; s32 count; unsigned long *words; } S_00512E18;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00512A40(s32, S_00512E18 *);
extern s32 func_L39_00513178(s32, S_00512E18 *, s32, s32, s32);
extern void func_L39_005128F8(S_00512E18 *);
/* Converts a number out of Montgomery form by a Montgomery multiplication with 1. Parameters:
   value the number, modulus the modulus, mont_constant its Montgomery constant, result receives
   the converted number. */
s32 func_L39_00512E18(s32 value, s32 modulus, s32 mont_constant, s32 result) {
    S_00512E18 one;
    s32 err;
    func_L39_005128E8((s32 *)&one);
    do {
        err = func_L39_00512A40(1, &one);
        if (err != 0) break;
        *one.words = 1;
        one.count = 1;
        err = func_L39_00513178(value, &one, modulus, mont_constant, result);
    } while (0);
    func_L39_005128F8(&one);
    return err;
}
/* localdecomp:end func_L39_00512E18 */
