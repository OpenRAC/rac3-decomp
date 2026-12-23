#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_answer_get.h"

/* localdecomp:start func_L01_00498108 */
extern s32 popup_answer_00498108;

/* Clears `popup_answer`, probably the last popup's result. */
void popup_answer_clear(void) { popup_answer_00498108 = 0; }
/* localdecomp:end func_L01_00498108 */

/* localdecomp:start func_L01_00498110 */
extern s32 popup_answer_00498110;
/* Returns `popup_answer`, probably the last popup's result; menus compare it with 2 after their
   popup closes. */
s32 popup_answer_get(void) {
    return popup_answer_00498110;
}
/* localdecomp:end func_L01_00498110 */
