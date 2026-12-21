#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The keyboard library state (D_001EB760) and its per-port devices. */
typedef struct {
    u8 keyData[12];
    u16 action;
    u16 pad;
} KeyboardEvent;

typedef struct {
    u16 flags;
    u16 count;
    KeyboardEvent events[1];
} KeyboardEvents;

typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 handle;
    s32 id;
    s32 state;
    u8 pad20[6];
    u16 count;
    KeyboardEvent events[10];
    KeyboardEvent last;
    unsigned long time;
    u8 padE0[0x30];
} KeyboardPort;

typedef struct {
    u8 pad0[0x2C];
    s32 lock;
    u8 pad30[4];
    s32 inputInitialized;
    s32 suppressReplies;
    s32 closeRequest;
    s32 keyboardCount;
    s32 mouseCount;
    u8 pad48[0x10];
    s32 opened;
    u8 pad5c[4];
    s32 repeat;
    u8 pad64[0xC];
    unsigned long interval;
    s32 delay;
    void *keyTable;
    unsigned long (*time)(void);
    s32 tableSize;
    KeyboardPort keyboards[1];
} KeyboardService;

extern KeyboardService input_device_state;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start keyboard_open */
/* keyboard_open: Open the assigned keyboard with this id and write its one-based port to out.
 * Return 0 or an argument, state or lookup error. */
s32 keyboard_open(s32 id, s32 *out) {
    KeyboardPort *keyboard;
    s32 slotIndex;

    if (id > input_device_state.keyboardCount || id < 0 || out == 0) {
        return 0x80000004;
    }
    *out = -1;
    for (slotIndex = 0; slotIndex < input_device_state.keyboardCount; slotIndex++) {
        keyboard = &input_device_state.keyboards[slotIndex];
        if (keyboard->id == id) {
            if (keyboard->state == 4) {
                return 0x80000005;
            }
            if (keyboard->state == 6) {
                return 0x80000006;
            }
            /* An assigned keyboard moves from state 2 to open state 4. */
            if (keyboard->state == 2) {
                func_001262A0(input_device_state.lock);
                keyboard->handle = slotIndex + 1;
                keyboard->state = 4;
                input_device_state.opened++;
                func_00126280(input_device_state.lock);
                *out = keyboard->handle;
                return 0;
            }
        }
    }
    return 0x80000002;
}
/* localdecomp:end keyboard_open */
/* localdecomp:start keyboard_read_events */
extern s32 keyboard_is_modifier(void *);
extern void keyboard_clear_events(void *);

/* keyboard_read_events: Drain the events for port into out. If the queue is empty, repeat the
 * last nonmodifier press after its deadline. Return 0 or a device error. */
s32 keyboard_read_events(s32 port, KeyboardEvents *out) {
    KeyboardPort *keyboard;
    s32 status;
    s32 eventIndex;
    unsigned long now;

    port--;
    if (port > input_device_state.keyboardCount || port < 0 || out == 0) {
        return 0x80000004;
    }
    keyboard = &input_device_state.keyboards[port];
    switch (keyboard->state) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (keyboard->error != 0) {
        return keyboard->error;
    }
    now = input_device_state.time();
    func_001262A0(input_device_state.lock);
    out->count = keyboard->count;
    if (keyboard->count != 0) {
        for (eventIndex = 0; eventIndex < keyboard->count; eventIndex++) {
            out->events[eventIndex] = keyboard->events[eventIndex];
        }
        keyboard->last = keyboard->events[keyboard->count - 1];
        keyboard->time = now + input_device_state.delay;
    } else if (input_device_state.repeat != 0 && keyboard->last.action == 1 && now >= keyboard->time &&
               keyboard_is_modifier(&keyboard->last) == 0) {
        out->events[0] = keyboard->last;
        out->count = 1;
        /* Action 3 marks a generated repeat. */
        out->events[0].action = 3;
        keyboard->time = now + input_device_state.interval;
    }
    out->flags = 0;
    keyboard_clear_events(keyboard);
    func_00126280(input_device_state.lock);
    return 0;
}
/* localdecomp:end keyboard_read_events */
/* localdecomp:start keyboard_translate_events */
extern u32 keyboard_translate_key();

/* keyboard_translate_events: Convert presses and repeats in events for port to at most five
 * characters in out. Store the count first. Return 0 or an error. */
s32 keyboard_translate_events(s32 port, KeyboardEvents *events, s32 *out) {
    s32 status;
    s32 eventIndex;
    s32 characterCount = 0;

    port--;
    if (port > input_device_state.keyboardCount || port < 0 || events == 0 || out == 0) {
        return 0x80000004;
    }
    out[0] = 0;
    switch ((input_device_state.keyboards + port)->state) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (events->flags & 0x8000) {
        return 0x8000000E;
    }
    for (eventIndex = 0; eventIndex < events->count; eventIndex++) {
        switch (events->events[eventIndex].action) {
        case 2:
            break;
        case 1:
        case 3:
            if (characterCount >= 5) {
                return 0x8000000D;
            }
            out[1 + characterCount++] = keyboard_translate_key(&events->events[eventIndex], input_device_state.keyTable, input_device_state.tableSize);
            break;
        }
    }
    out[0] = characterCount;
    return 0;
}
/* localdecomp:end keyboard_translate_events */
LINKER_REMNANT("asm/mp_core/remnants", func_00191438);
/* localdecomp:start input_initialize */
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} InputLockConfig;

extern char input_lock_error_text[];
extern char input_already_initialized_text[];
extern char input_client_version_text[];
extern KeyboardEvent keyboard_default_key_table[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_00126260(void *);
extern void keyboard_sort_map(void *, s32, s32);
extern s32 input_bind_service(void);
extern void input_start_timer(void);
extern long input_timer_milliseconds(void);
extern void input_start_poll_thread(s32);

/* input_initialize: Configure keyboardCount and mouseCount slots, key repeat and the translation
 * table. Start polling at priority using clock or the built-in timer. Return 0 or an error on
 * repeat initialization. */
s32 input_initialize(s32 keyboardCount, s32 mouseCount, s32 priority, unsigned long (*clock)(void)) {
    InputLockConfig lockConfig;

    if (input_device_state.inputInitialized != 0) {
        func_0011E718(input_already_initialized_text);
        return 0x80000000;
    }
    func_0011E718(input_client_version_text, 1, 8, 1, priority);
    /* Each device table has four slots. */
    if (mouseCount >= 5) {
        mouseCount = 4;
    }
    if (keyboardCount >= 5) {
        keyboardCount = 4;
    }
    input_device_state.keyboardCount = keyboardCount;
    input_device_state.mouseCount = mouseCount;
    input_device_state.interval = 100;
    input_device_state.delay = 500;
    input_device_state.repeat = 1;
    if (keyboard_default_key_table != 0) {
        input_device_state.tableSize = 0x4B;
        input_device_state.keyTable = keyboard_default_key_table;
        keyboard_sort_map(keyboard_default_key_table, 0, 0x4A);
    }
    input_device_state.suppressReplies = 0;
    input_device_state.closeRequest = 0;
    lockConfig.init_count = 1;
    lockConfig.max_count = 1;
    input_device_state.lock = func_00126260(&lockConfig);
    if (input_device_state.lock == -1) {
        func_0011E718(input_lock_error_text);
        while (1) {
        }
    }
    input_bind_service();
    if (clock == 0) {
        input_start_timer();
        input_device_state.time = (unsigned long (*)(void))input_timer_milliseconds;
    } else {
        input_device_state.time = clock;
    }
    input_start_poll_thread(priority);
    input_device_state.inputInitialized = 1;
    return 0;
}
/* localdecomp:end input_initialize */
LINKER_REMNANT("asm/mp_core/remnants", func_001915E0);
