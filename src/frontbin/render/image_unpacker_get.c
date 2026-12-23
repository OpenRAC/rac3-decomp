#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/image_unpacker_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *image_unpacker_get(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

/* localdecomp:start func_003B43B0 */
typedef struct { u8 b[0x14]; } ImageUnpackerBoot;
extern ImageUnpackerBoot static_image_unpackers[];
extern s32 image_unpackers_constructed;
extern void **image_unpacker_init(void **);
/* Returns image unpacker idx (of four), constructing them all on first use. */
s32 *image_unpacker_get(s32 index) {
    s32 i;
    ImageUnpackerBoot *unpacker;
    if (image_unpackers_constructed == 0) {
        unpacker = static_image_unpackers;
        i = 3;
        do {
            image_unpacker_init((void **)unpacker);
            i--;
            unpacker++;
        } while (i != -1);
        image_unpackers_constructed = 1;
    }
    return (s32 *)&static_image_unpackers[index];
}
/* localdecomp:end func_003B43B0 */
