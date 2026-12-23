/* Request thread entry point, stack, priorities and attributes. See func_0011FAE8 and func_0011FD40. */
#ifndef KERNEL_THREAD_PARAMS_H
#define KERNEL_THREAD_PARAMS_H

typedef struct {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    u8 pad24[0x30 - 0x24];
} KernelThreadParams;

#endif
