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

/* localdecomp:start func_0012B5E8 */
/* libcdvd: mode command over the CD RPC (sema, bind loop, uncached reply); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 x24; } S_12B5E8;

extern s32 func_0012B138(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void func_00121760_0012B5E8();
extern void func_00121F38();
extern s32 func_00122810();
extern s32 func_00124920(void);
extern void func_00124970_0012B5E8(void);
extern void func_0012AC40_0012B5E8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern s32 D_0013F910;
extern volatile s32 D_0013F92C;
extern s32 D_0013F940;
extern s32 D_0013F950;
extern S_12B5E8 D_15A390;
extern s32 D_15A3D0;
extern s32 D_00140B00_0012B5E8[];
extern char D_00151488[];
extern char D_001514A0[];
extern char D_001514C0[];

/* Asks the CD/DVD drive whether it is ready, over remote procedure call 0x8000059A, binding it
   on first use. Returns the drive's answer; if a command is already in flight it returns 6, or
   -1 when mode is 8. */
s32 func_0012B5E8(s32 mode) {
    s32 had_interrupts;
    s32 result;

    if (D_0013F910 > 0) {
        func_00121760_0012B5E8(D_00151488);
    }
    had_interrupts = func_00124920();
    D_0013F940 = 1;
    if (had_interrupts) {
        func_00124970_0012B5E8();
    }
    func_0012AC40_0012B5E8();
    if (D_0013F92C != func_0011EE70(D_0013F92C)) {
        return 6;
    }
    if (func_0012B138(1) != 0) {
        func_0011EE40(D_0013F92C);
        return mode != 8 ? 6 : -1;
    }
    func_00121FE8(0);
    if (D_0013F950 < 0) {
        while (1) {
            s32 spin;
            if (func_00122630(&D_15A390, 0x8000059A, 0) < 0) {
                if (D_0013F910 > 0) {
                    func_00121760_0012B5E8(D_001514A0);
                }
                spin = 0x100000;
                while (--spin != -1) {
                }
            } else if (D_15A390.x24 != 0) {
                D_0013F950 = 0;
                break;
            } else {
                spin = 0x100000;
                while (--spin != -1) {
                }
            }
        }
    }
    D_15A3D0 = mode;
    func_00121F38(&D_15A3D0, 4);
    if (func_00122810(&D_15A390, 0, 0, &D_15A3D0, 4, D_00140B00_0012B5E8, 4, 0, 0) < 0) {
        func_0011EE40(D_0013F92C);
        return mode != 8 ? 6 : -1;
    }
    if (D_0013F910 > 0) {
        func_00121760_0012B5E8(D_001514C0);
    }
    result = *(s32 *)((u32)D_00140B00_0012B5E8 | 0x20000000);
    func_0011EE40(D_0013F92C);
    return result;
}
/* localdecomp:end func_0012B5E8 */

/* localdecomp:start func_0012B800 */
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} Cd_12B800;
extern int D_0013F910;
extern volatile int D_0013F930;
extern int D_0013F940;
extern int D_0013F950;
extern char D_001514A0[];
extern char D_001514C0[];
extern char D_001514D8[];
extern Cd_12B800 D_15A390_0012B800;
extern int D_15A3D0;
extern int D_00141380[];
extern int func_00121760();
extern int func_0011EE40();
extern int func_0011EE70();
extern int func_00121FE8_0012B800();
extern void func_00121F38();
extern int func_0012AC40();
extern int func_0012B5E8();
extern int func_00124920();
extern int func_00124970_0012B800();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();

/* Asks the CD/DVD drive whether it is ready, over remote procedure call 0x8000059C. If that
   server still has not bound after repeated tries, it falls back to func_0012B5E8. Returns the
   drive's answer, or 6 on failure (-1 when mode is 8). */
int func_0012B800(int mode)
{
    int bind_tries;
    int spin;
    int result;
    int next_tries;

    if (D_0013F910 > 0) {
        func_00121760(D_001514D8);
    }
    func_0012AC40();
    if (D_0013F930 != func_0011EE70(D_0013F930)) {
        return mode != 8 ? 6 : -1;
    }
    func_00121FE8_0012B800(0);
    bind_tries = 0;
    if (D_0013F950 < 0) {
        for (;;) {
    bind:
        if (func_00122630(&D_15A390_0012B800, 0x8000059C, 0) < 0) {
            if (D_0013F910 > 0) {
                func_00121760(D_001514A0);
            }
            spin = 0x100000;
            while (spin--) {
            }
            goto bind;
        }
        if (D_15A390_0012B800.serve != 0) {
            D_0013F950 = 0;
            break;
        }
        if (bind_tries > 16) {
            func_0011EE40(D_0013F930);
            return func_0012B5E8(mode);
        }
        next_tries = bind_tries + 1;
        spin = 0x100000;
        while (spin--) {
        }
        bind_tries = next_tries;
        }
    }
    result = func_00124920();
    D_0013F940 = 0;
    if (result) {
        func_00124970_0012B800();
    }
    D_15A3D0 = mode;
    func_00121F38(&D_15A3D0, 4);
    if (func_00122810(&D_15A390_0012B800, 0, 0, &D_15A3D0, 4, D_00141380, 4, 0, 0) < 0) {
        func_0011EE40(D_0013F930);
        return mode != 8 ? 6 : -1;
    }
    if (D_0013F910 > 0) {
        func_00121760(D_001514C0);
    }
    result = *(int *)((u32)D_00141380 | 0x20000000);
    func_0011EE40(D_0013F930);
    return result;
}
/* localdecomp:end func_0012B800 */
