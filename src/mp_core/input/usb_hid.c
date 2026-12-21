#include "structs/mp_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern InputState input_device_state;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start input_attach_keyboard */
/* input_attach_keyboard: Reserve a keyboard slot for device and clear its key history and queue.
 * Return 0 on success or 1 for a duplicate or a full table. */
s32 input_attach_keyboard(InputDevice *device)
{
    s32 slotIndex;
    Keyboard *slot;

    for (slotIndex = 0; slotIndex < input_device_state.keyboardCount; slotIndex++) {
        if (input_device_state.keyboards[slotIndex].device.id == device->id) {
            return 1;
        }
    }
    for (slotIndex = 0; slotIndex < input_device_state.keyboardCount; slotIndex++) {
        if (input_device_state.keyboards[slotIndex].device.id == -1) {
            break;
        }
    }
    if (slotIndex < input_device_state.keyboardCount) {
        slot = &input_device_state.keyboards[slotIndex];
        slot->device = *device;
        slot->keyCount = 0;
        func_0011D534(slot->keys, 0, sizeof(slot->keys));
        slot->queue.count = 0;
        slot->queue.start = 0;
        func_0011D534(slot->held, 0, sizeof(slot->held));
        slot->error = 0;
        slot->state = 1;
        input_device_state.keyboardChanged = 1;
        return 0;
    }
    return 1;
}
/* localdecomp:end input_attach_keyboard */

/* localdecomp:start input_attach_mouse */
/* input_attach_mouse: Reserve a mouse slot for device and reset its event ring. Return 0 on
 * success or 1 for a duplicate or a full table. */
s32 input_attach_mouse(InputDevice *device)
{
    s32 slotIndex;
    Mouse *slot;

    for (slotIndex = 0; slotIndex < input_device_state.mouseCount; slotIndex++) {
        if (input_device_state.mice[slotIndex].device.id == device->id) {
            return 1;
        }
    }
    for (slotIndex = 0; slotIndex < input_device_state.mouseCount; slotIndex++) {
        if (input_device_state.mice[slotIndex].device.id == -1) {
            break;
        }
    }
    if (slotIndex < input_device_state.mouseCount) {
        slot = &input_device_state.mice[slotIndex];
        slot->device = *device;
        slot->state = 1;
        slot->error = 0;
        input_device_state.mouseChanged = 1;
        slot->read = 0;
        slot->write = 0;
        slot->count = 0;
        return 0;
    }
    return 1;
}
/* localdecomp:end input_attach_mouse */

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* releaseInput: Signal the input service lock after changing a device slot. */
static __inline__ void releaseInput(void)
{
    func_00126280(input_device_state.lock);
}

/* localdecomp:start input_detach_device */
/* input_detach_device: Find the keyboard or mouse with this id. Mark it disconnected and signal
 * the change to the polling code. */
void input_detach_device(s32 id)
{
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < input_device_state.keyboardCount; slotIndex++) {
        if (input_device_state.keyboards[slotIndex].device.id == id) {
            if (input_device_state.keyboards[slotIndex].state == 6) {
                return;
            }
            func_001262A0(input_device_state.lock);
            /* State 6 records a disconnect. An ID of -1 makes the slot available again. */
            input_device_state.keyboards[slotIndex].error = 0x80000006;
            input_device_state.keyboards[slotIndex].state = 6;
            input_device_state.keyboards[slotIndex].device.id = -1;
            input_device_state.keyboardChanged = 1;
            releaseInput();
            return;
        }
    }
    for (slotIndex = 0; slotIndex < input_device_state.mouseCount; slotIndex++) {
        if (input_device_state.mice[slotIndex].device.id == id) {
            if (input_device_state.mice[slotIndex].state == 6) {
                return;
            }
            func_001262A0(input_device_state.lock);
            input_device_state.mice[slotIndex].error = 0x80000006;
            input_device_state.mice[slotIndex].state = 6;
            input_device_state.mice[slotIndex].device.id = -1;
            input_device_state.mouseChanged = 1;
            releaseInput();
            return;
        }
    }
}
/* localdecomp:end input_detach_device */

/* containsKey: Return 1 if key occurs among the first count entries in keys or 0 if absent. */
static __inline__ s32 containsKey(const u8 *keys, s32 count, u8 key)
{
    s32 keyIndex;

    for (keyIndex = 0; keyIndex < count; keyIndex++) {
        if (key == keys[keyIndex]) {
            return 1;
        }
    }
    return 0;
}

/* updateKey: Set the bit for key in the held bitmap of keyboard on a press or repeat. Clear it
 * for release action 2. */
static __inline__ void updateKey(Keyboard *keyboard, u8 key, s32 action)
{
    s32 index = key >> 3;
    u8 mask = 1 << (key & 7);
    u8 bits = keyboard->held[index];

    switch (action) {
    case 1:
    case 3:
        bits |= mask;
        break;
    case 2:
        bits &= ~mask;
        break;
    }
    keyboard->held[index] = bits;
}

/* queueKey: Update the held state of keyboard and queue key and action with the time and
 * modifiers from report. Return 0 or 0x8000000D if all ten entries are occupied. */
static __inline__ s32 queueKey(Keyboard *keyboard, InputReport *report, u8 key, s32 action)
{
    KeyQueue *queue = &keyboard->queue;
    s32 index = queue->count;

    updateKey(keyboard, key, action);
    if (queue->count >= 10) {
        return 0x8000000D;
    }
    queue->events[index].time = report->time;
    queue->events[index].key = key;
    queue->events[index].leds = report->leds;
    queue->events[index].modifiers = report->modifiers;
    queue->events[index].action = action;
    queue->count++;
    return 0;
}

/* localdecomp:start keyboard_queue_releases */
/* keyboard_queue_releases: Queue action 2 for keys held by keyboard that disappeared from report.
 * Return the last queue result or 0. */
s32 keyboard_queue_releases(Keyboard *keyboard, InputReport *report)
{
    s32 result = 0;
    s32 keyIndex;
    s16 count = report->count;
    u8 *keys = report->data;

    for (keyIndex = 0; keyIndex < keyboard->keyCount; keyIndex++) {
        u8 key = keyboard->keys[keyIndex];

        if (!containsKey(keys, count, key)) {
            result = queueKey(keyboard, report, key, 2);
        }
    }
    return result;
}
/* localdecomp:end keyboard_queue_releases */

/* localdecomp:start keyboard_queue_presses */
/* keyboard_queue_presses: Queue action 1 for keys in report that keyboard did not previously
 * hold. Return the last queue result or 0. */
s32 keyboard_queue_presses(Keyboard *keyboard, InputReport *report)
{
    s32 result = 0;
    s32 keyIndex;
    s16 count = report->count;
    u8 *keys = report->data;

    for (keyIndex = 0; keyIndex < count; keyIndex++) {
        u8 key = keys[keyIndex];

        if (!containsKey(keyboard->keys, keyboard->keyCount, key)) {
            result = queueKey(keyboard, report, key, 1);
        }
    }
    return result;
}
/* localdecomp:end keyboard_queue_presses */

extern u8 keyboard_modifier_codes[8];

/* localdecomp:start keyboard_update_modifiers */
/* keyboard_update_modifiers: Compare report with the saved modifier byte for keyboard. Queue a
 * press or release and update the held flag for each changed bit. */
void keyboard_update_modifiers(Keyboard *keyboard, InputReport *report)
{
    u8 previous = keyboard->modifiers;
    u8 modifiers = report->modifiers;
    u8 changed = previous ^ modifiers;
    s32 bit;

    for (bit = 0; bit < 8; bit++) {
        u8 mask = 1 << bit;

        if (changed & mask) {
            u8 key = keyboard_modifier_codes[bit];
            s32 action = (modifiers & mask) ? 1 : 2;

            queueKey(keyboard, report, key, action);
            /* The modifier path repeats the bitmap update, even if the queue was full. */
            updateKey(keyboard, key, action);
        }
    }
}
/* localdecomp:end keyboard_update_modifiers */

#if 0 /* declarations and the inline helper of func_00190338's C version below */
extern InputState input_device_state;
extern char keyboard_held_key_format[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern void keyboard_update_modifiers(Keyboard *keyboard, InputReport *report);
extern s32 keyboard_queue_releases(Keyboard *keyboard, InputReport *report);
extern s32 keyboard_queue_presses(Keyboard *keyboard, InputReport *report);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00120048(char *, const char *, ...);
extern char *func_001202F4(char *, char *);

/* dumpHeld: Format the numbers of held keys on keyboard into a temporary line. The caller
 * discards the text. */
static __inline__ void dumpHeld(Keyboard *keyboard)
{
    s32 row;
    s32 bit;
    char line[200];
    char text[100];

    line[0] = 0;
    for (row = 0; row < 32; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((keyboard->held[row] >> bit) & 1) {
                func_00120048(text, keyboard_held_key_format, row * 8 + bit);
                func_001202F4(line, text);
            }
        }
    }
}
#endif
/* localdecomp:start keyboard_apply_report */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diff (with the neighbours' @ee296 line, now this file's row): the empty
 * loop over report->count ends in bnel (i++ annulled) where retail has bnez at 001904A4; an asm
 * clobber of $v1 after the loop fixes it but reschedules the calls. Retail's instructions, with
 * symbol names. */
#if 0 /* C version (1 diff) */

/* keyboard_apply_report: Find the keyboard for report and queue modifier changes, releases and
 * presses. Return the saved queue status or a device error. */
s32 keyboard_apply_report(InputReport *report)
{
    s32 index;
    s32 keyCount;
    Keyboard *keyboard;

    for (index = 0; index < input_device_state.keyboardCount; index++) {
        if (input_device_state.keyboards[index].device.id == report->id) {
            break;
        }
    }
    if (index >= input_device_state.keyboardCount) {
        return 0x80000000;
    }
    keyboard = &input_device_state.keyboards[index];
    if (report->error != 0) {
        keyboard->error = report->error;
        return report->error;
    }
    /* The first key slot contains 1 on rollover. */
    if (report->data[2] == 1) {
        report->count = 0;
        keyboard->error = 0x8000000C;
        return 0x8000000C;
    }
    func_001262A0(input_device_state.lock);
    keyboard_update_modifiers(keyboard, report);
    keyboard->leds = report->leds;
    keyboard->modifiers = report->modifiers;
    keyCount = 0;
    /* Skip the two header bytes and pack up to six nonzero key codes. */
    for (index = 0; index < 6; index++) {
        if (report->data[index + 2] != 0) {
            report->data[keyCount++] = report->data[index + 2];
        }
    }
    report->count = keyCount;
    for (index = 0; index < report->count; index++) {
    }
    keyboard->error = keyboard_queue_releases(keyboard, report);
    keyboard->error = keyboard_queue_presses(keyboard, report);
    func_0011D380(keyboard->keys, report->data, report->count);
    keyboard->keyCount = report->count;
    func_00126280(input_device_state.lock);
    dumpHeld(keyboard);
    return keyboard->error;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl keyboard_apply_report\n"
    ".ent keyboard_apply_report\n"
    "keyboard_apply_report:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x180\n"
    "	daddu $3, $0, $0\n"
    "	sd $16, 0x140($sp)\n"
    "	sd $18, 0x150($sp)\n"
    "	lui $18, %hi(input_device_state_short)\n"
    "	sd $17, 0x148($sp)\n"
    "	addiu $6, $18, %lo(input_device_state_short)\n"
    "	sd $19, 0x158($sp)\n"
    "	sd $20, 0x160($sp)\n"
    "	sd $21, 0x168($sp)\n"
    "	sd $31, 0x170($sp)\n"
    "	lw $5, 0x40($6)\n"
    "	blez $5, .L001903C8\n"
    "	daddu $16, $4, $0\n"
    "	lh $2, 0x8C($6)\n"
    "	lh $4, 0x6($16)\n"
    "	beql $2, $4, .L001903B8\n"
    "	addiu $4, $18, %lo(input_device_state_short)\n"
    "	daddu $7, $5, $0\n"
    "	daddu $5, $4, $0\n"
    "	addiu $4, $6, 0x8C\n"
    "	addiu $3, $3, 0x1\n"
    ".L00190390:\n"
    "	slt $2, $3, $7\n"
    "	beqz $2, .L001903C8\n"
    "	addiu $4, $4, 0x110\n"
    "	lh $2, 0x0($4)\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5445FFF8\n" /* bnel $2, $5, .L00190390 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	addiu $4, $18, %lo(input_device_state_short)\n"
    ".L001903B8:\n"
    "	lw $2, 0x40($4)\n"
    "	slt $2, $3, $2\n"
    "	bnel $2, $0, .L001903D0\n"
    "	sll $2, $3, 4\n"
    ".L001903C8:\n"
    "	b .L0019055C\n"
    "	lui $2, (0x80000000 >> 16)\n"
    ".L001903D0:\n"
    "	lw $5, 0xC($16)\n"
    "	addu $2, $2, $3\n"
    "	addiu $3, $4, 0x88\n"
    "	sll $2, $2, 4\n"
    "	beqz $5, .L001903F8\n"
    "	addu $19, $2, $3\n"
    "	sw $5, 0x10($19)\n"
    "	b .L0019055C\n"
    "	lw $2, 0xC($16)\n"
    "	nop\n"
    ".L001903F8:\n"
    "	lbu $3, 0x16($16)\n"
    "	addiu $2, $0, 0x1\n"
    "	bne $3, $2, .L00190420\n"
    "	nop\n"
    "	lui $3, (0x8000000C >> 16)\n"
    "	sw $0, 0x10($16)\n"
    "	ori $3, $3, (0x8000000C & 0xFFFF)\n"
    "	sw $3, 0x10($19)\n"
    "	b .L0019055C\n"
    "	daddu $2, $3, $0\n"
    ".L00190420:\n"
    "	jal func_001262A0\n"
    "	lw $4, 0x2C($4)\n"
    "	daddu $4, $19, $0\n"
    "	jal keyboard_update_modifiers\n"
    "	daddu $5, $16, $0\n"
    "	lbu $2, 0xA($16)\n"
    "	daddu $6, $0, $0\n"
    "	addiu $5, $16, 0x16\n"
    "	sb $2, 0x20($19)\n"
    "	addiu $4, $16, 0x14\n"
    "	addiu $3, $0, 0x5\n"
    "	lbu $2, 0xB($16)\n"
    "	sb $2, 0x21($19)\n"
    "	lbu $2, 0x0($5)\n"
    ".L00190458:\n"
    "	beqz $2, .L0019046C\n"
    "	addiu $5, $5, 0x1\n"
    "	sb $2, 0x0($4)\n"
    "	addiu $4, $4, 0x1\n"
    "	addiu $6, $6, 0x1\n"
    ".L0019046C:\n"
    "	addiu $3, $3, -0x1\n"
    "	nop\n"
    "	.word 0x0463FFF8\n" /* bgezl $3, .L00190458 -- raw so ee-as can't pad the short loop */
    "	lbu $2, 0x0($5)\n"
    "	sw $6, 0x10($16)\n"
    "	beqz $6, .L001904AC\n"
    "	daddu $3, $0, $0\n"
    "	daddu $4, $6, $0\n"
    "	addiu $3, $3, 0x1\n"
    ".L00190490:\n"
    "	sltu $2, $3, $4\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x1440FFFA\n" /* bnez $2, .L00190490 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    ".L001904AC:\n"
    "	daddu $4, $19, $0\n"
    "	jal keyboard_queue_releases\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	sw $2, 0x10($19)\n"
    "	daddu $5, $16, $0\n"
    "	daddu $20, $0, $0\n"
    "	jal keyboard_queue_presses\n"
    "	lui $21, %hi(keyboard_held_key_format)\n"
    "	addiu $4, $19, 0x104\n"
    "	sw $2, 0x10($19)\n"
    "	addiu $5, $16, 0x14\n"
    "	addiu $17, $19, 0xE0\n"
    "	jal func_0011D380\n"
    "	lw $6, 0x10($16)\n"
    "	lw $3, 0x10($16)\n"
    "	addiu $2, $18, %lo(input_device_state_short)\n"
    "	sw $3, 0x100($19)\n"
    "	jal func_00126280\n"
    "	lw $4, 0x2C($2)\n"
    "	sb $0, 0x0($sp)\n"
    ".L00190500:\n"
    "	daddu $16, $0, $0\n"
    "	sll $18, $20, 3\n"
    "	lbu $2, 0x0($17)\n"
    "	nop\n"
    ".L00190510:\n"
    "	srav $2, $2, $16\n"
    "	andi $2, $2, 0x1\n"
    "	beqz $2, .L00190538\n"
    "	addiu $4, $sp, 0xD0\n"
    "	addiu $5, $21, %lo(keyboard_held_key_format)\n"
    "	jal func_00120048\n"
    "	addu $6, $18, $16\n"
    "	daddu $4, $sp, $0\n"
    "	jal func_001202F4\n"
    "	addiu $5, $sp, 0xD0\n"
    ".L00190538:\n"
    "	addiu $16, $16, 0x1\n"
    "	slti $2, $16, 0x8\n"
    "	.word 0x5440FFF3\n" /* bnel $2, $0, .L00190510 -- raw so ee-as can't pad the short loop */
    "	lbu $2, 0x0($17)\n"
    "	addiu $20, $20, 0x1\n"
    "	slti $2, $20, 0x20\n"
    "	bnez $2, .L00190500\n"
    "	addiu $17, $17, 0x1\n"
    "	lw $2, 0x10($19)\n"
    ".L0019055C:\n"
    "	ld $16, 0x140($sp)\n"
    "	ld $17, 0x148($sp)\n"
    "	ld $18, 0x150($sp)\n"
    "	ld $19, 0x158($sp)\n"
    "	ld $20, 0x160($sp)\n"
    "	ld $21, 0x168($sp)\n"
    "	ld $31, 0x170($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x180\n"
    ".set at\n"
    ".set reorder\n"
    ".end keyboard_apply_report\n"
);
#endif
/* localdecomp:end keyboard_apply_report */

extern InputState input_device_state;
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start mouse_apply_report */
/* mouse_apply_report: Decode buttons, motion and an optional wheel from report into the matching
 * mouse queue. Ignore unrelated report IDs and record device errors. */
void mouse_apply_report(InputReport *report)
{
    u8 *data = report->data;
    Mouse *mouse;
    MouseEvent *event;
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < input_device_state.mouseCount; slotIndex++) {
        if (input_device_state.mice[slotIndex].device.id == report->id) {
            break;
        }
    }
    if (slotIndex < input_device_state.mouseCount) {
        mouse = &input_device_state.mice[slotIndex];
        event = &mouse->events[mouse->write];
        if ((mouse->device.flags & 0x8000) && *data++ != 1) {
            return;
        }
        if (report->error) {
            mouse->error = report->error;
            return;
        }
        func_001262A0(input_device_state.lock);
        event->time = report->time;
        event->buttons = *data++;
        event->x = *data++;
        event->y = *data++;
        if (mouse->device.flags & 0x4000) {
            event->wheel = *data;
        }
        mouse->write++;
        mouse->write %= 5;
        /* If the writer catches the reader, drop the oldest event. */
        if (mouse->write == mouse->read) {
            mouse->read++;
            mouse->read %= 5;
        } else {
            mouse->count++;
        }
        func_00126280(input_device_state.lock);
    }
}
/* localdecomp:end mouse_apply_report */

/* The input library's RPC buffer (D_1E8280): the read reply, the device list
 * and the init arguments. It is 64-byte aligned (a SIF DMA buffer); with that
 * alignment the compiler merges func_00190740's two-field version test into one
 * 32-bit compare (lwu against an unaligned lwl/lwr). */
typedef struct {
    s16 major;
    s16 minor;
} InputVersion;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 max;
    InputReport reports[16];
} InputReadArgs;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 pad3;
    InputDevice devices[8];
} InputDeviceArgs;

typedef struct {
    u16 keyboards;
    u16 mice;
    InputVersion version;
    s16 patch;
    InputVersion result;
    s16 serverPatch;
    s32 error;
} InputInitArgs;

typedef struct {
    InputReadArgs read;
    u8 pad1C4[0x3C];
    InputDeviceArgs devices;
    u8 pad284[0x3C];
    InputInitArgs init;
} __attribute__((aligned(64))) InputRpcBuf;

extern InputState input_device_state;
extern InputRpcBuf input_rpc_buffer;
extern char input_server_version_text[];
extern char input_mismatch_text[];
extern char input_patch_mismatch_text[];
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_001262A0(s32);
extern s32 func_0011E718(const char *, ...);
extern void input_signal_reply(void);
extern s32 input_attach_keyboard(InputDevice *device);
extern s32 input_attach_mouse(InputDevice *device);
extern void input_detach_device(s32 id);
extern void keyboard_apply_report(InputReport *report);
extern void mouse_apply_report(InputReport *report);

/* localdecomp:start input_negotiate_version */
/* input_negotiate_version: Send the device limits and version 1.8.1 to the input service. Stop on
 * error or a major or minor mismatch. Warn if only the patch differs. */
void input_negotiate_version(void)
{
    input_rpc_buffer.init.keyboards = input_device_state.keyboardCount;
    input_rpc_buffer.init.mice = input_device_state.mouseCount;
    input_rpc_buffer.init.version.major = 1;
    input_rpc_buffer.init.version.minor = 8;
    input_rpc_buffer.init.patch = 1;
    input_rpc_buffer.init.result.major = 0;
    input_rpc_buffer.init.result.minor = 0;
    input_rpc_buffer.init.serverPatch = 0;
    input_rpc_buffer.init.error = 0;
    if (sce_sif_call_rpc(&input_device_state, 3, 1, &input_rpc_buffer.init, 0x20, &input_rpc_buffer.init, 0x20, input_signal_reply, &input_rpc_buffer.init) >= 0) {
        func_001262A0(input_device_state.reply);
    }
    if (input_rpc_buffer.init.error != 0) {
        for (;;);
    }
    func_0011E718(input_server_version_text, input_rpc_buffer.init.result.major, input_rpc_buffer.init.result.minor, input_rpc_buffer.init.serverPatch);
    if (input_rpc_buffer.init.version.major != input_rpc_buffer.init.result.major || input_rpc_buffer.init.version.minor != input_rpc_buffer.init.result.minor) {
        func_0011E718(input_mismatch_text);
        for (;;);
    }
    if (input_rpc_buffer.init.patch != input_rpc_buffer.init.serverPatch) {
        func_0011E718(input_patch_mismatch_text);
    }
}
/* localdecomp:end input_negotiate_version */
/* localdecomp:start input_poll_thread */
/* updateDevices: Wait for the device list from the input service. Detach missing devices and
 * register keyboards and mice. */
static __inline__ void updateDevices(void)
{
    s32 deviceIndex;
    s32 deviceCount;
    InputDevice *device;
    InputDeviceArgs *args = &input_rpc_buffer.devices;

    sce_sif_call_rpc(&input_device_state, 1, 1, args, 0x90, args, 0x90, input_signal_reply, args);
    func_001262A0(input_device_state.reply);
    if (input_device_state.keyboardsConnected != args->keyboards) {
        input_device_state.keyboardsConnected = args->keyboards;
    }
    if (input_device_state.miceConnected != args->mice) {
        input_device_state.miceConnected = args->mice;
    }
    deviceCount = input_device_state.keyboardCount + input_device_state.mouseCount;
    for (deviceIndex = 0; deviceIndex < deviceCount; deviceIndex++) {
        device = &input_rpc_buffer.devices.devices[deviceIndex];
        if (device->type == 0) {
            input_detach_device(device->id);
        } else if (device->type == 1) {
            input_attach_keyboard(device);
        } else if (device->type == 2) {
            input_attach_mouse(device);
        }
    }
}

/* input_poll_thread: Initialize input slots and poll the service forever. Refresh the device list
 * when its counts change and dispatch each batch of reports. */
void input_poll_thread(void)
{
    s32 slotIndex;
    s32 reportIndex;
    InputReport *report;
    InputReadArgs *read;

    input_rpc_buffer.read.max = 16;
    input_rpc_buffer.devices.count = input_device_state.keyboardCount + input_device_state.mouseCount;
    input_rpc_buffer.devices.mice = 0;
    input_rpc_buffer.devices.keyboards = 0;
    for (slotIndex = 0; slotIndex < input_device_state.keyboardCount; slotIndex++) {
        input_device_state.keyboards[slotIndex].device.id = -1;
    }
    for (slotIndex = 0; slotIndex < input_device_state.mouseCount; slotIndex++) {
        input_device_state.mice[slotIndex].device.id = -1;
    }
    input_negotiate_version();
    while (input_device_state.keyboardsConnected == 0 && input_device_state.miceConnected == 0) {
        updateDevices();
    }
    for (;;) {
        if (input_rpc_buffer.devices.keyboards != input_device_state.keyboardsConnected || input_rpc_buffer.devices.mice != input_device_state.miceConnected) {
            updateDevices();
        }
        read = &input_rpc_buffer.read;
        sce_sif_call_rpc(&input_device_state, 2, 1, read, 0x1D0, read, 0x1D0, input_signal_reply, read);
        func_001262A0(input_device_state.reply);
        /* Command 4 handles a close request in place of the current batch. */
        if (input_device_state.closeRequest != 0) {
            if (sce_sif_call_rpc(&input_device_state, 4, 1, 0, 0, 0, 0, input_signal_reply, 0) >= 0) {
                func_001262A0(input_device_state.reply);
            }
            input_device_state.closeRequest = 0;
            continue;
        }
        if (input_device_state.keyboardsConnected != read->keyboards) {
            input_device_state.keyboardsConnected = read->keyboards;
        }
        if (input_device_state.miceConnected != read->mice) {
            input_device_state.miceConnected = read->mice;
        }
        for (reportIndex = 0; reportIndex < read->count; reportIndex++) {
            report = &read->reports[reportIndex];
            if (report->type == 1) {
                keyboard_apply_report(report);
            } else if (report->type == 2) {
                mouse_apply_report(report);
            }
        }
    }
}
/* localdecomp:end input_poll_thread */
