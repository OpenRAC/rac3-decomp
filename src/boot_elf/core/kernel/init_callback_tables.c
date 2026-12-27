#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/init_callback_tables.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void run_callbacks(s32, s32);
extern void init_callback_tables(void);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
extern s32 mem_set();
int DIntr(void);
int EIntr(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
int DIntr(void);
int EIntr(void);
int DIntr(void);
int EIntr(void);

/* localdecomp:start func_00125F38 */
extern s32 extra_callback_table;
extern s32 extra_callback_count;
extern u8 builtin_callback_table[];
/* Clears the registered callback tables: forgets the extra table and its size and zeroes the
   built-in 32 entries. */
void init_callback_tables(void) {
    extra_callback_table = 0;
    extra_callback_count = 0;
    mem_set(builtin_callback_table, 0, 0x200);
}
/* localdecomp:end func_00125F38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00125F60);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125F68);

/* localdecomp:start func_00125F70 */
#include "cpu.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} RegisteredCallback;

/* Calls every registered callback with event and its own argument, under the callback's $gp. A
   nonzero first argument selects the built-in 32-entry table, zero the extra table in
   `extra_callback_table`. */
void run_callbacks(s32 use_builtin, s32 event) {
    RegisteredCallback *table;
    s32 count;
    void *saved_gp;

    if (use_builtin != 0) {
        table = (RegisteredCallback *)builtin_callback_table;
        count = 32;
    } else {
        table = (RegisteredCallback *)extra_callback_table;
        count = extra_callback_count;
    }
    saved_gp = CpuGetGp();
    if (count > 0) {
        RegisteredCallback *slot = table;
        s32 remaining = count;
        do {
            if (slot->fn != 0) {
                CpuSwapGp(slot->gp);
                slot->fn(event, slot->arg);
            }
            slot++;
        } while (--remaining != 0);
    }
    CpuSwapGp(saved_gp);
}
/* localdecomp:end func_00125F70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00126018);
