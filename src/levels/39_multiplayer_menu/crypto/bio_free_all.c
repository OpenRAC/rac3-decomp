#include "common.h"

/* localdecomp:start func_L39_004DB040 */
s32 func_L39_004DAAB0(void *arg0);

/* bio_free_all: Release the chain starting at bio, stopping when another owner still holds a
 * reference. */
void func_L39_004DB040(void *bio) {
    s32 references;
    void *current;
    while (bio != 0) {
        current = bio;
        references = *(s32 *)((u8 *)bio + 0x2C);
        bio = *(void **)((u8 *)bio + 0x24);
        func_L39_004DAAB0(current);
        if (references >= 2) {
            break;
        }
    }
}
/* localdecomp:end func_L39_004DB040 */

/* localdecomp:start func_L39_004DB090 */
s32 func_L39_004BB440(void *arg0);
void func_L39_004BB3F0(void *arg0, s32 arg1);

/* bio_copy_next_retry: Propagate the next BIO's retry flags and reason to bio. */
void func_L39_004DB090(void *bio) {
    func_L39_004BB3F0(bio, func_L39_004BB440(*(void **)((u8 *)bio + 0x24)));
    *(s32 *)((u8 *)bio + 0x18) = *(s32 *)(*(u8 **)((u8 *)bio + 0x24) + 0x18);
}
/* localdecomp:end func_L39_004DB090 */

LINKER_REMNANT("asm/levels", func_L39_004DB0D0);
