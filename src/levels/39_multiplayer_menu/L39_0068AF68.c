#include "common.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
s32 func_L39_0068B3C0();

/* localdecomp:start func_L39_0068AF68 */
/*
 * Default event handling of a menu screen: moves the highlight between its widgets. Down (2)
 * selects the next usable widget (func_L39_0068B1E0) and Up (1) the previous one
 * (func_L39_0068B260), each with the move sound (3); Triangle (5) asks for back (screen request
 * +0x284 = 0x2C) with the back sound (0x17). Returns 1 when it used the event, otherwise 0.
 */
/* defined later in this file with S0_68B3C0 * parameters; declared without prototypes here so the types agree */
s32 func_L39_0068B3C0();
s32 func_L39_0068B1E0();
s32 func_L39_0068B260();
s32 func_L39_0068B2F8();
s32 func_L39_00688340(s32, s32, s32);
typedef struct { u8 pad[0x284]; s32 unk284; } S_0068AF68;
extern S_0068AF68 *D_L39_00247914[];

s32 func_L39_0068AF68(void *menu, s32 event) {
    s32 index;

    func_L39_0068B3C0(menu);
    if (event == 2) {
        index = func_L39_0068B1E0(menu, -1);
        if (index != -1) {
            func_L39_00688340(3, 0, 0);
        }
        func_L39_0068B2F8(menu, index, 2);
    } else if (event == 1) {
        index = func_L39_0068B260(menu, -1);
        if (index != -1) {
            func_L39_00688340(3, 0, 0);
        }
        func_L39_0068B2F8(menu, index, 1);
    } else if (event == 5) {
        D_L39_00247914[0]->unk284 = 0x2C;
        func_L39_00688340(0x17, 0, 0);
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_0068AF68 */
