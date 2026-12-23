#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517F48 */
typedef struct {
    char _p0[0x30];
    s32 count;
    s32 capacity;
    unsigned long *stack;
    s32 f3C;
    s32 f40;
    s32 f44;
    unsigned long regs[16];
} ScriptVmPopState;

/* script_vm_pop_regs: Pops values off the VM stack back into the registers named by the operands. An empty stack gives 4.
 * Parameters: a0 the VM, buf the operand bytes, n their count. */
s32 script_vm_pop_regs(s32 vm_ptr, s32 *operands, s32 operand_count) {
    ScriptVmPopState *vm = (ScriptVmPopState *)vm_ptr;
    s32 i;
    if (vm->count == 0) {
        return 4;
    }
    for (i = 0; i < operand_count; i++) {
        s32 operand = operands[i];
        if (operand & 0x80) {
            vm->count--;
            *(unsigned long *)((u8 *)vm + (operand & 0xF) * 8 + 0x48) = vm->stack[vm->count];
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00517F48 */

/* localdecomp:start func_L39_00517FB8 */
extern s32 script_vm_push_regs(s32, s32 *, s32);
extern s32 script_vm_pop_regs(s32, s32 *, s32);
/* script_vm_op_stack: Script opcode handler for the register stack: op 0 pushes the three operand registers, then pops them again and returns 2 (a save and restore pair); any other op does nothing.
 * Parameters: a0 the VM, a1 the operation, a2 to a4 the operands. */
s32 script_vm_op_stack(s32 vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    s32 operands[3];
    s32 err;
    operands[0] = operand1; operands[1] = operand2; operands[2] = operand3;
    /* Op 0 pushes the three operand registers, op 1 pops them; any other op returns 2. */
    if (op == 0) {
        err = script_vm_push_regs(vm, operands, 3);
        if (err != 0) return err;
    } else if (op == 1) {
        err = script_vm_pop_regs(vm, operands, 3);
        if (err != 0) return err;
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00517FB8 */
