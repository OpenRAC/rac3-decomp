#include "common.h"

/* localdecomp:start func_L01_003E1F48 */
extern u8 D_L01_001DF5A8[8];
__asm__(".extern D_L01_001DF5A8, 8");

/* Query hook, probably of a moby class: for query 0 stores 4 in the size output and returns the
   data block D_L01_001DF5A8; any other query returns 0. */
u8 *func_L01_003E1F48(s32 a0, s32 query, s32 *size_out) {
    if (query == 0) {
        *size_out = 4;
        return D_L01_001DF5A8;
    }
    return 0;
}
/* localdecomp:end func_L01_003E1F48 */
