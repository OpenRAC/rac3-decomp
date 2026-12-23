#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006010D0 */
/*
 * Returns the word at +0 of the object p.
 */
extern s32 widget_get_position_mp();

s32 widget_get_position_mp(void *obj) {
    return *(s32 *)((u8 *)obj + 0x0);
}
/* localdecomp:end func_L39_006010D0 */

/* localdecomp:start func_L39_006010D8 */
/* Returns the word at +4 of the object obj. */
s32 widget_get_size_mp(void *obj) {
    return (*(s32 *)((u8 *)obj + 4));
}
/* localdecomp:end func_L39_006010D8 */

/* localdecomp:start func_L39_006010E0 */
/* Returns the word at +0xC of the object obj. */
s32 widget_get_color_mp(void *obj) {
    return (*(s32 *)((u8 *)obj + 0xC));
}
/* localdecomp:end func_L39_006010E0 */
