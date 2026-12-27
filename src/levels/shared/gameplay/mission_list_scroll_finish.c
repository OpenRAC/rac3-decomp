#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mission_list_scroll_finish.h"
#include "structs/ui_types.h"

typedef struct MissionImageLoader MissionImageLoader;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 mission_list_count;
extern s32 mission_list_first_row;
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 mission_list_row_height;
extern f32 mission_list_scroll_offset;

/* localdecomp:start func_L01_0048E028 */
__asm__(".extern D_L01_001D8CCC, 4");
__asm__(".extern D_L01_001D8CA0, 4");
__asm__(".extern D_L01_001D8C78, 4");
__asm__(".extern D_L01_001D8C7C, 4");
extern s32 mission_screen_scroll_state_0048E028;

/* When the scroll offset has passed one row, moves the first visible row by one, clamped to the
   list, and ends the scroll. */
void mission_list_scroll_finish(void) {
    s32 first_row;
    s32 clamped_row;

    if (mission_list_scroll_offset > mission_list_row_height || mission_list_scroll_offset < -mission_list_row_height) {
        if (mission_screen_scroll_state_0048E028 == 1 || mission_screen_scroll_state_0048E028 == 3) {
            first_row = ++mission_list_first_row;
        } else {
            first_row = --mission_list_first_row;
        }
        clamped_row = (first_row > -1) ? first_row : 0;
        mission_screen_scroll_state[0] = 0;
        mission_list_scroll_offset = 0.0f;
        mission_list_first_row = (clamped_row < mission_list_count) ? clamped_row : mission_list_count - 1;
    }
}
/* localdecomp:end func_L01_0048E028 */
