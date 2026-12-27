#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_003FD578 */

extern struct TextScreenPages text_screen_pages_us[];

/* Stores ten values into slot `index` (ignored when index is 32 or more) of a table of ten-word
 * records; the tenth value is stored as tenth * 45 + 240. */
void text_screen_set_page_us(s32 first, s32 second, s32 third, s32 fourth, s32 fifth,
                        s32 sixth, s32 seventh, s32 eighth, s32 ninth, s32 tenth, u32 index) {
    if (index >= 32u) {
        return;
    }
    text_screen_pages_us[index].unk_00 = first;
    text_screen_pages_us[index].first_text = second;
    text_screen_pages_us[index].last_text = third;
    text_screen_pages_us[index].unk_0C = fourth;
    text_screen_pages_us[index].unk_10 = fifth;
    text_screen_pages_us[index].unk_14 = sixth;
    text_screen_pages_us[index].state = seventh;
    text_screen_pages_us[index].unk_1C = eighth;
    text_screen_pages_us[index].line_height = ninth;
    text_screen_pages_us[index].unk_24 = tenth * 45 + 240;
}
/* localdecomp:end func_L01_003FD578 */
