#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 bytes[32];
} KeyState_1917B8;

typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 owner;
    u8 pad18[4];
    s32 state;
    u8 pad20[0xE0 - 0x20];
    KeyState_1917B8 held;
    u8 pad100[0x110 - 0x100];
} Keyboard_1917B8;

typedef struct {
    u8 pad00[0x2C];
    s32 lock;
    u8 pad30[0x10];
    s32 keyboardCount;
    u8 pad44[0x58 - 0x44];
    s32 openCount;
    u8 pad5C[0x88 - 0x5C];
    Keyboard_1917B8 keyboards[4];
} Input_1917B8;

extern Input_1917B8 D_001EB760;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start func_001917B8 */
s32 func_001917B8(s32 port) {
    Keyboard_1917B8 *keyboard;
    s32 index = port - 1;

    if (D_001EB760.keyboardCount < index || index < 0) {
        return 0x80000004;
    }
    keyboard = &D_001EB760.keyboards[index];
    func_001262A0(D_001EB760.lock);
    if (keyboard->owner != 0 && keyboard->owner == port) {
        D_001EB760.openCount--;
        keyboard->owner = 0;
    }
    if (keyboard->state == 4) {
        keyboard->state = 1;
    }
    func_00126280(D_001EB760.lock);
    return 0;
}
/* localdecomp:end func_001917B8 */
/* localdecomp:start func_00191878 */
s32 func_00191878(s32 port, KeyState_1917B8 *out) {
    Keyboard_1917B8 *keyboard;
    s32 result;

    port--;
    if (D_001EB760.keyboardCount < port || port < 0 || out == 0) {
        return 0x80000004;
    }
    keyboard = &D_001EB760.keyboards[port];
    switch (keyboard->state) {
    case 4:
        result = 1;
        break;
    case 1:
    case 2:
        result = 0x8000000F;
        break;
    case 6:
        result = 0x80000006;
        break;
    default:
        result = 0x80000000;
        break;
    }
    if (result != 1) {
        return result;
    }
    if (keyboard->error != 0) {
        return keyboard->error;
    }
    func_001262A0(D_001EB760.lock);
    *out = keyboard->held;
    func_00126280(D_001EB760.lock);
    return 0;
}
/* localdecomp:end func_00191878 */
LINKER_REMNANT("asm/mp_core/remnants", func_001919B0);
