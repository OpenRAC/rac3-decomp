#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00512EC0 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ unsigned long *words;
} MontgomeryModulusView;
extern unsigned long func_001306F8(unsigned long, unsigned long);
/* Computes the one-word Montgomery constant of an odd modulus (the negated inverse of its lowest
   word modulo 2^64), one bit at a time. An even modulus gives 0x107. Parameters: modulus the
   modulus, constant_out receives the constant. */
s32 montgomery_constant(MontgomeryModulusView *modulus, unsigned long *constant_out) {
    unsigned long low_word = *modulus->words;
    unsigned long bit, inverse, mask;
    s32 i;
    if ((low_word & 1) == 0) {
        return 0x107;
    }
    mask = 3;
    bit = 2;
    inverse = 1;
    if ((low_word & mask) > bit) {
        inverse += bit;
    }
    for (i = 0x3D; i >= 0; i--) {
        bit <<= 1;
        mask |= bit;
        if ((func_001306F8(low_word, inverse) & mask) > bit) {
            inverse += bit;
        }
    }
    *constant_out = ~inverse + 1;
    return 0;
}
/* localdecomp:end func_L39_00512EC0 */
