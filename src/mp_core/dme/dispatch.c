#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_lock_init(DmeLock *lock);
extern s32 dme_lock_destroy(DmeLock *lock);
extern s32 dme_dispatch(void *, s32, s32, u8 *, u32, NextClient);
extern s32 dme_dispatch_destroy(void);
extern s32 dme_dispatch_init(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe);
extern s32 dme_lock_enter(DmeLock *, u32 *);
extern s32 dme_lock_leave(DmeLock *, u32 *);
extern s32 dme_allocate_handler_id(s32 *, u32, ReceiveHandler);
extern s32 dme_set_handler(u32, u32, ReceiveHandler);
/* --- end of declarations from other files --- */

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    u32 attributes;
    u32 option;
} DmeSemaParam;

extern s32 func_00126150(void);
extern s32 func_00126260(DmeSemaParam *);
extern s32 func_00126270(s32);
extern s32 func_00126280(s32);
extern s32 func_001262A0(s32);
extern s32 dme_create_semaphore(DmeLock *);
extern s32 dme_semaphore_delete(DmeLock *);
extern s32 dme_semaphore_wait(DmeLock *);
extern s32 dme_semaphore_signal(DmeLock *);
extern s32 dme_current_thread(s32 *);

/* localdecomp:start dme_lock_init */
/* dme_lock_init: Clear ownership and create a semaphore for lock. Return zero or a creation or
 * argument error. */
s32 dme_lock_init(DmeLock *lock) {
    s32 status;

    if (!lock) {
        return 2;
    }
    lock->isInitialized = 0;
    lock->depth = 0;
    lock->owner = 0;
    status = dme_create_semaphore(lock);
    if (status) {
        return status;
    }
    lock->isInitialized = 1;
    return 0;
}
/* localdecomp:end dme_lock_init */

/* localdecomp:start dme_lock_destroy */
/* dme_lock_destroy: Delete the semaphore for an initialized lock. Return zero or a deletion or
 * argument error. */
s32 dme_lock_destroy(DmeLock *lock) {
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = dme_semaphore_delete(lock);
    if (status) {
        return status;
    }
    lock->isInitialized = 0;
    return 0;
}
/* localdecomp:end dme_lock_destroy */

/* localdecomp:start dme_lock_enter */
/* dme_lock_enter: Acquire lock or increase its depth for the owning thread. Optionally store
 * depth. Return zero or the thread or lock error. */
s32 dme_lock_enter(DmeLock *lock, u32 *depth) {
    s32 thread;
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = dme_current_thread(&thread);
    if (status) {
        return status;
    }
    if (lock->depth && thread == lock->owner) {
        lock->depth++;
    } else {
        status = dme_semaphore_wait(lock);
        if (status) {
            return status;
        }
        status = dme_current_thread(&lock->owner);
        if (status) {
            return status;
        }
        lock->depth++;
    }
    if (depth) {
        *depth = lock->depth;
    }
    return 0;
}
/* localdecomp:end dme_lock_enter */

LINKER_REMNANT("asm/mp_core/remnants", func_00152AA0);

/* localdecomp:start dme_lock_leave */
/* dme_lock_leave: Release one level of lock and optionally write depth. Return 4 for another
 * owner, 5 for underflow or the operation status. */
s32 dme_lock_leave(DmeLock *lock, u32 *depth) {
    s32 thread;
    s32 status;

    if (!lock) {
        return 2;
    }
    if (lock->isInitialized != 1) {
        return 2;
    }
    status = dme_current_thread(&thread);
    if (status) {
        return status;
    }
    if (thread != lock->owner) {
        return 4;
    }
    if (!lock->depth) {
        return 5;
    }
    lock->depth--;
    if (depth) {
        *depth = lock->depth;
    }
    if (!lock->depth) {
        /* Only the outermost release signals the semaphore. */
        lock->owner = 0;
        status = dme_semaphore_signal(lock);
        if (status) {
            return status;
        }
    }
    return 0;
}
/* localdecomp:end dme_lock_leave */

LINKER_REMNANT("asm/mp_core/remnants", func_00152B50);

/* localdecomp:start dme_create_semaphore */
/* dme_create_semaphore: Create a binary semaphore for lock with one permit. Return zero, 1 on
 * failure or 2 for null. */
s32 dme_create_semaphore(DmeLock *lock) {
    DmeSemaParam param;
    s32 semaphore;

    if (!lock) {
        return 2;
    }
    lock->field10 = 0;
    param.maximum = 1;
    param.initial = 1;
    semaphore = func_00126260(&param);
    if (semaphore == -1) {
        return 1;
    }
    lock->semaphore = semaphore;
    return 0;
}
/* localdecomp:end dme_create_semaphore */

/* localdecomp:start dme_semaphore_delete */
/* dme_semaphore_delete: Delete the semaphore of lock. Return 1 on kernel failure, 2 for null or
 * zero. */
s32 dme_semaphore_delete(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_00126270(lock->semaphore) == -1;
}
/* localdecomp:end dme_semaphore_delete */

/* localdecomp:start dme_semaphore_wait */
/* dme_semaphore_wait: Wait on the semaphore of lock. Return 1 on kernel failure, 2 for null or
 * zero. */
s32 dme_semaphore_wait(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_001262A0(lock->semaphore) == -1;
}
/* localdecomp:end dme_semaphore_wait */

LINKER_REMNANT("asm/mp_core/remnants", func_00152C18);

/* localdecomp:start dme_semaphore_signal */
/* dme_semaphore_signal: Signal the semaphore of lock. Return 1 on kernel failure, 2 for null or
 * zero. */
s32 dme_semaphore_signal(DmeLock *lock) {
    if (!lock) {
        return 2;
    }
    return func_00126280(lock->semaphore) == -1;
}
/* localdecomp:end dme_semaphore_signal */

/* localdecomp:start dme_current_thread */
/* dme_current_thread: Store the current thread ID in thread. Return zero or 2 for null. */
s32 dme_current_thread(s32 *thread) {
    if (!thread) {
        return 2;
    }
    *thread = func_00126150();
    return 0;
}
/* localdecomp:end dme_current_thread */

extern u8 dme_dispatch_ready;
extern u8 *dme_dispatch_buffer;
extern ReceiveHandler *dme_receive_handlers;
extern u32 *dme_next_handler_ids;
extern u32 *dme_receive_counts;
extern ObserveMessage dme_receive_observer;
extern u32 dme_channels_per_class;
extern u32 dme_message_classes;
extern u32 dme_packet_capacity;
extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start dme_dispatch_init */
/* dme_dispatch_init: Allocate handlers and counters for kinds classes of channels entries. Save
 * observe and reserve capacity bytes for packets. Return zero or a setup error. */
s32 dme_dispatch_init(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe) {
    if (dme_dispatch_ready) {
        return 1;
    }
    if (channels > 256) {
        return 2;
    }
    if (kinds > 256) {
        return 2;
    }
    dme_channels_per_class = channels;
    dme_message_classes = kinds;
    dme_packet_capacity = capacity;
    dme_receive_observer = observe;
    if (dme_heap_calloc(&dme_next_handler_ids, kinds * sizeof(u32))) {
        return 6;
    }
    if (dme_heap_calloc(&dme_receive_handlers, kinds * channels * sizeof(ReceiveHandler))) {
        return 6;
    }
    if (dme_heap_calloc(&dme_dispatch_buffer, capacity)) {
        return 6;
    }
    if (dme_heap_calloc(&dme_receive_counts, kinds * channels * sizeof(u32))) {
        return 6;
    }
    dme_dispatch_ready = 1;
    return 0;
}
/* localdecomp:end dme_dispatch_init */

extern u8 dme_dispatch_ready;
extern u8 *dme_dispatch_buffer;
extern ReceiveHandler *dme_receive_handlers;
extern u32 *dme_next_handler_ids;
extern u32 *dme_receive_counts;
extern s32 dme_heap_free(void *);

/* localdecomp:start dme_dispatch_destroy */
/* dme_dispatch_destroy: Release handler tables, counters and receive storage and mark the
 * dispatcher inactive. Return zero. */
s32 dme_dispatch_destroy(void) {
    if (dme_next_handler_ids) {
        dme_heap_free(&dme_next_handler_ids);
    }
    if (dme_receive_handlers) {
        dme_heap_free(&dme_receive_handlers);
    }
    if (dme_dispatch_buffer) {
        dme_heap_free(&dme_dispatch_buffer);
    }
    if (dme_receive_counts) {
        dme_heap_free(&dme_receive_counts);
    }
    dme_dispatch_ready = 0;
    return 0;
}
/* localdecomp:end dme_dispatch_destroy */

extern u8 dme_dispatch_ready;
extern ReceiveHandler *dme_receive_handlers;
extern u32 *dme_next_handler_ids;
extern u32 dme_channels_per_class;
extern u32 dme_message_classes;

/* localdecomp:start dme_allocate_handler_id */
/* dme_allocate_handler_id: Assign the next ID for kind to handler and write it to out. Return
 * zero or a registry, argument or capacity error. */
s32 dme_allocate_handler_id(s32 *out, u32 kind, ReceiveHandler handler) {
    u32 id = 0;

    if (dme_dispatch_ready != 1) {
        return 3;
    }
    if (!dme_receive_handlers) {
        return 3;
    }
    if (!dme_next_handler_ids) {
        return 3;
    }
    if (!out) {
        return 2;
    }
    if (kind >= dme_message_classes) {
        return 2;
    }
    if (dme_next_handler_ids[kind] > dme_channels_per_class) {
        return 5;
    }
    id = dme_next_handler_ids[kind];
    dme_next_handler_ids[kind]++;
    dme_receive_handlers[kind * dme_channels_per_class + id] = handler;
    *out = id;
    return 0;
}
/* localdecomp:end dme_allocate_handler_id */

extern u8 dme_dispatch_ready;
extern u8 *dme_dispatch_buffer;
extern ReceiveHandler *dme_receive_handlers;
extern u32 *dme_next_handler_ids;
extern u32 *dme_receive_counts;
extern ObserveMessage dme_receive_observer;
extern u32 dme_channels_per_class;
extern u32 dme_message_classes;
extern u32 dme_packet_capacity;

extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_lookup_handler(u32, u32, ReceiveHandler *);

/* localdecomp:start dme_set_handler */
/* dme_set_handler: Install handler at kind and id and advance the next ID if needed. Return 8
 * for an occupied slot, zero on success or a registry error. */
s32 dme_set_handler(u32 id, u32 kind, ReceiveHandler handler) {
    u32 index;

    if (dme_dispatch_ready != 1) {
        return 3;
    }
    if (!dme_receive_handlers) {
        return 3;
    }
    if (!dme_next_handler_ids) {
        return 3;
    }
    if (id >= 256) {
        return 2;
    }
    if (kind >= dme_message_classes) {
        return 2;
    }
    if (dme_next_handler_ids[kind] > dme_channels_per_class) {
        return 5;
    }
    if (id >= dme_next_handler_ids[kind]) {
        dme_next_handler_ids[kind] = id;
        dme_next_handler_ids[kind]++;
    }
    index = kind * dme_channels_per_class + id;
    if (dme_receive_handlers[index]) {
        return 8;
    }
    dme_receive_handlers[index] = handler;
    return 0;
}
/* localdecomp:end dme_set_handler */

/* localdecomp:start dme_dispatch */
/* dme_dispatch: Walk size bytes of packet as class and ID pairs followed by handler-sized data.
 * Pass connection, index and client to each handler and let next change them. Return zero or a
 * dispatch error. */
s32 dme_dispatch(void *connection, s32 index, s32 client, u8 *packet, u32 size, NextClient next) {
    ReceiveHandler receive;
    void *currentConnection;
    s32 currentIndex;
    s32 currentClient;
    u32 offset;
    u32 kind;
    u32 id;
    s32 used;

    if (dme_dispatch_ready != 1) {
        return 3;
    }
    if (!dme_receive_handlers) {
        return 3;
    }
    if (!dme_next_handler_ids) {
        return 3;
    }
    if (!dme_dispatch_buffer) {
        return 3;
    }
    if (!dme_receive_counts) {
        return 3;
    }
    if (!packet) {
        return 2;
    }
    if (size < 2) {
        return 2;
    }
    if (size > dme_packet_capacity) {
        return 2;
    }
    currentConnection = connection;
    currentIndex = index;
    currentClient = client;
    offset = 0;
    while (offset < size) {
        kind = packet[offset];
        id = packet[offset + 1];
        offset += 2;
        if (kind >= dme_message_classes || id >= dme_channels_per_class) {
            return 7;
        }
        if (dme_lookup_handler(kind, id, &receive)) {
            return 7;
        }
        if (!receive) {
            return 7;
        }
        dme_receive_counts[kind * dme_channels_per_class + id]++;
        func_0011D380(dme_dispatch_buffer, packet + offset, size - offset);
        if (dme_receive_observer) {
            dme_receive_observer(kind, id, currentConnection, currentIndex, currentClient, dme_dispatch_buffer);
        }
        used = receive(currentConnection, currentIndex, currentClient, dme_dispatch_buffer);
        if (used < 0) {
            return 7;
        }
        /* Handlers return the payload length. The two header bytes were already consumed. */
        offset += used;
        if (offset > size) {
            return 7;
        }
        if (next) {
            next(&currentConnection, &currentIndex, &currentClient);
        }
    }
    return 0;
}
/* localdecomp:end dme_dispatch */

/* localdecomp:start dme_lookup_handler */
/* dme_lookup_handler: Set out to the handler for kind and id. Return zero if present, 2 for a
 * bad or missing entry or 3 if inactive. */
s32 dme_lookup_handler(u32 kind, u32 id, ReceiveHandler *out) {
    if (!out) {
        return 2;
    }
    *out = 0;
    if (dme_dispatch_ready != 1) {
        return 3;
    }
    if (!dme_receive_handlers) {
        return 3;
    }
    if (!dme_next_handler_ids) {
        return 3;
    }
    if (kind >= dme_message_classes) {
        return 2;
    }
    if (id >= dme_channels_per_class) {
        return 2;
    }
    *out = dme_receive_handlers[kind * dme_channels_per_class + id];
    return *out ? 0 : 2;
}
/* localdecomp:end dme_lookup_handler */
