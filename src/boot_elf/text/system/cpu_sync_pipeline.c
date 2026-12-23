#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A1148(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003A1000);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1018);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1040);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1070);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1080);

/* localdecomp:start func_003A1090 */
#include "cpu.h"
/* Waits for the CPU pipeline to drain (the sync.p instruction). */
void func_003A1090(void) {
    CpuSyncP();
}
/* localdecomp:end func_003A1090 */

ASM_FUNC("asm/boot_elf/handwritten", func_003A10A0);

ASM_FUNC("asm/boot_elf/handwritten", func_003A10C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1108);

/* localdecomp:start func_003A1140 */
/* Does nothing. */
s32 func_003A1140(void) {
}
/* localdecomp:end func_003A1140 */

extern s32 D_001D5B94_003A1148;
extern s32 D_001D5B90_003A1148;
extern s32 D_001D5B8C;
extern s32 D_001D6D98;
extern s32 D_001D6D9C_003A1148;
extern s32 D_001D6DA0_003A1148;
extern u8 *D_001D6DA8_003A1148;
extern f32 D_002259B0[];
extern void func_003A8E10(void);
extern void func_00382BF0(s32, s32, s32, f32, f32, f32, f32);
extern void func_003877A0();
extern void func_003A8C70();
extern void func_003B35D0();
/* localdecomp:start func_003A1148 */
/* from frontbin's func_003A0D48 */
extern s32 D_001D5B94_003A1148;
extern s32 D_001D5B90_003A1148;
extern s32 D_001D5B8C;
extern s32 D_001D6D98;
extern s32 D_001D6D9C_003A1148;
extern s32 D_001D6DA0_003A1148;
extern u8 *D_001D6DA8_003A1148;
extern f32 D_002259B0[];
extern void func_003A8E10(void);
extern void func_00382BF0(s32, s32, s32, f32, f32, f32, f32);
extern void func_003877A0();
extern void func_003A8C70();
extern void func_003B35D0();
/* Applies a pending game mode change, once the delay in D_001D6D98 has counted down. It runs the
   leaving steps for mode 1 and the entry steps for modes 1 and 18, sets the requester's done
   flag and makes the pending mode current. */
void func_003A1148(void) {
    s32 current_mode = D_001D5B94_003A1148;
    s32 delay;
    u8 *done_flag;
    s32 new_mode;
    D_001D5B8C = current_mode;
    if (D_001D5B90_003A1148 == -2) return;
    delay = D_001D6D98;
    if (delay > 0) {
        D_001D6D98 = delay - 1;
        return;
    }
    switch (current_mode) {
    case 1:
        func_003A8E10();
        D_002259B0[0] = 0.62f;
        func_00382BF0(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_003877A0();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (D_001D5B90_003A1148) {
    case 1:
        func_003A8C70(D_001D6DA0_003A1148);
        done_flag = D_001D6DA8_003A1148;
        break;
    case 18:
        func_003B35D0(D_001D6D9C_003A1148);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
        done_flag = D_001D6DA8_003A1148;
        break;
    }
    if (done_flag) *done_flag = 1;
    new_mode = D_001D5B90_003A1148;
    D_001D5B90_003A1148 = -2;
    D_001D5B94_003A1148 = new_mode;
    D_001D6DA8_003A1148 = 0;
}
/* localdecomp:end func_003A1148 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A1290);

/* localdecomp:start func_003A12A0 */
extern s32 D_001D6D98;
/* Sets how many updates to wait before the pending game mode change is applied. */
void func_003A12A0(s32 frames) {
    D_001D6D98 = frames;
}
/* localdecomp:end func_003A12A0 */
