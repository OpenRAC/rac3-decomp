#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_action_vidcomic_request_3.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* localdecomp:start func_L01_004838A0 */
extern void *pause_menu_exit_screen_004838A0(void);
extern s32 gui_screen_set_next(s32);

/* Menu action: queues the exit screen, leaving the pause menu. */
void pause_menu_action_exit(void) {
    gui_screen_set_next(pause_menu_exit_screen_004838A0());
}
/* localdecomp:end func_L01_004838A0 */

/* localdecomp:start func_L01_004838C8 */
extern u8 vidcomic_level_request[];
extern void *pause_menu_exit_screen(void);

/* Menu action: sets the byte at `vidcomic_level_request` to 2 and leaves the pause menu. */
void pause_menu_action_vidcomic_request_2(void) {
    vidcomic_level_request[0] = 2;
    gui_screen_set_next(pause_menu_exit_screen());
}
/* localdecomp:end func_L01_004838C8 */

/* localdecomp:start func_L01_004838F8 */

/* Menu action: sets the byte at `vidcomic_level_request` to 3 and leaves the pause menu. */
void pause_menu_action_vidcomic_request_3(void) {
    vidcomic_level_request[0] = 3;
    gui_screen_set_next(pause_menu_exit_screen());
}
/* localdecomp:end func_L01_004838F8 */
