#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A0B60(u8 *, u32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_003A0B60(u8 *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4A38 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4A38(void) {
    return 1;
}
/* localdecomp:end func_003B4A38 */

/* localdecomp:start func_003B4A40 */
/* Unpacks the job's source (+0xC) to its destination (+0x10) and sets state 2, or state 1 if
   there is no source. Returns 1. */
s32 func_003B4A40(s32 *job) {
    s32 state = 1;
    if (job[3] != 0) {
        if (job[4] != 0) {
            func_003A0B60((u8 *)job[3], job[4]);
        }
        state = 2;
    }
    job[0] = state;
    return 1;
}
/* localdecomp:end func_003B4A40 */

/* localdecomp:start func_003B4A90 */
/* Returns the job's destination (+0x10) if set, else its source (+0xC). */
s32 func_003B4A90(s32 *job) {
    if (job[4] != 0) {
        return job[4];
    }
    return job[3];
}
/* localdecomp:end func_003B4A90 */

/* localdecomp:start func_003B4AB0 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AB0(void) {
    return 1;
}
/* localdecomp:end func_003B4AB0 */

/* localdecomp:start func_003B4AB8 */
/* Returns 2; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AB8(void) {
    return 2;
}
/* localdecomp:end func_003B4AB8 */

/* localdecomp:start func_003B4AC0 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AC0(void) {
    return 0;
}
/* localdecomp:end func_003B4AC0 */

/* localdecomp:start func_003B4AC8 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AC8(void) {
    return 1;
}
/* localdecomp:end func_003B4AC8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B4AD0);

/* localdecomp:start func_003B4AD8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AD8(void) {
    return 0;
}
/* localdecomp:end func_003B4AD8 */

/* localdecomp:start func_003B4AE0 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AE0(void) {
    return 1;
}
/* localdecomp:end func_003B4AE0 */

/* localdecomp:start func_003B4AE8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AE8(void) {
    return 0;
}
/* localdecomp:end func_003B4AE8 */

/* localdecomp:start func_003B4AF0 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AF0(void) {
    return 0;
}
/* localdecomp:end func_003B4AF0 */

/* localdecomp:start func_003B4AF8 */
/* Returns 0; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4AF8(void) {
    return 0;
}
/* localdecomp:end func_003B4AF8 */

/* localdecomp:start func_003B4B00 */
/* Returns 1; probably a fixed-answer method in one of the static objects' vtables. */
s32 func_003B4B00(void) {
    return 1;
}
/* localdecomp:end func_003B4B00 */

/* localdecomp:start func_003B4B08 */
extern void func_00398128(s32, s32);
 
/* Calls func_00398128(0, 0), which hands the path at D_001D5EE8 and an argument list to
   func_003980A0 (probably launching another program). */
void func_003B4B08(void) {
    func_00398128(0, 0);
}
/* localdecomp:end func_003B4B08 */

/* localdecomp:start func_003B4B28 */
extern void func_003BBB68(s32);
extern void func_003B35E0(void *);
extern void func_003B68C0(s32);
extern s32 func_003B8338(void);
extern s32 func_003E8780();
extern void *func_003B5388();
extern void func_003E73B0(void *p);
extern u8 D_00240AF0[];
/* Menu action: opens the save slot screen in mode 2 with D_00240AF0 as the save buffer, and
   calls func_003E73B0 on the menu screen. */
void func_003B4B28(void) {
    func_003BBB68(1);
    func_003B35E0(D_00240AF0);
    func_003B68C0(2);
    func_003E8780(func_003B8338());
    func_003E73B0(func_003B5388());
}
/* localdecomp:end func_003B4B28 */

/* localdecomp:start func_003B4B78 */
extern void func_003BBB68(s32);
extern void func_003B68C0(s32);
extern s32 func_003B8338(void);
extern s32 func_003E8780();
extern void *func_003B5388();
extern void func_003E73B0(void *p);
/* Menu action: opens the save slot screen in mode 1 and calls func_003E73B0 on the menu screen. */
void func_003B4B78(void) {
    func_003B68C0(1);
    func_003BBB68(1);
    func_003E8780(func_003B8338());
    func_003E73B0(func_003B5388());
}
/* localdecomp:end func_003B4B78 */

/* localdecomp:start func_003B4BC0 */
extern s32 func_003B5580(void);
extern s32 func_003E8780();
extern void *func_003B5388();   /* no prototype: func_003B53E0 passes an arg */
extern void func_003E73B0(void *p);
 
/* Menu action: opens the screen returned by func_003B5580 and calls func_003E73B0 on the menu
   screen. */
void func_003B4BC0(void) {
    func_003E8780(func_003B5580());
    func_003E73B0(func_003B5388());
}
/* localdecomp:end func_003B4BC0 */

/* localdecomp:start func_003B4BF8 */
extern u8 D_00227400[];
extern s32 func_00392F00();
extern s32 func_00393058(void *);
/* Queues item 0x2B on the D_00227400 queue (probably a movie) and starts it. */
void func_003B4BF8(void) {
    func_00392F00(D_00227400, 0x2B);
    func_00393058(D_00227400);
}
/* localdecomp:end func_003B4BF8 */
