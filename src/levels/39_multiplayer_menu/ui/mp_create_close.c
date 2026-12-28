#include "common.h"
#include "version.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069A600 */
extern void mp_menu_close(void *);
extern void mp_create_close(void *);

extern s32 mp_menu_slot_pop();
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 4");
extern void font_color_codes_set(s32);
/* Pop the GUI slot and close the Create Game widgets. */
void mp_create_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
#ifdef VERSION_ASIA
    font_color_codes_locked = 0;
    font_color_codes_set(1);
#endif
}
/* localdecomp:end func_L39_0069A600 */
