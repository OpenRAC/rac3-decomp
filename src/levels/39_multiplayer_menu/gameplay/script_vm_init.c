#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00516498 */
typedef struct Type1 ScriptVmTreeTable;
extern void mp_memset(void *, s32, s32);
extern void ber_node_table_init(ScriptVmTreeTable *, s32, s32, s32);

/* script_vm_init: Clears a script VM (0xE8 bytes), initialises its table at +8 and stores the program table value.
 * Parameters: p the VM, v the value stored at +0. */
void script_vm_init(s32 *p, s32 v) {
    mp_memset(p, 0, 0xE8);
    ber_node_table_init((ScriptVmTreeTable *)(p + 2), 0, 0, 0);
    *p = v;
}
/* localdecomp:end func_L39_00516498 */

/* localdecomp:start func_L39_005164E8 */
typedef struct ScriptVmFreeState {
    s32 f0;
    s32 f4;
    char f8[0x30];
    void *f38;
    void *f3C;
    void *f40;
    char _p44[0x9C];
    s64 fE0;
} ScriptVmFreeState;
extern void ber_node_table_free(ScriptVmTreeTable *);
extern void CRYPTO_free(void *);

/* script_vm_free: Frees the tables of a script VM and the VM itself when it owns its memory (bit 0 of +0xE0).
 * Parameter p is the VM. */
void script_vm_free(ScriptVmFreeState *p) {
    ber_node_table_free((ScriptVmTreeTable *)p->f8);
    if (p->f3C != 0) {
        CRYPTO_free(p->f3C);
    }
    if (p->f40 != 0) {
        CRYPTO_free(p->f40);
    }
    if (p->f38 != 0) {
        CRYPTO_free(p->f38);
    }
    if (p->fE0 & 1) {
        CRYPTO_free(p);
    }
}
/* localdecomp:end func_L39_005164E8 */

/* localdecomp:start func_L39_00516570 */
extern void ber_node_table_free(ScriptVmTreeTable *);

/* script_vm_reset: Resets a script VM to its start: clears its table, the position at +0x30, sets the current entry to -1 and clears the register block.
 * Parameter arg0 is the VM. */
void script_vm_reset(void *arg0) {
    ScriptVmTreeTable *q = (ScriptVmTreeTable *)((u8 *)arg0 + 0x8);

    ber_node_table_free(q);
    ber_node_table_init(q, 0, 0, 0);
    *(s32 *)((u8 *)arg0 + 0x30) = 0;
    *(s32 *)((u8 *)arg0 + 0xD0) = -1;
    mp_memset((u8 *)arg0 + 0x48, 0, 0x80);
}
/* localdecomp:end func_L39_00516570 */

/* localdecomp:start func_L39_005165D0 */
typedef struct {
    char pad0[8];
    s32 f8;
    char padC[0xC4];
    s32 fD0;
} ScriptVmStepState;
extern s32 ber_parse_tree(void *);

/* from rac4-decomp's func_L00_005523E0 */
/* script_vm_step_table: Advances the VM table (`ber_parse_tree`) and remembers the previous entry at +0xD0 when it changed. Returns the step result.
 * Parameter p is the VM. */
s32 script_vm_step_table(ScriptVmStepState *p) {
    s32 old = p->f8;
    s32 r = ber_parse_tree(&p->f8);
    if (r == 0 && old != p->f8) {
        p->fD0 = old;
    }
    return r;
}
/* localdecomp:end func_L39_005165D0 */
