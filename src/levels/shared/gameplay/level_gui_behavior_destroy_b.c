#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_gui_behavior_destroy_b.h"

/* localdecomp:start func_L01_004CC678 */
extern void gui_behavior_destroy_004CC678();

/* Calls `gui_behavior_destroy` and nothing else. */
void level_gui_behavior_destroy_a(void) {
    gui_behavior_destroy_004CC678();
}
/* localdecomp:end func_L01_004CC678 */

/* localdecomp:start func_L01_004CC698 */
extern void gui_behavior_destroy_004CC698();

/* Calls `gui_behavior_destroy` and nothing else. */
void level_gui_behavior_destroy_b(void) {
    gui_behavior_destroy_004CC698();
}
/* localdecomp:end func_L01_004CC698 */

/* localdecomp:start func_L01_004CC6B8 */
extern s32 D_L01_001DB138[];
extern void func_L01_004CC418();

extern s32 D_L01_001DB138[2];
/* Destructor of a derived widget class: sets its vtable, then runs the base destructor with the
   same flags. */
void func_L01_004CC6B8(void **object, s32 flags) {
    *object = D_L01_001DB138;
    func_L01_004CC418(object, flags);
}
/* localdecomp:end func_L01_004CC6B8 */

/* localdecomp:start func_L01_004CC6D8 */
extern s32 D_L01_001DB120[];
extern void func_L01_004CC418();

extern s32 D_L01_001DB120[2];
/* Destructor of another derived widget class: sets its vtable, then runs the base destructor
   with the same flags. */
void func_L01_004CC6D8(void **object, s32 flags) {
    *object = D_L01_001DB120;
    func_L01_004CC418(object, flags);
}
/* localdecomp:end func_L01_004CC6D8 */
