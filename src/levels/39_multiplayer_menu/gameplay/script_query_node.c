#include "common.h"

/* localdecomp:start func_L39_00516008 */
typedef struct R_00516008 { char pad[8]; s32 f8; s32 fC; s32 f10; } R_00516008;
typedef struct D_00516008 { s32 f0; s32 pad; s32 f8; s32 fC; s32 f10; } D_00516008;
typedef struct O_00516008 { char pad[0xD8]; D_00516008 *fD8; } O_00516008;
extern s32 func_L39_004E4AE8(s32, s32, s32, s32, R_00516008 **, s32);
extern void func_L39_005177C0(void *, s32, s32, u8 *, s32, s32, s32);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
/* Host callback of the script VM that works on named entries. Codes below 0x20 and code 0x41
   load an entry into the current output node (tagged with the code or with the entry's own
   type), 0x40 reports whether the entry exists, 0x44 gives its size, 0x42 stores the current
   node as an entry and 0x43 stores a register value. Answers are written to regs[0]; a failed
   lookup gives 1 and an unknown code 2. Parameters: vm the VM, user_data the lookup context,
   regs the registers, code the request, lookup_arg1 and lookup_arg2 passed to the lookup. */
s32 func_L39_00516008(O_00516008 *vm, s32 user_data, s64 *regs, s64 code, s64 lookup_arg1, s64 lookup_arg2) {
    R_00516008 *entry;

    if (code < 0x20) {
        if (func_L39_004E4AE8(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        func_L39_005177C0(vm->fD8, 0, code, (u8 *)entry->fC, entry->f10, 0, 0);
    } else if (code == 0x41) {
        if (func_L39_004E4AE8(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        func_L39_005177C0(vm->fD8, 0, entry->f8, (u8 *)entry->fC, entry->f10, 0, 0);
    } else if (code == 0x44) {
        if (func_L39_004E4AE8(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0)) return 1;
        *regs = entry->f10;
    } else if (code == 0x42) {
        func_L39_004E48A8(user_data, lookup_arg1, lookup_arg2, vm->fD8->f10, vm->fD8->f8, vm->fD8->f0, 0x10);
    } else if (code == 0x43) {
        func_L39_004E48A8(user_data, lookup_arg1, lookup_arg2, 2, 0, *regs, 0x10);
    } else if (code == 0x40) {
        func_L39_004E4AE8(user_data, lookup_arg1, lookup_arg2, 0, &entry, 0);
        *regs = entry != 0;
        return 0;
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L39_00516008 */

/* localdecomp:start func_L39_005161F8 */
extern void *func_L39_00516620(void);
extern void func_L39_00516498(s32 *, s32);

/* Initializes a script VM with the default program table (func_L39_00516620). Parameter vm is
   the VM. */
void func_L39_005161F8(void *vm)
{
    func_L39_00516498(vm, (s32)func_L39_00516620());
}
/* localdecomp:end func_L39_005161F8 */
