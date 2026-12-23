#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003A3A20 */
void moby_set_state(s32, s32, s32);
void obani_colour_lamp_colours_advance(void *arg0);
extern s32 obani_lamp_colours[];

/* While the moby is visible, advances the shared light colors and, in state 1, gives the moby
   the color that matches its class (0x1B44 upward). */
void obani_colour_lamp_update(void *moby) {
    s32 *colours;
    u32 colour_index;
    s32 colour;
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        obani_colour_lamp_colours_advance(moby);
        switch (*(u8 *)((u8 *)moby + 0x20)) {
        case 0:
            moby_set_state((s32) moby, 1, -1);
            break;
        case 1:
            colours = obani_lamp_colours;
            colour_index = *(s16 *)((u8 *)moby + 0xAA) - 0x1B44;
            do {
                colour = colours[colour_index];
            } while (0);
            *(s32 *)((u8 *)moby + 0x78) = colour;
            break;
        }
    }
}
/* localdecomp:end func_L21_003A3A20 */
