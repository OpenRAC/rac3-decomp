#include "common.h"

/* localdecomp:start func_L39_00516660 */
typedef struct N_00516660 {
    long count;
    s32 depth;
    u8 _pC[0x18 - 0xC];
    struct N_00516660 *f18;
    struct N_00516660 *f1C;
    struct N_00516660 *f20;
    u8 _p24[0x28 - 0x24];
} N_00516660;

typedef struct {
    u8 _p0[0x10];
    N_00516660 *f10;
    u8 _p14[0x3C - 0x14];
    s32 *f3C;
    u8 _p40[0x48 - 0x40];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
} T_00516660;

/* script_vm_node_op: Executes one node navigation instruction of a script VM: it stores the current node under a label (op 0), sets the flag and jumps (ops 1 to 3), or walks a repeat count along the next, previous or child links (ops 8 to 10), writing the steps left to a register when asked. Unknown operations give 3 and a missing node 2.
 * Parameters: a0 the VM, op the operation, a2 the jump target or register, a3 and a4 the operands. */
s32 func_L39_00516660(T_00516660 *vm, s32 op, s32 a2, s32 a3, s32 a4) {
    long count = 0;
    long start = 0;
    N_00516660 *n = 0;

    if (op & 8) {
        count = (a3 & 0x80) ? *(vm->regs + (a3 & 0xF)) : a3;
        start = count;
        if (vm->fD0 < 0) {
            return 2;
        }
        n = vm->f10 + vm->fD0;
    }
    switch (op) {
    case 0:
        vm->f3C[a3 | (a4 << 8)] = vm->fD0;
        return 0;
    case 1:
        vm->fD4 = 1;
        goto jump;
    case 2:
        vm->fD4 = 0;
        goto jump;
    case 3:
        goto jump;
    case 8:
        while (count > 0 && n->f20 != 0) {
            count--;
            n = n->f20;
        }
        break;
    case 9:
        while (count > 0 && n->f18 != 0) {
            count--;
            n = n->f18;
        }
        break;
    case 10:
        while (count > 0 && n->f1C != 0) {
            count--;
            n = n->f1C;
        }
        break;
    default:
        return 3;
    }
    if (a2 & 0x80) {
        *(vm->regs + (a2 & 0xF)) = start - count;
    } else if (count != 0) {
        return 2;
    }
    vm->fD0 = n - vm->f10;
    return 0;

jump:
    if (a2 != 0) {
        vm->fD0 = vm->f3C[a2];
    }
    return 0;
}
/* localdecomp:end func_L39_00516660 */

/* localdecomp:start func_L39_00516830 */
/* script_vm_op_nop: Script opcode handler that does nothing and returns 0. */
s32 func_L39_00516830(void) {
    return 0;
}
/* localdecomp:end func_L39_00516830 */

