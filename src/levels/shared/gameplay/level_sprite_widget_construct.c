#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/boot_elf_records.h"

/* localdecomp:start func_L01_004CD048 */
extern u8 *widget_construct(u8 *);

extern u8 level_sprite_widget_vtable[];
/* Constructor of a widget subclass: runs the base constructor, installs this class's vtable and
   returns the object. */
u8 *level_sprite_widget_construct(struct Widget *widget) {
    widget_construct(widget);
    widget->unk_24 = level_sprite_widget_vtable;
    return widget;
}
/* localdecomp:end func_L01_004CD048 */

LINKER_REMNANT("asm/levels", func_L01_004CD080);
