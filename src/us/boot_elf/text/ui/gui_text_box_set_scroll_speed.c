#include "common.h"
#include "names/us/boot_elf.h"

/* localdecomp:start func_U_003F0D38 */
typedef struct {
    u8 reserved[0x2C];
    u8 *state;
} Owner_003F0D38;

void text_box_widget_set_scroll_speed(Owner_003F0D38 *owner, f32 value) {
    *(f32 *)(owner->state + 0x50) = value;
}
/* localdecomp:end func_U_003F0D38 */
