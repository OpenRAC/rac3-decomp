#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start runtime_init_semaphores */
typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 heapMax;
    /* 0x08 */ s32 heapInitial;
    /* 0x0C */ s32 heapWaiters;
    /* 0x10 */ s32 heapAttributes;
    /* 0x14 */ void *heapOption;
    /* 0x18 */ s32 reserved18;
    /* 0x1C */ s32 reserved1C;
    /* 0x20 */ s32 secondCount;
    /* 0x24 */ s32 secondMax;
    /* 0x28 */ s32 secondInitial;
    /* 0x2C */ s32 secondWaiters;
    /* 0x30 */ s32 secondAttributes;
    /* 0x34 */ void *secondOption;
} RuntimeSemaphoreParams;
extern s32 mp_heap_semaphore[];
extern s32 mp_runtime_second_sema[];
extern u8 mp_heap_lock_option[];
extern u8 mp_second_lock_option[];
extern s32 func_00126260(void *);
/*
 * Create two initially available binary semaphores for the runtime. The allocator takes the first
 * one.
 */
void runtime_init_semaphores(void) {
    RuntimeSemaphoreParams params;
    params.heapMax = 1;
    params.heapInitial = 1;
    params.heapOption = mp_heap_lock_option;
    params.secondMax = 1;
    params.secondInitial = 1;
    params.secondOption = mp_second_lock_option;
    mp_heap_semaphore[0] = func_00126260(&params);
    mp_runtime_second_sema[0] = func_00126260((u8 *)&params + 0x20);
}
/* localdecomp:end runtime_init_semaphores */

LINKER_REMNANT("asm/mp_core/remnants", func_0012CE28);

/* localdecomp:start runtime_copy_words */
/*
 * Copy the whole words covered by bytes from source to destination. Return zero. System
 * initialization also uses this routine's address as a table marker.
 */
s32 runtime_copy_words(u32 *destination, const u32 *source, u32 bytes) {
    u32 index;

    for (index = 0; index < bytes / sizeof(*destination); index++) {
        *destination++ = *source++;
    }
    return 0;
}
/* localdecomp:end runtime_copy_words */

/* localdecomp:start runtime_find_word */
/*
 * Search from cursor toward end for value. Return its address before end or null. Used as the
 * other system call table marker.
 */
u32 *runtime_find_word(u32 *cursor, u32 *end, u32 value) {
    while (*cursor != value && cursor < end) {
        cursor++;
    }
    return cursor < end ? cursor : 0;
}
/* localdecomp:end runtime_find_word */

/* find_address: Return the address of the requested word in the supplied search interval. */
ASM_FUNC("asm/mp_core/handwritten", func_0012CEA8);
LINKER_REMNANT("asm/mp_core/remnants", func_0012CEB8);

/* localdecomp:start init_syscall_table */
extern u32 mp_syscall_markers[4];
extern u32 mp_syscall_table_base;
extern void func_0012CFC0(u32, u32);
extern u32 func_0012CEA8(u32, u32, void *);
extern u32 *runtime_find_word(u32 *, u32 *, u32);
extern s32 runtime_copy_words(u32 *, const u32 *, u32);

/*
 * Locate the kernel system call table by matching the known offsets of the search and copy
 * functions. Save the common base for later use.
 */
void init_syscall_table(void) {
    u32 searchEntry;
    u32 copyEntry;
    u32 searchBase;
    u32 copyBase;

    func_0012CFC0(mp_syscall_markers[0], mp_syscall_markers[1]);
    func_0012CFC0(mp_syscall_markers[2], mp_syscall_markers[3]);
    searchEntry = func_0012CEA8(0x80000000, 0x80080000, runtime_find_word);
    copyEntry = func_0012CEA8(0x80000000, 0x80080000, runtime_copy_words);
    searchBase = searchEntry - 0x20C;
    copyBase = copyEntry - 0x168;
    /* Advance only the lower estimate until both entries imply the same base. */
    while (searchBase != copyBase) {
        if (searchBase < copyBase) {
            searchEntry = func_0012CEA8(searchEntry + 4, 0x80080000, runtime_find_word);
            searchBase = searchEntry - 0x20C;
        } else {
            copyEntry = func_0012CEA8(copyEntry + 4, 0x80080000, runtime_copy_words);
            copyBase = copyEntry - 0x168;
        }
    }
    mp_syscall_table_base = searchBase;
}
/* localdecomp:end init_syscall_table */

/* set_syscall: Set a system call entry by number and handler address. */
ASM_FUNC("asm/mp_core/handwritten", func_0012CFC0);

/* localdecomp:start init_system */
extern void osd_init_compatibility(void);
extern int timer_init(int);
extern s32 timer_enable(void);
extern void iop_reset_events_init(void);
/*
 * Initialize runtime locks, the system call table, timer and worker thread. Install console and
 * execution support and clear the IOP event tables.
 */
void init_system(void) {
    runtime_init_semaphores();
    init_syscall_table();
    init_timer_support();
    timer_init(2);
    timer_enable();
    thread_request_init();
    osd_init_compatibility();
    exec_init_support();
    iop_reset_events_init();
}
/* localdecomp:end init_system */
TEXT_FILL(1);
