#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"

typedef char *va_list_00428400;

/* localdecomp:start func_L28_00428400 */
extern s32 text_get(s32);
extern void format_numbers_va(s32, s32, va_list_00428400);
extern void hud_message_show_holding_slot(void *);

/* Looks up a text by number, formats it with the following arguments and shows the result on
   screen; does nothing if the lookup returns 0. */
void message_show_formatted(s32 text_id, ...) {
    char message[0x200];
    s32 format;

    format = text_get(text_id);
    if (format != 0) {
        format_numbers_va((s32)message, format, (char *)__builtin_next_arg(text_id) - 0x38);
        hud_message_show_holding_slot(message);
    }
}
/* localdecomp:end func_L28_00428400 */
