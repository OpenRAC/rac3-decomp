#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} HashMethodDigestSizeMethod;


/* localdecomp:start func_L01_00494120 */
/* Returns the word at +8 of the given record. The multiplayer menu's callers use it as the
   digest length of a hash method. */
s32 hash_method_digest_size(HashMethodDigestSizeMethod *method) {
    return method->unk_08;
}
/* localdecomp:end func_L01_00494120 */
