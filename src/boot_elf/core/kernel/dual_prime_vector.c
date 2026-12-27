#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"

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
void dualPrimeVector(S_130210 *dec, struct DualPrimeVectorDmv *dmv, int *dmvector, int mvx, int mvy)
{
    if (dec->picture_structure == 3) {
        if (dec->top_field_first) {
            dmv->unk_00 = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv->timer = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv->unk_08 = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv->unk_0C = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            dmv->unk_00 = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv->timer = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            dmv->unk_08 = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            dmv->unk_0C = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        dmv->unk_00 = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        dmv->timer = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == 1) {
            dmv->timer--;
        } else {
            dmv->timer++;
        }
    }
}
/* localdecomp:end func_00130210 */
