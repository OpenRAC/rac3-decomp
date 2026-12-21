#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_apply_display_registers(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_apply_display_registers */
extern unsigned long mp_display_circuit_settings[];
/* mp_apply_display_registers: Program both GS display circuits from the saved video mode at the
   end of a loading frame. */
void mp_apply_display_registers(void) {
    *(volatile unsigned long *)0x120000E0 = 0;
    *(volatile unsigned long *)0x12000000 = 0xFFA1;
    *(volatile unsigned long *)0x12000020 = mp_display_circuit_settings[0];
    *(volatile unsigned long *)0x12000070 = mp_display_circuit_settings[1];
    *(volatile unsigned long *)0x12000090 = mp_display_circuit_settings[1];
    *(volatile unsigned long *)0x12000080 = mp_display_circuit_settings[2];
    *(volatile unsigned long *)0x120000A0 = mp_display_circuit_settings[2];
    *(volatile unsigned long *)0x120000D0 = 0;
}
/* localdecomp:end mp_apply_display_registers */

LINKER_REMNANT("asm/mp_core/remnants", func_0027E0D8);
