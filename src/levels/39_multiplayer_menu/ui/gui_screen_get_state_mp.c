#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00610490 */
extern s32 gui_screen_get_state_mp();

typedef struct {
    /* 0x00 */ s32 widget;
} GuiScreenGetStateMpObj;


/* Returns the state of a GUI screen. Returns the word at +0 of the object p. */
s32 gui_screen_get_state_mp(GuiScreenGetStateMpObj *obj) {
    return obj->widget;
}
/* localdecomp:end func_L39_00610490 */
