#include "common.h"

/* localdecomp:start func_L39_00516630 */
typedef struct {
    u8 pad[0x48];
    long regs[16];
} S_00516630;

/* script_vm_operand: Reads a script operand: values with bit 7 set name a register (low four bits), anything else is the value itself.
 * Parameters: ctx the VM, unused, v the operand. Returns the value. */
s32 func_L39_00516630(S_00516630 *ctx, s32 unused, s32 v) {
    return (v & 0x80) ? *(ctx->regs + (v & 0xF)) : v;
}
/* localdecomp:end func_L39_00516630 */
