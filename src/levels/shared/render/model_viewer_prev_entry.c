#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/model_viewer_prev_entry.h"
#include "structs/camera_types.h"
#include "structs/ui_types.h"

typedef struct {
    s32 story_flag_index;
    s32 pad[3];
} Ent;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* localdecomp:start func_L01_0049B428 */

extern u8 story_flags[];
extern Ent model_viewer_entries[];

/* Returns the previous model viewer entry, wrapping around the 15, whose item is owned; returns
   cur if there is no other. */
s32 model_viewer_prev_entry(s32 current)
{
    s32 step;
    s32 index;

    for (step = 1; step < 15; step++) {
        index = current - step;
        if (index < 0) {
            index += 15;
        }
        if (story_flags[model_viewer_entries[index].story_flag_index] != 0) {
            return index;
        }
    }
    return current;
}
/* localdecomp:end func_L01_0049B428 */

/* localdecomp:start func_L01_0049B490 */
/* Returns the next model viewer entry, wrapping around the 15, whose item is owned; returns a0
   if there is no other. Passing -1 finds the first. */
s32 model_viewer_next_entry(s32 current) {
    s32 step;
    s32 index;
    for (step = 1; step < 15; step++) {
        index = current + step;
        if (index >= 15) index -= 15;
        if (story_flags[((ModelViewerEntry *)&model_viewer_entries)[index].a]) return index;
    }
    return current;
}
/* localdecomp:end func_L01_0049B490 */

/* localdecomp:start func_L01_0049B4F8 */
extern s32 model_viewer_screen(void);

extern s32 model_viewer_screen_ready;
extern s32 model_viewer_screen_record[2];
extern void model_viewer_start();
extern void model_viewer_stop();
extern void model_viewer_update();
extern void model_viewer_pre_draw(void);
extern void model_viewer_draw();
/* Returns the model viewer screen record, setting it up with its five callbacks on first use. */
s32 model_viewer_screen(void) {
    if (model_viewer_screen_ready == 0) {
        gui_screen_init(model_viewer_screen_record, (s32)model_viewer_start, (s32)model_viewer_stop, (s32)model_viewer_update, (s32)model_viewer_pre_draw, (s32)model_viewer_draw);
        model_viewer_screen_ready = 1;
    }
    return (s32)model_viewer_screen_record;
}
/* localdecomp:end func_L01_0049B4F8 */

/* localdecomp:start func_L01_0049B550 */
extern s32 unlock_menu_screen_get(void);

extern s32 unlock_menu_screen_ready;
extern s32 unlock_menu_screen[2];
extern void unlock_menu_start();
extern void unlock_menu_exit();
extern void unlock_menu_update();
extern void unlock_menu_pre_draw(void);
extern void unlock_menu_post_draw();
/* Returns the screen record of the unlockable-entries menu (title string 0x1C2), setting it up
   with its five callbacks on first use. */
s32 unlock_menu_screen_get(void) {
    if (unlock_menu_screen_ready == 0) {
        gui_screen_init(unlock_menu_screen, (s32)unlock_menu_start, (s32)unlock_menu_exit, (s32)unlock_menu_update, (s32)unlock_menu_pre_draw, (s32)unlock_menu_post_draw);
        unlock_menu_screen_ready = 1;
    }
    return (s32)unlock_menu_screen;
}
/* localdecomp:end func_L01_0049B550 */
