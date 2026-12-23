/* Semaphore creation parameters, including initial count and maximum. See func_0011FAE8 and func_0011FD40. */
#ifndef KERNEL_SEMAPHORE_PARAMS_H
#define KERNEL_SEMAPHORE_PARAMS_H

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} KernelSemaphoreParams;

#endif
