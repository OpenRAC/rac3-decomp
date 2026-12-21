#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start interrupt_signal_and_return */
#include "cpu.h"

extern void func_00126290(s32);

/* interrupt_signal_and_return: Signal the supplied semaphore, synchronize and enable
 * interrupts. Ignore the first three callback arguments and return zero. */
s32 interrupt_signal_and_return(s32 unusedCause, s32 unusedContext, s32 unusedData, s32 semaphore) {
    func_00126290(semaphore);
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end interrupt_signal_and_return */

/* localdecomp:start deci2_open */
extern s32 func_00126690(s32, s32 *);
extern u8 mp_deci2_work_area[];
/* deci2_open: Open a debug channel for protocol with callback and context. Supply an uncached
 * work area and return the channel ID or an error. */
s32 deci2_open(u16 protocol, s32 context, s32 callback) {
    s32 arguments[4];
    arguments[0] = protocol;
    arguments[1] = context;
    arguments[2] = callback;
    arguments[3] = (s32)mp_deci2_work_area | 0x20000000;
    return func_00126690(1, arguments);
}
/* localdecomp:end deci2_open */

LINKER_REMNANT("asm/mp_core/remnants", func_001273B8);

/* localdecomp:start deci2_request_send */
#include "cpu.h"
extern s32 func_00126690(s32, s32 *);
/* deci2_request_send: Request transmission on channel to destination with debug operation 3.
 * Return the service status. */
s32 deci2_request_send(s32 channel, s8 destination) {
    s32 arguments[4];
    arguments[0] = channel;
    arguments[1] = destination;
    return func_00126690(3, arguments);
}
/* localdecomp:end deci2_request_send */

/* localdecomp:start deci2_poll */
extern s32 func_00126690(s32, s32 *);
/* deci2_poll: Run debug operation 4 for channel while a write is pending. Return the service
 * status. */
s32 deci2_poll(s32 channel) {
    s32 arguments[4];
    arguments[0] = channel;
    return func_00126690(4, arguments);
}
/* localdecomp:end deci2_poll */

LINKER_REMNANT("asm/mp_core/remnants", func_00127418);

/* localdecomp:start deci2_receive_interrupt */
#include "cpu.h"
extern s32 func_00126690(s32, s32 *);
/* deci2_receive_interrupt: Receive up to bytes into destination for channel in the debug
 * callback. Return the byte count or an error from operation -5. */
s32 deci2_receive_interrupt(s32 channel, s32 destination, u16 bytes) {
    s32 arguments[4];
    arguments[0] = channel;
    arguments[1] = destination;
    arguments[2] = bytes;
    return func_00126690(-5, arguments);
}
/* localdecomp:end deci2_receive_interrupt */

/* localdecomp:start deci2_send_interrupt */
extern s32 func_00126690(s32, s32 *);
/* deci2_send_interrupt: Send up to bytes from source on channel during the callback. Return
 * the byte count or an error from operation -6. */
s32 deci2_send_interrupt(s32 channel, s32 source, u16 bytes) {
    s32 arguments[4];
    arguments[0] = channel;
    arguments[1] = source;
    arguments[2] = bytes;
    return func_00126690(-6, arguments);
}
/* localdecomp:end deci2_send_interrupt */

LINKER_REMNANT("asm/mp_core/remnants", func_00127490);

/* localdecomp:start deci2_print_line */
#include "cpu.h"
extern s32 func_00126690(s32, s32 *);
/* deci2_print_line: Pass the terminated text buffer to debug operation 16 and return its
 * result. */
s32 deci2_print_line(s32 text) {
    s32 arguments[4];
    arguments[0] = text;
    return func_00126690(0x10, arguments);
}
/* localdecomp:end deci2_print_line */
TEXT_FILL(1);
