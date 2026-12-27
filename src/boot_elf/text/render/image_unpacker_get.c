#include "common.h"
#include "names/boot_elf.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *image_unpacker_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4768 */
extern ImageUnpackerBoot static_image_unpackers[];
extern s32 image_unpackers_constructed;
extern void **image_unpacker_init(void **);
/* Returns unpack job `index` of four static ones, constructing them all on first use. */
s32 *image_unpacker_get(s32 index) {
    s32 i;
    ImageUnpackerBoot *job;
    if (image_unpackers_constructed == 0) {
        job = static_image_unpackers;
        i = 3;
        do {
            image_unpacker_init((void **)job);
            i--;
            job++;
        } while (i != -1);
        image_unpackers_constructed = 1;
    }
    return (s32 *)&static_image_unpackers[index];
}
/* localdecomp:end func_003B4768 */
