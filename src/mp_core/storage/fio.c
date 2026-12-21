#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_open */
extern s32 mp_file_initialized[];
typedef struct {
    s32 semaphore;
    void *resultAddress;
    s32 resultSize;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 descriptor;
} OpenRequest_123430;

typedef struct {
    s32 handle;
    s32 flags;
} OpenFile_123430;

typedef struct {
    s32 attributes;
    s32 option;
    s32 initialCount;
    s32 maxCount;
    s32 numWaitThreads;
    void *name;
} SemaphoreParams_123430;

extern OpenRequest_123430 mp_file_request;
extern u8 mp_file_descriptors[];
extern u8 mp_file_rpc_client[];
extern u8 mp_file_rpc_result[];
extern char mp_open_sema_name[];
extern s32 mp_file_descriptor_lock;
extern s32 file_lock_request();
extern void file_service_init(void);
extern s32 file_tag_mismatch(void);
extern void file_unlock_request(void);
extern OpenFile_123430 *file_reserve_descriptor(void);
extern s32 func_00126260_0012AA38(SemaphoreParams_123430 *);
extern s32 func_00126270(s32);
extern s32 func_00126280(s32);
extern s32 func_001262A0_0012AA38(s32);
extern s32 file_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

/* sce_open: Open path on the IOP with flags and the trailing mode argument. Reserve a local
 * slot and store the remote handle there. Return the local descriptor or a negative error. */
s32 sce_open(const char *path, s32 flags, ...) {
    char *arguments;
    OpenRequest_123430 *request;
    OpenFile_123430 *entry;
    s32 descriptor;
    s32 index;
    s32 semaphore;
    s32 accepted;
    s32 mode;
    SemaphoreParams_123430 params;
    s32 result[4];

    request = &mp_file_request;
    ((s32 (*)(s32))file_lock_request)(0);
    if (mp_file_initialized[0] == 0) {
        file_service_init();
    }
    if (file_tag_mismatch() != 0) {
        file_unlock_request();
        return 0xFFFEFFFC;
    }
    entry = file_reserve_descriptor();
    if (entry == 0) {
        file_unlock_request();
        return -0x13;
    }
    arguments = (char *)__builtin_next_arg(flags)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    mode = *(s32 *)arguments;
    index = 0;
    if ((request->name[0] = path[0]) != 0) {
        while (++index < 0x400) {
            if ((request->name[index] = path[index]) == 0) break;
        }
    }
    if (index == 0x400) {
        request->name[0x3FF] = 0;
    }
    /* The public descriptor is the index of a 16 byte slot, separate from the IOP handle. */
    descriptor = ((u8 *)entry - mp_file_descriptors) >> 4;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    params.option = 1;
    params.name = mp_open_sema_name;
    request->descriptor = descriptor;
    params.initialCount = 0;
    semaphore = func_00126260_0012AA38(&params);
    request->resultAddress = result;
    request->semaphore = semaphore;
    request->resultSize = 4;
    if (file_call_rpc(mp_file_rpc_client, 0, 0, &mp_file_request, 0x418, mp_file_rpc_result, 4, 0, 0, 0) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -0xB;
    }
    accepted = *(s32 *)((u32)mp_file_rpc_result | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -0xB;
    }
    func_001262A0_0012AA38(semaphore);
    func_00126270(semaphore);
    if (result[0] < 0) {
        func_001262A0_0012AA38(mp_file_descriptor_lock);
        entry->flags = 0;
        func_00126280(mp_file_descriptor_lock);
        return result[0];
    }
    accepted = descriptor;
    func_001262A0_0012AA38(mp_file_descriptor_lock);
    entry->handle = result[0];
    entry->flags |= flags;
    func_00126280(mp_file_descriptor_lock);
    return accepted;
}
/* localdecomp:end sce_open */

/* localdecomp:start sce_close */
extern s32 func_001262A0(s32);
/* libkernl: file I/O RPC close; 2.9-ee-991111. func_001230D8 takes an argument here, the file declares it (void). */
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileEntry_1236C0;
typedef struct { s32 semaphore; void *resultAddress; s32 resultSize; s32 handle; s32 descriptor; } CloseRequest_1236C0;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_1236C0;

extern void *file_lookup_descriptor(s32);
extern s32 file_lock_request_0012ACC8(s32);
extern void file_unlock_request(void);
extern s32 func_00126260_0012ACC8(SemaphoreParams_1236C0 *);
extern s32 func_00126270(s32);
extern s32 file_call_rpc();
extern FileEntry_1236C0 mp_file_descriptors_0012ACC8[];
extern CloseRequest_1236C0 mp_file_request_0012ACC8;
extern u8 mp_file_rpc_client[];
extern s32 mp_file_rpc_result_0012ACC8[];
extern char mp_close_sema_option[];

/* sce_close: Close the IOP handle for descriptor, release its local slot and wait for
 * completion. Return zero or a negative error. */
s32 sce_close(s32 descriptor) {
    FileEntry_1236C0 *entry;
    SemaphoreParams_1236C0 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    CloseRequest_1236C0 *request = &mp_file_request_0012ACC8;

    entry = file_lookup_descriptor(descriptor);
    file_lock_request_0012ACC8(1);
    if (mp_file_initialized[0] == 0 || entry == 0 || entry->flags == 0) {
        file_unlock_request();
        return -9;
    }
    request->handle = entry->handle;
    request->descriptor = entry - mp_file_descriptors_0012ACC8;
    params.maximum = 1;
    params.initial = 0;
    params.option = mp_close_sema_option;
    semaphore = func_00126260_0012ACC8(&params);
    request->semaphore = semaphore;
    request->resultAddress = &result;
    request->resultSize = 4;
    if (file_call_rpc(mp_file_rpc_client, 1, 0, request, 0x14, mp_file_rpc_result_0012ACC8, 4, 0, 0, 0) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -11;
    }
    entry->flags = 0;
    accepted = *(s32 *)((u32)mp_file_rpc_result_0012ACC8 | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -11;
    }
    func_001262A0(semaphore);
    func_00126270(semaphore);
    if (result < 0) {
        return result;
    }
    return 0;
}
/* localdecomp:end sce_close */

typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileEntry_12AE40;
typedef struct { s32 semaphore; void *resultAddress; s32 resultSize; s32 handle; s32 offsetOrBuffer; s32 originOrSize; s32 seekDescriptor; s32 readDescriptor; } FileRequest_12AE40;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_12AE40;

extern s32 mp_file_initialized[];
extern s32 mp_file_async_lock[];
extern s32 mp_file_async_requests[];
extern FileEntry_12AE40 mp_file_descriptors_0012AE40[];
extern FileRequest_12AE40 mp_file_request_0012AE40;
extern u8 mp_file_rpc_client[];
extern s32 mp_file_rpc_result_0012AE40[];
extern char mp_seek_sema_option[];
extern char mp_read_sema_option[];
extern void *file_lookup_descriptor(s32);
extern s32 file_lock_request();
extern void file_unlock_request(void);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_00126280();
extern s32 func_001262A0(s32);
extern s32 file_call_rpc();
extern void func_001293E0();

/* localdecomp:start sce_lseek */
/* sce_lseek: Seek descriptor by offset relative to whence. Return the new position, zero for
 * an asynchronous submission or a negative error. */
s32 sce_lseek(s32 descriptor, s32 offset, s32 whence) {
    FileEntry_12AE40 *entry;
    SemaphoreParams_12AE40 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 index;
    s32 token;
    s32 *slot;
    FileRequest_12AE40 *request = &mp_file_request_0012AE40;

    entry = file_lookup_descriptor(descriptor);
    file_lock_request(4);
    if (mp_file_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        file_unlock_request();
        return -9;
    }
    request->handle = entry->handle;
    request->offsetOrBuffer = offset;
    request->originOrSize = whence;
    /* Seek ends with the descriptor here. The read request places it one word later. */
    request->seekDescriptor = entry - mp_file_descriptors_0012AE40;
    params.maximum = 1;
    params.option = mp_seek_sema_option;
    params.initial = 0;
    semaphore = func_00126260(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (flags & 0x8000) {
        func_001262A0(mp_file_async_lock[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
        slot = mp_file_async_requests;
        do {
            index = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; index < 0x20; index++) {
            if (mp_file_async_requests[index] == -1) {
                slot = &mp_file_async_requests[index];
                token = request->semaphore;
                *slot = token;
                request->semaphore = -token;
                break;
            }
        }
        func_00126280(mp_file_async_lock[0]);
    } else {
        /* FAKEMATCH: dead stores of slot (flow deletes them): their high(D_001C6A00) and
         * high(D_001C5F40) come before async = 0 for gcse PRE, as in boot_elf func_00123840 */
        slot = (s32 *)mp_file_rpc_client;
        slot = mp_file_rpc_result_0012AE40;
        async = 0;
    }
    if (file_call_rpc(mp_file_rpc_client, 4, 0, &mp_file_request_0012AE40, 0x1C, mp_file_rpc_result_0012AE40, 4, 0, 0, async) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -11;
    }
    accepted = *(s32 *)((u32)mp_file_rpc_result_0012AE40 | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -11;
    }
    if (async) {
        func_00126270(semaphore);
        return 0;
    }
    func_001262A0(semaphore);
    func_00126270(semaphore);
    return result;
}
/* localdecomp:end sce_lseek */
/* localdecomp:start sce_read */
/* sce_read: Read up to size bytes from descriptor into buffer. Return bytes read, zero for an
 * asynchronous submission or a negative error. */
s32 sce_read(s32 descriptor, void *buffer, s32 size) {
    FileEntry_12AE40 *entry;
    SemaphoreParams_12AE40 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 index;
    s32 token;
    s32 *slot;
    FileRequest_12AE40 *request = &mp_file_request_0012AE40;

    entry = file_lookup_descriptor(descriptor);
    file_lock_request(2);
    if (mp_file_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        file_unlock_request();
        return -9;
    }
    request->handle = entry->handle;
    request->readDescriptor = entry - mp_file_descriptors_0012AE40;
    params.maximum = 1;
    params.option = mp_read_sema_option;
    request->offsetOrBuffer = (s32)buffer;
    request->originOrSize = size;
    params.initial = 0;
    semaphore = func_00126260(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (flags & 0x8000) {
        func_001262A0(mp_file_async_lock[0]);
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0019DD10) so the lui leads
         * i = 0, and the nested do { } while (0) groups keep the async copy below the call and
         * give async $s2, s $s3 (global.c priority), as in boot_elf func_00123840 */
        slot = mp_file_async_requests;
        do {
            index = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; index < 0x20; index++) {
            if (mp_file_async_requests[index] == -1) {
                slot = &mp_file_async_requests[index];
                token = request->semaphore;
                *slot = token;
                request->semaphore = -token;
                break;
            }
        }
        func_00126280(mp_file_async_lock[0]);
    } else {
        /* FAKEMATCH: dead store of slot; its high(D_001C5F40) comes before async = 0 for gcse PRE */
        slot = mp_file_rpc_result_0012AE40;
        async = 0;
    }
    /* Synchronize cached input buffers before the IOP writes them. */
    if (!(flags & 0x20000000)) {
        func_001293E0(buffer, size);
    }
    func_001293E0(request, 0x20);
    if (file_call_rpc(mp_file_rpc_client, 2, 0, &mp_file_request_0012AE40, 0x20, mp_file_rpc_result_0012AE40, 4, 0, 0, async) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -11;
    }
    accepted = *(s32 *)((u32)mp_file_rpc_result_0012AE40 | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -11;
    }
    if (async) {
        func_00126270(semaphore);
        return 0;
    }
    func_001262A0(semaphore);
    func_00126270(semaphore);
    return result;
}
/* localdecomp:end sce_read */

typedef struct {
    s32 semaphore;
    void *resultAddress;
    s32 resultSize;
    char name[0x400];
    u8 input[0x400];
    s32 command;
    u32 inputSize;
    void *output;
    u32 outputSize;
} DeviceRequest_12B610;
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; u32 attributes; void *option; } SemaphoreParams_12B610;

extern s32 mp_file_initialized[];
extern DeviceRequest_12B610 mp_file_request_0012B2F0;
extern u8 mp_file_rpc_client[];
extern s32 mp_file_rpc_result_0012AE40[];
extern char mp_devctl_sema_option[];
extern s32 file_lock_request();
extern void file_unlock_request(void);
extern void file_service_init(void);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_001262A0(s32);
extern s32 file_call_rpc();
extern void func_001293E0();

/* localdecomp:start sce_write */
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileEntry_12B2F0;
/* The write request (RPC 3): the bytes before the first 16-byte boundary of the buffer
 * travel inside it (x18 = their count), the rest by DMA. */
typedef struct {
    s32 semaphore;
    void *resultAddress;
    s32 resultSize;
    s32 handle;
    s32 buffer;
    s32 bytes;
    s32 prefixLength;
    u8 prefix[16];
    s32 descriptor;
} WriteRequest_12B2F0;

extern s32 mp_file_async_lock[];
extern s32 mp_file_async_requests[];
extern FileEntry_12B2F0 mp_file_descriptors_0012B2F0[];
extern char mp_write_sema_option[];
extern void *file_lookup_descriptor(s32);
extern s32 func_00126280();

/* sce_write: Write size bytes from buffer to descriptor. Send the unaligned prefix inline and
 * the rest by DMA. Return bytes written, zero if queued asynchronously or a negative error. */
s32 sce_write(s32 descriptor, void *buffer, s32 size) {
    FileEntry_12B2F0 *entry;
    SemaphoreParams_12B610 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 index;
    s32 prefixLength;
    s32 byte;
    u32 start;
    s32 *slot;
    s32 token;
    WriteRequest_12B2F0 *request = (WriteRequest_12B2F0 *)&mp_file_request_0012B2F0;

    entry = file_lookup_descriptor(descriptor);
    file_lock_request(3);
    if (mp_file_initialized[0] == 0 || entry == 0 || (flags = entry->flags) == 0) {
        file_unlock_request();
        return -9;
    }
    request->handle = entry->handle;
    request->descriptor = entry - mp_file_descriptors_0012B2F0;
    params.maximum = 1;
    params.option = mp_write_sema_option;
    request->bytes = size;
    request->buffer = (s32)buffer;
    params.initial = 0;
    semaphore = func_00126260(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    /* Use the negated semaphore ID as an asynchronous completion token. */
    if (flags & 0x8000) {
        func_001262A0(mp_file_async_lock[0]);
        /* FAKEMATCH: as in func_0012B080 (12AE40.c), the dead store of slot and the nested
         * do { } while (0) groups put the lui of D_0019DD10 before i = 0 */
        slot = mp_file_async_requests;
        do {
            index = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; index < 0x20; index++) {
            if (mp_file_async_requests[index] == -1) {
                slot = &mp_file_async_requests[index];
                token = request->semaphore;
                *slot = token;
                request->semaphore = -token;
                break;
            }
        }
        func_00126280(mp_file_async_lock[0]);
    } else {
        /* FAKEMATCH: dead store; it makes buf & 0xF available here, so gcse PRE computes it
         * before async = 0 */
        prefixLength = (u32)buffer & 0xF;
        async = 0;
    }
    if (((u32)buffer & 0xF) == 0) {
        prefixLength = 0;
    } else {
        start = (u32)buffer - 16;
        prefixLength = (((u32)buffer >> 4) << 4) - start;
    }
    if (size < prefixLength) {
        prefixLength = size;
    }
    if (!(flags & 0x20000000)) {
        func_001293E0(buffer, size);
    }
    buffer = (void *)((u32)buffer | 0x20000000);
    request->prefixLength = prefixLength;
    for (byte = 0; byte < prefixLength; byte++) {
        request->prefix[byte] = ((u8 *)buffer)[byte];
    }
    if (file_call_rpc(mp_file_rpc_client, 3, 0, &mp_file_request_0012B2F0, 0x30, mp_file_rpc_result_0012AE40, 4, 0, 0, async) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -11;
    }
    accepted = *(s32 *)((u32)mp_file_rpc_result_0012AE40 | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -11;
    }
    if (async) {
        func_00126270(semaphore);
        return 0;
    }
    func_001262A0(semaphore);
    func_00126270(semaphore);
    return result;
}
/* localdecomp:end sce_write */
LINKER_REMNANT("asm/mp_core/remnants", func_0012B5B0);
/* localdecomp:start sce_devctl */
/* sce_devctl: Send command with input and inputSize to device. Copy back up to outputSize
 * bytes to output. Return the device result or a negative error. */
s32 sce_devctl(const char *device, s32 command, void *input, u32 inputSize, void *output, u32 outputSize) {
    SemaphoreParams_12B610 params;
    s32 result;
    s32 semaphore;
    s32 accepted;
    s32 index;
    s32 operation;
    DeviceRequest_12B610 *request = &mp_file_request_0012B2F0;

    file_lock_request(0x17);
    if (mp_file_initialized[0] == 0) {
        file_service_init();
    }
    for (index = 0; index < 0x400; index++) {
        if ((request->name[index] = device[index]) == 0) {
            break;
        }
    }
    if (index == 0x400) {
        request->name[0x3FF] = 0;
    }
    /* The request and reply each have a 1024 byte data area. */
    if (inputSize > 0x400 || outputSize > 0x400) {
        file_unlock_request();
        return -22;
    }
    if (command == 0x4601) {
        if (((s32 *)input)[1] == 0) {
            file_unlock_request();
            return 0;
        }
        if (((s32 *)input)[3] == 0) {
            file_unlock_request();
            return -22;
        }
    }
    for (index = 0; index < inputSize; index++) {
        request->input[index] = ((u8 *)input)[index];
    }
    request->inputSize = inputSize;
    request->command = command;
    params.maximum = 1;
    params.option = mp_devctl_sema_option;
    params.initial = 0;
    semaphore = func_00126260(&params);
    request->resultAddress = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    request->output = output;
    request->outputSize = outputSize;
    if (command == 0x4601) {
        operation = 0x1C;
        func_001293E0(((void **)input)[2], ((s32 *)input)[1] * ((s32 *)input)[3]);
    } else {
        operation = 0x17;
    }
    func_001293E0(&mp_file_request_0012B2F0, 0x81C);
    if (file_call_rpc(mp_file_rpc_client, operation, 0, &mp_file_request_0012B2F0, 0x81C, mp_file_rpc_result_0012AE40, 4, 0, 0, 0) < 0) {
        func_00126270(semaphore);
        file_unlock_request();
        return -11;
    }
    accepted = *(s32 *)((u32)mp_file_rpc_result_0012AE40 | 0x20000000);
    file_unlock_request();
    if (accepted == 0) {
        func_00126270(semaphore);
        return -11;
    }
    func_001262A0(semaphore);
    func_00126270(semaphore);
    return result;
}
/* localdecomp:end sce_devctl */
