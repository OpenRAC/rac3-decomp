#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003FD578 */
typedef struct {
    s32 values[10];
} TextPage;

extern TextPage text_screen_pages_us[];

/* Stores ten values into slot `index` (ignored when index is 32 or more) of a table of ten-word
 * records; the tenth value is stored as tenth * 45 + 240. */
void text_screen_set_page(s32 first, s32 second, s32 third, s32 fourth, s32 fifth,
                        s32 sixth, s32 seventh, s32 eighth, s32 ninth, s32 tenth, u32 index) {
    if (index >= 32u) {
        return;
    }
    text_screen_pages_us[index].values[0] = first;
    text_screen_pages_us[index].values[1] = second;
    text_screen_pages_us[index].values[2] = third;
    text_screen_pages_us[index].values[3] = fourth;
    text_screen_pages_us[index].values[4] = fifth;
    text_screen_pages_us[index].values[5] = sixth;
    text_screen_pages_us[index].values[6] = seventh;
    text_screen_pages_us[index].values[7] = eighth;
    text_screen_pages_us[index].values[8] = ninth;
    text_screen_pages_us[index].values[9] = tenth * 45 + 240;
}
/* localdecomp:end func_L01_003FD578 */
