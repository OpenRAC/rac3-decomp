#include "common.h"

/* localdecomp:start func_L39_004B3100 */
typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    s32 attributes;
    s32 option;
} DnasSemaphoreParams_004B3100;
extern void func_0011D534(void *, s32, s32);
extern s32 func_00126260(void *);

/* dnas_create_semaphore: Create a DNAS semaphore with the given initial count, limit and option
 * word. Return its ID or a kernel error. */
s32 func_L39_004B3100(s32 initial, s32 maximum, s32 option)
{
    DnasSemaphoreParams_004B3100 params;
    func_0011D534(&params, 0, sizeof(params));
    params.initial = initial;
    params.maximum = maximum;
    params.option = option;
    return func_00126260(&params);
}
/* localdecomp:end func_L39_004B3100 */

/* localdecomp:start func_L39_004B3160 */
typedef struct {
    s32 f0;
    s32 entry;
    s32 stack;
    s32 stack_size;
    s32 gp;
    s32 priority;
    s32 f18;
    s32 f1C;
    s32 option;
    s32 f24;
    s32 f28;
    s32 f2C;
} DnasThreadParams_004B3160;
extern void func_0011D534(void *, s32, s32);
extern s32 func_00126060(void *);
extern s32 func_001271D0(s32, s32);
extern void func_00126070(s32);

/* dnas_start_thread: Create a worker on the supplied stack at priority and start it with
 * argument. Return its ID or the error. Delete it if startup fails. */
s32 func_L39_004B3160(s32 entry, s32 stack, s32 stack_size, s32 priority, s32 argument, s32 option) {
    DnasThreadParams_004B3160 params;
    s32 thread_id, result;
    func_0011D534(&params, 0, 0x30);
    params.entry = entry;
    params.stack = stack;
    params.stack_size = stack_size;
    params.gp = 0;
    params.priority = priority;
    params.option = option;
    thread_id = func_00126060(&params);
    if (thread_id <= 0) {
        return thread_id;
    }
    result = func_001271D0(thread_id, argument);
    if (result < 0) {
        func_00126070(thread_id);
        return result;
    }
    return thread_id;
}
/* localdecomp:end func_L39_004B3160 */
