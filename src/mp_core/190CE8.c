#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 client[0x24];
    void *server;
    s32 semaphore;
    s32 lock;
    s32 thread;
} Input_190CE8;

extern Input_190CE8 D_001EB760;
extern void func_00129490(s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00129C38(void *, u32, s32);

LINKER_REMNANT("asm/mp_core/remnants", func_00190CE8);
/* localdecomp:start func_00190CF0 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: four stores into the thread parameters D_001E8240 come out in
 * another order (all 120 statement orders were tried). Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 field10;
    s32 option;
} SemaphoreConfig_190CE8;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
} ThreadConfig_190CE8;

extern ThreadConfig_190CE8 D_001E8240;
extern u8 D_001E8560[];
extern u8 D_00247FC0[];
extern char D_001C2750[];
extern void func_001908B0(void);
extern s32 func_00126150(void);
extern s32 func_00126260(SemaphoreConfig_190CE8 *);
extern s32 func_00126060(ThreadConfig_190CE8 *);
extern s32 func_001271D0(s32, s32);
extern s32 func_001260F0(s32, s32);
extern void func_0011E718(const char *, ...);

void func_00190CF0(s32 priority) {
    SemaphoreConfig_190CE8 sema;
    s32 self;
    s32 thread;

    self = func_00126150();
    D_001E8240.stackSize = 0x1800;
    D_001E8240.entry = func_001908B0;
    D_001E8240.priority = priority;
    D_001E8240.stack = D_001E8560;
    D_001E8240.gp = D_00247FC0;
    sema.maximum = 1;
    sema.initial = 0;
    D_001EB760.semaphore = func_00126260(&sema);
    if (D_001EB760.semaphore == -1) {
        func_0011E718(D_001C2750);
        while (1) {
        }
    }
    thread = func_00126060(&D_001E8240);
    D_001EB760.thread = thread;
    if (thread > 0) {
        func_001271D0(thread, 0);
    }
    func_001260F0(self, func_001260F0(self, 0x1E));
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00190CF0\n"
    ".ent func_00190CF0\n"
    "func_00190CF0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $16, 0x20($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	lui $17, %hi(D_1EB760)\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x40($sp)\n"
    "	jal func_00126150\n"
    "	lui $19, %hi(D_1E8240)\n"
    "	lui $5, %hi(func_001908B0)\n"
    "	lui $6, %hi(D_1E8560)\n"
    "	lui $3, %hi(D_247FC0)\n"
    "	addiu $5, $5, %lo(func_001908B0)\n"
    "	addiu $3, $3, %lo(D_247FC0)\n"
    "	addiu $6, $6, %lo(D_1E8560)\n"
    "	addiu $7, $0, 0x1800\n"
    "	daddu $18, $2, $0\n"
    "	addiu $2, $19, %lo(D_1E8240)\n"
    "	addiu $8, $0, 0x1\n"
    "	sw $3, 0x10($2)\n"
    "	daddu $4, $sp, $0\n"
    "	sw $5, 0x4($2)\n"
    "	sw $16, 0x14($2)\n"
    "	sw $7, 0xC($2)\n"
    "	sw $6, 0x8($2)\n"
    "	sw $8, 0x4($sp)\n"
    "	jal func_00126260\n"
    "	sw $0, 0x8($sp)\n"
    "	addiu $3, $17, %lo(D_1EB760)\n"
    "	addiu $4, $0, -0x1\n"
    "	bne $2, $4, .L00190DA0\n"
    "	sw $2, 0x28($3)\n"
    "	lui $4, %hi(D_001C2750)\n"
    "	jal func_0011E718\n"
    "	addiu $4, $4, %lo(D_001C2750)\n"
    ".L00190D80:\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x1000FFFA\n" /* b .L00190D80 -- raw so ee-as can't pad the short loop */
    "	nop\n"
    "	nop\n"
    ".L00190DA0:\n"
    "	jal func_00126060\n"
    "	addiu $4, $19, %lo(D_1E8240)\n"
    "	daddu $4, $2, $0\n"
    "	addiu $2, $17, %lo(D_1EB760)\n"
    "	blez $4, .L00190DC0\n"
    "	sw $4, 0x30($2)\n"
    "	jal func_001271D0\n"
    "	daddu $5, $0, $0\n"
    ".L00190DC0:\n"
    "	daddu $4, $18, $0\n"
    "	jal func_001260F0\n"
    "	addiu $5, $0, 0x1E\n"
    "	daddu $4, $18, $0\n"
    "	jal func_001260F0\n"
    "	daddu $5, $2, $0\n"
    "	ld $16, 0x20($sp)\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $31, 0x40($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00190CF0\n"
);
#endif
/* localdecomp:end func_00190CF0 */
/* localdecomp:start func_00190DF8 */
s32 func_00190DF8(void) {
    s32 i;

    func_00129490(0);
    func_0011D534(&D_001EB760, 0, 0x28);
    while (1) {
        if (func_00129C38(&D_001EB760, 0x61766973, 0) < 0) {
            while (1) {
            }
        }
        if (D_001EB760.server != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    return 0;
}
/* localdecomp:end func_00190DF8 */
