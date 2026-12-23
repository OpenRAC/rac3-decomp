#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517888 */
typedef struct BerNode {
    long len;
    u8 *data;
    s32 fC;
    s32 tag;
    u8 flags;
    u8 hdrlen;
    u8 f16;
    u8 f17;
    struct BerNode *parent;
    struct BerNode *next;
    struct BerNode *child;
    s32 f24;
} BerNode;

typedef struct BerNodeTable {
    u32 count;
    u32 cap;
    BerNode *nodes;
    s32 flags;
} BerNodeTable;

extern s32 ber_node_alloc(BerNodeTable *, s32 *);
extern s32 ber_node_read_header(BerNode *, u8 *, s32);

/* Parses a BER encoded buffer into a tree of nodes, each with its tag, length, content, parent,
   next sibling and first child. A small state machine reads a node header
   (ber_node_read_header), descends into constructed nodes (including indefinite length ones) and
   climbs back out at the end of each one. The number of bytes used goes in *used_out.
   Parameters: table the node table, data the buffer, len its size, used_out receives the bytes
   used. Returns 0 or an error state (3 length wrap, 0xB bad end marker, 0xC bad indefinite
   length). */
s32 ber_parse_tree(BerNodeTable *table, u8 *data, long len, long *used_out) {
    s32 idx;
    u8 *cursor = data;
    u8 *limit = cursor + (s32)len;
    u8 *end = limit;
    BerNode *last_node = 0;
    s32 state = 1;
    s32 parent_indefinite = 0;
    s32 descend = 1;
    s32 prev = -1;
    BerNode *node;
    BerNode *parent;
    s32 constructed;
    s32 node_indefinite;

    for (;;) {
        switch (state) {
        case 1:
            state = ber_node_alloc(table, &idx);
            if (state != 0) {
                goto done;
            }
            node = &table->nodes[idx];
            state = ber_node_read_header(node, cursor, end - cursor);
            if (state != 0) {
                goto done;
            }
            node_indefinite = node->flags & 2;
            constructed = node->flags & 0x20;
            cursor += node->hdrlen;
            if (prev == -1) {
                last_node = 0;
            } else {
                last_node = &table->nodes[prev];
            }
            if (descend) {
                node->parent = last_node;
                if (last_node != 0) {
                    last_node->child = node;
                    if (!parent_indefinite) {
                        end = last_node->data + last_node->len;
                        if (end < last_node->data) {
                            state = 3;
                            goto done;
                        }
                    }
                    parent_indefinite = last_node->flags & 2;
                } else {
                    parent_indefinite = 0;
                }
                node->next = 0;
            } else {
                BerNode *up = last_node->parent;
                node->next = 0;
                node->parent = up;
                last_node->next = node;
            }
            last_node = node;
            descend = 0;
            prev = idx;
            if (last_node->tag == 0 && last_node->len == 0 && (last_node->flags & 0xC0) == 0) {
                if (parent_indefinite) {
                    state = 2;
                    last_node->parent->len = cursor - last_node->parent->data;
                    break;
                }
                state = 0xB;
                goto done;
            }
            if (constructed && (node_indefinite || node->len != 0)) {
                parent_indefinite = node_indefinite;
                descend = 1;
            } else {
                cursor += node->len;
                if (cursor < data) {
                    state = 3;
                    goto done;
                }
            }
            if (end < cursor) {
                state = 2;
                goto done;
            }
            state = (cursor == end) ? 2 : 1;
            if (node_indefinite && !constructed) {
                state = 0xC;
                goto done;
            }
            break;
        case 2:
            parent = last_node->parent;
            descend = 0;
            prev += parent - last_node;
            last_node = parent;
            if (last_node == 0) {
                state = 0;
                if (used_out != 0) {
                    *used_out = cursor - data;
                }
                goto done;
            }
            parent = last_node->parent;
            if (parent != 0) {
                parent_indefinite = parent->flags & 2;
                if (parent_indefinite) {
                    end = limit;
                } else {
                    end = parent->data + parent->len;
                    if (end < parent->data) {
                        state = 3;
                        goto done;
                    }
                }
            } else {
                parent_indefinite = 0;
                end = limit;
            }
            if (end < cursor) {
                state = 2;
                goto done;
            }
            state = (end == cursor) ? 2 : 1;
            break;
        }
    }
done:
    return state;
}
/* localdecomp:end func_L39_00517888 */

LINKER_REMNANT("asm/levels", func_L39_00517B68);

LINKER_REMNANT("asm/levels", func_L39_00517B70);

LINKER_REMNANT("asm/levels", func_L39_00517B78);

/* localdecomp:start func_L39_00517B80 */
typedef struct ScriptVm {
    u8 pad0[8];
    BerNodeTable tree;
    u8 pad18[0x30];
    unsigned long regs[16];
    s32 (*callback)(struct ScriptVm *, s32, unsigned long *, unsigned long, unsigned long, unsigned long);
    s32 user_data;
    s32 current;
    s32 add_as_child;
    BerNode *node;
} ScriptVm;

extern u8 ber_boolean_true_byte[];
extern u8 ber_boolean_false_byte[];
extern void ber_node_set(void *, s32, s32, u8 *, s32, s32, s32);
extern s32 ber_node_set_integer(BerNode *, long, u8 *);
extern void ber_node_set_unused_bits(BerNode *, s32);
extern s32 ber_node_add_child(BerNode *, BerNode *);
extern void ber_node_insert_after(BerNode *, BerNode *);

/* script_vm_op_build_node: Script opcode handler that builds the output tree: it takes a free node (or the current one, with bit 3 of op), then op 0 calls the host callback, op 1 calls it for a value and strips a leading sign byte, op 2 sets the node from register values, op 3 sets an integer, op 4 sets a one byte boolean (`ber_boolean_true_byte` or 00479A68), op 8 sets the tag and flags and op 9 sets the length. The node is linked after the previous one, as a child or sibling.
 * Parameters: ctx the VM, op, ra, rb, rc the operands (each a literal or a register). Returns 0 or an error. */
s32 script_vm_op_build_node(ScriptVm *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    unsigned long value1, value2, value3;
    s32 idx;
    s32 err;
    s32 reuse_current;
    BerNode *node;
    u8 *bool_byte;

    value1 = (operand1 & 0x80) ? *(unsigned long *)((u8 *)vm + (operand1 & 0xF) * 8 + 0x48) : operand1;
    value2 = (operand2 & 0x80) ? *(unsigned long *)((u8 *)vm + (operand2 & 0xF) * 8 + 0x48) : operand2;
    value3 = (operand3 & 0x80) ? *(unsigned long *)((u8 *)vm + (operand3 & 0xF) * 8 + 0x48) : operand3;
    reuse_current = op & 8;
    if (!reuse_current) {
        err = ber_node_alloc(&vm->tree, &idx);
        if (err != 0) {
            return err;
        }
        node = &vm->tree.nodes[idx];
    } else {
        if (vm->current < 0) {
            return 2;
        }
        node = &vm->tree.nodes[vm->current];
    }
    /* Op 1 adds a leading zero byte to an integer whose top bit is set; op 9 sets a bit string's
       unused-bit count. */
    switch (op) {
    case 0:
        vm->node = node;
        if (vm->callback == 0) {
            return 4;
        }
        vm->callback(vm, vm->user_data, vm->regs, value1, value2, value3);
        break;
    case 1:
        vm->node = node;
        if (vm->callback == 0) {
            return 4;
        }
        vm->callback(vm, vm->user_data, vm->regs, 2, value1, value2);
        if (node->len != 0 && (node->data[0] & 0x80)) {
            ber_node_set_unused_bits(node, 0);
        }
        break;
    case 2:
        ber_node_set(node, value1, value2, 0, 0, value3, 0);
        break;
    case 3:
        ber_node_set_integer(node, value1, 0);
        break;
    case 4:
        if (value1 != 0) {
            bool_byte = ber_boolean_true_byte;
        } else {
            bool_byte = ber_boolean_false_byte;
        }
        ber_node_set(node, 0, 1, bool_byte, 1, 0, 0);
        return 0;
    case 8:
        node->tag = value1;
        node->flags = (value2 & 0xC0) | (value3 & 0x2F);
        return 0;
    case 9:
        ber_node_set_unused_bits(node, value1);
        return 0;
    default:
        return 3;
    }
    if (!reuse_current) {
        if (vm->current >= 0) {
            BerNode *prev = &vm->tree.nodes[vm->current];
            if (vm->add_as_child) {
                ber_node_add_child(prev, node);
            } else {
                ber_node_insert_after(prev, node);
            }
        }
        vm->add_as_child = 0;
        vm->current = idx;
    }
    return 0;
}
/* localdecomp:end func_L39_00517B80 */

/* localdecomp:start func_L39_00517E58 */
typedef struct {
    char _p0[0x30];
    s32 count;
    s32 capacity;
    unsigned long *stack;
    s32 f3C;
    s32 f40;
    s32 f44;
    unsigned long regs[16];
} ScriptVmPushState;

extern void *crypto_realloc(void *, s32, s32);

/* script_vm_push_regs: Pushes the values of n registers (the operands that name one) onto the VM stack, growing the stack by 6 words when it is full. A failed grow gives 3.
 * Parameters: a0 the VM, buf the operand bytes, n their count. */
s32 script_vm_push_regs(s32 vm_ptr, s32 *operands, s32 operand_count) {
    ScriptVmPushState *vm = (ScriptVmPushState *)vm_ptr;
    s32 i;
    if (vm->count + operand_count >= vm->capacity) {
        unsigned long *grown = crypto_realloc(vm->stack, (vm->capacity * 8) | 6, vm->capacity * 8);
        if (grown == 0) {
            return 3;
        }
        vm->stack = grown;
        vm->capacity += 6;
    }
    for (i = operand_count - 1; i >= 0; i--) {
        if (operands[i] & 0x80) {
            vm->stack[vm->count++] = (operands[i] & 0x80) ? *(unsigned long *)((u8 *)vm + (operands[i] & 0xF) * 8 + 0x48) : operands[i];
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00517E58 */
