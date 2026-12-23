#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00516838 */
typedef struct {
    long length;
    s32 content;
} ScriptVmCallNode;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    ScriptVmCallNode *fD8;
} ScriptVmCallState;

typedef s32 (*F_00516838)(void *, s32, long *, long, long, long);

/* script_vm_op_call_host: Script opcode handler: calls the host callback stored at +0xC8 with the VM, its user value, the registers and three operands (each a literal or a register). In mode 1 the current node count is checked and lowered around the call (0x3 when it is zero). A VM with no callback gives 2.
 * Parameters: a0 the VM, a1 the mode, a2 to a4 the operands. Returns the callback result or an error. */
s32 script_vm_op_call_host(ScriptVmCallState *vm, s32 mode, s32 operand1, s32 operand2, s32 operand3) {
    ScriptVmCallNode *node = 0;
    long arg1, arg2, arg3;
    s32 skip_first_byte;
    s32 result;

    if (vm->fC8 == 0) {
        return 2;
    }
    arg1 = (operand1 & 0x80) ? *(vm->regs + (operand1 & 0xF)) : operand1;
    arg2 = (operand2 & 0x80) ? *(vm->regs + (operand2 & 0xF)) : operand2;
    arg3 = (operand3 & 0x80) ? *(vm->regs + (operand3 & 0xF)) : operand3;
    if (vm->fD0 < 0) {
        vm->fD8 = 0;
    } else {
        vm->fD8 = (ScriptVmCallNode *)(vm->f10 + vm->fD0 * 0x28);
    }
    /* Mode 1 hides the first byte of the current node's content from the callback, then restores
       it. */
    skip_first_byte = mode == 1;
    if (skip_first_byte) {
        node = vm->fD8;
        if (node->length == 0) {
            return 3;
        }
        node->length--;
        node->content++;
    }
    result = ((F_00516838)vm->fC8)(vm, vm->fCC, vm->regs, arg1, arg2, arg3);
    if (skip_first_byte) {
        node->length++;
        node->content--;
    }
    return result;
}
/* localdecomp:end func_L39_00516838 */

/* localdecomp:start func_L39_00516960 */
typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} ScriptVmFlagsNode;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
} ScriptVmFlagsState;

extern s32 ber_node_get_integer(void *, long *);

/* script_vm_op_node_flags: Script opcode handler for the flags of the current node: op 0 reads its type bits, value and low flags into registers, op 1 writes the node (or a copy of it with the value set to 2 when a3 is not 0) to a register through `ber_node_get_integer`. No node gives 2.
 * Parameters: a0 the VM, op, a2 to a4 the operands. */
s32 script_vm_op_node_flags(ScriptVmFlagsState *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    ScriptVmFlagsNode *node;
    ScriptVmFlagsNode node_copy;
    ScriptVmFlagsNode *source;

    if (vm->fD0 < 0) {
        return 2;
    }
    node = (ScriptVmFlagsNode *)(vm->f10 + vm->fD0 * 0x28);
    if (op == 0) {
        if (operand1 & 0x80) {
            *(vm->regs + (operand1 & 0xF)) = node->f14 & 0xC0;
        }
        if (operand2 & 0x80) {
            *(vm->regs + (operand2 & 0xF)) = node->f10;
        }
        if (operand3 & 0x80) {
            *(vm->regs + (operand3 & 0xF)) = node->f14 & 0x2F;
        }
        return 0;
    }
    /* Op 1 reads the node's INTEGER value into a register. With the second operand set, the node
       in the table is retagged, not the copy that is read: probably a slip. */
    if (op != 1) {
        return 2;
    }
    if (operand1 & 0x80) {
        if (operand2 & 0x80) {
            operand2 = *(vm->regs + (operand2 & 0xF));
        }
        if (operand2 != 0) {
            node_copy = *node;
            node->f10 = 2;
            source = &node_copy;
        } else {
            source = node;
        }
        return ber_node_get_integer(source, vm->regs + (operand1 & 0xF));
    }
    return 2;
}
/* localdecomp:end func_L39_00516960 */

/* localdecomp:start func_L39_00516A88 */
typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} ScriptVmTestNode;

/* the low six bits of an entry's flags byte */
static __inline__ s32 lo_00516A88(u8 b) { return b & 0x3F; }

/* script_vm_op_node_test: Script opcode handler that compares the current node with the operands (its kind, value and flag bits) and gives a result: bit 0 kind differs, bit 1 value differs, bit 2 flags differ. With bit 3 of op set the result goes to register 0; otherwise a non zero result returns 3.
 * Parameters: a0 the VM, op, a2 to a4 the operands. */
s32 script_vm_op_node_test(ScriptVmCallState *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    ScriptVmTestNode *node;
    long value1, value2, value3;
    s32 mismatch;

    if (vm->fD0 < 0) {
        return 2;
    }
    node = (ScriptVmTestNode *)(vm->f10 + vm->fD0 * 0x28);
    value1 = (operand1 & 0x80) ? *(vm->regs + (operand1 & 0xF)) : operand1;
    value2 = (operand2 & 0x80) ? *(vm->regs + (operand2 & 0xF)) : operand2;
    value3 = (operand3 & 0x80) ? *(vm->regs + (operand3 & 0xF)) : operand3;
    if (!(op & 4)) {
        mismatch = 0;
        if (((op & 3) << 6) != (node->f14 & 0xC0)) {
            mismatch = 1;
        }
        if (value1 != node->f10) {
            mismatch |= 2;
        }
        if ((lo_00516A88(node->f14) & value3) != value2) {
            mismatch |= 4;
        }
    } else {
        value3 = 1 << node->f10;
        mismatch = value1 != (node->f14 & 0xC0);
        if ((value3 & value2) != value3) {
            mismatch |= 2;
        }
    }
    if (op & 8) {
        vm->regs[0] = mismatch;
        return 0;
    }
    return mismatch ? 3 : 0;
}
/* localdecomp:end func_L39_00516A88 */

/* localdecomp:start func_L39_00516BB8 */
typedef struct {
    u8 _p0[0x20];
    s32 pc;
    u8 _p24[4];
    s32 label_count;
    u8 _p2C[0x40 - 0x2C];
    s32 *labels;
    long regs[16];
} ScriptVmBranchState;

/* script_vm_op_branch: Script opcode handler for conditional jumps: ops 0 to 5 test a value (equal, not equal, less or equal, greater or equal and so on) and jump to the label a3 | (a4 << 8) when true; op 6 reads the saved position into a register and op 7 saves the position. An unknown label gives 2.
 * Parameters: a0 the VM, a1 the operation, a2 the tested value, a3 and a4 the label bytes. */
s32 script_vm_op_branch(ScriptVmBranchState *vm, s32 cond, s32 operand, s32 label_low, s32 label_high) {
    long value;
    s32 gt, eq, neg;
    s32 take_jump;

    label_low = label_low | (label_high << 8);
    value = (operand & 0x80) ? *(vm->regs + (operand & 0xF)) : operand;
    gt = value > 0;
    eq = value == 0;
    neg = (u64)value >> 63;
    take_jump = 0;
    /* Op 6 is a call (save the position in a register, then jump) and op 7 is a return (set the
       position from the value). */
    switch (cond) {
    case 0:
        take_jump = eq;
        break;
    case 1:
        take_jump = !eq;
        break;
    case 2:
        take_jump = eq;
    case 4:
        take_jump |= neg;
        break;
    case 3:
        take_jump = eq;
    case 5:
        take_jump |= gt;
        break;
    case 6:
        take_jump = 1;
        if (!(operand & 0x80)) {
            return 2;
        }
        *(vm->regs + (operand & 0xF)) = vm->pc;
        break;
    case 7:
        vm->pc = value;
        take_jump = 0;
        break;
    default:
        return 2;
    }
    if (take_jump != 0) {
        if (label_low >= vm->label_count) {
            return 2;
        }
        vm->pc = vm->labels[label_low];
    }
    return 0;
}
/* localdecomp:end func_L39_00516BB8 */

/* localdecomp:start func_L39_00516CB8 */
/* script_vm_op_arith: Script opcode handler for arithmetic into a register: add, subtract, multiply, divide, remainder, or, and, xor of two operands (each a literal or a register). Division by 0 gives 5, a bad operation or a non register target gives 2.
 * Parameters: a0 the VM, op, a2 the target register, a3 and a4 the operands. */
s32 script_vm_op_arith(ScriptVmCallState *vm, s32 op, s32 target, s32 operand1, s32 operand2) {
    long *dest;
    long lhs, rhs;

    if (!(target & 0x80)) {
        return 2;
    }
    dest = vm->regs + (target & 0xF);
    lhs = (operand1 & 0x80) ? *(vm->regs + (operand1 & 0xF)) : operand1;
    rhs = (operand2 & 0x80) ? *(vm->regs + (operand2 & 0xF)) : operand2;
    switch (op) {
    case 0:
        *dest = lhs + rhs;
        break;
    case 1:
        *dest = lhs - rhs;
        break;
    case 2:
        *dest = lhs * rhs;
        break;
    case 3:
        if (rhs == 0) {
            return 5;
        }
        *dest = lhs / rhs;
        break;
    case 4:
        if (rhs == 0) {
            return 5;
        }
        *dest = lhs % rhs;
        break;
    case 5:
        *dest = lhs | rhs;
        break;
    case 6:
        *dest = lhs & rhs;
        break;
    case 7:
        *dest = lhs ^ rhs;
        break;
    default:
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00516CB8 */

/* localdecomp:start func_L39_00516DC8 */
typedef struct {
    u8 _p0[0x1C];
    long *code;
    s32 pc;
    u8 _p24[0x48 - 0x24];
    long regs[16];
} ScriptVmLoadState;

/* script_vm_op_load: Script opcode handler that loads a value into a register: op 0 a 16 bit literal, op 1 the high half added over the low 16 bits, op 2 the next word of the program. A bad target gives 2.
 * Parameters: a0 the VM, op, a2 the target register, a3 and a4 the literal bytes. */
s32 script_vm_op_load(ScriptVmLoadState *vm, s32 op, s32 target, s32 byte_low, s32 byte_high) {
    long *dest;

    if (!(target & 0x80)) {
        return 2;
    }
    dest = vm->regs + (target & 0xF);
    switch (op) {
    case 0:
        *dest = byte_low | (byte_high << 8);
        break;
    case 1:
        *dest = *(u16 *)dest | ((long)(byte_low | (byte_high << 8)) << 16);
        break;
    case 2:
        *dest = vm->code[vm->pc++];
        break;
    default:
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00516DC8 */

/* localdecomp:start func_L39_00516E70 */
/* script_vm_op_invalid: Script opcode handler for an unused opcode: returns 2. */
s32 script_vm_op_invalid(void) {
    return 2;
}
/* localdecomp:end func_L39_00516E70 */

/* localdecomp:start func_L39_00516E78 */
typedef s32 (*H_00516E78)(void *, u32, s32, s32, s32);
typedef s32 (*F_00516E78)(void *, s32, long *, u32, u32, u32);

typedef struct {
    H_00516E78 *handlers;
    u8 _p4[0x18 - 0x4];
    s32 code_size;
    unsigned long *code;
    s32 pc;
    u8 _p24[0x48 - 0x24];
    long regs[16];
    s32 callback;
    s32 user_data;
    u8 _pD0[0xE0 - 0xD0];
    long flags;
} ScriptVmRunState;

/* Runs a script program. Each instruction is a word whose low byte holds the handler group (high
   nibble) and the operation (low nibble), with three operand bytes above it; the handler comes
   from the VM's handler table. It stops at the end word 0, on an error, or after opcode byte 1.
   With the trace flag (bit 1 of the flags) the host callback is called before each instruction.
   A position past the program end gives 9. Parameters: vm the VM, user the value passed to the
   callback. Returns 0 or an error. */
s32 script_vm_run(ScriptVmRunState *vm, s32 user) {
    s32 result = 0;
    s32 trace;
    unsigned long *code;
    unsigned long instruction;
    u32 opcode;

    vm->pc = 0;
    trace = vm->flags & 2;
    code = vm->code;
    if (trace && vm->callback == 0) {
        trace = 0;
    }
    vm->user_data = user;
    for (;;) {
        if (vm->code_size < vm->pc) {
            return 9;
        }
        if (trace && (result = ((F_00516E78)vm->callback)(vm, vm->user_data, vm->regs, 0xFFFFFFFF, 0, 0)) != 0) {
            break;
        }
        instruction = code[vm->pc++];
        if (instruction == 0) {
            return result;
        }
        opcode = instruction & 0xFF;
        result = vm->handlers[opcode >> 4](vm, opcode & 0xF, (instruction >> 8) & 0xFF, (instruction >> 16) & 0xFF, (instruction >> 24) & 0xFF);
        if (result != 0) {
            break;
        }
        if (opcode == 1) {
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L39_00516E78 */

LINKER_REMNANT("asm/levels", func_L39_00516FC8);
