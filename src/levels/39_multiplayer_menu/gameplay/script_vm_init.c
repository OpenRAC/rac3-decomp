#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00516498 */
typedef struct Type1 ScriptVmTreeTable;
extern void mp_memset(void *, s32, s32);
extern void ber_node_table_init(ScriptVmTreeTable *, s32, s32, s32);

/*
 * Clears a script VM (0xE8 bytes), initialises its table at +8 and stores the program table value.
 * Parameters: p the VM, v the value stored at +0.
 */
void script_vm_init(s32 *p, s32 v) {
    mp_memset(p, 0, 0xE8);
    ber_node_table_init((ScriptVmTreeTable *)(p + 2), 0, 0, 0);
    *p = v;
}
/* localdecomp:end func_L39_00516498 */

/* localdecomp:start func_L39_005164E8 */
typedef struct ScriptVmFreeState {
    s32 unk_00;
    s32 unk_04;
    char unk_08[0x30];
    void *unk_38;
    void *unk_3C;
    void *unk_40;
    char _p44[0x9C];
    s64 unk_E0;
} ScriptVmFreeState;
extern void ber_node_table_free(ScriptVmTreeTable *);
extern void CRYPTO_free(void *);

/*
 * Frees the tables of a script VM and the VM itself when it owns its memory (bit 0 of +0xE0).
 * Parameter p is the VM.
 */
void script_vm_free(ScriptVmFreeState *p) {
    ber_node_table_free((ScriptVmTreeTable *)p->unk_08);
    if (p->unk_3C != 0) {
        CRYPTO_free(p->unk_3C);
    }
    if (p->unk_40 != 0) {
        CRYPTO_free(p->unk_40);
    }
    if (p->unk_38 != 0) {
        CRYPTO_free(p->unk_38);
    }
    if (p->unk_E0 & 1) {
        CRYPTO_free(p);
    }
}
/* localdecomp:end func_L39_005164E8 */

/* localdecomp:start func_L39_00516570 */

/*
 * Resets a script VM to its start: clears its table, the position, sets the current entry to -1
 * and clears the register block. Parameter arg0 is the VM.
 */
void script_vm_reset(struct ScriptVmResetArg0 *state) {
    ScriptVmTreeTable *q = (ScriptVmTreeTable *)(state->unk_08);

    ber_node_table_free(q);
    ber_node_table_init(q, 0, 0, 0);
    state->unk_30 = 0;
    state->unk_D0 = -1;
    mp_memset(state->unk_48, 0, 0x80);
}
/* localdecomp:end func_L39_00516570 */

/* localdecomp:start func_L39_005165D0 */
typedef struct {
    char pad0[8];
    s32 unk_08;
    char padC[0xC4];
    s32 old;
} ScriptVmStepState;
extern s32 ber_parse_tree(void *);

/* from rac4-decomp's func_L00_005523E0 */
/*
 * Advances the VM table (`ber_parse_tree`) and remembers the previous entry when it changed.
 * Returns the step result. Parameter p is the VM.
 */
s32 script_vm_step_table(ScriptVmStepState *p) {
    s32 old = p->unk_08;
    s32 r = ber_parse_tree(&p->unk_08);
    if (r == 0 && old != p->unk_08) {
        p->old = old;
    }
    return r;
}
/* localdecomp:end func_L39_005165D0 */
