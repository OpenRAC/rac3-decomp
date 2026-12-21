#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void input_signal_reply(void);
/* --- end of declarations from other files --- */

typedef struct {
    u32 time;
    u16 key;
} KeyEventHeader;
extern u8 keyboard_modifier_codes[8];

/* localdecomp:start keyboard_is_modifier */
/* keyboard_is_modifier: Return 1 if the key in event matches one of the eight modifier codes.
 * Return 0 for a key that can repeat. */
s32 keyboard_is_modifier(const KeyEventHeader *event) {
    u32 bit;

    for (bit = 0; bit < 8; bit++) {
        if (event->key == keyboard_modifier_codes[bit]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end keyboard_is_modifier */

/* localdecomp:start keyboard_clear_events */
/* keyboard_clear_events: Reset the start and count halfwords of the key queue in keyboard after a
 * read. */
void keyboard_clear_events(s16 *keyboard) {
    keyboard[19] = 0;
    keyboard[18] = 0;
}
/* localdecomp:end keyboard_clear_events */

typedef struct {
    u8 client[0x24];
    void *server;
    s32 reply;
    s32 lock;
    s32 thread;
} InputThreadState;

extern InputThreadState input_device_state;
extern void sce_sif_init_rpc(s32);
extern void func_0011D534(void *, s32, s32);
extern s32 sce_sif_bind_rpc(void *, u32, s32);

LINKER_REMNANT("asm/mp_core/remnants", func_00190CE8);
/* localdecomp:start input_start_poll_thread */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: four stores into the thread parameters D_001E8240 come out in
 * another order (all 120 statement orders were tried). Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 attributes;
    s32 option;
} InputSemaphoreConfig;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
} InputThreadConfig;

extern InputThreadConfig input_poll_thread_config;
extern u8 input_poll_stack[];
extern u8 mp_global_pointer[];
extern char input_reply_error_text[];
extern void input_poll_thread(void);
extern s32 func_00126150(void);
extern s32 func_00126260(InputSemaphoreConfig *);
extern s32 func_00126060(InputThreadConfig *);
extern s32 thread_start_clean(s32, s32);
extern s32 func_001260F0(s32, s32);
extern void func_0011E718(const char *, ...);

/* input_start_poll_thread: Create the reply semaphore and launch the input polling thread at
 * priority on a 6 KiB stack. */
void input_start_poll_thread(s32 priority) {
    InputSemaphoreConfig replyConfig;
    s32 callerThread;
    s32 thread;

    callerThread = func_00126150();
    input_poll_thread_config.stackSize = 0x1800;
    input_poll_thread_config.entry = input_poll_thread;
    input_poll_thread_config.priority = priority;
    input_poll_thread_config.stack = input_poll_stack;
    input_poll_thread_config.gp = mp_global_pointer;
    replyConfig.maximum = 1;
    replyConfig.initial = 0;
    input_device_state.reply = func_00126260(&replyConfig);
    if (input_device_state.reply == -1) {
        func_0011E718(input_reply_error_text);
        while (1) {
        }
    }
    thread = func_00126060(&input_poll_thread_config);
    input_device_state.thread = thread;
    if (thread > 0) {
        thread_start_clean(thread, 0);
    }
    func_001260F0(callerThread, func_001260F0(callerThread, 0x1E));
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl input_start_poll_thread\n"
    ".ent input_start_poll_thread\n"
    "input_start_poll_thread:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $16, 0x20($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	lui $17, %hi(input_device_state_short)\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x40($sp)\n"
    "	jal func_00126150\n"
    "	lui $19, %hi(input_poll_thread_config_short)\n"
    "	lui $5, %hi(input_poll_thread)\n"
    "	lui $6, %hi(input_poll_stack_short)\n"
    "	lui $3, %hi(mp_global_pointer_short)\n"
    "	addiu $5, $5, %lo(input_poll_thread)\n"
    "	addiu $3, $3, %lo(mp_global_pointer_short)\n"
    "	addiu $6, $6, %lo(input_poll_stack_short)\n"
    "	addiu $7, $0, 0x1800\n"
    "	daddu $18, $2, $0\n"
    "	addiu $2, $19, %lo(input_poll_thread_config_short)\n"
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
    "	addiu $3, $17, %lo(input_device_state_short)\n"
    "	addiu $4, $0, -0x1\n"
    "	bne $2, $4, .L00190DA0\n"
    "	sw $2, 0x28($3)\n"
    "	lui $4, %hi(input_reply_error_text)\n"
    "	jal func_0011E718\n"
    "	addiu $4, $4, %lo(input_reply_error_text)\n"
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
    "	addiu $4, $19, %lo(input_poll_thread_config_short)\n"
    "	daddu $4, $2, $0\n"
    "	addiu $2, $17, %lo(input_device_state_short)\n"
    "	blez $4, .L00190DC0\n"
    "	sw $4, 0x30($2)\n"
    "	jal thread_start_clean\n"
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
    ".end input_start_poll_thread\n"
);
#endif
/* localdecomp:end input_start_poll_thread */
/* localdecomp:start input_bind_service */
/* input_bind_service: Clear the RPC client and retry until the input server binds. Return 0 on
 * success. A bind error hangs. */
s32 input_bind_service(void) {
    s32 delay;

    sce_sif_init_rpc(0);
    func_0011D534(&input_device_state, 0, 0x28);
    while (1) {
        if (sce_sif_bind_rpc(&input_device_state, 0x61766973, 0) < 0) {
            while (1) {
            }
        }
        if (input_device_state.server != 0) {
            break;
        }
        delay = 0x10000;
        while (delay--) {
        }
    }
    return 0;
}
/* localdecomp:end input_bind_service */

extern s32 input_device_state_00190EC0[];
extern s32 func_00126290(s32);

/* localdecomp:start input_signal_reply */
/* input_signal_reply: Wake the input thread on RPC completion unless word 14 suppresses
 * notifications. Word 10 holds the reply semaphore. */
void input_signal_reply(void) {
    if (!input_device_state_00190EC0[14]) {
        func_00126290(input_device_state_00190EC0[10]);
    }
}
/* localdecomp:end input_signal_reply */
