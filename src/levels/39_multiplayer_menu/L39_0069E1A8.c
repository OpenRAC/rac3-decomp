#include "common.h"

/* localdecomp:start func_L39_0069E1A8 */
/* mp_controls_bind: (screen, profile) Set the profile to edit, or zero for a detached controls
 * screen. */
void func_L39_0069E1A8(void *screen, s32 profile) {
    *(s32 *)((u8 *)screen + 0x2C8) = profile;
}
/* localdecomp:end func_L39_0069E1A8 */

/* localdecomp:start func_L39_0069E1B0 */
extern char D_L39_00248340[];
extern char D_L39_00248348[];
extern char D_L39_00248350[];
extern char D_L39_00248358[];
extern f32 D_L39_004B03A0[]; /* 12 x {x, y, z} */
extern char *func_00381FF0(s32 id);
extern int func_00120048(char *, char *, ...);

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
void func_L39_0069E1B0(u8 *screen) {
    char firstAction[0x20];
    char secondAction[0x20];
    char lastAction[0x20];
    char **table;
    ControlsWidget **labels;
    s32 i;
    f32 *positions;
    f32 *labelY;


    func_00120048(firstAction, D_L39_00248348, func_00381FF0(0x12C));
    func_00120048(secondAction, D_L39_00248350, func_00381FF0(0x181D));
    func_00120048(lastAction, D_L39_00248358, func_00381FF0(0x1826));
    {
        char *layoutZero[12] = {
            func_00381FF0(0x180D), firstAction, func_00381FF0(0x180A), func_00381FF0(0x1815),
            func_00381FF0(0x8E6), func_00381FF0(0x1810), func_00381FF0(0x1809), func_00381FF0(0x1811),
            func_00381FF0(0x194B), func_00381FF0(0x180E), func_00381FF0(0x181C), D_L39_00248340,
        };
        char *layoutOne[12] = {
            func_00381FF0(0x1820), secondAction, func_00381FF0(0x194B), func_00381FF0(0x1815),
            func_00381FF0(0x8E6), func_00381FF0(0x1822), func_00381FF0(0x181E), func_00381FF0(0x1823),
            func_00381FF0(0x194B), func_00381FF0(0x1820), func_00381FF0(0x1825), lastAction,
        };
        char *layoutTwo[12] = {
            func_00381FF0(0x1816), secondAction, func_00381FF0(0x194B), func_00381FF0(0x1815),
            func_00381FF0(0x8E6), func_00381FF0(0x1818), func_00381FF0(0x181B), func_00381FF0(0x1819),
            func_00381FF0(0x194B), func_00381FF0(0x1816), func_00381FF0(0x181C), D_L39_00248340,
        };

        if (*(s32 *)(screen + 0x2A8) == 0) {
            table = layoutZero;
        } else if (*(s32 *)(screen + 0x2A8) == 1) {
            table = layoutOne;
        } else {
            table = layoutTwo;
        }
        labels = (ControlsWidget **)(screen + 0x12C);
        positions = D_L39_004B03A0;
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
