#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D2050 */
/* from rac4-decomp's func_003F7478, renamed */
/* dnas_sha1_init: Set the five starting words of the DNAS SHA-1 state. */
void dnas_sha1_init(unsigned int *state) {
    state[0] = 0x67452301;
    state[1] = 0xEFCDAB89;
    state[2] = 0x98BADCFE;
    state[3] = 0x10325476;
    state[4] = 0xC3D2E1F0;
}
/* localdecomp:end func_L39_004D2050 */
