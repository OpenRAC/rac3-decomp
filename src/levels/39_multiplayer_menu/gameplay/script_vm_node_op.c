#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00516660 */
typedef struct ScriptVmNode {
    long count;
    s32 depth;
    u8 _pC[0x18 - 0xC];
    struct ScriptVmNode *parent;
    struct ScriptVmNode *next;
    struct ScriptVmNode *child;
    u8 _p24[0x28 - 0x24];
} ScriptVmNode;

typedef struct {
    u8 _p0[0x10];
    ScriptVmNode *nodes;
    u8 _p14[0x3C - 0x14];
    s32 *saved;
    u8 _p40[0x48 - 0x40];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 current;
    s32 add_as_child;
} ScriptVm;

/* script_vm_node_op: Executes one node navigation instruction of a script VM: it stores the current node under a label (op 0), sets the flag and jumps (ops 1 to 3), or walks a repeat count along the next, previous or child links (ops 8 to 10), writing the steps left to a register when asked. Unknown operations give 3 and a missing node 2.
 * Parameters: a0 the VM, op the operation, a2 the jump target or register, a3 and a4 the operands. */
s32 script_vm_node_op(ScriptVm *vm, s32 op, s32 dest, s32 operand1, s32 operand2) {
    long steps = 0;
    long requested = 0;
    ScriptVmNode *node = 0;

    if (op & 8) {
        steps = (operand1 & 0x80) ? *(vm->regs + (operand1 & 0xF)) : operand1;
        requested = steps;
        if (vm->current < 0) {
            return 2;
        }
        node = vm->nodes + vm->current;
    }
    /* Ops 1 to 3 select a saved node (they do not move the program position); ops 8, 9 and 10
       follow the child, parent and next-sibling links. */
    switch (op) {
    case 0:
        vm->saved[operand1 | (operand2 << 8)] = vm->current;
        return 0;
    case 1:
        vm->add_as_child = 1;
        goto jump;
    case 2:
        vm->add_as_child = 0;
        goto jump;
    case 3:
        goto jump;
    case 8:
        while (steps > 0 && node->child != 0) {
            steps--;
            node = node->child;
        }
        break;
    case 9:
        while (steps > 0 && node->parent != 0) {
            steps--;
            node = node->parent;
        }
        break;
    case 10:
        while (steps > 0 && node->next != 0) {
            steps--;
            node = node->next;
        }
        break;
    default:
        return 3;
    }
    if (dest & 0x80) {
        *(vm->regs + (dest & 0xF)) = requested - steps;
    } else if (steps != 0) {
        return 2;
    }
    vm->current = node - vm->nodes;
    return 0;

jump:
    if (dest != 0) {
        vm->current = vm->saved[dest];
    }
    return 0;
}
/* localdecomp:end func_L39_00516660 */

/* localdecomp:start func_L39_00516830 */
/* script_vm_op_nop: Script opcode handler that does nothing and returns 0. */
s32 script_vm_op_nop(void) {
    return 0;
}
/* localdecomp:end func_L39_00516830 */

