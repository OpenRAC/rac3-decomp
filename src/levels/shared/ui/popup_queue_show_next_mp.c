#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/ui/popup_queue_show_next_mp.h"

typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} PopupQueue;

/* localdecomp:start func_L39_0059A4A8 */

extern s32 mp_current_mode[];
extern void popup_queue_pop(PopupQueue *, s32 *, s32 *);
extern s32 game_mode_push_mp(s32, s32, s32, s32, u8 *);
extern void hud_gauges_stop(s32 *);

/* Takes the next entry off the pop-up queue and asks for the game mode that shows it (1 for kind
   0, 2 for kind 1). Returns 1 if the request was accepted; a refused request (negative result)
   empties the queue. */
s32 popup_queue_show_next_mp(PopupQueue *queue) {
    s32 result;
    s32 entry[2];
    s32 push_mode;

    if (queue->active == 0) {
        goto inactive;
    }
    queue->flag64 = 0;
    queue->flag6C = 1;
    entry[0] = 0;
    result = 0;
    entry[1] = 0;
    popup_queue_pop(queue, &entry[0], &entry[1]);

    push_mode = 1;
    if ((u32)(mp_current_mode[0] - 1) < 2) {
        push_mode = 2;
    }
    queue->mode68 = push_mode;

    if (entry[1] == 0) {
        result = game_mode_push_mp(1, push_mode, 0, entry[0], 0);
    } else if (entry[1] == 1) {
        result = game_mode_push_mp(2, push_mode, entry[0], 0, 0);
    }
    if (result < 0) {
        hud_gauges_stop((s32 *)queue);
    }
    return result == 0;
inactive:
    return 0;
}
/* localdecomp:end func_L39_0059A4A8 */
