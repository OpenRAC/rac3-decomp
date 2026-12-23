#include "common.h"

typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} Object_005991D8;

/* localdecomp:start func_L39_0059A4A8 */

extern s32 D_L39_00241128[];
extern void func_00392A80(Object_005991D8 *, s32 *, s32 *);
extern s32 func_L39_005BF798(s32, s32, s32, s32, u8 *);
extern void func_L01_0047C518_0059A4A8(s32 *);

/* Takes the next entry off the pop-up queue and asks for the game mode that shows it (1 for kind
   0, 2 for kind 1). Returns 1 if the request was accepted; a refused request (negative result)
   empties the queue. */
s32 func_L39_0059A4A8(Object_005991D8 *queue) {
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
    func_00392A80(queue, &entry[0], &entry[1]);

    push_mode = 1;
    if ((u32)(D_L39_00241128[0] - 1) < 2) {
        push_mode = 2;
    }
    queue->mode68 = push_mode;

    if (entry[1] == 0) {
        result = func_L39_005BF798(1, push_mode, 0, entry[0], 0);
    } else if (entry[1] == 1) {
        result = func_L39_005BF798(2, push_mode, entry[0], 0, 0);
    }
    if (result < 0) {
        func_L01_0047C518_0059A4A8((s32 *)queue);
    }
    return result == 0;
inactive:
    return 0;
}
/* localdecomp:end func_L39_0059A4A8 */
