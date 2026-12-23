#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003CE1B0(void);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *D_001DA5F0_003CE098;
extern s32 D_001DA610[2];
extern void func_0038D348(void *, void *);
/* localdecomp:start func_003CE098 */
/* Advances the three 16-bit rotation angles of a sky shell by its spin, steps times, and builds
   the shell's rotation matrix in D_001DA610. Same code as boot_elf's func_003CE450. */
s32 func_003CE098(s32 shell, s32 steps) {
    f32 angles[4] __attribute__((aligned(16)));
    s16 *header = D_001DA5F0_003CE098->arr[shell];
    if (steps > 0) {
        s32 spin_x = (u16)header[5], spin_y = (u16)header[6], spin_z = (u16)header[7];
        s32 next_x, next_y, next_z;
        s32 angle_x = (u16)header[2], angle_y = (u16)header[3], angle_z = (u16)header[4];
        do {
            next_x = angle_x + spin_x;
            next_y = angle_y + spin_y;
            next_z = angle_z + spin_z;
            angle_x = next_x;
            angle_y = next_y;
            angle_z = next_z;
        } while (--steps);
        header[4] = next_z;
        header[3] = next_y;
        header[2] = next_x;
    }
    qzero(angles);
    if (header[2] != 0) angles[0] = header[2] * 9.58738019107841e-05f;
    if (header[3] != 0) angles[1] = header[3] * 9.58738019107841e-05f;
    if (header[4] != 0) angles[2] = header[4] * 9.58738019107841e-05f;
    func_0038D348(D_001DA610, angles);
}
/* localdecomp:end func_003CE098 */

extern s32 func_003CE098(s32, s32);
s32 func_003CE3E0_003CE1B0(s32);
extern s32 D_001D9D00;
extern void *D_001DA5F0_003CE1B0;
extern s32 D_001DA650;
/* localdecomp:start func_003CE1B0 */
/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28_003CE1B0;
extern S_3C8B28_003CE1B0 *D_001DA5F0_003CE098_003CE1B0;
extern s32 D_001DA610_003CE1B0[2];
extern void func_0038D728(void *, void *);

extern s32 func_003CE098_003CE1B0(s32, s32);
s32 func_003CE3E0_003CE1B0(s32);                         /* extern */
extern s32 D_001D9D00_003CE1B0;
extern void *D_001DA5F0_003CE1B0_003CE1B0;
extern s32 D_001DA650_003CE1B0;

/* Rotates and draws every sky shell, advancing the rotation by the frames passed since the last
   call (at most 2). */
void func_003CE1B0(void) {
    s32 elapsed;
    s32 steps;
    s32 shell;

    shell = 0;
    elapsed = D_001D9D00_003CE1B0 - D_001DA650_003CE1B0;
    steps = (elapsed >= 3) ? 2 : elapsed;
    if ((*(s16 *)((u8 *)(D_001DA5F0_003CE1B0_003CE1B0) + 6)) > 0) {
        do {
            func_003CE098_003CE1B0(shell, steps);
            func_003CE3E0_003CE1B0(shell);
            shell += 1;
        } while (shell < (*(s16 *)((u8 *)(D_001DA5F0_003CE1B0_003CE1B0) + 6)));
    }
    D_001DA650_003CE1B0 = D_001D9D00_003CE1B0;
}
/* localdecomp:end func_003CE1B0 */
