#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `ship_set_destination` in src/levels/shared/vehicles/ship_ramp_close.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L01_003C5E20 */
extern void func_L01_003C5670_003C5E20(void *, ShipDestinationVars *);
extern s32 func_L01_003C4FE0_003C5E20(void *);
extern void func_L01_003C5F90_003C5E20(void *, ShipDestinationVars *, s32, s32, s32);
extern void func_L01_00441FB8_003C5E20(void *, s32, s32);
extern void func_L01_003C3C68_003C5E20(void *, ShipDestinationVars *);
extern void func_L01_003C3F30_003C5E20(void *, ShipDestinationVars *, s32);
extern void func_L01_003C55F8_003C5E20(void *, ShipDestinationVars *);
extern void func_L01_003C3A10_003C5E20(void *, ShipDestinationVars *);
extern f32 D_L01_001DECC0_003C5E20;
__asm__(".extern D_L01_001DECC0_003C5E20, 4");

/* Sets the ship up for the destination in vars +0x6BC. With fly_in set, an arrival path, and the
   hero not aboard, it starts the flight along that path at the lowest speed; otherwise it puts
   the ship straight on the destination cuboid and opens the ramp. */
void ship_set_destination_us(void *obj, ShipDestinationVars *s, s32 enabled) {
    func_L01_003C5670_003C5E20(obj, s);
    if (enabled && s->d[s->index] != -1 && !func_L01_003C4FE0_003C5E20(obj)) {
        func_L01_003C5F90_003C5E20(obj, s, s->d[s->index], s->a[s->index], 1);
        s->timer = D_L01_001DECC0_003C5E20 * 0.0166666675f;
        if (s->c[s->index] != -1) {
            func_L01_00441FB8_003C5E20(obj, 1, -1);
        } else {
            func_L01_00441FB8_003C5E20(obj, 2, -1);
        }
        func_L01_003C3C68_003C5E20(obj, s);
    } else {
        s->timer = 0;
        func_L01_003C3F30_003C5E20(obj, s, s->a[s->index]);
        if (s->b[s->index]) {
            func_L01_00441FB8_003C5E20(obj, 5, -1);
        } else {
            func_L01_00441FB8_003C5E20(obj, 4, -1);
        }
        func_L01_003C55F8_003C5E20(obj, s);
        func_L01_003C3A10_003C5E20(obj, s);
    }
}
/* localdecomp:end func_L01_003C5E20 */
