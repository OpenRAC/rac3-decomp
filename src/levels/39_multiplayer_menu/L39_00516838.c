#include "common.h"

/* localdecomp:start func_L39_00516838 */
typedef struct {
    long count;
    s32 depth;
} C_00516838;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    C_00516838 *fD8;
} T_00516838;

typedef s32 (*F_00516838)(void *, s32, long *, long, long, long);

/* script_vm_op_call_host: Script opcode handler: calls the host callback stored at +0xC8 with the VM, its user value, the registers and three operands (each a literal or a register). In mode 1 the current node count is checked and lowered around the call (0x3 when it is zero). A VM with no callback gives 2.
 * Parameters: a0 the VM, a1 the mode, a2 to a4 the operands. Returns the callback result or an error. */
s32 func_L39_00516838(T_00516838 *vm, s32 mode, s32 a2, s32 a3, s32 a4) {
    C_00516838 *c = 0;
    long x, y, z;
    s32 sync;
    s32 r;

    if (vm->fC8 == 0) {
        return 2;
    }
    x = (a2 & 0x80) ? *(vm->regs + (a2 & 0xF)) : a2;
    y = (a3 & 0x80) ? *(vm->regs + (a3 & 0xF)) : a3;
    z = (a4 & 0x80) ? *(vm->regs + (a4 & 0xF)) : a4;
    if (vm->fD0 < 0) {
        vm->fD8 = 0;
    } else {
        vm->fD8 = (C_00516838 *)(vm->f10 + vm->fD0 * 0x28);
    }
    sync = mode == 1;
    if (sync) {
        c = vm->fD8;
        if (c->count == 0) {
            return 3;
        }
        c->count--;
        c->depth++;
    }
    r = ((F_00516838)vm->fC8)(vm, vm->fCC, vm->regs, x, y, z);
    if (sync) {
        c->count++;
        c->depth--;
    }
    return r;
}
/* localdecomp:end func_L39_00516838 */

/* localdecomp:start func_L39_00516960 */
typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} E_00516960;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
} T_00516960;

extern s32 func_L39_005175B0(void *, long *);

/* script_vm_op_node_flags: Script opcode handler for the flags of the current node: op 0 reads its type bits, value and low flags into registers, op 1 writes the node (or a copy of it with the value set to 2 when a3 is not 0) to a register through func_L39_005175B0. No node gives 2.
 * Parameters: a0 the VM, op, a2 to a4 the operands. */
s32 func_L39_00516960(T_00516960 *vm, s32 op, s32 a2, s32 a3, s32 a4) {
    E_00516960 *e;
    E_00516960 tmp;
    E_00516960 *p;

    if (vm->fD0 < 0) {
        return 2;
    }
    e = (E_00516960 *)(vm->f10 + vm->fD0 * 0x28);
    if (op == 0) {
        if (a2 & 0x80) {
            *(vm->regs + (a2 & 0xF)) = e->f14 & 0xC0;
        }
        if (a3 & 0x80) {
            *(vm->regs + (a3 & 0xF)) = e->f10;
        }
        if (a4 & 0x80) {
            *(vm->regs + (a4 & 0xF)) = e->f14 & 0x2F;
        }
        return 0;
    }
    if (op != 1) {
        return 2;
    }
    if (a2 & 0x80) {
        if (a3 & 0x80) {
            a3 = *(vm->regs + (a3 & 0xF));
        }
        if (a3 != 0) {
            tmp = *e;
            e->f10 = 2;
            p = &tmp;
        } else {
            p = e;
        }
        return func_L39_005175B0(p, vm->regs + (a2 & 0xF));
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
} E_00516A88;

/* the low six bits of an entry's flags byte */
static __inline__ s32 lo_00516A88(u8 b) { return b & 0x3F; }

/* script_vm_op_node_test: Script opcode handler that compares the current node with the operands (its kind, value and flag bits) and gives a result: bit 0 kind differs, bit 1 value differs, bit 2 flags differ. With bit 3 of op set the result goes to register 0; otherwise a non zero result returns 3.
 * Parameters: a0 the VM, op, a2 to a4 the operands. */
s32 func_L39_00516A88(T_00516838 *vm, s32 op, s32 a2, s32 a3, s32 a4) {
    E_00516A88 *e;
    long x, y, z;
    s32 r;

    if (vm->fD0 < 0) {
        return 2;
    }
    e = (E_00516A88 *)(vm->f10 + vm->fD0 * 0x28);
    x = (a2 & 0x80) ? *(vm->regs + (a2 & 0xF)) : a2;
    y = (a3 & 0x80) ? *(vm->regs + (a3 & 0xF)) : a3;
    z = (a4 & 0x80) ? *(vm->regs + (a4 & 0xF)) : a4;
    if (!(op & 4)) {
        r = 0;
        if (((op & 3) << 6) != (e->f14 & 0xC0)) {
            r = 1;
        }
        if (x != e->f10) {
            r |= 2;
        }
        if ((lo_00516A88(e->f14) & z) != y) {
            r |= 4;
        }
    } else {
        z = 1 << e->f10;
        r = x != (e->f14 & 0xC0);
        if ((z & y) != z) {
            r |= 2;
        }
    }
    if (op & 8) {
        vm->regs[0] = r;
        return 0;
    }
    return r ? 3 : 0;
}
/* localdecomp:end func_L39_00516A88 */

/* localdecomp:start func_L39_00516BB8 */
typedef struct {
    u8 _p0[0x20];
    s32 f20;
    u8 _p24[4];
    s32 f28;
    u8 _p2C[0x40 - 0x2C];
    s32 *f40;
    long regs[16];
} T_00516BB8;

/* script_vm_op_branch: Script opcode handler for conditional jumps: ops 0 to 5 test a value (equal, not equal, less or equal, greater or equal and so on) and jump to the label a3 | (a4 << 8) when true; op 6 reads the saved position into a register and op 7 saves the position. An unknown label gives 2.
 * Parameters: a0 the VM, a1 the operation, a2 the tested value, a3 and a4 the label bytes. */
s32 func_L39_00516BB8(T_00516BB8 *vm, s32 cond, s32 a2, s32 a3, s32 a4) {
    long x;
    s32 gt, eq, neg;
    s32 r;

    a3 = a3 | (a4 << 8);
    x = (a2 & 0x80) ? *(vm->regs + (a2 & 0xF)) : a2;
    gt = x > 0;
    eq = x == 0;
    neg = (u64)x >> 63;
    r = 0;
    switch (cond) {
    case 0:
        r = eq;
        break;
    case 1:
        r = !eq;
        break;
    case 2:
        r = eq;
    case 4:
        r |= neg;
        break;
    case 3:
        r = eq;
    case 5:
        r |= gt;
        break;
    case 6:
        r = 1;
        if (!(a2 & 0x80)) {
            return 2;
        }
        *(vm->regs + (a2 & 0xF)) = vm->f20;
        break;
    case 7:
        vm->f20 = x;
        r = 0;
        break;
    default:
        return 2;
    }
    if (r != 0) {
        if (a3 >= vm->f28) {
            return 2;
        }
        vm->f20 = vm->f40[a3];
    }
    return 0;
}
/* localdecomp:end func_L39_00516BB8 */

/* localdecomp:start func_L39_00516CB8 */
/* script_vm_op_arith: Script opcode handler for arithmetic into a register: add, subtract, multiply, divide, remainder, or, and, xor of two operands (each a literal or a register). Division by 0 gives 5, a bad operation or a non register target gives 2.
 * Parameters: a0 the VM, op, a2 the target register, a3 and a4 the operands. */
s32 func_L39_00516CB8(T_00516838 *vm, s32 op, s32 a2, s32 a3, s32 a4) {
    long *dst;
    long x, y;

    if (!(a2 & 0x80)) {
        return 2;
    }
    dst = vm->regs + (a2 & 0xF);
    x = (a3 & 0x80) ? *(vm->regs + (a3 & 0xF)) : a3;
    y = (a4 & 0x80) ? *(vm->regs + (a4 & 0xF)) : a4;
    switch (op) {
    case 0:
        *dst = x + y;
        break;
    case 1:
        *dst = x - y;
        break;
    case 2:
        *dst = x * y;
        break;
    case 3:
        if (y == 0) {
            return 5;
        }
        *dst = x / y;
        break;
    case 4:
        if (y == 0) {
            return 5;
        }
        *dst = x % y;
        break;
    case 5:
        *dst = x | y;
        break;
    case 6:
        *dst = x & y;
        break;
    case 7:
        *dst = x ^ y;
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
    long *f1C;
    s32 f20;
    u8 _p24[0x48 - 0x24];
    long regs[16];
} T_00516DC8;

/* script_vm_op_load: Script opcode handler that loads a value into a register: op 0 a 16 bit literal, op 1 the high half added over the low 16 bits, op 2 the next word of the program. A bad target gives 2.
 * Parameters: a0 the VM, op, a2 the target register, a3 and a4 the literal bytes. */
s32 func_L39_00516DC8(T_00516DC8 *vm, s32 op, s32 a2, s32 a3, s32 a4) {
    long *dst;

    if (!(a2 & 0x80)) {
        return 2;
    }
    dst = vm->regs + (a2 & 0xF);
    switch (op) {
    case 0:
        *dst = a3 | (a4 << 8);
        break;
    case 1:
        *dst = *(u16 *)dst | ((long)(a3 | (a4 << 8)) << 16);
        break;
    case 2:
        *dst = vm->f1C[vm->f20++];
        break;
    default:
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00516DC8 */

/* localdecomp:start func_L39_00516E70 */
/* script_vm_op_invalid: Script opcode handler for an unused opcode: returns 2. */
s32 func_L39_00516E70(void) {
    return 2;
}
/* localdecomp:end func_L39_00516E70 */

/* localdecomp:start func_L39_00516E78 */
typedef s32 (*H_00516E78)(void *, u32, s32, s32, s32);
typedef s32 (*F_00516E78)(void *, s32, long *, u32, u32, u32);

typedef struct {
    H_00516E78 *f0;
    u8 _p4[0x18 - 0x4];
    s32 f18;
    unsigned long *f1C;
    s32 f20;
    u8 _p24[0x48 - 0x24];
    long regs[16];
    s32 fC8;
    s32 fCC;
    u8 _pD0[0xE0 - 0xD0];
    long fE0;
} T_00516E78;

/* script_vm_run: Runs a script program: it fetches each instruction (a word whose low byte holds the handler group in the high nibble and the operation in the low nibble, with three operand bytes above it), calls the handler from the table at +0, and stops at the end word 0, on an error, or after opcode 1. With the trace flag (bit 1 of +0xE0) it calls the host callback before each instruction. A position past the program end gives 9.
 * Parameters: a0 the VM, a1 the user value passed to the callback. Returns 0 or an error. */
s32 func_L39_00516E78(T_00516E78 *vm, s32 user) {
    s32 r = 0;
    s32 trace;
    unsigned long *code;
    unsigned long ins;
    u32 op;

    vm->f20 = 0;
    trace = vm->fE0 & 2;
    code = vm->f1C;
    if (trace && vm->fC8 == 0) {
        trace = 0;
    }
    vm->fCC = user;
    for (;;) {
        if (vm->f18 < vm->f20) {
            return 9;
        }
        if (trace && (r = ((F_00516E78)vm->fC8)(vm, vm->fCC, vm->regs, 0xFFFFFFFF, 0, 0)) != 0) {
            break;
        }
        ins = code[vm->f20++];
        if (ins == 0) {
            return r;
        }
        op = ins & 0xFF;
        r = vm->f0[op >> 4](vm, op & 0xF, (ins >> 8) & 0xFF, (ins >> 16) & 0xFF, (ins >> 24) & 0xFF);
        if (r != 0) {
            break;
        }
        if (op == 1) {
            break;
        }
    }
    return r;
}
/* localdecomp:end func_L39_00516E78 */

LINKER_REMNANT("asm/levels", func_L39_00516FC8);
