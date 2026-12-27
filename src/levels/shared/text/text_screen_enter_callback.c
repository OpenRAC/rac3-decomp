#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/text_screen_enter_callback.h"
#include "vu0.h"


/* localdecomp:start func_L01_00422FE0 */
extern void text_screen_enter();

/* Forwards its arguments unchanged to `text_screen_enter`. */
void text_screen_enter_callback(void) {
    text_screen_enter();
}
/* localdecomp:end func_L01_00422FE0 */

/* localdecomp:start func_L01_00423000 */
extern void text_screen_leave();

/* Forwards its arguments unchanged to `text_screen_leave`. */
void text_screen_leave_callback(void) {
    text_screen_leave();
}
/* localdecomp:end func_L01_00423000 */

/* localdecomp:start func_L01_00423020 */
extern void text_screen_update();

/* Forwards its arguments unchanged to `text_screen_update`. */
void text_screen_update_callback(void) {
    text_screen_update();
}
/* localdecomp:end func_L01_00423020 */

/* localdecomp:start func_L01_00423040 */
extern void text_screen_draw();

/* Forwards its arguments unchanged to `text_screen_draw`. */
void text_screen_draw_callback(void) {
    text_screen_draw();
}
/* localdecomp:end func_L01_00423040 */

LINKER_REMNANT("asm/levels", func_L01_00423060);
