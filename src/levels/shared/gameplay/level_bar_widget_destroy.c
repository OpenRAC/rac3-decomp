#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_bar_widget_destroy.h"
#include "structs/boot_elf_records.h"

LINKER_REMNANT("asm/levels", func_L01_004CCDA0);

/* localdecomp:start func_L01_004CCDA8 */
extern void widget_destroy();
extern u8 level_bar_widget_vtable[];

/* Destructor of a widget subclass: restores this class's vtable, then runs the shared
   destructor. */
void level_bar_widget_destroy(struct BarWidgetDestroyRecord *widget) {
    widget->unk_24 = level_bar_widget_vtable;
    widget_destroy(widget);
}
/* localdecomp:end func_L01_004CCDA8 */
