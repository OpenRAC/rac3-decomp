#include "common.h"

typedef char *va_list_00428400;

/* localdecomp:start func_L28_00428400 */
extern s32 func_00381FF0(s32);
extern void func_L03_0044DC88(s32, s32, va_list_00428400);
extern void func_L01_0041D0F8(void *);

/* Looks up a text by number, formats it with the following arguments and shows the result on
   screen; does nothing if the lookup returns 0. */
void func_L28_00428400(s32 text_id, ...) {
    char message[0x200];
    s32 format;

    format = func_00381FF0(text_id);
    if (format != 0) {
        func_L03_0044DC88((s32)message, format, (char *)__builtin_next_arg(text_id) - 0x38);
        func_L01_0041D0F8(message);
    }
}
/* localdecomp:end func_L28_00428400 */
