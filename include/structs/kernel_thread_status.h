/* Thread status record with entry point and stack bounds. See func_0011FAE8 and func_0011FD40. */
#ifndef KERNEL_THREAD_STATUS_H
#define KERNEL_THREAD_STATUS_H

typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} KernelThreadStatus;

#endif
