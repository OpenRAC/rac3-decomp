#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* declared by functions of L21_003A3BA0.c, which this file was cut from */
extern s32 rand_below(s32 a0);

/* localdecomp:start func_L21_003A4500 */
extern s32 damage_queue_get(void *, s32, s32);
extern void obani_float_lamp_destroy(u8 *a0);
extern void obani_float_lamp_aim(u8 *a0, u8 *a1);
extern void obani_float_lamp_blink(u8 *a0, u8 *a1);
extern s32 obani_float_lamp_palette[];
extern s32 obani_float_lamp_colours[];

/* Update for a floating moby with blinking lights: unless pvars +0x58 is set, any damage
   destroys it; otherwise it sets itself up, then keeps aiming at the hero and blinking. */
void obani_float_lamp_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;

    if (*(s32 *)(pvars + 0x58) == 0 && damage_queue_get(moby, -1, 0)) {
        obani_float_lamp_destroy(moby);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        obani_float_lamp_init(moby, pvars);
        *(s32 *)(pvars + 0x50) = rand_below(3);
        for (i = 0; i < 3; i++) {
            obani_float_lamp_colours[i] = obani_float_lamp_palette[rand_below(4)];
        }
        break;
    case 1:
        obani_float_lamp_aim(moby, pvars);
        obani_float_lamp_blink(moby, pvars);
        break;
    }
}
/* localdecomp:end func_L21_003A4500 */
