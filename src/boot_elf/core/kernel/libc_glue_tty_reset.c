#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011F5A8();
extern s32 func_0011F5A0();
extern s32 func_0011F468();
extern s32 func_0011F4F0();
extern s32 func_0011F5C8(s32, s32);
extern s32 func_0011F5C0(void);
extern s32 func_0011F3E8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011F2A0 */
extern s32 D_0013DBE8;
/* Candidate for func_0011F2A0 (boot_elf, PAL retail).
 *
 * Retail reaches the global through lui/%lo, not through $gp:
 *   lui  $v0, %hi(D_0013DBE8)
 *   jr   $ra
 *   sw   $zero, %lo(D_0013DBE8)($v0)
 * With -G8 a sized scalar is small data and gcc emits "sw $zero, off($gp)".
 * An unsized array is never small data, so the global is reached through an
 * alias symbol at the same address (the plain name stays a sized scalar for
 * the rest of the file).
 */

extern s32 D_0013DBE8_0011F2A0[];

/* Clears the flag that records that the debug console has been initialized, so the next read or
   write initializes it again. */
void func_0011F2A0(void) {
    D_0013DBE8_0011F2A0[0] = 0;
}
/* localdecomp:end func_0011F2A0 */

/* localdecomp:start func_0011F2B0 */
extern s32 func_00124920(void);
extern s32 func_00124970(void);

/* Waits for the start of the next vertical blank by clearing and polling its interrupt status
   bit, then clears the bit again. */
void func_0011F2B0(void)
{
    s32 interrupts_were_on;

    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (interrupts_were_on) {
        func_00124970();
    }
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (interrupts_were_on) {
        func_00124970();
    }
}
/* localdecomp:end func_0011F2B0 */

/* localdecomp:start func_0011F340 */
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_0011F190(volatile s32 *flag, volatile long *out);

/* Waits for the next vertical blank, polling both the interrupt status bit and a flag set by the
   kernel, and returns the 64-bit value the kernel stores with that flag, probably the GS status
   register. */
long func_0011F340(void)
{
    volatile s32 vsync_flag;
    volatile long gs_status;
    s32 interrupts_were_on;

    vsync_flag = 0;
    func_0011F190(&vsync_flag, &gs_status);
    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (interrupts_were_on) {
        func_00124970();
    }
    while ((*(volatile u32 *)0x1000F000 & 4) == 0) {
        if (vsync_flag != 0) {
            break;
        }
    }
    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (interrupts_were_on) {
        func_00124970();
    }
    return gs_status;
}
/* localdecomp:end func_0011F340 */

/* localdecomp:start func_0011F3E8 */
/* Low-level write: for file descriptors 1 and 2, initializes the debug console on first use and
   writes count bytes to it. Returns the number written, or -1 for other descriptors or a failed
   initialization. */
s32 func_0011F3E8(s32 fd, const void *data, s32 length)
{
    extern s32 func_001204C0(void);
    extern s32 func_00120278(s8 *data, s32 len);

    if ((u32)(fd - 1) < 2) {
        if (D_0013DBE8 == 0) {
            if (func_001204C0() == 0) {
                return -1;
            }
            D_0013DBE8 = 1;
        }
        return func_00120278((s8 *)data, length);
    }
    return -1;
}
/* localdecomp:end func_0011F3E8 */

/* localdecomp:start func_0011F468 */
/* Low-level read: for file descriptor 0, initializes the debug console on first use and reads up
   to count bytes from it. Returns the number read, or -1 for other descriptors or a failed
   initialization. */
s32 func_0011F468(s32 fd, void *buf, s32 length)
{
    extern s32 func_001204C0(void);
    extern int func_001203F0(char *buf, int n);

    if (fd == 0) {
        if (D_0013DBE8 == 0) {
            if (func_001204C0() == 0) {
                return -1;
            }
            D_0013DBE8 = 1;
        }
        return func_001203F0((char *)buf, length);
    }
    return -1;
}
/* localdecomp:end func_0011F468 */

/* localdecomp:start func_0011F4E0 */
/* Low-level close stub: always fails with -1. */
s32 func_0011F4E0(void) {
    return -1;
}
/* localdecomp:end func_0011F4E0 */

/* localdecomp:start func_0011F4E8 */
/* Low-level seek stub: always fails with -1. */
s32 func_0011F4E8(void) {
    return -1;
}
/* localdecomp:end func_0011F4E8 */

ASM_FUNC("asm/boot_elf/handwritten", func_0011F4F0);

/* localdecomp:start func_0011F5A0 */
/* Reports every file descriptor as a terminal. */
s32 func_0011F5A0(void) {
    return 1;
}
/* localdecomp:end func_0011F5A0 */

/* localdecomp:start func_0011F5A8 */
typedef struct { s32 x0; s32 mode; u8 pad[0x40]; long block_size; } S_11F5A8;
/* Low-level file status stub: reports a character device with no preferred block size. Always
   returns 0. */
s32 func_0011F5A8(s32 fd, S_11F5A8 *status) {
    status->mode = 0x2000;
    status->block_size = 0;
    return 0;
}
/* localdecomp:end func_0011F5A8 */

/* localdecomp:start func_0011F5C0 */
/* Returns 1 as the process id. */
s32 func_0011F5C0(void) {
    return 1;
}
/* localdecomp:end func_0011F5C0 */

/* localdecomp:start func_0011F5C8 */
extern void func_00124F20(s32);
/* Low-level signal stub: for process 1, passes the signal number to func_00124F20, which
   probably ends the program. Always returns 0. */
s32 func_0011F5C8(s32 pid, s32 signal) {
    if (pid == 1) {
        func_00124F20(signal);
    }
    return 0;
}
/* localdecomp:end func_0011F5C8 */
