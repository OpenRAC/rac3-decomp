#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "version.h"

/*
 * NTSC-U version of `mp_profile_editor_confirm_cancel` in
 * src/levels/39_multiplayer_menu/ui/mp_profile_editor_close.c: the dialog's float argument is 0.6f
 * where PAL passes 0.0f; everything else is the same. Its line has @ps2as: retail builds 0.6f with
 * lui/ori/mtc1 (Ps2EeAs's li.s), while PAL's 0.0f is a plain mtc1 of $zero under either assembler.
 */

/* localdecomp:start func_L39_006B4EE8 */
__asm__(".extern D_L39_00247A74_006B4EE8, 16");
__asm__(".extern D_L39_002492C4, 4");
extern s32 *D_L39_00247A74_006B4EE8;
extern s32 D_L39_002492C4;
s32 level_sound_play_now(s32, s32, s32);
extern s32 text_get_us(s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);

/* Ask to discard edits and schedule a return to Profiles on Yes. Return 1 to consume Back. */
s32 mp_profile_editor_confirm_cancel_us(void) {
    level_sound_play_now(0x17, 0, 0);
    if (mp_menu_message_box(D_L39_00247A74_006B4EE8, 0, text_get_us(0x1CAA), 3, 0, BY_VERSION(0.6f, 0.6f, 0.0f)) == 1) {
        D_L39_002492C4 = 7;
    }
    return 1;
}
/* localdecomp:end func_L39_006B4EE8 */
