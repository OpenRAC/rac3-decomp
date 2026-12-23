#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00602240 */
/*
 * Returns the address of the table `mp_gui_image_buffer`.
 */
extern u8 mp_gui_image_buffer[];

void *mp_gui_image_buffer_get(void) {
    return mp_gui_image_buffer;
}
/* localdecomp:end func_L39_00602240 */
