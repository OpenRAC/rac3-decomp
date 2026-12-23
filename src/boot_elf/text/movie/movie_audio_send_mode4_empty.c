#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_audio_send_mode4_empty.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B0400.c's earlier functions */
extern s32 front_movie_audio_send_mode4_empty(void);

/* localdecomp:start func_003B0F68 */
/* Empty: the mode 4 audio send routine does nothing. */
s32 front_movie_audio_send_mode4_empty(void) {
}
/* localdecomp:end func_003B0F68 */
