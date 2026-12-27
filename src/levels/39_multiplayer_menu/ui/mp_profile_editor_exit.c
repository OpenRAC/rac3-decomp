#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_exit.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_006B7D80 */
__asm__(".extern D_001DDA64_sda, 4");
extern struct MpMenuManager *mp_menu_manager;
extern int mp_profile_editor_state;
extern void mp_menu_frame_install(void);
/* Request screen zero and reset the editor state. Return 1. */
int mp_profile_editor_exit(void)
{
    mp_menu_manager->goto_id = 0;
    mp_menu_frame_install();
    mp_profile_editor_state = 0;
    return 1;
}
/* localdecomp:end func_L39_006B7D80 */
