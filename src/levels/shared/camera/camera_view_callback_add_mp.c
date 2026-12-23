#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00578D30 */
extern s32 view_callback_counts[2];
extern void (*camera_view_callbacks_mp[][16])(s32);

/* Adds a callback to one of the two per-index callback queues, unless it is already there or the
   queue holds 16. */
void camera_view_callback_add_mp(s32 queue, void (*fn)(s32)) {
    s32 i;
    if (view_callback_counts[queue] < 16) {
        for (i = 0; i < view_callback_counts[queue]; i++) {
            if (fn == camera_view_callbacks_mp[queue][i]) return;
        }
        {
            s32 count = view_callback_counts[queue];
            view_callback_counts[queue] = count + 1;
            camera_view_callbacks_mp[queue][count] = fn;
        }
    }
}
/* localdecomp:end func_L39_00578D30 */

/* localdecomp:start func_L39_00578DB8 */
extern s32 view_callback_counts[2];
extern void (*camera_view_callbacks_mp[][16])(s32);
/* from rac4-decomp's func_0043A470 */
void camera_view_callbacks_run_mp(s32 queue) {
    s32 i;
    for (i = 0; i < view_callback_counts[queue]; i++) camera_view_callbacks_mp[queue][i](queue);
    view_callback_counts[queue] = 0;
}
/* localdecomp:end func_L39_00578DB8 */
