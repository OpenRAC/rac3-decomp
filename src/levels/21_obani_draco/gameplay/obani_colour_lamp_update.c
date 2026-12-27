#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003A3A20 */
void moby_set_state(s32, s32, s32);
void obani_colour_lamp_colours_advance(void *arg0);
extern s32 obani_lamp_colours[];

/* While the moby is visible, advances the shared light colors and, in state 1, gives the moby
   the color that matches its class (0x1B44 upward). */
void obani_colour_lamp_update(struct Moby *moby) {
    s32 *colours;
    u32 colour_index;
    s32 colour;
    if (moby->in_view != 0) {
        obani_colour_lamp_colours_advance(moby);
        switch (moby->state) {
        case 0:
            moby_set_state((s32) moby, 1, -1);
            break;
        case 1:
            colours = obani_lamp_colours;
            colour_index = moby->oclass - 0x1B44;
            do {
                colour = colours[colour_index];
            } while (0);
            moby->glow_color = colour;
            break;
        }
    }
}
/* localdecomp:end func_L21_003A3A20 */
