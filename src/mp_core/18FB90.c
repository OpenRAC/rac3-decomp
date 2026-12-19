#include "structs/mp_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern InputState D_001EB760;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0018FB90 */
s32 func_0018FB90(InputDevice *device)
{
    s32 i;
    Keyboard *slot;

    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        if (D_001EB760.keyboards[i].device.id == device->id) {
            return 1;
        }
    }
    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        if (D_001EB760.keyboards[i].device.id == -1) {
            break;
        }
    }
    if (i < D_001EB760.keyboardCount) {
        slot = &D_001EB760.keyboards[i];
        slot->device = *device;
        slot->keyCount = 0;
        func_0011D534(slot->keys, 0, sizeof(slot->keys));
        slot->queue.count = 0;
        slot->queue.start = 0;
        func_0011D534(slot->held, 0, sizeof(slot->held));
        slot->error = 0;
        slot->state = 1;
        D_001EB760.keyboardChanged = 1;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0018FB90 */

/* localdecomp:start func_0018FCE0 */
s32 func_0018FCE0(InputDevice *device)
{
    s32 i;
    Mouse *slot;

    for (i = 0; i < D_001EB760.mouseCount; i++) {
        if (D_001EB760.mice[i].device.id == device->id) {
            return 1;
        }
    }
    for (i = 0; i < D_001EB760.mouseCount; i++) {
        if (D_001EB760.mice[i].device.id == -1) {
            break;
        }
    }
    if (i < D_001EB760.mouseCount) {
        slot = &D_001EB760.mice[i];
        slot->device = *device;
        slot->state = 1;
        slot->error = 0;
        D_001EB760.mouseChanged = 1;
        slot->read = 0;
        slot->write = 0;
        slot->count = 0;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0018FCE0 */

extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

static __inline__ void releaseInput(void)
{
    func_00126280(D_001EB760.lock);
}

/* localdecomp:start func_0018FE00 */
void func_0018FE00(s32 id)
{
    s32 i;

    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        if (D_001EB760.keyboards[i].device.id == id) {
            if (D_001EB760.keyboards[i].state == 6) {
                return;
            }
            func_001262A0(D_001EB760.lock);
            D_001EB760.keyboards[i].error = 0x80000006;
            D_001EB760.keyboards[i].state = 6;
            D_001EB760.keyboards[i].device.id = -1;
            D_001EB760.keyboardChanged = 1;
            releaseInput();
            return;
        }
    }
    for (i = 0; i < D_001EB760.mouseCount; i++) {
        if (D_001EB760.mice[i].device.id == id) {
            if (D_001EB760.mice[i].state == 6) {
                return;
            }
            func_001262A0(D_001EB760.lock);
            D_001EB760.mice[i].error = 0x80000006;
            D_001EB760.mice[i].state = 6;
            D_001EB760.mice[i].device.id = -1;
            D_001EB760.mouseChanged = 1;
            releaseInput();
            return;
        }
    }
}
/* localdecomp:end func_0018FE00 */

static __inline__ s32 containsKey(const u8 *keys, s32 count, u8 key)
{
    s32 i;

    for (i = 0; i < count; i++) {
        if (key == keys[i]) {
            return 1;
        }
    }
    return 0;
}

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

/* localdecomp:start func_0018FF80 */
s32 func_0018FF80(Keyboard *keyboard, InputReport *report)
{
    s32 result = 0;
    s32 i;
    s16 count = report->count;
    u8 *keys = report->data;

    for (i = 0; i < keyboard->keyCount; i++) {
        u8 key = keyboard->keys[i];

        if (!containsKey(keys, count, key)) {
            result = queueKey(keyboard, report, key, 2);
        }
    }
    return result;
}
/* localdecomp:end func_0018FF80 */

/* localdecomp:start func_00190098 */
s32 func_00190098(Keyboard *keyboard, InputReport *report)
{
    s32 result = 0;
    s32 i;
    s16 count = report->count;
    u8 *keys = report->data;

    for (i = 0; i < count; i++) {
        u8 key = keys[i];

        if (!containsKey(keyboard->keys, keyboard->keyCount, key)) {
            result = queueKey(keyboard, report, key, 1);
        }
    }
    return result;
}
/* localdecomp:end func_00190098 */

extern u8 D_001A34A8[8];

/* localdecomp:start func_001901A8 */
void func_001901A8(Keyboard *keyboard, InputReport *report)
{
    u8 previous = keyboard->modifiers;
    u8 modifiers = report->modifiers;
    u8 changed = previous ^ modifiers;
    s32 i;

    for (i = 0; i < 8; i++) {
        u8 mask = 1 << i;

        if (changed & mask) {
            u8 key = D_001A34A8[i];
            s32 action = (modifiers & mask) ? 1 : 2;

            queueKey(keyboard, report, key, action);
            /* The modifier path repeats the bitmap update, even if the queue was full. */
            updateKey(keyboard, key, action);
        }
    }
}
/* localdecomp:end func_001901A8 */
