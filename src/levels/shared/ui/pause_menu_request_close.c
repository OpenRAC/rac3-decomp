#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_request_close.h"

/* localdecomp:start func_L01_0047DA90 */
extern s8 pause_menu_play_open_sound;

/* Sets `pause_menu_play_open_sound`, which makes the next opening of the pause menu play level sound 0x12. */
void pause_menu_request_open_sound(void) {
    pause_menu_play_open_sound = 1;
}
/* localdecomp:end func_L01_0047DA90 */

/* localdecomp:start func_L01_0047DAA0 */
extern u8 pause_menu_close_request_0047DAA0;

/* Raises the request to close the menu (`pause_menu_close_request`). */
void pause_menu_request_close(void) {
    pause_menu_close_request_0047DAA0 = 1;
}
/* localdecomp:end func_L01_0047DAA0 */

/* localdecomp:start func_L01_0047DAB0 */
extern u8 pause_menu_popup_open[];
extern u8 pause_menu_close_request;

/* Returns the menu close request flag. The request is dropped first while `pause_menu_popup_open` is set. */
u8 pause_menu_close_requested(void) {
    if (pause_menu_popup_open[0] != 0) {
        pause_menu_close_request = 0;
    }
    return pause_menu_close_request;
}
/* localdecomp:end func_L01_0047DAB0 */

/* localdecomp:start func_L01_0047DAC8 */
extern u8 pause_menu_close_request;

/* Clears the menu close request. */
void pause_menu_clear_close_request(void) {
    pause_menu_close_request = 0;
}
/* localdecomp:end func_L01_0047DAC8 */
