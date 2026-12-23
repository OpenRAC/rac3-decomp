#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/image_unpacker_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 *image_unpacker_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4768 */
typedef struct { u8 b[0x14]; } ImageUnpackerBoot;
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
