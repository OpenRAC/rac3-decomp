#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/message_screen_moby_queue_draw.h"

/* localdecomp:start func_L01_004DB8A8 */
extern void draw_callback2_add(void (*)(), s32);
extern void message_screen_moby_queue_draw();

extern void message_screen_moby_draw();

/* Queues `message_screen_moby_draw` as a draw callback for the moby. */
void message_screen_moby_queue_draw(s32 moby) {
    draw_callback2_add(message_screen_moby_draw, moby);
}
/* localdecomp:end func_L01_004DB8A8 */
