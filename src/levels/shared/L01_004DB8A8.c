#include "common.h"
#include "names/levels/frontbin.h"
#include "names/variants/levels/shared/l01_004db8a8.h"

/* localdecomp:start func_L01_004DB8A8 */
extern void draw_callback2_add(void (*)(), s32);
extern void func_L01_004DB8A8();

extern void message_screen_moby_draw();

/* Queues `message_screen_moby_draw` as a draw callback for the moby. */
void func_L01_004DB8A8(s32 moby) {
    draw_callback2_add(message_screen_moby_draw, moby);
}
/* localdecomp:end func_L01_004DB8A8 */
