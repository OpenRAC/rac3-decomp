#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011FA10 */
typedef struct {
    u8 type;
    u8 id;
} Ent_11FA10;

typedef struct {
    s32 read_index;
    s32 x4;
    Ent_11FA10 ent[0x200];
} Q_11FA10;

extern s32 D_152800;
extern char D_00150788[];
extern s32 func_0011EE60_0011FA10(s32);
extern void func_0011ED50(s32);
extern void func_0011ECD0(s32);
extern void func_0011ED90(s32);
extern void func_001217E0(const char *, ...);

/* Thread body that serves a ring of deferred requests: waits on the semaphore, takes the next
   entry and calls one of three kernel routines on its id according to its type, reporting
   unknown types. Never returns. */
void func_0011FA10(Q_11FA10 *queue) {
    s32 index;

    while (1) {
        func_0011EE60_0011FA10(D_152800);
        index = queue->read_index & 0x1FF;
        queue->read_index = index + 1;
        switch (queue->ent[index].type) {
        case 0:
            func_0011ED50(queue->ent[index].id);
            break;
        case 1:
            func_0011ECD0(queue->ent[index].id);
            break;
        case 2:
            func_0011ED90(queue->ent[index].id);
            break;
        default:
            func_001217E0(D_00150788);
            break;
        }
    }
}
/* localdecomp:end func_0011FA10 */

/* localdecomp:start func_0011FAE8 */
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
} ThreadParam_11FAE8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int D_0013DBF0;
extern int D_152800;
extern int D_152808[];
extern u8 D_152400[];
extern u8 D_1DC8B0[];
extern char D_001507B0[];
extern int func_0011EE20();
extern int func_0011EE30();
extern int func_0011EC20();
extern int func_0011FD40();
extern int func_0011ED10();
extern int func_0011ECB0();
extern void func_0011FA10();

/* Creates the request semaphore and the thread that serves the request queue, empties the queue,
   starts the thread and changes the calling thread's priority to 1. Returns the thread id, or -1
   if it already exists or cannot be created. */
int func_0011FAE8(void)
{
    ThreadParam_11FAE8 thread_param;
    SemaParam_11FAE8 sema_param;

    if (D_0013DBF0 > 0) {
        return -1;
    }
    sema_param.max_count = 0xFF;
    sema_param.init_count = 0;
    sema_param.option = (u32)D_001507B0;
    D_152800 = func_0011EE20(&sema_param);
    if (D_152800 < 0) {
        return -1;
    }
    thread_param.entry = func_0011FA10;
    thread_param.stack = D_152400;
    thread_param.stackSize = 0x400;
    thread_param.gpReg = D_1DC8B0;
    thread_param.initPriority = 0;
    thread_param.option = (u32)D_001507B0;
    D_0013DBF0 = func_0011EC20(&thread_param);
    if (D_0013DBF0 < 0) {
        func_0011EE30(D_152800);
        return -1;
    }
    D_152808[0] = 0;
    D_152808[1] = 0;
    func_0011FD40(D_0013DBF0, D_152808);
    func_0011ECB0(func_0011ED10(), 1);
    return D_0013DBF0;
}
/* localdecomp:end func_0011FAE8 */
