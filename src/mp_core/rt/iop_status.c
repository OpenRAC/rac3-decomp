#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
/* --- end of declarations from other files --- */

/* localdecomp:start rt_count_interrupt_handlers */
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern s32 rt_interrupt_probe(void);
extern s32 rt_remove_interrupt_probe(s32 cause, s32 handler, s32 *count);

/* rt_count_interrupt_handlers: Install the empty handler func_0016A480 first for each INTC
 * cause from 0 through 10. Have func_0016A488 remove it and add the result to count. Return
 * zero or 2 for a missing count. */
s32 rt_count_interrupt_handlers(s32 *count) {
    if (count == 0)
        return 2;
    rt_remove_interrupt_probe(0, func_00125F40(0, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(1, func_00125F40(1, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(2, func_00125F40(2, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(3, func_00125F40(3, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(4, func_00125F40(4, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(5, func_00125F40(5, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(6, func_00125F40(6, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(7, func_00125F40(7, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(8, func_00125F40(8, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(9, func_00125F40(9, rt_interrupt_probe, -1), count);
    rt_remove_interrupt_probe(10, func_00125F40(10, rt_interrupt_probe, -1), count);
    return 0;
}
/* localdecomp:end rt_count_interrupt_handlers */

extern s32 func_00126160(s32, ThreadStatus *);

/* localdecomp:start rt_count_active_threads */
/* rt_count_active_threads: Scan 256 thread IDs and write the number of readable records with
 * nonzero status. Return zero or 2 if the output is missing. */
s32 rt_count_active_threads(s32 *outCount) {
    s32 threadId;
    s32 count = 0;
    ThreadStatus entry;

    if (!outCount) {
        return 2;
    }

    *outCount = 0;
    for (threadId = 0; threadId < 256; threadId++) {
        if (func_00126160(threadId, &entry) != -1) {
            if (entry.status)
                count++;
        }
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end rt_count_active_threads */

extern s32 func_00126160(s32, ThreadStatus *);
extern void *func_0011D534(void *, s32, u32);
typedef struct { u32 words[7]; } SifTransfer;
extern s32 dme_buffer_calloc(DmeBuffer *, u32, u16);
extern void func_001264E0(s32);
extern void rpc_get_other_data(SifTransfer *, void *, void *, s32, s32);

/* localdecomp:start rt_count_inactive_threads */
/* rt_count_inactive_threads: Count readable zero-status thread records with either auxiliary
 * field set. Write the count and return zero or 2 for a missing output. */
s32 rt_count_inactive_threads(s32 *outCount) {
    ThreadStatus entry;
    s32 threadId;
    s32 count = 0;

    if (outCount == 0) {
        return 2;
    }

    *outCount = 0;
    for (threadId = 0; threadId < 256; threadId++) {
        if (func_00126160(threadId, &entry) == -1)
            continue;
        if (entry.status != 0)
            continue;
        if (entry.field18 != 0 || entry.field0C != 0)
            count++;
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end rt_count_inactive_threads */

/* localdecomp:start rt_read_thread_status */
/* rt_read_thread_status: Copy the thread handle's status record to the output if it fits. Write
 * zero bytes for an unavailable handle. Return zero or 2 for invalid storage. */
s32 rt_read_thread_status(s32 handle, ThreadStatus *output, u32 capacity, u32 *written) {
    ThreadStatus record;
    s32 status;

    if (!written) {
        return 2;
    }
    *written = 0;
    if (!output) {
        return 2;
    }
    if (capacity < sizeof(ThreadStatus)) {
        return 2;
    }

    func_0011D534(&record, 0, sizeof(ThreadStatus));
    status = func_00126160(handle, &record);
    if (status != -1) {
        *output = record;
        *written = sizeof(ThreadStatus);
    }
    return 0;
}
/* localdecomp:end rt_read_thread_status */

/* localdecomp:start rt_copy_iop_buffer */
/* rt_copy_iop_buffer: Allocate an aligned buffer of the given length and transfer from the IOP
 * source. Return zero or a buffer error. */
s32 rt_copy_iop_buffer(void *source, s32 length, DmeBuffer *buffer) {
    SifTransfer request;

    if (buffer == 0) {
        return 4;
    }
    if (dme_buffer_calloc(buffer, length, 0x40) != 0) {
        return 3;
    }
    if (buffer->data == 0) {
        return 3;
    }

    func_0011D534(&request, 0, sizeof(request));
    func_001264E0(0);
    rpc_get_other_data(&request, source, buffer->data, length, 0);
    func_001264E0(0);
    return 0;
}
/* localdecomp:end rt_copy_iop_buffer */

/* localdecomp:start rt_release_iop_buffer */
extern void dme_buffer_free(void);

/* rt_release_iop_buffer: Call the buffer release helper after a diagnostic transfer. This
 * wrapper declares no parameters and returns zero. */
s32 rt_release_iop_buffer(void) {
    dme_buffer_free();
    return 0;
}
/* localdecomp:end rt_release_iop_buffer */

/* A transfer to IOP memory. */
typedef struct {
    void *source;
    s32 destination;
    u32 size;
    s32 flags;
} IopTransfer;

extern u8 rt_iop_helper_start[];
extern u8 rt_iop_helper_end[];
extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00126600(s32);
extern s32 func_00126620(IopTransfer *, s32);
extern s32 sce_sif_alloc_iop_heap(s32, s32, s32);
extern s32 iop_free(s32);
extern s32 module_load_buffer_wrapper(s32, s32, char *, u32 *);

/* localdecomp:start rt_run_iop_helper */
/* rt_run_iop_helper: Load the embedded IOP helper with a path and optional arguments. Write the
 * shifted module status to the result, initially zero. Return zero. */
s32 rt_run_iop_helper(const char *path, const char *arguments, u32 *result)
{
    IopTransfer transfer;
    char buffer[0x100];
    u32 status = 0;
    char *argumentBlock = buffer;
    char *cursor;
    s32 argumentBytes;
    u32 imageSize;
    s32 iopAddress;
    s32 transferId;

    *result = 0;
    if (arguments != 0) {
        argumentBytes = func_00120884(path) + func_00120884(arguments) + 2;
        if (argumentBytes >= 0xFB) {
            return 0;
        }
        func_00120D28(argumentBlock, path, 0xFB);
        cursor = argumentBlock + func_00120884(path);
        *cursor++ = 0;
        func_00120D28(cursor, arguments, 0xFB);
        cursor += func_00120884(arguments);
        *cursor = 0;
    } else {
        argumentBytes = func_00120884(path) + 1;
        if (argumentBytes >= 0xFB) {
            return 0;
        }
        func_00120D28(argumentBlock, path, 0xFB);
        cursor = argumentBlock + func_00120884(path);
        *cursor = 0;
    }
    /* Round up to a 16-byte DMA transfer. */
    imageSize = (rt_iop_helper_end - rt_iop_helper_start + 0xF) & ~0xF;
    iopAddress = sce_sif_alloc_iop_heap(0, imageSize, 0);
    if (iopAddress != 0) {
        transfer.source = rt_iop_helper_start;
        transfer.size = imageSize;
        transfer.destination = iopAddress;
        transfer.flags = 0;
        transferId = func_00126620(&transfer, 1);
        if (transferId != 0) {
            while (func_00126600(transferId) >= 0) {
            }
            module_load_buffer_wrapper(iopAddress, argumentBytes, argumentBlock, &status);
            *result = status >> 8;
        }
        iop_free(iopAddress);
    }
    return 0;
}
/* localdecomp:end rt_run_iop_helper */
/* localdecomp:start rt_normalize_code_words */
/* rt_normalize_code_words: Normalize instruction fields in place over the supplied code byte
 * count for a diagnostic comparison. Return zero. */
s32 rt_normalize_code_words(u32 *code, u32 byteCount)
{
    u32 *end = (u32 *)((u8 *)code + byteCount);
    u32 instruction;

    while (code < end) {
        instruction = *code;
        switch (instruction >> 26) {
        case 0:
        case 2:
        case 3:
            *code = instruction & 0xFC000000;
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            *code = instruction & 0xFFFF0000;
            break;
        }
        code++;
    }
    return 0;
}
/* localdecomp:end rt_normalize_code_words */

/* localdecomp:start rt_interrupt_probe */
/* rt_interrupt_probe: Supply a temporary interrupt callback for the handler count. Return zero. */
s32 rt_interrupt_probe(void) {
    return 0;
}
/* localdecomp:end rt_interrupt_probe */

extern s32 func_00125F60(s32, s32);

/* localdecomp:start rt_remove_interrupt_probe */
/* rt_remove_interrupt_probe: Remove the registered probe handler for this cause. Add positive
 * removal results to the caller's count and return zero. */
s32 rt_remove_interrupt_probe(s32 cause, s32 handler, s32 *count) {
    if (handler >= 0) {
        s32 result = func_00125F60(cause, handler);
        if (result > 0) {
            *count += result;
        }
    }
    return 0;
}
/* localdecomp:end rt_remove_interrupt_probe */
