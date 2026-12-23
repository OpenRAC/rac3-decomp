#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00494120 */
/* Returns the word at +8 of the given record. The multiplayer menu's callers use it as the
   digest length of a hash method. */
s32 hash_method_digest_size(void *method) {
    return *(s32 *)((u8 *)method + 0x8);
}
/* localdecomp:end func_L01_00494120 */
