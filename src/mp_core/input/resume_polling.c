#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 input_device_state[];
extern s32 func_001261F0(s32);

/* localdecomp:start input_resume_polling */
/* input_resume_polling: Resume the input thread when the lobby begins keyboard polling. Return 0
 * if the thread ID matches or the high error bit on failure. */
s32 input_resume_polling(void) {
    if (!input_device_state[12]) {
        return 0x80000000;
    }
    if (func_001261F0(input_device_state[12]) != input_device_state[12]) {
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end input_resume_polling */

extern s32 input_device_state[];
extern s32 func_001261D0(s32);

/* localdecomp:start input_suspend_polling */
/* input_suspend_polling: Suspend the input thread and request a close on its next poll. Return 0
 * or the high error bit on failure. */
s32 input_suspend_polling(void) {
    if (!input_device_state[12]) {
        return 0x80000000;
    }
    if (func_001261D0(input_device_state[12]) == input_device_state[12]) {
        /* Word 15 is the close request consumed after the next read. */
        input_device_state[15] = 1;
        return 0;
    }
    return 0x80000000;
}
/* localdecomp:end input_suspend_polling */
/* localdecomp:start keyboard_assign */
typedef struct {
    s16 words[5];
} KeyboardDescriptor;

typedef struct {
    u8 pad00[6];
    KeyboardDescriptor info;
    s32 error;
    s32 handle;
    s32 id;
    s32 state;
    u8 pad20[0xF0];
} KeyboardAssignment;

typedef struct {
    u8 pad00[0x2C];
    s32 lock;
    u8 pad30[0x10];
    s32 keyboardCount;
    u8 pad44[4];
    s32 lowestId;
    u8 pad4c[0x3C];
    KeyboardAssignment keyboards[1];
} Kb_00191698;

#define KB_00191698 ((Kb_00191698 *)input_device_state)

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* keyboard_assign: Assign id to the first newly attached keyboard and copy its descriptor to out.
 * Return 0 for a new or existing assignment or an error. */
s32 keyboard_assign(s32 id, KeyboardDescriptor *out) {
    KeyboardAssignment *keyboard;
    s32 slotIndex;

    if (id < 0 || out == 0) {
        return 0x80000004;
    }
    if (id < KB_00191698->lowestId) {
        KB_00191698->lowestId = id;
    }
    for (slotIndex = 0; slotIndex < KB_00191698->keyboardCount; slotIndex++) {
        keyboard = &KB_00191698->keyboards[slotIndex];
        if (keyboard->state == 1) {
            func_001262A0(KB_00191698->lock);
            /* State 1 is newly attached. State 2 reserves the device for this ID. */
            keyboard->state = 2;
            keyboard->id = id;
            func_00126280(KB_00191698->lock);
            *out = keyboard->info;
            return 0;
        }
        if (keyboard->id == id) {
            if (keyboard->state == 4) {
                return 0x80000005;
            }
            if (keyboard->state == 6) {
                return 0x80000006;
            }
            if (keyboard->state == 2) {
                return 0;
            }
        }
    }
    return 0x80000002;
}
/* localdecomp:end keyboard_assign */

typedef struct {
    u8 bits[32];
} HeldKeys;

typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 openPort;
    u8 pad18[4];
    s32 state;
    u8 pad20[0xE0 - 0x20];
    HeldKeys held;
    u8 pad100[0x110 - 0x100];
} KeyboardSlot;

typedef struct {
    u8 pad00[0x2C];
    s32 lock;
    u8 pad30[0x10];
    s32 keyboardCount;
    u8 pad44[0x58 - 0x44];
    s32 openCount;
    u8 pad5C[0x88 - 0x5C];
    KeyboardSlot keyboards[4];
} KeyboardSlots;

extern KeyboardSlots input_device_state_001917B8;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start keyboard_close */
/* keyboard_close: Release the one-based port and return the open keyboard to the unassigned
 * state. Return 0 or a range error. */
s32 keyboard_close(s32 port) {
    KeyboardSlot *keyboard;
    s32 index = port - 1;

    if (input_device_state_001917B8.keyboardCount < index || index < 0) {
        return 0x80000004;
    }
    keyboard = &input_device_state_001917B8.keyboards[index];
    func_001262A0(input_device_state_001917B8.lock);
    if (keyboard->openPort != 0 && keyboard->openPort == port) {
        input_device_state_001917B8.openCount--;
        keyboard->openPort = 0;
    }
    if (keyboard->state == 4) {
        keyboard->state = 1;
    }
    func_00126280(input_device_state_001917B8.lock);
    return 0;
}
/* localdecomp:end keyboard_close */
/* localdecomp:start keyboard_get_held */
/* keyboard_get_held: Copy the held key bitmap for open port to out under the input lock. Return 0
 * or a port or device error. */
s32 keyboard_get_held(s32 port, HeldKeys *out) {
    KeyboardSlot *keyboard;
    s32 result;

    port--;
    if (input_device_state_001917B8.keyboardCount < port || port < 0 || out == 0) {
        return 0x80000004;
    }
    keyboard = &input_device_state_001917B8.keyboards[port];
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
    func_001262A0(input_device_state_001917B8.lock);
    *out = keyboard->held;
    func_00126280(input_device_state_001917B8.lock);
    return 0;
}
/* localdecomp:end keyboard_get_held */
LINKER_REMNANT("asm/mp_core/remnants", func_001919B0);
