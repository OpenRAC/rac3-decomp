#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0069E1A8 */
/* mp_controls_bind: (screen, profile) Set the profile to edit, or zero for a detached controls
 * screen. */
void mp_controls_bind(void *screen, s32 profile) {
    *(s32 *)((u8 *)screen + 0x2C8) = profile;
}
/* localdecomp:end func_L39_0069E1A8 */

/* localdecomp:start func_L39_0069E1B0 */
extern char mp_controls_empty_text[];
extern char mp_controls_glyph_pair_format[];
extern char mp_controls_glyph_17_format[];
extern char mp_controls_glyph_16_format[];
extern f32 mp_control_label_positions[]; /* 12 x {x, y, z} */
extern char *text_get(s32 id);
extern int mp_sprintf(char *, char *, ...);

typedef struct ControlsWidgetMethods ControlsWidgetMethods;
typedef struct ControlsWidget {
    u8 pad[0x60];
    ControlsWidgetMethods *methods;
} ControlsWidget;
struct ControlsWidgetMethods {
    u8 pad[0x1C];
    void (*setState)(ControlsWidget *, s32, s32);
    u8 pad20[4];
    void (*setText)(ControlsWidget *, char *);
    void (*setPosition)(ControlsWidget *, f32, f32);
};

/* mp_controls_refresh_diagram: (screen) Position the twelve captions for the current layout and
 * hide the empty ones. */
void mp_controls_refresh_diagram(u8 *screen) {
    char firstAction[0x20];
    char secondAction[0x20];
    char lastAction[0x20];
    char **table;
    ControlsWidget **labels;
    s32 i;
    f32 *positions;
    f32 *labelY;


    mp_sprintf(firstAction, mp_controls_glyph_pair_format, text_get(0x12C));
    mp_sprintf(secondAction, mp_controls_glyph_17_format, text_get(0x181D));
    mp_sprintf(lastAction, mp_controls_glyph_16_format, text_get(0x1826));
    {
        char *layoutZero[12] = {
            text_get(0x180D), firstAction, text_get(0x180A), text_get(0x1815),
            text_get(0x8E6), text_get(0x1810), text_get(0x1809), text_get(0x1811),
            text_get(0x194B), text_get(0x180E), text_get(0x181C), mp_controls_empty_text,
        };
        char *layoutOne[12] = {
            text_get(0x1820), secondAction, text_get(0x194B), text_get(0x1815),
            text_get(0x8E6), text_get(0x1822), text_get(0x181E), text_get(0x1823),
            text_get(0x194B), text_get(0x1820), text_get(0x1825), lastAction,
        };
        char *layoutTwo[12] = {
            text_get(0x1816), secondAction, text_get(0x194B), text_get(0x1815),
            text_get(0x8E6), text_get(0x1818), text_get(0x181B), text_get(0x1819),
            text_get(0x194B), text_get(0x1816), text_get(0x181C), mp_controls_empty_text,
        };

        if (*(s32 *)(screen + 0x2A8) == 0) {
            table = layoutZero;
        } else if (*(s32 *)(screen + 0x2A8) == 1) {
            table = layoutOne;
        } else {
            table = layoutTwo;
        }
        labels = (ControlsWidget **)(screen + 0x12C);
        positions = mp_control_label_positions;
        for (i = 0; i < 12; i++) {
            char *caption = table[i];
            (*labels)->methods->setText(*labels, caption);
            labelY = &positions[i * 3 + 1];
            (*labels)->methods->setPosition(*labels, labelY[-1], labelY[0]);
            (*labels)->methods->setState(*labels, *(u8 *)caption != 0, 0);
            labels++;
        }

    }
}
/* localdecomp:end func_L39_0069E1B0 */

LINKER_REMNANT("asm/levels", func_L39_0069E5B8);
