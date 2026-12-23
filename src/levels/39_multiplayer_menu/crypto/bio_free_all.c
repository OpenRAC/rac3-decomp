#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DB040 */
s32 bio_free(void *arg0);

/* bio_free_all: Release the chain starting at bio, stopping when another owner still holds a
 * reference. */
void bio_free_all(void *bio) {
    s32 references;
    void *current;
    while (bio != 0) {
        current = bio;
        references = *(s32 *)((u8 *)bio + 0x2C);
        bio = *(void **)((u8 *)bio + 0x24);
        bio_free(current);
        if (references >= 2) {
            break;
        }
    }
}
/* localdecomp:end func_L39_004DB040 */

/* localdecomp:start func_L39_004DB090 */
s32 bio_retry_flags(void *arg0);
void bio_add_flags(void *arg0, s32 arg1);

/* bio_copy_next_retry: Propagate the next BIO's retry flags and reason to bio. */
void bio_copy_next_retry(void *bio) {
    bio_add_flags(bio, bio_retry_flags(*(void **)((u8 *)bio + 0x24)));
    *(s32 *)((u8 *)bio + 0x18) = *(s32 *)(*(u8 **)((u8 *)bio + 0x24) + 0x18);
}
/* localdecomp:end func_L39_004DB090 */

LINKER_REMNANT("asm/levels", func_L39_004DB0D0);
