#include "common.h"
#include "cpu.h"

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

/* localdecomp:start func_0012AD28 */
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern int func_0011EE30();
extern int func_0011EE40();
extern void func_00121BE8(s32);
extern volatile int D_0013F914;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F92C;
extern volatile int D_0013F930;
extern volatile int D_0013F960;

/* Shuts the disc library down: tells the callback thread to stop, deletes the four semaphores
   and removes the SIF command handler 0x80000012. */
void func_0012AD28(void)
{
    s32 interrupts_were_enabled;

    if (D_0013F914 != 0) {
        D_0013F960 = -1;
        func_0011EE40(D_0013F920);
    }
    func_0011EE30(D_0013F928);
    func_0011EE30(D_0013F92C);
    func_0011EE30(D_0013F930);
    func_0011EE30(D_0013F920);
    interrupts_were_enabled = func_00124920();
    func_00121BE8(0x80000012);
    if (interrupts_were_enabled) {
        func_00124970();
    }
}
/* localdecomp:end func_0012AD28 */

/* localdecomp:start func_0012ADC8 */
extern void (*D_15A148)(s32);
extern void *D_15A14C;
extern s32 D_15A150;
extern s32 D_0013F924;

/* SIF command handler that calls the function in D_15A148 with D_15A150, under its saved $gp.
   Does nothing if there is no function or D_0013F924 is set. */
void func_0012ADC8(void) {
    void (*handler)(s32) = D_15A148;

    if (handler != 0 && D_0013F924 == 0) {
        void *saved_gp = CpuLoadGp(&D_15A14C);
        handler(D_15A150);
        CpuSetGp(saved_gp);
    }
}
/* localdecomp:end func_0012ADC8 */
