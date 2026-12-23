#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00516008 */
typedef struct ScriptNamedEntry { char pad[8]; s32 f8; s32 fC; s32 f10; } ScriptNamedEntry;
typedef struct ScriptOutputNode { s32 f0; s32 pad; s32 f8; s32 fC; s32 f10; } ScriptOutputNode;
typedef struct ScriptQueryVm { char pad[0xD8]; ScriptOutputNode *fD8; } ScriptQueryVm;
extern s32 crypto_attrs_find(s32, s32, s32, s32, ScriptNamedEntry **, s32);
extern void ber_node_set(void *, s32, s32, u8 *, s32, s32, s32);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
/* Host callback of the script VM that works on named entries. Codes below 0x20 and code 0x41
   load an entry into the current output node (tagged with the code or with the entry's own
   type), 0x40 reports whether the entry exists, 0x44 gives its size, 0x42 stores the current
   node as an entry and 0x43 stores a register value. Answers are written to regs[0]; a failed
   lookup gives 1 and an unknown code 2. Parameters: vm the VM, user_data the lookup context,
   regs the registers, code the request, lookup_arg1 and lookup_arg2 passed to the lookup. */
s32 script_query_node(ScriptQueryVm *vm, s32 user_data, s64 *regs, s64 code, s64 lookup_arg1, s64 lookup_arg2) {
    ScriptNamedEntry *entry;

    if (code < 0x20) {
        if (crypto_attrs_find(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        ber_node_set(vm->fD8, 0, code, (u8 *)entry->fC, entry->f10, 0, 0);
    } else if (code == 0x41) {
        if (crypto_attrs_find(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        ber_node_set(vm->fD8, 0, entry->f8, (u8 *)entry->fC, entry->f10, 0, 0);
    } else if (code == 0x44) {
        if (crypto_attrs_find(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        *regs = entry->f10;
    } else if (code == 0x42) {
        crypto_attrs_set(user_data, lookup_arg1, lookup_arg2, vm->fD8->f10, vm->fD8->f8, vm->fD8->f0, 0x10);
    } else if (code == 0x43) {
        crypto_attrs_set(user_data, lookup_arg1, lookup_arg2, 2, 0, *regs, 0x10);
    } else if (code == 0x40) {
        crypto_attrs_find(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0);
        *regs = entry != 0;
        return 0;
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00516008 */

/* localdecomp:start func_L39_005161F8 */
extern void *script_default_program_table(void);
extern void script_vm_init(s32 *, s32);

/* Initializes a script VM with the default program table (`script_default_program_table`). Parameter vm is
   the VM. */
void script_vm_init_default(void *vm)
{
    script_vm_init(vm, (s32)script_default_program_table());
}
/* localdecomp:end func_L39_005161F8 */
