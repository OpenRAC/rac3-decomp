#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"

typedef struct MissionImageLoader MissionImageLoader;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 mission_list_scroll_offset;

/* localdecomp:start func_L01_0048DF60 */
__asm__(".extern D_L01_001D8CCC, 4");

/* Advances the list's scroll offset for the scroll state in `mission_screen_scroll_state`: 1 and 3 move it
   negative, 2 and 4 positive, with 3 and 4 four times as fast. */
void mission_list_scroll_advance(void) {
    f32 speed;
    f32 direction;

    speed = 0.0048076923f;
    switch (mission_screen_scroll_state[0]) {
    case 1:
        direction = -1.0f;
        break;
    case 3:
        direction = -1.0f;
        speed = 0.01923077f;
        break;
    case 2:
        direction = 1.0f;
        break;
    case 4:
        direction = 1.0f;
        speed = 0.01923077f;
        break;
    default:
        direction = 0.0f;
        break;
    }
    mission_list_scroll_offset += direction * speed;
}
/* localdecomp:end func_L01_0048DF60 */
