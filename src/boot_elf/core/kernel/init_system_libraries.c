#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } S_124988;
extern s32 D_0013E310[];
extern s32 D_0013E314[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 func_0011EE20(void *);
extern u32 D_0013E300[4];
extern u32 D_0013E2F8;
extern void func_00124B80(u32, u32);
extern u32 func_00124A68(u32, u32, void *);
extern u32 *func_00124A28(void);
extern s32 func_001249F0(void);

ASM_FUNC("asm/boot_elf/handwritten", func_00124B80);

/* localdecomp:start func_00124B90 */
extern void func_00124CB8(void);
extern int func_00125130(int);
extern s32 func_00125290(void);
extern void func_00125F38(void);
/* Initializes the kernel-side libraries in order: semaphores, system call table address, alarms,
   the timer system, threads, the ExecPS2 patch, the TLB calls and the callback table. */
void func_00124B90(void) {
    func_00124988();
    func_00124A80();
    func_00124FB8();
    func_00125130(2);
    func_00125290();
    func_0011FAE8();
    func_00124CB8();
    func_00124488();
    func_00125F38();
}
/* localdecomp:end func_00124B90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00124BE4);

ASM_FUNC("asm/boot_elf/handwritten", func_00124BE8);

ASM_FUNC("asm/boot_elf/handwritten", func_00124BF8);
