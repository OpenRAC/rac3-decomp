#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004DB040 */
s32 bio_free(void *arg0);

/* Release the chain starting at bio, stopping when another owner still holds a reference. */
void bio_free_all(struct BioFreeAllBio *bio) {
    s32 references;
    void *current;
    while (bio != 0) {
        current = bio;
        references = bio->references;
        bio = bio->unk_24;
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

/* Propagate the next BIO's retry flags and reason to bio. */
void bio_copy_next_retry(struct BioRecord *bio) {
    bio_add_flags(bio, bio_retry_flags(bio->bio));
    bio->unk_18 = ((struct BioRecord *)bio->bio)->unk_18;
}
/* localdecomp:end func_L39_004DB090 */

LINKER_REMNANT("asm/levels", func_L39_004DB0D0);
