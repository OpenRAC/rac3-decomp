#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/render_types.h"

/* The NTSC-U counterpart stores 5 in the hold state. */
/* localdecomp:start func_U_00397E08 */
/* Update callback of the ammo counter widget: copies the value, clamped to 0..max, into the shown
   field. While the hold timer is at least 5 (which it caps at 5) it advances two opening steps
   (each up to 8); otherwise it winds them back and then lets the widget hide. */
void hud_ammo_widget_update_boot_us(HudAmmoCounter *p) {
    u8 *b = p->b;
    s32 t = *p->unk_0C;
    s32 a = p->max;
    p->max2 = t;
    if (a < t) {
        p->max2 = a;
    } else if (t < 0) {
        p->max2 = 0;
    }
    if (p->hold_timer >= 5) {
        p->hold_timer = 5;
        if (b[0] < 8) {
            b[0]++;
        } else if (b[1] < 8) {
            b[1]++;
        }
    } else {
        p->fade_level = 1;
        if (b[1] != 0) {
            b[1]--;
        } else if (b[0] != 0) {
            b[0]--;
        } else {
            p->fade_level = -6;
        }
    }
}
/* localdecomp:end func_U_00397E08 */
