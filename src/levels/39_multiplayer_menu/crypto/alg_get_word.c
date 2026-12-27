#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} AlgGetWordRec;


/* localdecomp:start func_L39_00508448 */
/* Copies a word: *arg1 = *arg0. Returns 0. Parameters: arg0 the source, arg1 the destination. */
s32 alg_get_word(s32 *src, s32 *dst) {
    *dst = *src;
    return 0;
}
/* localdecomp:end func_L39_00508448 */

/* localdecomp:start func_L39_00508458 */
void rsa_public_key_free(void);

/*
 * Stores the function `rsa_public_key_free` at +8 of a record and returns 0. Parameter arg0 is the
 * record.
 */
s32 alg_set_default_hook(AlgGetWordRec *rec) {
    rec->unk_08 = rsa_public_key_free;
    return 0;
}
/* localdecomp:end func_L39_00508458 */
