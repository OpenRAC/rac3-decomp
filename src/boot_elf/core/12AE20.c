#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00122810();
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 func_0012B098(s32);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 D_15A140;
extern void *D_15A144;
extern volatile int D_0013F914;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F934;
extern volatile int D_0013F960;
extern volatile int D_0013F964;
extern int D_15A140;
extern void func_0011EE50(s32);
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12AC40;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F92C;
extern volatile int D_0013F930;
extern volatile int D_0013F934;
extern char D_00151300[];
extern char D_00151310[];
extern char D_00151320[];
extern char D_00151330[];
extern int func_0011EE20();

/* localdecomp:start func_0012AE20 */
extern s32 D_0013F924_0012AE20[];
extern s32 D_0013F948_0012AE20[];
extern void func_0012ADC8(void);
extern void func_00121B70();
extern s32 func_00124920(void);
extern s32 func_00124970(void);

/* Installs the handler for SIF command 0x80000012 with interrupts disabled, flagging the
   installation while it runs. Returns 1. */
s32 func_0012AE20(void) {
    s32 interrupts_were_enabled;
    D_0013F924_0012AE20[0] = 1;
    interrupts_were_enabled = func_00124920();
    func_00121B70(0x80000012, func_0012ADC8, 0);
    if (interrupts_were_enabled != 0) {
        func_00124970();
    }
    D_0013F924_0012AE20[0] = 0;
    D_0013F948_0012AE20[0] = 1;
    return 1;
}
/* localdecomp:end func_0012AE20 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AE98);

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AEA0);

/* localdecomp:start func_0012AEA8 */
/* libcdvd: init-style RPC bind under the sema (D_0013F928); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 serve; } S_12AEA8;

extern void func_0012AC40_0012AEA8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121760_0012AEA8();
extern s32 func_0012B098(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern volatile s32 D_0013F928;
extern s32 D_0013F910;
extern s32 D_0013F91C;
extern s32 D_0013F93C;
extern S_12AEA8 D_00140AD0;
extern char D_001513B8[];
extern char D_001513E0[];

/* Prepares to send a disc N command: takes the N command semaphore, checks that no command is in
   progress and binds the RPC server on first use. Returns 1 with the semaphore held, or 0 if the
   library is busy. */
s32 func_0012AEA8(s32 command) {
    func_0012AC40_0012AEA8();
    if (D_0013F928 != func_0011EE70(D_0013F928)) {
        if (D_0013F910 > 0) {
            func_00121760_0012AEA8(D_001513B8, command, D_0013F91C);
        }
        return 0;
    }
    D_0013F91C = command;
    if (func_0012B098(1) != 0) {
        func_0011EE40(D_0013F928);
        return 0;
    }
    func_00121FE8(0);
    if (D_0013F93C < 0) {
        while (1) {
            s32 delay;
            if (func_00122630(&D_00140AD0, 0x80000595, 0) < 0) {
                if (D_0013F910 > 0) {
                    func_00121760_0012AEA8(D_001513E0);
                }
                delay = 0x100000;
                while (--delay != -1) {
                }
            } else if (D_00140AD0.serve != 0) {
                D_0013F93C = 0;
                break;
            } else {
                delay = 0x100000;
                while (--delay != -1) {
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_0012AEA8 */

/* localdecomp:start func_0012B000 */
extern u8 D_0013F980[];
/* Asks the disc N command server (function 0xE) for its status and returns the reply word,
   probably the drive's ready state. Returns 0 if the command cannot be sent. */
s32 func_0012B000(void) {
    s32 result;
    s32 reply;

    if (func_0012AEA8(2) == 0) {
        return 0;
    }
    result = func_00122810(&D_00140AD0, 0xE, 0, 0, 0, D_0013F980, 4, 0, 0);
    if (result < 0) {
        func_0011EE40(*(s32 *)&D_0013F928);
        return 0;
    }
    reply = *(s32 *)((u32)D_0013F980 | 0x20000000);
    func_0011EE40(*(s32 *)&D_0013F928);
    return reply;
}
/* localdecomp:end func_0012B000 */
