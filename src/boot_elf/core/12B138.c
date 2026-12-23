#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern s32 D_0013F924_0012AE20[];
extern s32 D_0013F948_0012AE20[];
extern void func_0012ADC8(void);
extern void func_00121B70();
extern s32 func_00124920(void);
extern s32 func_00124970(void);
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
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
extern u8 D_0013F980[];

/* localdecomp:start func_0012B138 */
extern s32 D_0013F910_0012B138[];
extern u8 D_00141480_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 func_0011FC78(s32);
extern void func_00121760_0012B1A8(const char *, ...);

/* Waits for or polls the disc S command RPC. With flag 0 it blocks until the call finishes and
   returns 0; otherwise it returns the RPC's busy status. */
s32 func_0012B138(s32 poll) {
    if (poll == 0) {
        if (D_0013F910_0012B138[0] > 0) {
            func_00121760_0012B1A8(D_00151408_0012B138);
        }
        while (func_00122A10(D_00141480_0012B138) != 0) {
            func_0011FC78(0xFA0);
        }
        return 0;
    }
    return func_00122A10(D_00141480_0012B138);
}
/* localdecomp:end func_0012B138 */

/* localdecomp:start func_0012B1A8 */
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;

extern volatile s32 D_0013F92C;
extern s32 D_0013F910;
extern s32 D_0013F918;
extern s32 D_0013F954;
extern Cd_12B1A8 D_00141480_0012B1A8;
extern char D_00151418[];
extern char D_00151440[];
extern void func_0012AC40_0012B1A8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121760_0012B1A8(const char *, ...);
extern s32 func_0012B138(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630_0012B1A8(Cd_12B1A8 *, u32, s32);

/* Prepares to send a disc S command: takes the S command semaphore, checks that no call is in
   progress and binds the RPC server on first use. Returns 1 with the semaphore held, or 0 if the
   library is busy. */
s32 func_0012B1A8(s32 command) {
    s32 delay;

    func_0012AC40_0012B1A8();
    if (D_0013F92C != func_0011EE70(D_0013F92C)) {
        if (D_0013F910 > 0) {
            func_00121760_0012B1A8(D_00151418, command, D_0013F918);
        }
        return 0;
    }
    D_0013F918 = command;
    if (func_0012B138(1) != 0) {
        func_0011EE40(D_0013F92C);
        return 0;
    }
    func_00121FE8(0);
    if (D_0013F954 >= 0) {
        return 1;
    }
    while (1) {
        if (func_00122630_0012B1A8(&D_00141480_0012B1A8, 0x80000593, 0) < 0) {
            if (D_0013F910 > 0) {
                func_00121760_0012B1A8(D_00151440);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (D_00141480_0012B1A8.serve != 0) {
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    D_0013F954 = 0;
    return 1;
}
/* localdecomp:end func_0012B1A8 */
