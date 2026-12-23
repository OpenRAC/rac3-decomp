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
extern s32 D_0013F910_0012B138[];
extern u8 D_00141480_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 func_0011FC78(s32);
extern void func_00121760_0012B1A8(const char *, ...);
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

/* localdecomp:start func_0012B300 */
/* libcdvd: init RPC bind, then the init call (mode 5 = exit); 2.9-ee-991111 */
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B300;

extern s32 D_0013F924;
extern s32 D_0013F938;
extern s32 D_0013F944;
extern s32 D_0013F948;
extern s32 D_0013F94C;
extern s32 D_0013F950;
extern s32 D_0013F958;
extern s32 D_0013F95C;
extern Cd_12B300 D_15A368;
extern s32 D_15A3C0;
extern s32 D_00140B00[];
extern char D_00151458[];
extern char D_00151478[];
extern void func_00121F38(void *, s32);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_0012AD28(void);
extern void func_0012AC40(void);
extern s32 func_0012AE20(void);

/* Initializes the disc library, or shuts it down when mode is 5: binds the init server, sends
   mode and, except on shutdown, creates the semaphores and installs the poweroff handler.
   Returns 1 on success, 2 if a version word in the reply is below 0x200, and 0 if it cannot be
   done. */
s32 func_0012B300(s32 mode) {
    s32 result;
    s32 init_result;
    s32 delay;
    s32 status;
    s32 version1;
    s32 version2;
    s32 *reply;

    if (func_0012B138(1) != 0) {
        return 0;
    }
    func_00121FE8(0);
    /* FAKEMATCH: volatile access orders this store for sched1 (all four D_0013F924/938 stores needed) */
    *(volatile s32 *)&D_0013F924 = 1;
    D_0013F94C = -1;
    D_0013F93C = -1;
    D_0013F954 = -1;
    D_0013F950 = -1;
    D_0013F958 = -1;
    D_0013F948 = -1;
    /* FAKEMATCH: volatile access orders this store for sched1 (all four D_0013F924/938 stores needed) */
    *(volatile s32 *)&D_0013F938 = 0;
    D_0013F95C++;
    while (1) {
        result = func_00122630(&D_15A368, 0x80000592, 0);
        if (result < 0) {
            if (D_0013F910 > 0) {
                func_00121760_0012B1A8(D_00151458, result, D_0013F95C);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (D_15A368.serve != 0) {
            D_0013F958 = 0;
            D_15A3C0 = mode;
            func_00121F38(&D_15A3C0, 4);
            reply = D_00140B00;
            if (func_00122810(&D_15A368, 0, 0, &D_15A3C0, 4, reply, 0x10, 0, 0) < 0) {
                /* FAKEMATCH: volatile access orders this store for sched1 (all four D_0013F924/938 stores needed) */
                *(volatile s32 *)&D_0013F924 = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    version1 = *(s32 *)((u32)&reply[1] | 0x20000000);
    version2 = *(s32 *)((u32)&reply[2] | 0x20000000);
    status = *(s32 *)((u32)&reply[3] | 0x20000000);
    init_result = 1;
    if (status != 0xFF) {
        if (status == 0xFE) {
            D_0013F910 = 1;
        } else if (version1 / 256 < 2 || version2 / 256 < 2) {
            init_result = 2;
        }
    }
    /* FAKEMATCH: volatile access orders this store for sched1 (all four D_0013F924/938 stores needed) */
    *(volatile s32 *)&D_0013F924 = 0;
    switch (mode) {
    case 5:
        if (D_0013F910 > 0) {
            func_00121760_0012B1A8(D_00151478);
        }
        func_0012AD28();
        D_0013F928 = -1;
        D_0013F92C = -1;
        D_0013F920 = -1;
        D_0013F944 = 0;
        break;
    case 0:
    case 1:
    default:
        func_0012AC40();
        func_0012AE20();
        D_0013F944 = 1;
        break;
    }
    return init_result;
}
/* localdecomp:end func_0012B300 */
