#include "structs/mp_callback.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void iop_notify_reset_events(s32, s32);
extern void iop_reset_events_init(void);
/* --- end of declarations from other files --- */

extern EventSlot *mp_reset_user_events;
extern u32 mp_reset_user_event_count;
extern EventSlot mp_reset_system_events[32];
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start iop_reset_events_init */
/* iop_reset_events_init: Clear the 32 built in reset event slots and detach any user table. */
void iop_reset_events_init(void) {
    mp_reset_user_events = 0;
    mp_reset_user_event_count = 0;
    func_0011D534(mp_reset_system_events, 0, 0x200);
}
/* localdecomp:end iop_reset_events_init */

extern EventSlot *mp_reset_user_events;
extern u32 mp_reset_user_event_count;
extern EventSlot mp_reset_system_events[32];
extern s32 func_0012CD60();
extern s32 func_0012CDB0();

LINKER_REMNANT("asm/mp_core/remnants", func_0012E5A8);
/* localdecomp:start iop_register_reset_event */
/* iop_register_reset_event: Store callback, argument and global pointer in slot id. A set
 * high bit selects the default table. Return zero or an error for an invalid slot. */
s32 iop_register_reset_event(s32 id, void *callback, void *argument) {
    EventSlot *table;
    u32 count;
    s32 restoreInterrupts;

    if (id < 0) {
        table = mp_reset_system_events;
        id &= 0x7FFFFFFF;
        count = 32;
    } else {
        table = mp_reset_user_events;
        count = mp_reset_user_event_count;
    }
    if ((u32)id >= count) {
        return 0x80000069;
    }
    restoreInterrupts = func_0012CD60();
    table[id].fn = callback;
    table[id].arg = argument;
    table[id].gp = CpuGetGp();
    if (restoreInterrupts)
        func_0012CDB0();
    return 0;
}
/* localdecomp:end iop_register_reset_event */

extern EventSlot mp_reset_system_events[32];
extern EventSlot *mp_reset_user_events;
extern u32 mp_reset_user_event_count;

/* localdecomp:start iop_remove_reset_event */
/* iop_remove_reset_event: Clear the callback identified by handle. Return zero or -105 if the
 * index exceeds the selected table. */
s32 iop_remove_reset_event(s32 handle) {
    EventSlot *slots;
    u32 count;

    if (handle < 0) {
        handle &= 0x7FFFFFFF;
        slots = mp_reset_system_events;
        count = 32;
    } else {
        slots = mp_reset_user_events;
        count = mp_reset_user_event_count;
    }
    if ((u32)handle >= count) {
        return -105;
    }
    slots[handle].fn = 0;
    return 0;
}
/* localdecomp:end iop_remove_reset_event */

/* localdecomp:start iop_notify_reset_events */
extern EventSlot *mp_reset_user_events;
extern u32 mp_reset_user_event_count;
extern EventSlot mp_reset_system_events[32];
#include "cpu.h"

/* iop_notify_reset_events: Deliver event to each registered slot, selecting the built in
 * table when useDefault is set. Restore each callback's global pointer and then the caller's. */
void iop_notify_reset_events(s32 useDefault, s32 event) {
    EventSlot *table;
    s32 count;
    void *savedGp;

    if (useDefault != 0) {
        table = mp_reset_system_events;
        count = 32;
    } else {
        table = mp_reset_user_events;
        count = mp_reset_user_event_count;
    }
    savedGp = CpuGetGp();
    if (count > 0) {
        EventSlot *slot = table;
        s32 remaining = count;
        do {
            if (slot->fn != 0) {
                CpuSwapGp(slot->gp);
                slot->fn(event, slot->arg);
            }
            slot++;
        } while (--remaining != 0);
    }
    CpuSwapGp(savedGp);
}
/* localdecomp:end iop_notify_reset_events */
