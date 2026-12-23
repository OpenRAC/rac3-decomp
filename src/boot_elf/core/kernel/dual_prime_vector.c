#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00130210 */
typedef struct {
    u8 pad0[0x184];
    int picture_structure;
    int top_field_first;
} S_130210;

/* Derives the two dual-prime motion vectors in dmv from the decoded vector (mvx, mvy) and the
   small offsets in dmvector (MPEG-2 video). Frame pictures (picture structure 3) scale by field
   order; field pictures fill only the first pair. */
void dualPrimeVector(S_130210 *dec, int *dmv, int *dmvector, int mvx, int mvy)
{
    if (dec->picture_structure == 3) {
        if (dec->top_field_first) {
            dmv[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv[2] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[3] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            dmv[0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv[2] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv[3] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        dmv[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        dmv[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == 1) {
            dmv[1]--;
        } else {
            dmv[1]++;
        }
    }
}
/* localdecomp:end func_00130210 */
